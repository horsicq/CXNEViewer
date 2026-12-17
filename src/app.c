/* Copyright (c) 2026 hors<horsicq@gmail.com>. SPDX-License-Identifier: MIT */
#include "app.h"

const xxfv_app cxneviewer_app = {
    "CXNEViewer", "cxneviewer", CXNEVIEWER_VERSION,
    "NE (16-bit Windows and OS/2 executable) viewer", "ne",
    "Pages: DOS_HEADER, NE_HEADER, DOS stub, Segments, segment data and relocations,\n"
    "Entry points, Entry table, Resource table, resident/non-resident names,\n"
    "Module references, Imported names, Resource data, Overlay; plus memory map,\n"
    "imports, exports, resources, symbols, strings, entropy, hashes, hex,\n"
    "disassembly and DataStructs structures. Non-NE files show generic pages."};
