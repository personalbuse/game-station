"""Map candidate panic-location lines to the nearest preceding Rust function.

This heuristic can name an inlined helper rather than the enclosing compiled
function. Use native source and disassembly together to verify a match.
"""
from pathlib import Path
import argparse
import csv
import functools
import re
import sys

PATTERN = re.compile(
    r"^\s*(?:pub(?:\([^)]*\))?\s+)?(?:const\s+)?(?:unsafe\s+)?(?:async\s+)?fn\s+(\w+)"
)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("upstream", type=Path)
    parser.add_argument("candidates", type=Path)
    args = parser.parse_args()

    @functools.lru_cache()
    def contents(file):
        return (args.upstream / file).read_text().splitlines()

    table = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    table.writerow(("start", "end_exclusive", "instruction", "ghidra_entry",
                    "source_location", "nearest_preceding_fn", "source_line"))
    with args.candidates.open() as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            location = row["source"]
            file, line, column = location.rsplit(":", 2)
            line = int(line)
            source = contents(file)
            nearest = ""
            for i, text in enumerate(source[:line], start=1):
                if match := PATTERN.match(text):
                    nearest = f"{match[1]}:{i}"
            table.writerow((row["start"], row["end"], row["lea"],
                            f'{int(row["start"],16)+0x100000:08x}', location,
                            nearest, source[line-1].strip() if line <= len(source) else ""))

if __name__ == "__main__":
    main()
