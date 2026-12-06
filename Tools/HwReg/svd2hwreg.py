#!/usr/bin/env python3
"""
svd2hwreg.py - generates typed C++20 register headers (HwReg) from a CMSIS SVD.

Usage (from anywhere):
    py Tools/HwReg/svd2hwreg.py Tools/HwReg/stm32h533.toml

The overlay (TOML) selects the peripherals to generate and adds what the SVD
does not contain or gets wrong: readable enum names, allowed value ranges,
value encoding (bias) and flags that are cleared by writing.

Only the Python standard library is used (xml.etree, tomllib; Python >= 3.11).
"""

from __future__ import annotations

import argparse
import fnmatch
import re
import sys
import tomllib
import xml.etree.ElementTree as ET
from dataclasses import dataclass, field
from pathlib import Path

GENERATOR = "Tools/HwReg/svd2hwreg.py"

CPP_KEYWORDS = {
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor", "bool", "break", "case",
    "catch", "char", "char8_t", "char16_t", "char32_t", "class", "compl", "concept", "const",
    "consteval", "constexpr", "constinit", "const_cast", "continue", "co_await", "co_return",
    "co_yield", "decltype", "default", "delete", "do", "double", "dynamic_cast", "else", "enum",
    "explicit", "export", "extern", "false", "float", "for", "friend", "goto", "if", "inline", "int",
    "long", "mutable", "namespace", "new", "noexcept", "not", "not_eq", "nullptr", "operator", "or",
    "or_eq", "private", "protected", "public", "register", "reinterpret_cast", "requires", "return",
    "short", "signed", "sizeof", "static", "static_assert", "static_cast", "struct", "switch",
    "template", "this", "thread_local", "throw", "true", "try", "typedef", "typeid", "typename",
    "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
}

# Members of hwreg::Reg / hwreg::Field that generated names must not hide.
RESERVED_MEMBERS = {
    "address", "resetValue", "access", "clearOnWrite", "ref", "readRaw", "writeRaw",
    "reg", "value_type", "mask", "pos", "width", "maxRaw", "val", "valUnchecked", "is", "read",
    "encodeChecked", "E",
}


def die(msg: str) -> None:
    print(f"svd2hwreg: error: {msg}", file=sys.stderr)
    sys.exit(1)


def warn(msg: str) -> None:
    print(f"svd2hwreg: warning: {msg}", file=sys.stderr)


def parse_int(text: str | None, default: int | None = None) -> int | None:
    if text is None:
        return default
    t = text.strip().lower()
    if t.startswith("#"):
        return int(t[1:].replace("x", "0"), 2)
    return int(t, 0)


def clean(text: str | None) -> str:
    return re.sub(r"\s+", " ", text or "").strip()


# --------------------------------------------------------------------------- #
#  SVD model
# --------------------------------------------------------------------------- #

@dataclass
class SvdField:
    name: str
    offset: int
    width: int
    access: str
    description: str
    enum_docs: dict[int, str]

    @property
    def mask(self) -> int:
        return ((1 << self.width) - 1) << self.offset


@dataclass
class SvdRegister:
    name: str
    offset: int
    reset: int
    access: str
    description: str
    fields: list[SvdField] = field(default_factory=list)


@dataclass
class SvdPeripheral:
    name: str
    base: int
    description: str
    derived_from: str | None
    registers: list[SvdRegister] = field(default_factory=list)


def field_geometry(f: ET.Element) -> tuple[int, int]:
    if f.find("bitOffset") is not None:
        return parse_int(f.findtext("bitOffset")), parse_int(f.findtext("bitWidth"), 1)
    if f.find("lsb") is not None:
        lsb, msb = parse_int(f.findtext("lsb")), parse_int(f.findtext("msb"))
        return lsb, msb - lsb + 1
    rng = f.findtext("bitRange")
    if rng:
        msb, lsb = (int(x) for x in rng.strip("[]").split(":"))
        return lsb, msb - lsb + 1
    die(f"field {f.findtext('name')}: no bit position")
    return 0, 0


