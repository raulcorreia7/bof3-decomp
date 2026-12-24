cmake_minimum_required(VERSION 3.24)
project(bof3-decomp VERSION 0.1.0 LANGUAGES NONE)

# Period-toolchain PSX images plus optional native host build (docs/toolchain.md#commands).
if(PROJECT_IS_TOP_LEVEL)
  enable_testing()
  set(CMAKE_OPTIMIZE_DEPENDENCIES ON)
endif()

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
set(BLD "${CMAKE_CURRENT_BINARY_DIR}")
set(TOOLS "${ROOT}/tools")

set(BOF3_DECOMP_GENERATOR_PYTHON "" CACHE FILEPATH "Python interpreter for decomp generators")
set(DECOMP_PYTHON "${BOF3_DECOMP_GENERATOR_PYTHON}")
if(NOT DECOMP_PYTHON AND EXISTS "${ROOT}/.venv/bin/python")
  set(DECOMP_PYTHON "${ROOT}/.venv/bin/python")
elseif(NOT DECOMP_PYTHON)
  find_package(Python3 COMPONENTS Interpreter QUIET)
  set(DECOMP_PYTHON "${Python3_EXECUTABLE}")
endif()

find_program(SH_EXE sh)
find_program(ENV_EXE env)

option(BOF3_DECOMP_BUILD_PSX "Configure PS1 retail build and header-probe targets" ${PROJECT_IS_TOP_LEVEL})
set(MISSING_TOOLS "")
foreach(entry IN ITEMS
  ".venv/bin/python|run tools/setup.sh"
  "toolchains/gcc-2.7.2-psx/gcc|run tools/setup.sh"
  "toolchains/psn00b_toolchain/bin/mipsel-none-elf-as|run tools/setup.sh"
  "third_party/maspsx/maspsx.py|run git submodule update --init third_party/maspsx"
)
  string(REPLACE "|" ";" parts "${entry}")
  list(GET parts 0 rel_path)
  list(GET parts 1 fix_msg)
  if(NOT EXISTS "${ROOT}/${rel_path}")
    list(APPEND MISSING_TOOLS "${rel_path} (${fix_msg})")
  endif()
endforeach()

set(HAVE_COMPILER FALSE)
if(BOF3_DECOMP_BUILD_PSX AND MISSING_TOOLS STREQUAL "")
  set(HAVE_COMPILER TRUE)
endif()
set(HAVE_PAYLOADS FALSE)
if(IS_DIRECTORY "${ROOT}/build/bin" OR IS_DIRECTORY "${ROOT}/build/disc")
  set(HAVE_PAYLOADS TRUE)
endif()
set(HAVE_PSYQ FALSE)
if(IS_DIRECTORY "${ROOT}/toolchains/psyq")
  set(HAVE_PSYQ TRUE)
endif()
set(HAVE_GAME FALSE)
if(HAVE_COMPILER AND HAVE_PAYLOADS AND HAVE_PSYQ)
  set(HAVE_GAME TRUE)
endif()

if(HAVE_COMPILER)
  if(NOT SH_EXE OR NOT ENV_EXE)
    message(FATAL_ERROR "PS1 build requires POSIX sh and env")
  endif()
  set(VENV_PYTHON "${ROOT}/.venv/bin/python")
  set(BINUTILS "${ROOT}/bin/internal/binutils")
  set(AS_EXE "${BINUTILS}/as")
  set(LD_EXE "${BINUTILS}/ld")
  set(OBJCOPY_EXE "${BINUTILS}/objcopy")
endif()

if(BOF3_DECOMP_BUILD_PSX AND NOT HAVE_GAME)
  set(REASONS ${MISSING_TOOLS})
  if(NOT HAVE_PAYLOADS)
    list(APPEND REASONS "build/bin or build/disc (extracted retail data)")
  endif()
  if(NOT HAVE_PSYQ)
    list(APPEND REASONS "toolchains/psyq (run tools/setup.sh)")
  endif()
  string(JOIN ", " REASONS_STR ${REASONS})
  message(STATUS "Disc-free build: no game images. Missing: ${REASONS_STR}.")
