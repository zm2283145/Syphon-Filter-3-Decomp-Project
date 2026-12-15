"""Regional MAIN code boundaries. The embedded archive and storage stay outside code."""

import hashlib
import json
import struct

from bootstrap_matching import ROOT
from regional_sdk import sdk_address

RANGES = ROOT / "config/main_code_exclusions.json"
SCOPES = ROOT / "regional/main_scope.json"


def exclusions(b, raw=None):
    """Apply only the US exclusions supported by the same boundaries in this build."""
    result = []
    for us in json.loads(RANGES.read_text())["ranges"]:
        a, size = int(us["start"], 16), us["size"]
        expected = us["sha256"]
        if a == 0x800C6168:
            # German has four additional bytes in the player animation archive.
            end = sdk_address(b, 0x800F2980)
            size += 4 * (b["build"] == "pal-g")
            start = end - size
            expected = json.loads(SCOPES.read_text())[b["version"]]["archive_sha256"]
        elif a >= 0x800F2980:
            start = sdk_address(b, a)
        elif a == 0x800112FC:
            start = a
        elif a < 0x80020000:
            start = a + 0x38
        elif a < 0x800A0000:
            start = a + 0xE8 - 0x158 * (a > 0x80090000 and b["build"] == "pal-g")
        else:
            start = a + (int(b["code_end_exclusive"], 16) - 0x8010B510) - 56 - 4 * (b["build"] == "pal-g")
        if raw is not None:
            off = start - 0x80010000 + 2048
            block = raw[off:off + size]
            if hashlib.sha256(block).hexdigest() != expected:
                raise ValueError(f"Unverified MAIN exclusion at {start:#x}")
            if a == 0x800C6168:
                if block[:4] != bytes.fromhex("5baf8838") or struct.unpack_from("<I", raw, off - 8)[0] != 0x03E00008:
                    raise ValueError("Unverified archive boundary")
        result.append((start, start + size))
    return sorted(result)