def load_svd(path: Path) -> tuple[ET.Element, dict[str, SvdPeripheral]]:
    root = ET.parse(path).getroot()
    dev_access = root.findtext("access") or "read-write"
    dev_reset = parse_int(root.findtext("resetValue"), 0)

    raw: dict[str, ET.Element] = {p.findtext("name"): p for p in root.find("peripherals")}
    result: dict[str, SvdPeripheral] = {}

    def build(name: str) -> SvdPeripheral:
        if name in result:
            return result[name]
        p = raw[name]
        derived = p.get("derivedFrom")
        per = SvdPeripheral(name, parse_int(p.findtext("baseAddress")), clean(p.findtext("description")), derived)
        if derived:
            per.registers = build(derived).registers
            if not per.description:
                per.description = result[derived].description
        regs_el = p.find("registers")
        if regs_el is not None:
            if regs_el.find("cluster") is not None:
                warn(f"{name}: clusters are not supported and are skipped")
            per_access = p.findtext("access") or dev_access
            per_reset = parse_int(p.findtext("resetValue"), dev_reset)
            regs = []
            for r in regs_el.findall("register"):
                if r.find("dim") is not None:
                    warn(f"{name}.{r.findtext('name')}: register arrays are not supported, skipped")
                    continue
                r_access = r.findtext("access") or per_access
                reg = SvdRegister(
                    name=r.findtext("name"),
                    offset=parse_int(r.findtext("addressOffset")),
                    reset=parse_int(r.findtext("resetValue"), per_reset),
                    access=r_access,
                    description=clean(r.findtext("description")),
                )
                fields_el = r.find("fields")
                for f in (fields_el.findall("field") if fields_el is not None else []):
                    off, width = field_geometry(f)
                    docs = {}
                    ev = f.find("enumeratedValues")
                    if ev is not None:
                        for e in ev.findall("enumeratedValue"):
                            v = e.findtext("value")
                            if v is None or "x" in v.lower().replace("0x", ""):
                                continue  # don't-care patterns are not representable
                            docs[parse_int(v)] = clean(e.findtext("description"))
                    reg.fields.append(SvdField(
                        name=f.findtext("name"), offset=off, width=width,
                        access=f.findtext("access") or r_access,
                        description=clean(f.findtext("description")), enum_docs=docs,
                    ))
                regs.append(reg)
            per.registers = regs
        result[name] = per
        return per

    for n in raw:
        build(n)
    return root, result


# --------------------------------------------------------------------------- #
#  Code generation
# --------------------------------------------------------------------------- #

def cpp_access(svd_access: str) -> str:
    a = svd_access.lower()
    if a == "read-only":
        return "hwreg::Access::ReadOnly"
    if a in ("write-only", "writeonce"):
        return "hwreg::Access::WriteOnly"
    return "hwreg::Access::ReadWrite"


class NameChecker:
    def __init__(self, macros: set[str]):
        self.macros = macros

    def safe(self, name: str, where: str, extra_reserved: set[str] = frozenset()) -> str:
        new = name
        if new in CPP_KEYWORDS or new in self.macros or new in extra_reserved:
            new = name + "_"
            warn(f"{where}: '{name}' collides with a keyword, CMSIS macro or member, renamed to '{new}'")
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", new):
            die(f"{where}: '{name}' is not a valid identifier")
        return new


def strip_prefix(reg_name: str, per: SvdPeripheral) -> str:
    for prefix in (per.name, per.derived_from):
        if prefix and reg_name.startswith(prefix + "_"):
            return reg_name[len(prefix) + 1:]
    return reg_name


def find_twin(name: str, peripherals: dict[str, SvdPeripheral]) -> SvdPeripheral | None:
    for cand in (name + "_S", "SEC_" + name):
        p = peripherals.get(cand)
        if p is not None:
            return p
    return None


def lookup(table: dict, key: str) -> dict:
    """Merges all overlay entries whose (wildcard) key matches, exact key last."""
    merged: dict = {}
    for pattern, value in table.items():
        if pattern != key and fnmatch.fnmatchcase(key, pattern):
            merged.update(value)
    merged.update(table.get(key, {}))
    return merged


def doc_lines(text: str, indent: str) -> list[str]:
    return [f"{indent}/// {text}"] if text else []


