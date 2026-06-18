#!/usr/bin/env python3
"""
PNG 转 C 数组工具（ARGB8888 格式）
用法: python3 img_to_c.py input.png [output.c]
"""

import sys
import os

try:
    from PIL import Image
except ImportError:
    print("需要安装 Pillow: pip3 install Pillow")
    sys.exit(1)


def img_to_c(input_path, output_path=None):
    img = Image.open(input_path).convert("RGBA")
    w, h = img.size

    if output_path is None:
        base = os.path.splitext(input_path)[0]
        output_path = base + ".c"

    name = os.path.splitext(os.path.basename(input_path))[0]
    name = name.replace("-", "_").replace(" ", "_")

    pixels = []
    for y in range(h):
        for x in range(w):
            r, g, b, a = img.getpixel((x, y))
            # ARGB8888: A<<24 | R<<16 | G<<8 | B
            pixel = (a << 24) | (r << 16) | (g << 8) | b
            pixels.append(pixel)

    with open(output_path, "w") as f:
        f.write(f'/* Auto-generated from {os.path.basename(input_path)} */\n')
        f.write(f'#include "ll_img.h"\n\n')
        f.write(f'static const uint32_t {name}_map[] = {{\n')

        for i, p in enumerate(pixels):
            if i % 8 == 0:
                f.write("    ")
            f.write(f"0x{p:08X}")
            if i < len(pixels) - 1:
                f.write(", ")
            if i % 8 == 7:
                f.write("\n")

        if len(pixels) % 8 != 0:
            f.write("\n")
        f.write("};\n\n")

        f.write(f'const ll_img_dsc_t {name} = {{\n')
        f.write(f'    .header = {{ .w = {w}, .h = {h} }},\n')
        f.write(f'    .data_size = {w} * {h} * 4,\n')
        f.write(f'    .data = (const uint8_t *){name}_map,\n')
        f.write("};\n")

    print(f"OK: {output_path} ({w}x{h}, {len(pixels)*4} bytes)")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("用法: python3 img_to_c.py input.png [output.c]")
        sys.exit(1)

    input_path = sys.argv[1]
    output_path = sys.argv[2] if len(sys.argv) > 2 else None
    img_to_c(input_path, output_path)
