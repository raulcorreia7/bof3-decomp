#!/usr/bin/env python3
"""Verify that every pointer-bearing NativeStateRegion in ``bof3-native`` has complete NativePointerSpan coverage.

Compares the runtime ``native_images`` state/pointer tables (dumped via ``bof3-native --dump-spans``)
against the C compiler's own DWARF type graph (``.debug_info`` / ``.debug_abbrev`` / ``.debug_str`` /
``.symtab``) in the linked ELF64 binary. Every data pointer, function pointer, and pointer-sized
typedef (``uptr``, ``sptr``, ``O_TAG``, ``OT_TYPE``) at any nesting depth inside structs, unions,
and arrays of every mutable global must be covered by an emitted ``NativePointerSpan``.

Usage: python3 tools/checks/native_pointers.py build/cmake/bof3-native
"""

from __future__ import annotations

import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path
from typing import NamedTuple

# DWARF tags
DW_TAG_array_type = 0x01
DW_TAG_enumeration_type = 0x04
DW_TAG_member = 0x0D
DW_TAG_pointer_type = 0x0F
DW_TAG_structure_type = 0x13
DW_TAG_subroutine_type = 0x15
DW_TAG_typedef = 0x16
DW_TAG_union_type = 0x17
DW_TAG_subrange_type = 0x21
DW_TAG_base_type = 0x24
DW_TAG_const_type = 0x26
DW_TAG_subprogram = 0x2E
DW_TAG_variable = 0x34
DW_TAG_volatile_type = 0x35
DW_TAG_restrict_type = 0x37

# DWARF attributes
DW_AT_sibling = 0x01
DW_AT_location = 0x02
DW_AT_name = 0x03
DW_AT_byte_size = 0x0B
DW_AT_upper_bound = 0x2F
DW_AT_abstract_origin = 0x31
DW_AT_count = 0x37
DW_AT_data_member_location = 0x38
DW_AT_specification = 0x47
DW_AT_type = 0x49

# DWARF location opcodes
DW_OP_addr = 0x03
DW_OP_plus_uconst = 0x23

# Pointer-sized integer typedefs whose runtime values carry host pointers / OT tags.
PTR_TYPEDEF_NAMES = frozenset({"uptr", "sptr", "O_TAG", "OT_TYPE"})

# DWARF tags we retain when scanning a CU.
_KEEP_TAGS = frozenset(
    {
        DW_TAG_array_type,
        DW_TAG_enumeration_type,
        DW_TAG_member,
        DW_TAG_pointer_type,
        DW_TAG_structure_type,
        DW_TAG_subroutine_type,
        DW_TAG_typedef,
        DW_TAG_union_type,
        DW_TAG_subrange_type,
        DW_TAG_base_type,
        DW_TAG_const_type,
        DW_TAG_variable,
        DW_TAG_volatile_type,
        DW_TAG_restrict_type,
    }
)

_KEEP_ATTRS = frozenset(
    {
        DW_AT_sibling,
        DW_AT_location,
        DW_AT_name,
        DW_AT_byte_size,
        DW_AT_upper_bound,
        DW_AT_abstract_origin,
        DW_AT_count,
        DW_AT_data_member_location,
        DW_AT_specification,
        DW_AT_type,
    }
)


class StateRegion(NamedTuple):
    image: str
    name: str
    rel_addr: int
    size: int


class PointerSpan(NamedTuple):
    image: str
    rel_addr: int
    count: int
    stride: int
    field_offset: int


def _read_uleb128(data: bytes, pos: int) -> tuple[int, int]:
    result = 0
    shift = 0
    while True:
        b = data[pos]
        pos += 1
        result |= (b & 0x7F) << shift
        if (b & 0x80) == 0:
            return result, pos
        shift += 7


def _read_sleb128(data: bytes, pos: int) -> tuple[int, int]:
    result = 0
    shift = 0
    while True:
        b = data[pos]
        pos += 1
        result |= (b & 0x7F) << shift
        shift += 7
        if (b & 0x80) == 0:
            if b & 0x40:
                result -= 1 << shift
            return result, pos


