"""Report the SHA-256 of a Windows x86 executable and its on-disk code."""

import argparse
import hashlib
import json
import struct
from pathlib import Path


def fingerprint(data: bytes) -> dict:
    def read(fmt: str, offset: int):
        if offset < 0 or offset + struct.calcsize(fmt) > len(data):
            raise ValueError("Ucięty nagłówek PE")
        return struct.unpack_from(fmt, data, offset)

    if data[:2] != b"MZ":
        raise ValueError("Brak sygnatury MZ")
    (pe_offset,) = read("<I", 0x3C)
    if data[pe_offset:pe_offset + 4] != b"PE\0\0":
        raise ValueError("Brak sygnatury PE")

    coff = pe_offset + 4
    machine, section_count = read("<HH", coff)
    (optional_size,) = read("<H", coff + 16)
    if machine != 0x014C or optional_size < 2 or read("<H", coff + 20) != (0x010B,):
        raise ValueError("Oczekiwano pliku PE32 dla x86")

    section_table = coff + 20 + optional_size
    sections = []
    for index in range(section_count):
        name, virtual_size, rva, raw_size, raw_offset, flags = read(
            "<8sIIII12xI", section_table + index * 40
        )
        if not flags & 0x20:  # IMAGE_SCN_CNT_CODE
            continue
        if not raw_size or raw_offset + raw_size > len(data):
            raise ValueError("Nieprawidłowy zakres sekcji kodu")
        contents = data[raw_offset:raw_offset + raw_size]
        sections.append({
            "name": name.rstrip(b"\0").decode("ascii", errors="backslashreplace"),
            "rva": rva,
            "virtual_size": virtual_size,
            "file_size": raw_size,
            "sha256": hashlib.sha256(contents).hexdigest(),
        })
    if not sections:
        raise ValueError("Brak sekcji kodu")
    return {"machine": "x86", "sha256": hashlib.sha256(data).hexdigest(), "code": sections}


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    args = parser.parse_args()
    try:
        print(json.dumps(fingerprint(args.executable.read_bytes()), indent=2))
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error.strerror if isinstance(error, OSError) else error}\n")


if __name__ == "__main__":
    main()
