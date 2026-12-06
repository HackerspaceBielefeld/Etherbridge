#!/usr/bin/env python3
"""
Compile tests for HwReg with the STM32CubeIDE toolchain.

    py Tools/HwReg/test/run_tests.py [--gxx PATH] [--asm]

Builds hwreg_test.cpp once normally (must succeed) and once per NEG_* case
(must fail with the expected message). --asm prints the generated assembly.
"""

from __future__ import annotations

import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SRC = HERE / "hwreg_test.cpp"

NEGATIVE = {
    "NEG_RANGE": "error_value_not_allowed",
    "NEG_TOO_WIDE": "error_value_out_of_range",
    "NEG_ODD_P": "error_value_not_allowed",
    "NEG_P1": "error_value_not_allowed",
    "NEG_OVERLAP": "the same field is set more than once",
    "NEG_MIXED_REGS": "fields of different registers cannot be combined",
    "NEG_WRITE_RO_FIELD": "constraints not satisfied",
    "NEG_ENUM_TYPE": "invalid conversion|cannot convert|could not convert",
    "NEG_RO_IN_WRITE": "no matching function",
}

FLAGS = [
    "-mcpu=cortex-m33", "-mthumb", "-mfpu=fpv5-sp-d16", "-mfloat-abi=hard",
    "-std=gnu++20", "-Og", "-fno-exceptions", "-fno-rtti", "-fshort-enums",
    "-Wall", "-Wextra", "-pedantic", "-Werror",
    f"-I{ROOT / 'Common'}",
]


def find_gxx(explicit: str | None) -> str:
    if explicit:
        return explicit
    found = shutil.which("arm-none-eabi-g++")
    if found:
        return found
    pattern = "C:/ST/STM32CubeIDE_*/STM32CubeIDE/plugins/*gnu-tools-for-stm32*/tools/bin/arm-none-eabi-g++.exe"
    hits = sorted(glob.glob(pattern))
    if hits:
        return hits[-1]
    sys.exit("arm-none-eabi-g++ not found, use --gxx")


def compile_(gxx: str, defines: list[str], asm: bool = False) -> subprocess.CompletedProcess:
    out = ["-S", "-o", "-"] if asm else ["-fsyntax-only"]
    cmd = [gxx, *FLAGS, *[f"-D{d}" for d in defines], *out, str(SRC)]
    return subprocess.run(cmd, capture_output=True, text=True)


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--gxx")
    ap.add_argument("--asm", action="store_true")
    args = ap.parse_args()
    gxx = find_gxx(args.gxx)

    failed = 0
    res = compile_(gxx, [], asm=True)
    if res.returncode != 0:
        print("FAIL  positive build\n" + res.stderr)
        sys.exit(1)
    print("ok    positive build")
    body = re.search(r"_Z19hwreg_test_sequencev:\n(.*?)\n\s*bx\s+lr", res.stdout, re.S)
    if body:
        instr = [l.strip() for l in body.group(1).splitlines() if l.strip() and not l.strip().startswith((".", "@"))]
        stores = [i for i in instr if i.startswith("str")]
        calls = [i for i in instr if i.startswith("bl")]
        ok = len(calls) == 0 and len(stores) == 3 and not any("sp" in s for s in stores)
        print(f"{'ok  ' if ok else 'FAIL'}  codegen: {len(instr)} instructions, {len(stores)} stores, {len(calls)} calls")
        failed += not ok
        if args.asm:
            print("\n".join("        " + i for i in instr))

    for define, expect in NEGATIVE.items():
        res = compile_(gxx, [define])
        if res.returncode == 0:
            print(f"FAIL  {define}: compiled, but must not")
            failed += 1
        elif not re.search(expect, res.stderr):
            print(f"FAIL  {define}: failed with unexpected message:\n{res.stderr[:1500]}")
            failed += 1
        else:
            print(f"ok    {define}")

    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