def _read_elf64_sections(data: bytes) -> tuple[dict[str, bytes], int]:
    """Return ELF64 section byte slices and the virtual address of ``native_images``."""
    if data[:4] != b"\x7fELF" or data[4] != 2 or data[5] != 1:
        raise ValueError("expected 64-bit little-endian ELF executable")
    e_shoff = struct.unpack_from("<Q", data, 40)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 58)
    shstr_off = struct.unpack_from("<Q", data, e_shoff + e_shstrndx * e_shentsize + 24)[
        0
    ]
    shstr_sz = struct.unpack_from("<Q", data, e_shoff + e_shstrndx * e_shentsize + 32)[
        0
    ]
    shstr = data[shstr_off : shstr_off + shstr_sz]
    sections: dict[str, bytes] = {}
    for i in range(e_shnum):
        hdr = e_shoff + i * e_shentsize
        sh_name, _sh_type, _flags, _addr, sh_off, sh_size = struct.unpack_from(
            "<IIQQQQ", data, hdr
        )
        end = shstr.index(b"\0", sh_name)
        name = shstr[sh_name:end].decode("utf-8", errors="replace")
        if name in (
            ".debug_info",
            ".debug_abbrev",
            ".debug_str",
            ".symtab",
            ".strtab",
        ):
            sections[name] = data[sh_off : sh_off + sh_size]
    symtab = sections.get(".symtab", b"")
    strtab = sections.get(".strtab", b"")
    ref_addr: int | None = None
    for off in range(0, len(symtab), 24):
        st_name, _info, _other, _shndx, st_value, _st_size = struct.unpack_from(
            "<IBBHQQ", symtab, off
        )
        if st_name == 0:
            continue
        end = strtab.index(b"\0", st_name)
        if strtab[st_name:end] == b"native_images":
            ref_addr = st_value
            break
    if ref_addr is None:
        raise ValueError("symbol 'native_images' not found in .symtab")
    return sections, ref_addr


def _parse_abbrev_table(
    abbrev: bytes, offset: int
) -> dict[int, tuple[int, bool, list[tuple[int, int, int]]]]:
    table: dict[int, tuple[int, bool, list[tuple[int, int, int]]]] = {}
    pos = offset
    n = len(abbrev)
    while pos < n:
        code, pos = _read_uleb128(abbrev, pos)
        if code == 0:
            break
        tag, pos = _read_uleb128(abbrev, pos)
        has_children = abbrev[pos] != 0
        pos += 1
        attrs: list[tuple[int, int, int]] = []
        while True:
            attr, pos = _read_uleb128(abbrev, pos)
            form, pos = _read_uleb128(abbrev, pos)
            if attr == 0 and form == 0:
                break
            if form == 0x21:  # DW_FORM_implicit_const
                val, pos = _read_sleb128(abbrev, pos)
            else:
                val = 0
            attrs.append((attr, form, val))
        table[code] = (tag, has_children, attrs)
    return table


def _read_cstr(buf: bytes, off: int) -> str:
    end = buf.index(b"\0", off)
    return buf[off:end].decode("utf-8", errors="replace")


