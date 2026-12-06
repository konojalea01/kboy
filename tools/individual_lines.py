import sys
import ctypes
import re
from pathlib import Path

PATTERN = re.compile(r"\bPREFIX \$[0-9A-Fa-f]{2}\b")

def unique_matching_lines(file_path: Path) -> list[str]:
    unique: dict[str, None] = {}

    with file_path.open("r", encoding="utf-8", errors="replace") as f:
        for raw_line in f:
            line = raw_line.strip()
            if line and PATTERN.search(line):
                unique.setdefault(line, None)

    return sorted(
            unique.keys(),
            key = lambda item: int(item.split("$", 1)[1],16),
            reverse=False,
    )

    #return list(unique.keys())

if len(sys.argv) < 2:
    print(f"Use: python3 {sys.argv[0]} <path>", file=sys.stderr)
    sys.exit(1)

route = Path(sys.argv[1])

so_path = Path(__file__).resolve().parent / "shared" / "validpath.so"

validPathLib = ctypes.CDLL(str(so_path))
validPathLib.isValidPath.argtypes = [ctypes.c_char_p]
validPathLib.isValidPath.restypes = ctypes.c_bool

result = validPathLib.isValidPath(str(route).encode('utf-8'))
print("RESULTS : ", bool(result))

if(bool(result)):
    matches = unique_matching_lines(route)

    for i in matches:
        print(i,"\n")

    print(f"{len(matches)}")
