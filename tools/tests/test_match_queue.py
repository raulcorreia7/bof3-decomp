from bof3.source.index import function_symbols
from worklist import classify


def test_absolute_function_needs_matching_section_backed_fallback() -> None:
    lines = [
        "800ab0b8 g O .main 000003b8 Battle_CommitCommand.NON_MATCHING",
        "800ab0b8 g F *ABS* 000003b8 Battle_CommitCommand",
        "800ab0b8 g F *ABS* 00000004 unrelated_alias",
        "800ab0b8 g F *ABS* 00000400 other_alias",
        "800ab0b8 g O .main 000003b8 other_alias.NON_MATCHING",
        "800aed5c g O .main 0000016c Battle_CanTarget.NON_MATCHING",
        "800aed5c g F .main 0000016c Battle_CanTarget",
    ]
    assert set(function_symbols(lines)) == {
        ("Battle_CommitCommand", 0x800AB0B8, 0x3B8),
        ("Battle_CanTarget", 0x800AED5C, 0x16C),
    }


def test_worklist_distinguishes_frame_from_shape() -> None:
    retail = [("0", "addiu", "sp,sp,-48"), ("4", "lw", "v0,0(a0)")]
    different_shape = [retail[0], ("4", "lbu", "v0,0(a0)")]
    different_frame = [("0", "addiu", "sp,sp,-56"), retail[1]]
    assert classify(retail, different_shape)["kind"] == "shape"
    assert classify(retail, different_frame)["kind"] == "frame"