endif()

if(DECOMP_PYTHON)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${TOOLS}/build/emit_units.py" "${TOOLS}/build/emit_images.py")
  execute_process(COMMAND "${DECOMP_PYTHON}" "${TOOLS}/build/emit_units.py" --output "${BLD}/units.tsv"
    WORKING_DIRECTORY "${ROOT}" COMMAND_ERROR_IS_FATAL ANY)
  execute_process(COMMAND "${DECOMP_PYTHON}" "${TOOLS}/build/emit_images.py" --output-dir "${BLD}/images"
    WORKING_DIRECTORY "${ROOT}" COMMAND_ERROR_IS_FATAL ANY)
endif()

include("${ROOT}/cmake/native.cmake")
include(CheckLanguage)
check_language(C)
option(BOF3_DECOMP_CCACHE "Use ccache as the host C compiler launcher" ON)
option(BOF3_DECOMP_FAST_LINKER "Use wild, mold, or lld for standalone native builds on Linux" ON)
option(BOF3_DECOMP_SPLIT_DWARF "Enable -gsplit-dwarf for standalone native Debug builds on Linux (OFF by default: native_pointers.py reads full DWARF from bof3-native)" OFF)
option(BOF3_DECOMP_TIME_TRACE "Emit compile timing traces for standalone native builds" OFF)

# Configure ccache sloppiness before enable_language(C) so PCH hits work immediately.
if(BOF3_DECOMP_CCACHE AND NOT BOF3_DECOMP_TIME_TRACE AND NOT CMAKE_C_COMPILER_LAUNCHER)
  find_program(BOF3_DECOMP_CCACHE_PROGRAM NAMES ccache)
  if(BOF3_DECOMP_CCACHE_PROGRAM)
    if((NOT DEFINED BOF3_DECOMP_NATIVE_PCH OR BOF3_DECOMP_NATIVE_PCH) AND NOT CMAKE_DISABLE_PRECOMPILE_HEADERS)
      set(_decomp_slop "$ENV{CCACHE_SLOPPINESS}")
      string(REGEX REPLACE "(^|,)pch_defines(,|$)" "\\1\\2" _decomp_slop "${_decomp_slop}")
      string(REGEX REPLACE ",," "," _decomp_slop "${_decomp_slop}")
      string(REGEX REPLACE "^,|,$" "" _decomp_slop "${_decomp_slop}")
      foreach(_item IN ITEMS time_macros include_file_ctime include_file_mtime)
        if(NOT _decomp_slop MATCHES "(^|,)${_item}(,|$)")
          if(_decomp_slop)
            string(APPEND _decomp_slop ",${_item}")
          else()
            set(_decomp_slop "${_item}")
          endif()
        endif()
      endforeach()
      # Avoid pch_defines so ccache never serves a stale .gch after macro-only edits in PCH headers.
      set(CMAKE_C_COMPILER_LAUNCHER "${CMAKE_COMMAND};-E;env;CCACHE_DEPEND=1;CCACHE_SLOPPINESS=${_decomp_slop};${BOF3_DECOMP_CCACHE_PROGRAM}")
    else()
      set(CMAKE_C_COMPILER_LAUNCHER "${BOF3_DECOMP_CCACHE_PROGRAM}")
    endif()
  endif()
endif()
if(CMAKE_C_COMPILER AND DECOMP_PYTHON)
  enable_language(C)
endif()

# Compile options for first-party native objects live here, never at directory scope, so
# add_subdirectory() consumers do not inherit them or see an extra link-library entry.
if(PROJECT_IS_TOP_LEVEL)
  add_library(bof3_native_options INTERFACE)
endif()