def gen_field(f: SvdField, reg_ident: str, reg_name: str, ov: dict, names: NameChecker,
              indent: str, used: set) -> tuple[list[str], dict]:
    where = f"{reg_name}.{f.name}"
    unknown = set(ov) - {"enum", "range", "even", "bias", "doc"}
    if unknown:
        die(f"{where}: unknown overlay keys {sorted(unknown)}")

    ident = names.safe(f.name, where, RESERVED_MEMBERS)
    access = cpp_access(f.access)
    writable = f.access.lower() != "read-only"
    readable = f.access.lower() not in ("write-only", "writeonce")
    bias = int(ov.get("bias", 0))
    max_raw = (1 << f.width) - 1

    lines = doc_lines(clean(ov.get("doc")) or f.description, indent)
    enum = ov.get("enum")
    constants: list[tuple[str, str]] = []

    if enum:
        enum_ident = names.safe(f"{f.name}_E", where)
        if enum_ident in used:
            die(f"{where}: name '{enum_ident}' already used in register {reg_name}")
        used.add(enum_ident)
        lines.append(f"{indent}enum class {enum_ident} : uint32_t")
        lines.append(f"{indent}{{")
        for en, ev in enum.items():
            en_ident = names.safe(en, f"{where} enum", RESERVED_MEMBERS | {"Set", "Clr"})
            raw = int(ev) + bias
            if not 0 <= raw <= max_raw:
                die(f"{where}: enum value {en} = {ev} does not fit into {f.width} bit(s)")
            d = f.enum_docs.get(raw, "")
            lines.append(f"{indent}    {en_ident} = {int(ev)},{'  ///< ' + d if d else ''}")
            constants.append((en_ident, f"E::{en_ident}"))
        lines.append(f"{indent}}};")
        value_type = enum_ident
    elif f.width == 1:
        value_type = "bool"
        constants = [("Set", "true"), ("Clr", "false")]
    else:
        value_type = "uint32_t"
        if f.enum_docs and "doc" not in ov:
            for raw, d in sorted(f.enum_docs.items()):
                lines.append(f"{indent}///   {raw - bias:#x}: {d}")

    check = "hwreg::AnyValue"
    if "range" in ov:
        lo, hi = (int(x) for x in ov["range"])
        if not (0 <= lo + bias and hi + bias <= max_raw):
            die(f"{where}: range [{lo}, {hi}] with bias {bias} does not fit into {f.width} bit(s)")
        check = f"hwreg::{'EvenRange' if ov.get('even') else 'Range'}<{lo}, {hi}>"
    elif ov.get("even"):
        check = f"hwreg::EvenRange<{-bias}, {max_raw - bias}>"

    targs = [reg_ident, f"{f.mask:#010x}u", value_type, access]
    if check != "hwreg::AnyValue" or bias:
        targs.append(check)
    if bias:
        targs.append(str(bias))
    base = f"hwreg::Field<{', '.join(targs)}>"

    if ident in used:
        die(f"{where}: name '{ident}' already used in register {reg_name}")
    used.add(ident)

    if not constants:
        lines.append(f"{indent}struct {ident} : {base} {{}};")
    else:
        lines.append(f"{indent}struct {ident} : {base}")
        lines.append(f"{indent}{{")
        if enum:
            lines.append(f"{indent}    using E = {value_type};")
        maker = "val" if writable else "is"
        if writable or readable:
            for cname, cval in constants:
                lines.append(f"{indent}    static constexpr auto {cname} = {ident}::{maker}({cval});")
        lines.append(f"{indent}}};")
    return lines, ov


