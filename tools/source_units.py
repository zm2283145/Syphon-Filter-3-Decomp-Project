"""Select the original compiler inputs inside subsystem source files."""

from functools import lru_cache
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
# Each marker names the original object and all manifest symbols it supplies.
_MARKER = re.compile(rb"^/\* SF3 unit: (\w+) \| (\w+(?: \w+)*) \*/\n", re.M)
_MODULES = ("src/main/", "src/missions/", "src/overlays/", "src/bnr/",
            "regional/src/pal/", "regional/src/pal_lang/", "regional/src/menu/",
            "regional/src/retail/")


@lru_cache(maxsize=256)
def _index(path, mtime_ns, size):
    data = path.read_bytes().replace(b"\r\n", b"\n")
    markers = list(_MARKER.finditer(data))
    if not markers or markers[0].start() != 0:
        raise ValueError(f"Missing SF3 unit marker in {path}")
    if data.count(b"/* SF3 unit:") != len(markers):
        raise ValueError(f"Malformed SF3 unit marker in {path}")
    result = {}
    objects = set()
    for i, marker in enumerate(markers):
        stem = marker[1].decode()
        end = markers[i + 1].start() if i + 1 < len(markers) else len(data)
        body = data[marker.end():end]
        if not body.endswith(b"\n") or not body.strip() or stem in objects:
            raise ValueError(f"Invalid or duplicate compiler input {stem} in {path}")
        objects.add(stem)
        # Remove only the separator: some original inputs had no final newline.
        unit = (stem, body[:-1])
        for symbol in marker[2].decode().split():
            if symbol in result:
                raise ValueError(f"Duplicate symbol {symbol} in {path}")
            result[symbol] = unit
    return result


def _select(row):
    source = row["source_path"]
    if not source.startswith(_MODULES) or not source.endswith(".c"):
        return Path(source).stem, None
    path = ROOT / source
    stat = path.stat()
    index = _index(path, stat.st_mtime_ns, stat.st_size)
    items = row.get("items")
    name = items[0]["name"] if items else row.get("function") or row["name"]
    if name not in index:
        raise ValueError(f"No compiler input for {name} in {source}")
    if items and any(index.get(item["name"]) is not index[name] for item in items[1:]):
        raise ValueError(f"Mixed compiler inputs for {name} in {source}")
    return index[name]


def stem(row):
    """Stable object directory, including for a multi-function translation unit."""
    return _select(row)[0]


def key(row):
    return row["source_path"], stem(row)


def contents(row):
    """Canonical LF bytes for attribution, source pins and forced-match checks."""
    body = _select(row)[1]
    if body is None:
        return (ROOT / row["source_path"]).read_bytes().replace(b"\r\n", b"\n")
    return body


def cpp_input(row, folder):
    """Write only the selected source beside its build products, retaining local includes."""
    source = row["source_path"]
    body = _select(row)[1]
    if body is None:
        return [source]
    path = folder / "module.c"
    path.write_bytes(body)
    return ["-iquote", str(Path(source).parent), path.relative_to(ROOT).as_posix()]