if(PROJECT_IS_TOP_LEVEL AND CMAKE_C_COMPILER AND NOT CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
  if(BOF3_DECOMP_FAST_LINKER AND NOT DEFINED CMAKE_LINKER_TYPE
     AND NOT CMAKE_EXE_LINKER_FLAGS MATCHES "-fuse-ld=|--ld-path="
     AND NOT CMAKE_SHARED_LINKER_FLAGS MATCHES "-fuse-ld=|--ld-path=")
    include(CheckLinkerFlag)
    foreach(_spec IN ITEMS WILD:wild:wild MOLD:mold:mold LLD:lld:ld.lld)
      string(REPLACE ":" ";" _p "${_spec}")
      list(GET _p 0 _type)
      list(GET _p 1 _name)
      list(GET _p 2 _bin)
      find_program(_ld_${_name} "${_bin}")
      if(NOT _ld_${_name})
        continue()
      endif()
      if(DEFINED CMAKE_C_USING_LINKER_${_type})
        check_linker_flag(C "${CMAKE_C_USING_LINKER_${_type}}" _ld_${_name}_ok)
        if(_ld_${_name}_ok)
          set(CMAKE_LINKER_TYPE "${_type}")
          message(STATUS "Fast linker (native): ${_name} (CMAKE_LINKER_TYPE=${_type})")
          break()
        endif()
      else()
        foreach(_flag IN ITEMS "-fuse-ld=${_name}" "--ld-path=${_name}")
          if(_flag MATCHES "^--ld-path=" AND NOT (_name STREQUAL "wild" AND CMAKE_C_COMPILER_ID MATCHES "Clang"))
            continue()
          endif()
          check_linker_flag(C "${_flag}" _ld_${_name}_ok)
          if(_ld_${_name}_ok)
            add_link_options("${_flag}")
            message(STATUS "Fast linker (native): ${_name}")
            break()
          endif()
        endforeach()
        if(_ld_${_name}_ok)
          break()
        endif()
      endif()
    endforeach()
  endif()
  if(BOF3_DECOMP_SPLIT_DWARF)
    include(CheckCCompilerFlag)
    check_c_compiler_flag("-gsplit-dwarf" _decomp_has_split_dwarf)
    if(_decomp_has_split_dwarf)
      target_compile_options(bof3_native_options INTERFACE $<$<OR:$<CONFIG:>,$<CONFIG:Debug>>:-gsplit-dwarf>)
      message(STATUS "Split DWARF (native): -gsplit-dwarf")
    endif()
  endif()
endif()
if(PROJECT_IS_TOP_LEVEL AND CMAKE_C_COMPILER AND BOF3_DECOMP_TIME_TRACE)
  set(BOF3_DECOMP_NATIVE_UNITY OFF CACHE BOOL "" FORCE)
  include(CheckCCompilerFlag)
  foreach(_flag IN ITEMS -ftime-trace -ftime-report)
    string(MAKE_C_IDENTIFIER "${_flag}" _flag_var)
    check_c_compiler_flag("${_flag}" "_decomp_has${_flag_var}")
    if(_decomp_has${_flag_var})
      target_compile_options(bof3_native_options INTERFACE "${_flag}")
      message(STATUS "Time trace (native): ${_flag}")
      break()
    endif()
  endforeach()
endif()
_decomp_native_targets()

if(HAVE_COMPILER)
  set(CC_CMD "${VENV_PYTHON}" "${TOOLS}/harness/cc.py" --build-dir "${BLD}")
  set(CC_DEPS "${TOOLS}/harness/cc.py" "${TOOLS}/harness/dmpsx.py")
  set(CPP_INCLUDES -Isrc -Iinclude -isystem include/platform/psx/psyq)
  set(CC_OPT -O2)
  set(CC_TARGET -G0 -funsigned-char -msoft-float -gcoff)
  set(CFLAGS -DTARGET_PSX=1 ${CPP_INCLUDES} ${CC_TARGET}
    -Wa,--aspsx-version=2.56 -Wa,--expand-div -Wa,-G0,-EL,-mips1
    "-Wa,-I${ROOT}/src" "-Wa,-I${ROOT}/build/asm" "-Wa,-I${ROOT}/include/match")
  set(ASFLAGS -G0 -EL -mips1 -Iinclude/match)

  string(JOIN " " PLAIN_FLAGS_STR -DPSX_ABI=1 ${CPP_INCLUDES} ${CC_TARGET} ${CC_OPT})
  file(WRITE "${BLD}/plain-flags.txt" "${PLAIN_FLAGS_STR}\n")
  string(JOIN " " CFLAGS_STR ${CFLAGS})
  file(WRITE "${BLD}/cflags.txt" "${CFLAGS_STR}\n")

  file(GLOB_RECURSE _inc_headers RELATIVE "${ROOT}" "${ROOT}/include/*.h")
  file(GLOB_RECURSE _src_headers RELATIVE "${ROOT}" "${ROOT}/src/*.h")
  set(HEADERS_LIST ${_inc_headers} ${_src_headers})
  list(SORT HEADERS_LIST)
  string(JOIN "\n" HEADERS_TXT ${HEADERS_LIST})
  file(WRITE "${BLD}/headers.txt" "${HEADERS_TXT}\n")

  set(PROBES "")
  foreach(h IN LISTS HEADERS_LIST)
    if(h MATCHES "^include/platform/psx/psyq/")
      continue()
    endif()
    string(REPLACE "/" ";" parts "${h}")
    list(LENGTH parts nparts)
    list(GET parts 0 p0)
    math(EXPR last_idx "${nparts} - 1")
    math(EXPR prev_idx "${nparts} - 2")
    list(GET parts ${last_idx} plast)
    list(GET parts ${prev_idx} pprev)
    set(_probe FALSE)
    if(p0 STREQUAL "include" OR h STREQUAL "src/shared/etc.h" OR plast STREQUAL "${pprev}.h"
       OR (pprev STREQUAL "area" AND plast MATCHES "^world0"))
      set(_probe TRUE)
    elseif(nparts GREATER_EQUAL 5)
      math(EXPR prev2_idx "${nparts} - 3")
      list(GET parts ${prev2_idx} pprev2)
      if(plast STREQUAL "${pprev2}_${pprev}.h")
        set(_probe TRUE)
      endif()
    endif()
    if(_probe)
      string(REPLACE "/" "+" flat_h "${h}")
      set(probe_obj "header-probe+${flat_h}.o")
      add_custom_command(
        OUTPUT "${BLD}/${probe_obj}"
        COMMAND ${CC_CMD} ${CFLAGS} -I. "-DASM_DIR=\"build/asm/exe/slus_004_22\"" ${CC_OPT}
                -MMD -MP -MF "${probe_obj}.d" -include "${h}" -c tools/harness/empty.c -o "${probe_obj}"
        DEPFILE "${BLD}/${probe_obj}.d"
        DEPENDS "${ROOT}/${h}" "${ROOT}/tools/harness/empty.c" ${CC_DEPS}
        WORKING_DIRECTORY "${BLD}" VERBATIM)
      list(APPEND PROBES "${BLD}/${probe_obj}")
    endif()
  endforeach()
  add_custom_target(check-headers
    COMMAND "${TOOLS}/check_configured.sh" headers "${BLD}/headers.txt"
    DEPENDS ${PROBES} WORKING_DIRECTORY "${ROOT}" VERBATIM)
endif()

if(HAVE_GAME)
  execute_process(COMMAND "${VENV_PYTHON}" "${TOOLS}/build/split.py"
    WORKING_DIRECTORY "${ROOT}" OUTPUT_FILE "${BLD}/split-graph.tsv"
    ERROR_VARIABLE _split_err RESULT_VARIABLE _split_rc)
  string(STRIP "${_split_err}" _split_err)
  if(NOT _split_rc EQUAL 0)
    message(FATAL_ERROR "${_split_err}")
  endif()
  message(STATUS "${_split_err}")

  file(GLOB_RECURSE _hand_files RELATIVE "${ROOT}" "${ROOT}/asm/*.s")
  list(FILTER _hand_files INCLUDE REGEX "/hand/[^/]+\\.s$")
  list(SORT _hand_files)
  string(JOIN "\n" HAND_TXT ${_hand_files})
  file(WRITE "${BLD}/hand.txt" "${HAND_TXT}\n")

  string(REPLACE "\\" "\\\\" CDB_ROOT "${ROOT}")
  string(REPLACE "\"" "\\\"" CDB_ROOT "${CDB_ROOT}")
  set(CDB_FLAGS "")
  foreach(flag IN LISTS CFLAGS)
    string(REPLACE "\\" "\\\\" _f "${flag}")
    string(REPLACE "\"" "\\\"" _f "${_f}")
    list(APPEND CDB_FLAGS "\"${_f}\"")
  endforeach()
  string(JOIN ", " CDB_FLAGS_STR ${CDB_FLAGS})
  string(JOIN "\", \"" CDB_OPT_STR ${CC_OPT})

  file(STRINGS "${BLD}/split-graph.tsv" GRAPH_LINES)
  set(UNIT_IMAGES "")
  set(CDB_ENTRIES "")
  set(CONFIGURE_DEPS "")
  set(_cur_image "")

  function(_flush_unit)
    if(NOT _cur_image STREQUAL "")
      set(UNIT_IMAGES ${UNIT_IMAGES} "${_cur_image}" PARENT_SCOPE)
      set("UNIT_FLAT_${_cur_image}" "${_cur_flat}" PARENT_SCOPE)
      set("UNIT_SHA1_${_cur_image}" "${_cur_sha1}" PARENT_SCOPE)
      set("UNIT_SCRIPT_${_cur_image}" "${_cur_script}" PARENT_SCOPE)
      set("UNIT_DISCS_${_cur_image}" "${_cur_discs}" PARENT_SCOPE)
      set("UNIT_SYMMAPS_${_cur_image}" "${_cur_sym_maps}" PARENT_SCOPE)
      set("UNIT_OBJS_${_cur_image}" "${_cur_objs}" PARENT_SCOPE)
    endif()
  endfunction()

  foreach(line IN LISTS GRAPH_LINES)
    string(REPLACE "\t" ";" row "${line}")
    list(GET row 0 kind)
    if(kind STREQUAL "dep")
      list(GET row 1 dep_path)
      list(APPEND CONFIGURE_DEPS "${ROOT}/${dep_path}")
    elseif(kind STREQUAL "target")
      _flush_unit()
      list(GET row 1 _cur_image)
      string(REPLACE "/" "+" _cur_flat "${_cur_image}")
      list(GET row 2 _cur_sha1)
      list(GET row 3 _cur_payload)
      list(GET row 4 _cur_script)
      list(GET row 5 _cur_discs)
      set(_cur_sym_maps "")
      set(_cur_objs "")
    elseif(kind STREQUAL "m")
      list(GET row 1 sym_map)
      list(APPEND _cur_sym_maps "${ROOT}/${sym_map}")
    elseif(kind STREQUAL "c")
      list(GET row 1 obj_name)
      list(GET row 2 src_path)
      list(GET row 3 asm_dir_val)
      get_filename_component(inc_dir "${src_path}" DIRECTORY)
      add_custom_command(
        OUTPUT "${BLD}/${obj_name}"
        COMMAND ${CC_CMD} ${CFLAGS} "-DASM_DIR=\"${asm_dir_val}\"" "-I${inc_dir}" ${CC_OPT}
                -MMD -MP -MF "${obj_name}.d" -c "${src_path}" -o "${obj_name}"
        DEPFILE "${BLD}/${obj_name}.d" DEPENDS "${ROOT}/${src_path}" ${CC_DEPS}
        WORKING_DIRECTORY "${BLD}" VERBATIM)
      list(APPEND _cur_objs "${BLD}/${obj_name}")
      list(APPEND CDB_ENTRIES
        "{\"directory\": \"${CDB_ROOT}\", \"arguments\": [\"clang\", ${CDB_FLAGS_STR}, \"-DASM_DIR=\\\"${asm_dir_val}\\\"\", \"-I${inc_dir}\", \"${CDB_OPT_STR}\", \"-c\", \"${src_path}\"], \"file\": \"${src_path}\", \"output\": \"${obj_name}\"}")
    elseif(kind STREQUAL "s")
      list(GET row 1 obj_name)
      list(GET row 2 src_path)
      set(_extra_dep "")
      if(src_path MATCHES "^build/p2/")
        set(_extra_dep "${ROOT}/${_cur_payload}")
      endif()
      add_custom_command(
        OUTPUT "${BLD}/${obj_name}"
        COMMAND "${ENV_EXE}" -C "${ROOT}" "${AS_EXE}" ${ASFLAGS} -o "${BLD}/${obj_name}" "${src_path}"
        DEPENDS "${ROOT}/${src_path}" ${_extra_dep} WORKING_DIRECTORY "${BLD}" VERBATIM)
      list(APPEND _cur_objs "${BLD}/${obj_name}")
    elseif(kind STREQUAL "b")
      list(GET row 1 obj_name)
      list(GET row 2 src_path)
      add_custom_command(
        OUTPUT "${BLD}/${obj_name}"
        COMMAND "${ENV_EXE}" -C "${ROOT}" "${OBJCOPY_EXE}" -I binary -O elf32-littlemips -B mips
                "${src_path}" "${BLD}/${obj_name}"
        DEPENDS "${ROOT}/${src_path}" WORKING_DIRECTORY "${BLD}" VERBATIM)
      list(APPEND _cur_objs "${BLD}/${obj_name}")
    endif()
  endforeach()
  _flush_unit()

  if(CONFIGURE_DEPS)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CONFIGURE_DEPS})
  endif()

  set(SYMS_TOOL_DEPS "${ROOT}/config/link.toml" "${TOOLS}/build/link_symbols.py"
    "${TOOLS}/bof3/link/symbols.py" "${TOOLS}/bof3/link/inputs.py")
  set(IMAGE_BINS "")
  set(ENGINE_BINS "")
  set(OVERLAY_BINS "")
  set(CHECKSUMS "")

  foreach(image IN LISTS UNIT_IMAGES)
    set(flat "${UNIT_FLAT_${image}}")
    set(retail_sha1 "${UNIT_SHA1_${image}}")
    set(objs "${UNIT_OBJS_${image}}")
    set(link_inputs "${ROOT}/${UNIT_SCRIPT_${image}}"
      "${ROOT}/build/asm/${image}/undefined_syms_auto.txt"
      "${ROOT}/build/asm/${image}/undefined_funcs_auto.txt")
    add_custom_command(
      OUTPUT "${BLD}/${flat}.syms.ld"
      COMMAND "${VENV_PYTHON}" "${TOOLS}/build/link_symbols.py" --root "${ROOT}" --build-dir "${BLD}"
              --target "${image}" --output "${BLD}/${flat}.syms.ld"
      DEPENDS ${objs} ${UNIT_SYMMAPS_${image}} ${link_inputs}
              "${ROOT}/build/ld/${flat}.maps" "${ROOT}/config/${image}/splat.yaml" ${SYMS_TOOL_DEPS}
      WORKING_DIRECTORY "${ROOT}" VERBATIM)
    set(ld_args "")
    foreach(inp IN LISTS link_inputs)
      list(APPEND ld_args -T "${inp}")
    endforeach()
    list(APPEND ld_args -T "${BLD}/${flat}.syms.ld")
    add_custom_command(
      OUTPUT "${BLD}/${flat}.elf" "${BLD}/${flat}.map"
      COMMAND "${SH_EXE}" -c
        "py=$1 tool=$2 root=$3 target=$4 map=$5; shift 5; \"$@\" || { \"$py\" \"$tool\" --root \"$root\" --target \"$target\" --explain \"$map\"; exit 1; }"
        link "${VENV_PYTHON}" "${TOOLS}/build/link_symbols.py" "${ROOT}" "${image}" "${BLD}/${flat}.map"
        "${LD_EXE}" -EL ${ld_args} "-Map=${BLD}/${flat}.map" -o "${BLD}/${flat}.elf"
      DEPENDS ${objs} "${BLD}/${flat}.syms.ld" ${link_inputs} WORKING_DIRECTORY "${BLD}" VERBATIM)
    add_custom_command(
      OUTPUT "${BLD}/${flat}.bin"
      COMMAND "${OBJCOPY_EXE}" -O binary "${BLD}/${flat}.elf" "${BLD}/${flat}.bin"
      DEPENDS "${BLD}/${flat}.elf" WORKING_DIRECTORY "${BLD}" VERBATIM)

    list(APPEND IMAGE_BINS "${BLD}/${flat}.bin")
    if(image MATCHES "^exe/")
      list(APPEND ENGINE_BINS "${BLD}/${flat}.bin")
    else()
      list(APPEND OVERLAY_BINS "${BLD}/${flat}.bin")
    endif()
    list(APPEND CHECKSUMS "${retail_sha1}  ${BLD}/${flat}.bin")

    string(REPLACE " " ";" disc_list "${UNIT_DISCS_${image}}")
    foreach(disc_id IN LISTS disc_list)
      if(disc_id MATCHES "^([^#]+)#(.+)$")
        string(REPLACE "/" "+" emi_key "${CMAKE_MATCH_1}")
        list(APPEND "ARCHIVE_SLOTS_${emi_key}" "${CMAKE_MATCH_2}|${BLD}/${flat}.bin")
      endif()
    endforeach()

    add_custom_target("check-${flat}"
      COMMAND "${SH_EXE}" -c "\"$2\" hand \"$3\" && echo \"$0  $1\" | sha1sum -c -"
        "${retail_sha1}" "${BLD}/${flat}.bin" "${TOOLS}/check_configured.sh" "${BLD}/hand.txt"
      DEPENDS "${BLD}/${flat}.bin" WORKING_DIRECTORY "${ROOT}" VERBATIM)
  endforeach()

  add_custom_target(images ALL DEPENDS ${IMAGE_BINS})
  add_custom_target(engine DEPENDS ${ENGINE_BINS})
  add_custom_target(overlays DEPENDS ${OVERLAY_BINS})

  list(LENGTH CHECKSUMS NUM_CHECKSUMS)
  string(JOIN "\n" CHECKSUMS_TXT ${CHECKSUMS})
  file(WRITE "${BLD}/images.sha1" "${CHECKSUMS_TXT}\n")
  string(JOIN ",\n" CDB_TXT ${CDB_ENTRIES})
  file(WRITE "${BLD}/compile_commands.json" "[\n${CDB_TXT}\n]\n")

  add_custom_target(check
    COMMAND "${SH_EXE}" -c "\"$2\" hand \"$3\" && sha1sum --quiet -c \"$0\" && echo \"check: $1 images match\""
      "${BLD}/images.sha1" "${NUM_CHECKSUMS}" "${TOOLS}/check_configured.sh" "${BLD}/hand.txt"
    DEPENDS ${IMAGE_BINS} WORKING_DIRECTORY "${ROOT}" VERBATIM)

  file(STRINGS "${ROOT}/config/disc.toml" DISC_TOML_LINES REGEX "\\.EMI\"")
  set(ARCHIVES "")
  foreach(line IN LISTS DISC_TOML_LINES)
    if(line MATCHES "\"([^\"]+\\.EMI)\"")
      set(emi "${CMAKE_MATCH_1}")
      string(REPLACE ".EMI" "" emi_stem "${emi}")
      set(folder "build/disc/${emi_stem}")
      string(REPLACE "/" "+" emi_flat "${emi}")
      set(pack_cmd "${VENV_PYTHON}" "${TOOLS}/build/disc.py" pack "${folder}" --output "${BLD}/archive+${emi_flat}")
      set(pack_deps "${ROOT}/${folder}/emi.json" "${TOOLS}/build/disc.py" "${TOOLS}/bof3/emi/archive.py")
      foreach(entry IN LISTS "ARCHIVE_SLOTS_${emi_flat}")
        string(REPLACE "|" ";" slot_pair "${entry}")
        list(GET slot_pair 0 slot_id)
        list(GET slot_pair 1 bin_path)
        list(APPEND pack_cmd --built "${slot_id}" "${bin_path}")
        list(APPEND pack_deps "${bin_path}")
      endforeach()
      add_custom_command(OUTPUT "${BLD}/archive+${emi_flat}" COMMAND ${pack_cmd}
        DEPENDS ${pack_deps} WORKING_DIRECTORY "${ROOT}" VERBATIM)
      list(APPEND ARCHIVES "${BLD}/archive+${emi_flat}")
    endif()
  endforeach()
  add_custom_target(archives DEPENDS ${ARCHIVES})
  add_custom_target(disc
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/disc.py" rebuild --build-dir "${BLD}"
    DEPENDS ${ARCHIVES} ${ENGINE_BINS} WORKING_DIRECTORY "${ROOT}" VERBATIM)

  add_custom_command(
    OUTPUT "${BLD}/objdiff.json" "${BLD}/sdk.json"
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/objdiff_config.py" generate --root "${ROOT}" --build-dir "${BLD}"
    DEPENDS ${IMAGE_BINS} "${ROOT}/config/sdk_units.jsonl" "${TOOLS}/build/objdiff_config.py"
    WORKING_DIRECTORY "${ROOT}" VERBATIM)
  add_custom_target(objdiff DEPENDS "${BLD}/objdiff.json")
  add_custom_target(report
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/objdiff_config.py" report --root "${ROOT}" --build-dir "${BLD}"
    DEPENDS "${BLD}/objdiff.json" WORKING_DIRECTORY "${ROOT}" VERBATIM)