def generate_peripheral(svd_name: str, cfg: dict, peripherals: dict[str, SvdPeripheral],
                        names: NameChecker, ns: str, header_info: str) -> tuple[str, str]:
    per = peripherals.get(svd_name)
    if per is None:
        die(f"peripheral {svd_name} not found in SVD")

    unknown = set(cfg) - {"name", "fields", "registers"}
    if unknown:
        die(f"[{svd_name}]: unknown overlay keys {sorted(unknown)}")

    inst = cfg.get("name", svd_name.lower())
    inst = names.safe(inst, svd_name)
    tmpl = names.safe(inst[:1].upper() + inst[1:] + "_", svd_name)
    twin = find_twin(svd_name, peripherals)
    fields_ov: dict = cfg.get("fields", {})
    regs_ov: dict = cfg.get("registers", {})

    # Check that every overlay entry matches something, catches typos.
    all_fields = {f"{strip_prefix(r.name, per)}.{f.name}" for r in per.registers for f in r.fields}
    all_regs = {strip_prefix(r.name, per) for r in per.registers}
    for key in fields_ov:
        if not any(fnmatch.fnmatchcase(k, key) for k in all_fields):
            die(f"[{svd_name}.fields] '{key}' matches no field")
    for key in regs_ov:
        if not any(fnmatch.fnmatchcase(k, key) for k in all_regs):
            die(f"[{svd_name}.registers] '{key}' matches no register")

    guard = f"HWREG_{ns.upper()}_{inst.upper()}_HPP_"
    out = [
        "// GENERATED FILE - DO NOT EDIT.",
        f"// {header_info}",
        f"// Peripheral: {svd_name}{' / ' + twin.name if twin else ''} - {per.description}",
        "",
        f"#ifndef {guard}",
        f"#define {guard}",
        "",
        "#include \"HwReg/HwReg.hpp\"",
        "",
        f"namespace {ns}",
        "{",
        "namespace detail",
        "{",
        "template<uintptr_t Base>",
        f"struct {tmpl}",
        "{",
    ]

    reg_idents: set[str] = set()
    for r in sorted(per.registers, key=lambda x: (x.offset, x.name)):
        rname = strip_prefix(r.name, per)
        rident = names.safe(rname, f"{svd_name}.{r.name}", RESERVED_MEMBERS)
        if rident in reg_idents:
            die(f"{svd_name}: register name '{rident}' used twice")
        reg_idents.add(rident)
        rov = lookup(regs_ov, rname)
        unknown = set(rov) - {"clear_on_write"}
        if unknown:
            die(f"[{svd_name}.registers] {rname}: unknown overlay keys {sorted(unknown)}")
        rargs = [f"Base + {r.offset:#05x}u", f"{r.reset:#010x}u", cpp_access(r.access)]
        if rov.get("clear_on_write"):
            rargs.append("true")
        out += doc_lines(r.description, "    ")
        out.append(f"    struct {rident} : hwreg::Reg<{', '.join(rargs)}>")
        out.append("    {")
        used: set[str] = set()
        first = True
        for f in sorted(r.fields, key=lambda x: x.offset):
            if not first:
                out.append("")
            first = False
            lines, _ = gen_field(f, rident, rname, lookup(fields_ov, f"{rname}.{f.name}"),
                                 names, "        ", used)
            out += lines
        out.append("    };")
        out.append("")
    if out[-1] == "":
        out.pop()

    ns_base = f"{per.base:#010x}u"
    if twin:
        base_expr = f"hwreg::secure ? {twin.base:#010x}u : {ns_base}"
    else:
        base_expr = ns_base
    out += [
        "};",
        "} // namespace detail",
        "",
        f"/// {per.description}",
        f"using {inst} = detail::{tmpl}<{base_expr}>;",
        "",
        f"}} // namespace {ns}",
        "",
        f"#endif /* {guard} */",
        "",
    ]
    return inst, "\n".join(out)


def read_macros(paths: list[Path]) -> set[str]:
    macros: set[str] = set()
    for p in paths:
        if not p.exists():
            die(f"CMSIS header {p} not found")
        macros |= set(re.findall(r"^\s*#\s*define\s+([A-Za-z_]\w*)", p.read_text(errors="replace"), re.M))
    return macros


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("overlay", type=Path, help="overlay TOML file")
    ap.add_argument("--check", action="store_true",
                    help="do not write, exit with 1 if a generated file is out of date")
    args = ap.parse_args()

    ov_path: Path = args.overlay.resolve()
    with ov_path.open("rb") as fh:
        overlay = tomllib.load(fh)
    dev = overlay.pop("device", None)
    if dev is None:
        die("overlay has no [device] table")
    here = ov_path.parent
    svd_path = (here / dev["svd"]).resolve()
    out_dir = (here / dev["out_dir"]).resolve()
    ns = dev.get("namespace", "hw")

    root, peripherals = load_svd(svd_path)
    names = NameChecker(read_macros([(here / p).resolve() for p in dev.get("cmsis_headers", [])]))
    header_info = (f"Source: {svd_path.name} (SVD version {root.findtext('version')}) + {ov_path.name}, "
                   f"generator: {GENERATOR}")

    stale = []
    for svd_name, cfg in overlay.items():
        inst, text = generate_peripheral(svd_name, cfg, peripherals, names, ns, header_info)
        target = out_dir / f"{inst}.hpp"
        old = target.read_text(encoding="utf-8") if target.exists() else None
        if old == text:
            print(f"unchanged  {target}")
            continue
        if args.check:
            stale.append(target)
            continue
        out_dir.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8", newline="\n")
        print(f"written    {target}")
    if stale:
        for s in stale:
            print(f"OUT OF DATE {s}", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
