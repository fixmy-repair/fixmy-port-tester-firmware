"""Inventory serial control calls in the supplied updater bytecode.

Reads the packaged EXE and its four selected Python modules. It does not
execute the updater, open a COM port, or send a packet to the tester.
"""

from pathlib import Path

from xdis.load import load_module

from extract_updater import OUTPUT, main as extract_updater


MODULES = ("main", "Uart_Handlers", "Ota_Handlers", "ConfigJson")
CONTROL_NAMES = {
    "setDataTerminalReady", "setRequestToSend", "setBreakEnabled",
    "setDTR", "setRTS", "dtr", "rts", "break_condition",
}


def walk(code):
    yield code
    for value in code.co_consts:
        if hasattr(value, "co_names") and hasattr(value, "co_consts"):
            yield from walk(value)


def inspect(directory: Path) -> dict[str, list[tuple[str, list[str]]]]:
    result = {}
    for name in MODULES:
        code = load_module(str(directory / f"{name}.pyc"))[3]
        result[name] = [
            (method.co_name, sorted(CONTROL_NAMES.intersection(method.co_names)))
            for method in walk(code)
        ]
    return result


def main() -> None:
    extract_updater()
    for module, methods in inspect(OUTPUT).items():
        print(f"{module}: {len(methods)} code objects")
        for method, matches in methods:
            if matches:
                print(f"  {method}: serial-line control names {matches}")
        if not any(matches for _, matches in methods):
            print("  no DTR/RTS/break control names in these code objects")


if __name__ == "__main__":
    main()