def _read_form(
    info: bytes,
    pos: int,
    form: int,
    implicit: int,
    addr_size: int,
    cu_start: int,
    debug_str: bytes,
    want: bool,
) -> tuple[object, int]:
    if form == 0x16:  # DW_FORM_indirect
        form, pos = _read_uleb128(info, pos)
    if form == 0x01:  # addr
        val = (
            struct.unpack_from("<Q" if addr_size == 8 else "<I", info, pos)[0]
            if want
            else None
        )
        return val, pos + addr_size
    if form == 0x0B or form == 0x0C:  # data1 / flag
        return (info[pos] if want else None), pos + 1
    if form == 0x05:  # data2
        return (struct.unpack_from("<H", info, pos)[0] if want else None), pos + 2
    if form == 0x06 or form == 0x17 or form == 0x1C or form == 0x1D or form == 0x1F:
        return (struct.unpack_from("<I", info, pos)[0] if want else None), pos + 4
    if form == 0x07 or form == 0x20 or form == 0x24:
        return (struct.unpack_from("<Q", info, pos)[0] if want else None), pos + 8
    if form == 0x08:  # string
        end = info.index(b"\0", pos)
        val = info[pos:end].decode("utf-8", errors="replace") if want else None
        return val, end + 1
    if form == 0x0E:  # strp
        off = struct.unpack_from("<I", info, pos)[0]
        return (_read_cstr(debug_str, off) if want else None), pos + 4
    if form == 0x0D:  # sdata
        val, pos = _read_sleb128(info, pos)
        return (val if want else None), pos
    if form in (0x0F, 0x1A, 0x1B, 0x22, 0x23):  # udata / strx / addrx / listx
        val, pos = _read_uleb128(info, pos)
        return (val if want else None), pos
    if form == 0x10:  # ref_addr (DWARF32)
        return (struct.unpack_from("<I", info, pos)[0] if want else None), pos + 4
    if form == 0x11:  # ref1
        return (cu_start + info[pos] if want else None), pos + 1
    if form == 0x12:  # ref2
        return (
            cu_start + struct.unpack_from("<H", info, pos)[0] if want else None
        ), pos + 2
    if form == 0x13:  # ref4
        return (
            cu_start + struct.unpack_from("<I", info, pos)[0] if want else None
        ), pos + 4
    if form == 0x14:  # ref8
        return (
            cu_start + struct.unpack_from("<Q", info, pos)[0] if want else None
        ), pos + 8
    if form == 0x15:  # ref_udata
        val, pos = _read_uleb128(info, pos)
        return (cu_start + val if want else None), pos
    if form == 0x18 or form == 0x09:  # exprloc / block
        ln, pos = _read_uleb128(info, pos)
        return (info[pos : pos + ln] if want else None), pos + ln
    if form == 0x0A:  # block1
        ln = info[pos]
        pos += 1
        return (info[pos : pos + ln] if want else None), pos + ln
    if form == 0x03:  # block2
        ln = struct.unpack_from("<H", info, pos)[0]
        pos += 2
        return (info[pos : pos + ln] if want else None), pos + ln
    if form == 0x04:  # block4
        ln = struct.unpack_from("<I", info, pos)[0]
        pos += 4
        return (info[pos : pos + ln] if want else None), pos + ln
    if form == 0x19:  # flag_present
        return (True if want else None), pos
    if form == 0x21:  # implicit_const
        return (implicit if want else None), pos
    if form == 0x1E:  # data16
        return None, pos + 16
    if form in (0x25, 0x29):  # strx1 / addrx1
        return None, pos + 1
    if form in (0x26, 0x2A):  # strx2 / addrx2
        return None, pos + 2
    if form in (0x27, 0x2B):  # strx3 / addrx3
        return None, pos + 3
    if form in (0x28, 0x2C):  # strx4 / addrx4
        return None, pos + 4
    raise ValueError(f"unsupported DWARF form 0x{form:x}")


def _decode_op_addr(expr: object, addr_size: int) -> int | None:
    if not isinstance(expr, (bytes, bytearray)) or len(expr) != 1 + addr_size:
        return None
    if expr[0] != DW_OP_addr:
        return None
    return struct.unpack_from("<Q" if addr_size == 8 else "<I", expr, 1)[0]


def _decode_member_offset(val: object) -> int:
    if isinstance(val, int):
        return val
    if isinstance(val, (bytes, bytearray)) and val and val[0] == DW_OP_plus_uconst:
        off, _ = _read_uleb128(bytes(val), 1)
        return off
    return 0


