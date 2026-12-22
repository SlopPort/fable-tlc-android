"""Verify retail concrete-interface table slots used by SetDoorOpen."""
import argparse
import hashlib
import json
import struct
from pathlib import Path
from prologue_code_anchors import Pe


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    pe = Pe(args.exe)
    digest = hashlib.sha256(pe.data).hexdigest()
    assert digest == "41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10"
    store = pe.read(0x6E7769, 6)
    assert store == bytes.fromhex("c7060c0f2601")
    slots = pe.read(0x1260F0C + 425 * 4, 8)
    assert struct.unpack("<II", slots) == (0x895DB0, 0x895DE0)
    report = {
        "status": "pass",
        "scope": "Static retail concrete-interface table and constructor store; not live observation of the original game process",
        "table": 0x1260F0C,
        "slots": {"425": 0x895DB0, "426": 0x895DE0},
        "constructor_store": {"start": 0x6E7769, "end": 0x6E776F,
                              "sha256": hashlib.sha256(store).hexdigest()},
        "slots_sha256": hashlib.sha256(slots).hexdigest(),
        "exe_sha256": digest,
        "audit_source_sha256": hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
    }
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print("PASS: retail interface slots425/426 and constructor store")


if __name__ == "__main__":
    main()