endif()

if(PROJECT_IS_TOP_LEVEL)
  if(SH_EXE AND ENV_EXE)
    file(STRINGS "${TOOLS}/gate.txt" GATE_LINES)
    foreach(row IN LISTS GATE_LINES)
      if(row MATCHES "^#" OR row STREQUAL "")
        continue()
      endif()
      string(REPLACE "|" ";" fields "${row}")
      list(LENGTH fields nfields)
      if(nfields EQUAL 5)
        list(GET fields 3 target_name)
        list(GET fields 4 cmd)
        if(NOT target_name STREQUAL "")
          add_custom_target("${target_name}"
            COMMAND "${ENV_EXE}" "bld=${BLD}" "ref=" "${SH_EXE}" -c "${cmd}"
            WORKING_DIRECTORY "${ROOT}" VERBATIM)
        endif()
      endif()
    endforeach()
  endif()

  add_custom_target(format COMMAND "${TOOLS}/format.sh" WORKING_DIRECTORY "${ROOT}" VERBATIM)
  add_custom_target(pre-push COMMAND "${TOOLS}/pre_push.sh" WORKING_DIRECTORY "${ROOT}" VERBATIM)

  if(EXISTS "${ROOT}/.venv/bin/pytest")
    add_test(NAME tools COMMAND "${ROOT}/.venv/bin/pytest" -q -n auto --dist worksteal -m "not slow" WORKING_DIRECTORY "${ROOT}")
    add_test(NAME tools-slow COMMAND "${ROOT}/.venv/bin/pytest" -q -n auto --dist worksteal -m slow WORKING_DIRECTORY "${ROOT}")
    set_tests_properties(tools tools-slow PROPERTIES TIMEOUT 900)
  elseif(SH_EXE)
    message(STATUS "Tool tests cannot run: pytest is missing. Run tools/setup.sh --dev, then cmake -G Ninja -B build/cmake -S .")
    add_test(NAME tools
      COMMAND "${SH_EXE}" -c "echo 'pytest is missing: run tools/setup.sh --dev, then cmake -G Ninja -B build/cmake -S .' >&2; exit 1")
  else()
    message(STATUS "Tool tests cannot run: pytest is missing.")
  endif()
endif()
