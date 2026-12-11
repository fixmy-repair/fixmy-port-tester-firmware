"""Map decompiled firmware routines to HDSC 3.2.0 source using assert lines.

The compiler embedded __FILE__ strings and __LINE__ values in DDL_ASSERT
calls. The latter can identify the original driver function exactly when
the source revision agrees. This tool does not rewrite the decompilation.
"""

from bisect import bisect_right
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
IMAGE = (ROOT / "resources/Tail-YCS.bin").read_bytes()
PSEUDOCODE = (ROOT / "recovered/Tail-YCS.decompiled.c").read_text(errors="replace")
DRIVERS = ROOT / "firmware/vendor/HDSC/hc32_ll_driver/src"
BASE = 0xE000


def source_functions(path: Path):
    """Find conventional function definitions in the shipped HDSC source."""
    starts = []
    lines = path.read_text(errors="replace").splitlines()
    for number, line in enumerate(lines, 1):
        if line.lstrip().startswith(("*", "//", "#")) or "(" not in line:
            continue
        match = re.search(r"\b([A-Za-z_]\w*)\s*\(", line)
        if match is None or match.group(1) in {"if", "for", "while", "switch"}:
            continue
        following = next((part.strip() for part in lines[number:] if part.strip()), "")
        if "{" in line[line.find("("):] or following == "{":
            starts.append((number, match.group(1)))
    return starts


def embedded_driver(address: int):
    offset = address - BASE
    if offset < 0 or offset >= len(IMAGE):
        return None
    fragment = IMAGE[offset:offset + 100].split(b"\0", 1)[0]
    match = re.search(rb"hc32_ll_[a-z0-9_]+\.c", fragment)
    return match.group().decode() if match else None


def main():
    headers = list(re.finditer(r"(?m)^/\* ([0-9a-f]{8}) \*/", PSEUDOCODE))
    rows = []
    for index, header in enumerate(headers):
        body = PSEUDOCODE[header.end():headers[index + 1].start() if index + 1 < len(headers) else None]
        function_address = header.group(1)
        candidates = []
        for address_token in re.findall(r"\bs_[A-Za-z0-9_]+_([0-9a-f]{8})\b", body):
            filename = embedded_driver(int(address_token, 16))
            if filename:
                candidates.append(filename)
        if not candidates:
            continue
        filename = max(set(candidates), key=candidates.count)
        source = DRIVERS / filename
        if not source.exists():
            continue
        line_tokens = re.findall(r"FUN_0001159c\([^,]+,\s*(0x[0-9a-f]+|\d+)", body)
        source_lines = source.read_text(errors="replace").splitlines()
        functions = source_functions(source)
        starts = [line for line, _ in functions]
        matched = []
        nearby = []
        for token in line_tokens:
            line_number = int(token, 0)
            if not 1 <= line_number <= len(source_lines):
                continue
            if "DDL_ASSERT" not in source_lines[line_number - 1]:
                for candidate in range(max(1, line_number - 3),
                                       min(len(source_lines), line_number + 3) + 1):
                    if "DDL_ASSERT" not in source_lines[candidate - 1]:
                        continue
                    position = bisect_right(starts, candidate) - 1
                    if position >= 0:
                        nearby.append((functions[position][1], line_number, candidate))
                continue
            position = bisect_right(starts, line_number) - 1
            if position >= 0:
                matched.append((functions[position][1], line_number))
        if matched:
            name = max(set(name for name, _ in matched), key=lambda value: sum(
                item[0] == value for item in matched))
            lines = ",".join(str(number) for found_name, number in matched if found_name == name)
            rows.append((function_address, name, filename, lines, "assert-line-match"))
        elif nearby and len(set(name for name, _, _ in nearby)) == 1:
            name = nearby[0][0]
            lines = ",".join("%d->%d" % (original, actual)
                             for _, original, actual in nearby)
            rows.append((function_address, name, filename, lines, "near-assert-line-match"))
        else:
            rows.append((function_address, "", filename, "", "file-only"))
    output = ROOT / "recovered/vendor_symbol_map.tsv"
    output.write_text("address\tsymbol\tsource\tassert_lines\tconfidence\n" + "\n".join(
        "\t".join(row) for row in rows) + "\n")
    print(f"Mapped {sum(row[4] == 'assert-line-match' for row in rows)} exact and "
          f"{sum(row[4] == 'near-assert-line-match' for row in rows)} near-line symbols; "
          f"{sum(row[4] == 'file-only' for row in rows)} file-only references")
    print(output)


if __name__ == "__main__":
    main()
