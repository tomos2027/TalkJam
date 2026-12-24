#!/usr/bin/env python3
"""Merge PlatformIO build outputs of the TalkJam envs into 0x0-based images
and write them to docs/firmware/ (same layout as docs/build_firmware.py).
"""
import os

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
PIO = os.path.join(REPO, "ijm5stack", ".pio", "build")
FW = os.path.join(REPO, "docs", "firmware")
BOOT_APP0 = os.path.expanduser(
    "~/.platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin")

ENVS = [
    # (pio env, output name, bootloader offset)
    ("core2_talk", "m5stack_core2_talk_merged.bin", 0x1000),
    ("atoms3_talk", "m5atoms3_talk_merged.bin", 0x0),
    ("atom_echo_talk", "m5atom_echo_talk_merged.bin", 0x1000),
]


def merge(env, out_name, boot_off):
    b = os.path.join(PIO, env)
    parts = [
        (boot_off, os.path.join(b, "bootloader.bin")),
        (0x8000, os.path.join(b, "partitions.bin")),
        (0xE000, BOOT_APP0),
        (0x10000, os.path.join(b, "firmware.bin")),
    ]
    segs = []
    end_max = 0
    for off, p in parts:
        with open(p, "rb") as f:
            data = f.read()
        segs.append((off, data))
        end_max = max(end_max, off + len(data))
    buf = bytearray(b"\xFF" * end_max)
    for off, data in segs:
        buf[off:off + len(data)] = data
    out = os.path.join(FW, out_name)
    with open(out, "wb") as f:
        f.write(buf)
    print(f"{env} -> docs/firmware/{out_name} ({end_max} bytes)")


for env, name, off in ENVS:
    merge(env, name, off)
