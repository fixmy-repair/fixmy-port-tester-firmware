"""Cross-check the buildable Type-C pin names against recovered SRAM order."""

from pathlib import Path
import re


root = Path(__file__).resolve().parent.parent
source = (root / "firmware/src/ycs_connectors.c").read_text()
initializer = source.split("type_c_labels[24]", 1)[1].split("};", 1)[0]
source_labels = re.findall(r'"([^"]+)"', initializer)
recovered_rows = (root / "recovered/type_c_pin_labels.tsv").read_text().splitlines()[1:]
recovered_labels = [row.split("\t")[-1] for row in recovered_rows]
if len(source_labels) != 24 or source_labels != recovered_labels:
    raise SystemExit("Type-C source labels differ from recovered pin table")
print("24 source Type-C labels match recovered pointer table")
