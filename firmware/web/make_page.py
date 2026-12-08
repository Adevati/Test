#!/usr/bin/env python3
"""Packs web/index.html into Gate/page.h (gzipped bytes the finish gate serves).

Run it after editing index.html:  python3 firmware/web/make_page.py
"""
import gzip
import pathlib

here = pathlib.Path(__file__).resolve().parent
html = (here / "index.html").read_bytes()
gz = gzip.compress(html, compresslevel=9, mtime=0)

lines = []
for i in range(0, len(gz), 20):
    lines.append("  " + ",".join(f"0x{b:02x}" for b in gz[i:i + 20]) + ",")

out = here.parent / "Gate" / "page.h"
out.write_text(
    "#pragma once\n"
    "// The tablet page, gzipped. GENERATED from firmware/web/index.html by\n"
    "// firmware/web/make_page.py: edit index.html, then run the script.\n"
    "#include <stddef.h>\n#include <stdint.h>\n\n"
    f"// {len(html)} bytes of HTML, {len(gz)} bytes gzipped\n"
    "static const uint8_t PAGE_GZ[] = {\n" + "\n".join(lines) + "\n};\n"
    "static const size_t PAGE_GZ_LEN = sizeof(PAGE_GZ);\n"
)
print(f"{out}: {len(html)} -> {len(gz)} bytes")
