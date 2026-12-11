"""Compare the reconstructed panel table with the supplied image's decompilation."""

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
PSEUDOCODE = ROOT / "recovered/Tail-YCS.decompiled.c"
SOURCE = ROOT / "firmware/src/ycs_lcd.c"


def original_steps(text: str) -> list[tuple[int, tuple[int, ...]]]:
    body = text.split("void init_lcd_panel(void)", 1)[1]
    body = body.split("set_lcd_rotation(0);", 1)[0]
    body = body.split("DDL_DelayMS(0x78);", 1)[1]
    steps: list[tuple[int, tuple[int, ...]]] = []
    for operation, value in re.findall(r"lcd_(command|data8)\((0x[0-9a-f]+|\d+)\);", body):
        number = int(value, 0)
        if operation == "command":
            steps.append((number, ()))
        else:
            command, values = steps[-1]
            steps[-1] = (command, values + (number,))
    return steps


def reconstructed_steps(text: str) -> list[tuple[int, tuple[int, ...]]]:
    table = text.split("static const lcd_init_step_t init_steps[] = {", 1)[1]
    table = table.split("\n};", 1)[0]
    steps: list[tuple[int, tuple[int, ...]]] = []
    for command, count, data in re.findall(
        r"\{(0x[0-9A-Fa-f]+), (\d+), \{([^}]*)\}\}", table
    ):
        values = tuple(int(value.strip(), 0) for value in data.split(","))
        assert len(values) == int(count), (command, count, values)
        steps.append((int(command, 0), values))
    # The original issues 0x36 immediately before calling set_lcd_rotation(0).
    return steps + [(0x36, ())]


def main() -> None:
    expected = original_steps(PSEUDOCODE.read_text(encoding="utf-8"))
    actual = reconstructed_steps(SOURCE.read_text(encoding="utf-8"))
    assert actual == expected, next(
        ((i, a, b) for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
        (len(actual), len(expected)),
    )
    print(f"Verified {len(actual)} LCD commands and their data against the image")


if __name__ == "__main__":
    main()