def _parse_cu_vars_and_types(
    info: bytes,
    cu_start: int,
    cu_end: int,
    body_pos: int,
    addr_size: int,
    abbrev_tbl: dict[int, tuple[int, bool, list[tuple[int, int, int]]]],
    debug_str: bytes,
    wanted_addrs: set[int],
) -> tuple[dict[int, int], dict[int, tuple[int, dict[int, object], list[int]]]]:
    """Parse one CU, returning ``addr -> type_die_off`` for wanted globals and the CU's type DIE map."""
    pos = body_pos
    dies: dict[int, tuple[int, dict[int, object], list[int]]] = {}
    decl_types: dict[int, int] = {}
    var_types: dict[int, int] = {}
    # Stack of (parent_die_off_or_None) for tracking children.
    stack: list[int | None] = []
    while pos < cu_end:
        die_off = pos
        code, pos = _read_uleb128(info, pos)
        if code == 0:
            if stack:
                stack.pop()
            continue
        tag, has_children, attrs = abbrev_tbl[code]
        keep = tag in _KEEP_TAGS
        sibling: int | None = None
        parsed: dict[int, object] = {}
        for attr, form, implicit in attrs:
            want = (keep and attr in _KEEP_ATTRS) or (
                tag == DW_TAG_subprogram and attr == DW_AT_sibling
            )
            val, pos = _read_form(
                info, pos, form, implicit, addr_size, cu_start, debug_str, want
            )
            if attr == DW_AT_sibling and isinstance(val, int):
                sibling = val
            elif want:
                parsed[attr] = val
        # Skip subprogram bodies in O(1) via DW_AT_sibling.
        if tag == DW_TAG_subprogram and has_children and sibling is not None:
            pos = sibling
            continue
        if keep:
            if tag == DW_TAG_variable:
                ty = parsed.get(DW_AT_type)
                if isinstance(ty, int):
                    decl_types[die_off] = ty
                addr = _decode_op_addr(parsed.get(DW_AT_location), addr_size)
                if addr is not None and addr in wanted_addrs:
                    if not isinstance(ty, int):
                        spec = parsed.get(DW_AT_specification) or parsed.get(
                            DW_AT_abstract_origin
                        )
                        if isinstance(spec, int):
                            ty = decl_types.get(spec)
                    if isinstance(ty, int):
                        var_types[addr] = ty
            else:
                children: list[int] = []
                dies[die_off] = (tag, parsed, children)
                if stack and stack[-1] is not None and stack[-1] in dies:
                    dies[stack[-1]][2].append(die_off)
        if has_children:
            stack.append(die_off if (keep and tag != DW_TAG_variable) else None)
    return var_types, dies


def _type_byte_size(
    die_off: int,
    dies: dict[int, tuple[int, dict[int, object], list[int]]],
    addr_size: int,
    cache: dict[int, int],
) -> int:
    if die_off in cache:
        return cache[die_off]
    rec = dies.get(die_off)
    if rec is None:
        return 0
    tag, attrs, children = rec
    if DW_AT_byte_size in attrs and isinstance(attrs[DW_AT_byte_size], int):
        sz = attrs[DW_AT_byte_size]
        cache[die_off] = sz
        return sz
    if tag == DW_TAG_pointer_type:
        cache[die_off] = addr_size
        return addr_size
    if tag in (
        DW_TAG_typedef,
        DW_TAG_const_type,
        DW_TAG_volatile_type,
        DW_TAG_restrict_type,
    ):
        sub = attrs.get(DW_AT_type)
        sz = _type_byte_size(sub, dies, addr_size, cache) if isinstance(sub, int) else 0
        cache[die_off] = sz
        return sz
    if tag == DW_TAG_array_type:
        elem = attrs.get(DW_AT_type)
        esz = (
            _type_byte_size(elem, dies, addr_size, cache)
            if isinstance(elem, int)
            else 0
        )
        total = 1
        for ch in children:
            crec = dies.get(ch)
            if crec and crec[0] == DW_TAG_subrange_type:
                cattrs = crec[1]
                if DW_AT_count in cattrs and isinstance(cattrs[DW_AT_count], int):
                    total *= cattrs[DW_AT_count]
                elif DW_AT_upper_bound in cattrs and isinstance(
                    cattrs[DW_AT_upper_bound], int
                ):
                    total *= cattrs[DW_AT_upper_bound] + 1
                else:
                    total = 0
        sz = esz * total
        cache[die_off] = sz
        return sz
    cache[die_off] = 0
    return 0


