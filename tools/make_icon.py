#!/usr/bin/env python3
"""Generate a simple original 512x512 RGB ICON0 image using only Python stdlib."""
import struct
import zlib

W = H = 512
pixels = bytearray()
for y in range(H):
    pixels.append(0)  # PNG filter: None
    for x in range(W):
        # Deep navy background with a warm central board.
        r, g, b = 18, 25, 36
        if 72 <= x < 440 and 72 <= y < 440:
            cell = 46
            if ((x - 72) // cell + (y - 72) // cell) % 2:
                r, g, b = 81, 103, 99
            else:
                r, g, b = 225, 211, 183
        # A simple gold rook-like silhouette, drawn from rectangles.
        if (218 <= x < 294 and 170 <= y < 355) or (190 <= x < 322 and 326 <= y < 370):
            r, g, b = 235, 190, 103
        if (196 <= x < 316 and 145 <= y < 190) and ((x-196)//24)%2 == 0:
            r, g, b = 235, 190, 103
        pixels.extend((r, g, b))

def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)

png = b"\x89PNG\r\n\x1a\n"
png += chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
png += chunk(b"IDAT", zlib.compress(bytes(pixels), 9))
png += chunk(b"IEND", b"")
with open("src/ChessStation/sce_sys/icon0.png", "wb") as f:
    f.write(png)