def _type_pointer_offsets(
    die_off: int,
    dies: dict[int, tuple[int, dict[int, object], list[int]]],
    addr_size: int,
    size_cache: dict[int, int],
    ptr_cache: dict[int, tuple[int, ...]],
) -> tuple[int, ...]:
    """Return sorted relative byte offsets of every pointer/pointer-typedef inside ``die_off``."""
    if die_off in ptr_cache:
        return ptr_cache[die_off]
    rec = dies.get(die_off)
    if rec is None:
        return ()
    tag, attrs, children = rec
    if tag == DW_TAG_pointer_type:
        res: tuple[int, ...] = (0,)
        ptr_cache[die_off] = res
        return res
    if tag == DW_TAG_typedef:
        if attrs.get(DW_AT_name) in PTR_TYPEDEF_NAMES:
            res = (0,)
        else:
            sub = attrs.get(DW_AT_type)
            res = (
                _type_pointer_offsets(sub, dies, addr_size, size_cache, ptr_cache)
                if isinstance(sub, int)
                else ()
            )
        ptr_cache[die_off] = res
        return res
    if tag in (DW_TAG_const_type, DW_TAG_volatile_type, DW_TAG_restrict_type):
        sub = attrs.get(DW_AT_type)
        res = (
            _type_pointer_offsets(sub, dies, addr_size, size_cache, ptr_cache)
            if isinstance(sub, int)
            else ()
        )
        ptr_cache[die_off] = res
        return res
    if tag in (DW_TAG_structure_type, DW_TAG_union_type):
        # Guard against cycles via empty sentinel before recursing.
        ptr_cache[die_off] = ()
        offs: set[int] = set()
        for ch in children:
            crec = dies.get(ch)
            if not crec or crec[0] != DW_TAG_member:
                continue
            cattrs = crec[1]
            mty = cattrs.get(DW_AT_type)
            if not isinstance(mty, int):
                continue
            moff = (
                0
                if tag == DW_TAG_union_type
                else _decode_member_offset(cattrs.get(DW_AT_data_member_location))
            )
            for sub_off in _type_pointer_offsets(
                mty, dies, addr_size, size_cache, ptr_cache
            ):
                offs.add(moff + sub_off)
        res = tuple(sorted(offs))
        ptr_cache[die_off] = res
        return res
    if tag == DW_TAG_array_type:
        elem = attrs.get(DW_AT_type)
        if not isinstance(elem, int):
            ptr_cache[die_off] = ()
            return ()
        eoffs = _type_pointer_offsets(elem, dies, addr_size, size_cache, ptr_cache)
        if not eoffs:
            ptr_cache[die_off] = ()
            return ()
        esz = _type_byte_size(elem, dies, addr_size, size_cache)
        total = 1
        for ch in children:
            crec = dies.get(ch)
            if crec and crec[0] == DW_TAG_subrange_type:
                cattrs = crec[1]
                if DW_AT_count in cattrs and isinstance(cattrs[DW_AT_count], int):
                    total *= cattrs[DW_AT_count]
                elif DW_AT_upper_bound in cattrs and isinstance(
                    cattrs[DW_AT_upper_bound], int
                ):
                    total *= cattrs[DW_AT_upper_bound] + 1
                else:
                    total = 0
        res = tuple(i * esz + o for i in range(total) for o in eoffs)
        ptr_cache[die_off] = res
        return res
    ptr_cache[die_off] = ()
    return ()


def _dump_runtime_tables(binary: Path) -> tuple[list[StateRegion], list[PointerSpan]]:
    run = subprocess.run(
        [str(binary), "--dump-spans"],
        capture_output=True,
        text=True,
        check=True,
    )
    regions: list[StateRegion] = []
    spans: list[PointerSpan] = []
    for line in run.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        if parts[0] == "R":
            regions.append(
                StateRegion(parts[1], parts[2], int(parts[3]), int(parts[4]))
            )
        elif parts[0] == "P":
            spans.append(
                PointerSpan(
                    parts[1],
                    int(parts[2]),
                    int(parts[3]),
                    int(parts[4]),
                    int(parts[5]),
                )
            )
    return regions, spans


def check_binary(binary: Path) -> tuple[int, int, list[str]]:
    """Verify every pointer-bearing NativeStateRegion in ``binary`` has full NativePointerSpan coverage.

    Returns ``(total_regions, missing_regions_count, error_lines)``.
    """
    regions, spans = _dump_runtime_tables(binary)
    data = binary.read_bytes()
    sections, ref_addr = _read_elf64_sections(data)
    info = sections.get(".debug_info", b"")
    abbrev = sections.get(".debug_abbrev", b"")
    debug_str = sections.get(".debug_str", b"")
    if not info or not abbrev:
        return (
            len(regions),
            0,
            [
                f"native-pointers: {binary} has no DWARF .debug_info/.debug_abbrev (build native_game with -g)"
            ],
        )

    wanted_addrs = {ref_addr + r.rel_addr for r in regions}
    abbrev_cache: dict[
        int, dict[int, tuple[int, bool, list[tuple[int, int, int]]]]
    ] = {}
    # Map ELF virtual address -> sorted tuple of relative pointer byte offsets from DWARF.
    dwarf_ptrs: dict[int, tuple[int, ...]] = {}
    pos = 0
    n = len(info)
    while pos < n:
        cu_start = pos
        unit_len = struct.unpack_from("<I", info, pos)[0]
        pos += 4
        cu_end = pos + unit_len
        version = struct.unpack_from("<H", info, pos)[0]
        pos += 2
        if version == 5:
            _unit_type = info[pos]
            addr_size = info[pos + 1]
            abbrev_off = struct.unpack_from("<I", info, pos + 2)[0]
            pos += 6
        elif version in (2, 3, 4):
            abbrev_off = struct.unpack_from("<I", info, pos)[0]
            addr_size = info[pos + 4]
            pos += 5
        else:
            pos = cu_end
            continue
        if abbrev_off not in abbrev_cache:
            abbrev_cache[abbrev_off] = _parse_abbrev_table(abbrev, abbrev_off)
        var_types, dies = _parse_cu_vars_and_types(
            info,
            cu_start,
            cu_end,
            pos,
            addr_size,
            abbrev_cache[abbrev_off],
            debug_str,
            wanted_addrs,
        )
        if var_types:
            size_cache: dict[int, int] = {}
            ptr_cache: dict[int, tuple[int, ...]] = {}
            for addr, ty_off in var_types.items():
                offs = _type_pointer_offsets(
                    ty_off, dies, addr_size, size_cache, ptr_cache
                )
                prev = dwarf_ptrs.get(addr)
                if prev is None or len(offs) > len(prev):
                    dwarf_ptrs[addr] = offs
        pos = cu_end

    # Index emitted NativePointerSpan covered addresses per image.
    covered_by_img: dict[str, set[int]] = defaultdict(set)
    for sp in spans:
        s = covered_by_img[sp.image]
        base = ref_addr + sp.rel_addr + sp.field_offset
        stride = sp.stride
        for i in range(sp.count):
            s.add(base + i * stride)

    errors: list[str] = []
    missing_regions = 0
    missing_dwarf = 0
    for r in regions:
        vaddr = ref_addr + r.rel_addr
        if vaddr not in dwarf_ptrs:
            missing_dwarf += 1
            errors.append(
                f"{r.image} {r.name} (size={r.size}): no DWARF variable found at vaddr 0x{vaddr:x}"
            )
            continue
        expected = dwarf_ptrs[vaddr]
        if not expected:
            continue
        cov = covered_by_img.get(r.image, set())
        uncovered = [off for off in expected if (vaddr + off) not in cov]
        if uncovered:
            missing_regions += 1
            sample = ", ".join(f"+0x{o:X}" for o in uncovered[:8])
            more = f" (+{len(uncovered) - 8} more)" if len(uncovered) > 8 else ""
            errors.append(
                f"{r.image} {r.name} (size=0x{r.size:X}): missing {len(uncovered)}/{len(expected)} "
                f"pointer span(s) at {sample}{more}"
            )
    return len(regions), missing_regions, errors


def main() -> int:
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <path/to/bof3-native>", file=sys.stderr)
        return 2
    binary = Path(sys.argv[1])
    total, missing, errors = check_binary(binary)
    if errors:
        for line in errors:
            print(f"native-pointers: {line}", file=sys.stderr)
        print(
            f"native-pointers: {missing} pointer-bearing region(s) missing spans "
            f"({len(errors)} error(s) across {total} state regions)",
            file=sys.stderr,
        )
        return 1
    print(
        f"native-pointers: all pointer-bearing globals covered across {total} state regions"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
