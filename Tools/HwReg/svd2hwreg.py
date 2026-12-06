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
    "address", "resetValue", "access", "clearOnWrite", "writeDefault", "ref", "readRaw", "writeRaw", "refAs",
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
    # ST SVDs contain mangled HTML such as "tless thansub>DTSless than/sub>"
    text = re.sub(r"less than/?(sub|sup)>", "", text or "")
    return re.sub(r"\s+", " ", text).strip()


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


def layout_signature(per: SvdPeripheral) -> list:
    """Register/field geometry and access. Names of the peripheral itself,
    descriptions and reset values may differ between instances (differing
    reset values become template parameters)."""
    return sorted(
        (r.offset, strip_prefix(r.name, per), r.access.lower(),
         tuple(sorted((f.name, f.offset, f.width, f.access.lower()) for f in r.fields)))
        for r in per.registers
    )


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


@dataclass
class FieldSpec:
    """One field or a group of equally built fields (NAME<first>..NAME<last>)."""
    name: str            # SVD name (single) or common prefix (group)
    first_field: SvdField
    first: int = 0       # group only: first index
    count: int = 0       # group only: number of elements (0 = single field)
    stride: int = 0      # group only: bit distance between elements

    @property
    def is_group(self) -> bool:
        return self.count > 0


def find_specs(fields: list[SvdField]) -> list[FieldSpec]:
    """Combines fields like MODE0..MODE15 into index groups. A group needs at
    least two members with consecutive indices, equal width and access and a
    constant bit distance. Everything else stays a single field."""
    names = {f.name for f in fields}
    candidates: dict[str, list[tuple[int, SvdField]]] = {}
    for f in fields:
        m = re.fullmatch(r"([A-Za-z_]*[A-Za-z_])(\d+)", f.name)
        if m:
            candidates.setdefault(m.group(1), []).append((int(m.group(2)), f))
    grouped: dict[str, FieldSpec] = {}
    for prefix, items in candidates.items():
        if len(items) < 2 or prefix in names:
            continue
        items.sort(key=lambda x: x[0])
        idx = [i for i, _ in items]
        fs = [f for _, f in items]
        if idx != list(range(idx[0], idx[0] + len(idx))):
            continue
        if any(f.width != fs[0].width or f.access.lower() != fs[0].access.lower() for f in fs):
            continue
        stride = fs[1].offset - fs[0].offset
        if stride < fs[0].width or any(f.offset != fs[0].offset + k * stride for k, f in enumerate(fs)):
            continue
        spec = FieldSpec(prefix, fs[0], idx[0], len(fs), stride)
        for f in fs:
            grouped[f.name] = spec
    specs: list[FieldSpec] = []
    seen: set[int] = set()
    for f in sorted(fields, key=lambda x: x.offset):
        spec = grouped.get(f.name)
        if spec is None:
            specs.append(FieldSpec(f.name, f))
        elif id(spec) not in seen:
            seen.add(id(spec))
            specs.append(spec)
    return specs


def gen_field(spec: FieldSpec, reg_ident: str, reg_name: str, ov: dict, names: NameChecker,
              indent: str, used: set, enum_ns: str, enum_out: list[str]) -> list[str]:
    f = spec.first_field
    where = f"{reg_name}.{spec.name}" + ("[]" if spec.is_group else "")
    unknown = set(ov) - {"enum", "range", "even", "bias", "doc"}
    if unknown:
        die(f"{where}: unknown overlay keys {sorted(unknown)}")

    # A nested class must not have the name of its enclosing class (C++
    # [class.mem]), e.g. TIM2_PSC.PSC -> tim2::PSC::VALUE.
    name = "VALUE" if spec.name == reg_ident else spec.name
    ident = names.safe(name, where, RESERVED_MEMBERS | {"at"})
    access = cpp_access(f.access)
    writable = f.access.lower() != "read-only"
    bias = int(ov.get("bias", 0))
    max_raw = (1 << f.width) - 1

    desc = clean(ov.get("doc")) or f.description
    if spec.is_group and "doc" not in ov:
        desc = re.sub(r"\s*\d+\s*$", "", desc)
    if spec.is_group:
        desc = f"{desc} [index {spec.first}..{spec.first + spec.count - 1}]".strip()
    lines = doc_lines(desc, indent)
    enum = ov.get("enum")
    constants: list[tuple[str, str]] = []

    if enum:
        # Enums live outside the instance template, so all instances (e.g.
        # gpioa, gpiob) share the same enum type.
        enum_ident = names.safe(f"{reg_ident}_{name}_E", where)
        elines = [f"/// {reg_name}.{spec.name}: {desc}", f"enum class {enum_ident} : uint32_t", "{"]
        for en, ev in enum.items():
            en_ident = names.safe(en, f"{where} enum", RESERVED_MEMBERS | {"Set", "Clr", "at"})
            raw = int(ev) + bias
            if not 0 <= raw <= max_raw:
                die(f"{where}: enum value {en} = {ev} does not fit into {f.width} bit(s)")
            d = f.enum_docs.get(raw, "")
            elines.append(f"    {en_ident} = {int(ev)},{'  ///< ' + d if d else ''}")
            constants.append((en_ident, f"E::{en_ident}"))
        elines += ["};", ""]
        # The same register can exist in several channel types (e.g. GPDMA
        # Channel and Channel2D): emit its enum once, they must be identical.
        head = f"enum class {enum_ident} : uint32_t"
        if head in enum_out:
            k = enum_out.index(head) - 1
            if enum_out[k:k + len(elines)] != elines:
                die(f"{where}: enum {enum_ident} differs between channel types")
        else:
            enum_out += elines
        value_type = f"{enum_ns}::{enum_ident}"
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
    tail = []
    if check != "hwreg::AnyValue" or bias:
        tail.append(check)
    if bias:
        tail.append(str(bias))

    if ident in used:
        die(f"{where}: name '{ident}' already used in register {reg_name}")
    used.add(ident)
    maker = "val" if writable else "is"

    if not spec.is_group:
        base = f"hwreg::Field<{', '.join([reg_ident, f'{f.mask:#010x}u', value_type, access] + tail)}>"
        if not constants:
            lines.append(f"{indent}struct {ident} : {base} {{}};")
            return lines
        lines.append(f"{indent}struct {ident} : {base}")
        lines.append(f"{indent}{{")
        if enum:
            lines.append(f"{indent}    using E = {value_type};")
        for cname, cval in constants:
            lines.append(f"{indent}    static constexpr auto {cname} = {ident}::{maker}({cval});")
        lines.append(f"{indent}}};")
        return lines

    # Index group: IndexedField for indices from loops, at<I> for constants.
    last = spec.first + spec.count - 1
    gbase = (f"hwreg::IndexedField<{', '.join([reg_ident, f'{f.mask:#010x}u', str(spec.stride), str(spec.count), str(spec.first), value_type, access] + tail)}>")
    idx = "I" if spec.first == 0 else f"(I - {spec.first})"
    elem_mask = f"({f.mask:#010x}u << ({idx} * {spec.stride}))"
    cond = f"I <= {last}" if spec.first == 0 else f"I >= {spec.first} && I <= {last}"
    ebase = f"hwreg::Field<{', '.join([reg_ident, elem_mask, value_type, access] + tail)}>"
    lines.append(f"{indent}struct {ident} : {gbase}")
    lines.append(f"{indent}{{")
    if enum:
        lines.append(f"{indent}    using E = {value_type};")
    lines.append(f"{indent}    template<uint8_t I>")
    if not constants:
        lines.append(f"{indent}    struct at : {ebase}")
        lines.append(f"{indent}    {{")
        lines.append(f"{indent}        static_assert({cond}, \"{reg_name}.{spec.name}: index out of range\");")
        lines.append(f"{indent}    }};")
    else:
        lines.append(f"{indent}    struct at : {ebase}")
        lines.append(f"{indent}    {{")
        lines.append(f"{indent}        static_assert({cond}, \"{reg_name}.{spec.name}: index out of range\");")
        for cname, cval in constants:
            lines.append(f"{indent}        static constexpr auto {cname} = at::{maker}({cval});")
        lines.append(f"{indent}    }};")
    lines.append(f"{indent}}};")
    return lines


def reset_values(r: SvdRegister, rov: dict, instances: list, where: str) -> list[int]:
    """Effective reset value per instance: SVD value, overridden by the overlay
    (reset = 0x.. for all, or { INSTANCE = 0x.., default = 0x.. })."""
    spec = rov.get("reset")
    result = []
    for _, p in instances:
        own = next((x for x in p.registers if x.offset == r.offset and strip_prefix(x.name, p) == strip_prefix(r.name, p)), r)
        value = own.reset
        if isinstance(spec, int):
            value = spec
        elif isinstance(spec, dict):
            unknown = set(spec) - {"default"} - {q.name for _, q in instances}
            if unknown:
                die(f"{where}: reset given for unknown instance(s) {sorted(unknown)}")
            value = spec.get(p.name, spec.get("default", value))
        elif spec is not None:
            die(f"{where}: reset must be an integer or a table")
        result.append(int(value))
    return result


@dataclass
class GenCtx:
    """State shared by all register blocks of one generated header."""
    svd_name: str
    names: NameChecker
    regs_ov: dict
    fields_ov: dict
    enum_ns: str
    instances: list
    enum_out: list[str] = field(default_factory=list)
    reset_params: list[str] = field(default_factory=list)   # template parameter names
    reset_args: list[list[int]] = field(default_factory=list)


def gen_register(r: SvdRegister, rname: str, rel_offset: int, resets: list[int],
                 ctx: GenCtx, reg_idents: set, template_reset_ok: bool) -> list[str]:
    """One register struct with its fields. rname is the name used in the
    overlay and in C++, rel_offset the offset to the template parameter Base."""
    rident = ctx.names.safe(rname, f"{ctx.svd_name}.{r.name}", RESERVED_MEMBERS)
    if rident in reg_idents:
        die(f"{ctx.svd_name}: register name '{rident}' used twice")
    reg_idents.add(rident)
    where = f"[{ctx.svd_name}.registers] {rname}"
    rov = lookup(ctx.regs_ov, rname)
    unknown = set(rov) - {"clear_on_write", "reset", "index_fields", "skip"}
    if unknown:
        die(f"{where}: unknown overlay keys {sorted(unknown)}")

    if len(set(resets)) == 1:
        reset = resets[0]
        reset_expr = f"{reset:#010x}u"
    else:
        if not template_reset_ok:
            die(f"{where}: reset value differs between channels, not supported in channel blocks")
        # Differs between instances -> template parameter of the peripheral
        reset = None
        reset_expr = f"Reset{rident}"
        ctx.reset_params.append(reset_expr)
        for k, v in enumerate(resets):
            ctx.reset_args[k].append(v)

    rargs = [f"Base + {rel_offset:#05x}u", reset_expr, cpp_access(r.access)]
    cow = rov.get("clear_on_write")
    if cow is not None:
        if reset is None:
            die(f"{where}: clear_on_write with instance specific reset values is not supported")
        # w0: flags are cleared by writing 0 -> write() must write 1 to all
        #     flags it does not touch. w1: cleared by writing 1 -> write 0.
        # Reserved bits are never set, they keep their reset value.
        flags = 0
        for f in r.fields:
            if f.access.lower() != "read-only":
                flags |= f.mask
        if cow == "w0":
            write_default = (reset & ~flags) | flags
        elif cow == "w1":
            write_default = reset & ~flags
        else:
            die(f"{where}: clear_on_write must be \"w0\" or \"w1\", not {cow!r}")
        rargs += ["true", f"{write_default:#010x}u"]
    body = doc_lines(r.description, "    ")
    body.append(f"    struct {rident} : hwreg::Reg<{', '.join(rargs)}>")
    body.append("    {")
    used: set[str] = set()
    first = True
    if rov.get("index_fields"):
        specs = find_specs(r.fields)
        if not any(sp.is_group for sp in specs):
            die(f"{where}: index_fields = true, but no field group found")
    else:
        specs = [FieldSpec(f.name, f) for f in sorted(r.fields, key=lambda x: x.offset)]
    for spec in specs:
        if not first:
            body.append("")
        first = False
        if spec.is_group:
            members = [f for f in r.fields if re.fullmatch(re.escape(spec.name) + r"\d+", f.name)]
            ovs = [lookup(ctx.fields_ov, f"{rname}.{m.name}") for m in members]
            if any(o != ovs[0] for o in ovs):
                die(f"[{ctx.svd_name}.fields] {rname}.{spec.name}*: overlay must be the same for all elements")
            ov = ovs[0]
        else:
            ov = lookup(ctx.fields_ov, f"{rname}.{spec.name}")
        body += gen_field(spec, rident, rname, ov, ctx.names, "        ", used, ctx.enum_ns, ctx.enum_out)
    body.append("    };")
    body.append("")
    return body


@dataclass
class ChannelType:
    name: str                                         # e.g. "Channel"
    members: list[int]                                # channel numbers
    regs: dict[int, list[tuple[str, SvdRegister]]]    # channel -> [(name without prefix, register)]


def split_channels(per: SvdPeripheral, chan_cfg: dict, svd_name: str):
    """Splits the registers into peripheral-level ones and repeated channel
    blocks (e.g. GPDMA_C0CR .. GPDMA_C7CR). Returns (top, types, base0, stride):
    top = [(name, register)], base0 = offset of channel 0, stride = distance
    between channels."""
    unknown = set(chan_cfg) - {"pattern", "alias", "stride", "types"}
    if unknown:
        die(f"[{svd_name}.channels]: unknown keys {sorted(unknown)}")
    for k in ("pattern", "stride", "types"):
        if k not in chan_cfg:
            die(f"[{svd_name}.channels]: '{k}' missing")
    pat = re.compile(chan_cfg["pattern"])
    if pat.groups != 2:
        die(f"[{svd_name}.channels]: pattern needs two groups (channel number, register name)")
    stride = int(chan_cfg["stride"])
    top: list[tuple[str, SvdRegister]] = []
    chans: dict[int, list[tuple[str, SvdRegister]]] = {}
    for r in per.registers:
        sn = strip_prefix(r.name, per)
        m = pat.fullmatch(sn)
        if m:
            chans.setdefault(int(m.group(1)), []).append((m.group(2), r))
        else:
            top.append((sn, r))
    if not chans:
        die(f"[{svd_name}.channels]: pattern matches no register")
    c_first = min(chans)
    base0 = min(r.offset for _, r in chans[c_first]) - c_first * stride

    def signature(ch: int) -> list:
        return sorted((n, r.offset - (base0 + ch * stride), r.access.lower(),
                       tuple(sorted((f.name, f.offset, f.width, f.access.lower()) for f in r.fields)))
                      for n, r in chans[ch])

    types: list[ChannelType] = []
    assigned: dict[int, str] = {}
    for tname, rng in chan_cfg["types"].items():
        lo, hi = (int(x) for x in rng)
        members = list(range(lo, hi + 1))
        for ch in members:
            if ch not in chans:
                die(f"[{svd_name}.channels] type {tname}: channel {ch} not found in the SVD")
            if ch in assigned:
                die(f"[{svd_name}.channels]: channel {ch} in types {assigned[ch]} and {tname}")
            assigned[ch] = tname
            if signature(ch) != signature(members[0]):
                die(f"[{svd_name}.channels] type {tname}: channel {ch} has another layout than channel {members[0]}")
        types.append(ChannelType(tname, members, chans))
    missing = sorted(set(chans) - set(assigned))
    if missing:
        die(f"[{svd_name}.channels]: channels {missing} have no type")
    return top, types, base0, stride


def generate_peripheral(svd_name: str, cfg: dict, peripherals: dict[str, SvdPeripheral],
                        names: NameChecker, ns: str, header_info: str) -> tuple[str, str]:
    per = peripherals.get(svd_name)
    if per is None:
        die(f"peripheral {svd_name} not found in SVD")

    unknown = set(cfg) - {"name", "names", "instances", "header", "type", "fields", "registers", "channels"}
    if unknown:
        die(f"[{svd_name}]: unknown overlay keys {sorted(unknown)}")

    # Instances sharing this register layout: one template, one alias each.
    instance_svd = cfg.get("instances", [svd_name])
    if svd_name not in instance_svd:
        die(f"[{svd_name}]: 'instances' must contain {svd_name} itself")
    alias_names: dict = dict(cfg.get("names", {}))
    if "name" in cfg:
        alias_names[svd_name] = cfg["name"]
    instances: list[tuple[str, SvdPeripheral]] = []
    for n in instance_svd:
        p = peripherals.get(n)
        if p is None:
            die(f"[{svd_name}]: instance {n} not found in SVD")
        if layout_signature(p) != layout_signature(per):
            die(f"[{svd_name}]: {n} does not have the same register layout as {svd_name}")
        instances.append((names.safe(alias_names.get(n, n.lower()), n), p))
    for n in alias_names:
        if n not in instance_svd:
            die(f"[{svd_name}]: name given for {n}, which is not an instance")

    inst = cfg.get("header", "_".join(a for a, _ in instances))
    tmpl = names.safe(cfg.get("type", "".join(x[:1].upper() + x[1:] for x in inst.split("_")) + "_"), svd_name)
    enum_ns = names.safe(tmpl.rstrip("_") + "_enums", svd_name)
    ctx = GenCtx(svd_name, names, cfg.get("registers", {}), cfg.get("fields", {}), enum_ns, instances)
    ctx.reset_args = [[] for _ in instances]

    # Peripheral-level registers and (optional) repeated channel blocks
    chan_cfg = cfg.get("channels")
    if chan_cfg:
        top, types, base0, stride = split_channels(per, chan_cfg, svd_name)
    else:
        top, types, base0, stride = [(strip_prefix(r.name, per), r) for r in per.registers], [], 0, 0

    # Check that every overlay entry matches something, catches typos.
    named_regs = list(top) + [(n, r) for t in types for ch in t.members for n, r in t.regs[ch]]
    all_fields = {f"{n}.{f.name}" for n, r in named_regs for f in r.fields}
    all_regs = {n for n, _ in named_regs}
    for key in ctx.fields_ov:
        if not any(fnmatch.fnmatchcase(k, key) for k in all_fields):
            die(f"[{svd_name}.fields] '{key}' matches no field")
    for key in ctx.regs_ov:
        if not any(fnmatch.fnmatchcase(k, key) for k in all_regs):
            die(f"[{svd_name}.registers] '{key}' matches no register")

    # Registers excluded by the overlay (skip = true), e.g. alternative SVD
    # views of the same address: they get no struct and no fields.
    skipped = {rn for rn in all_regs if lookup(ctx.regs_ov, rn).get("skip")}
    for key in ctx.fields_ov:
        hits = [k for k in all_fields if fnmatch.fnmatchcase(k, key)]
        if all(k.split(".")[0] in skipped for k in hits):
            die(f"[{svd_name}.fields] '{key}' only matches fields of skipped registers")

    def where_of(n: str) -> str:
        return f"[{svd_name}.registers] {n}"

    # One template per channel type, parameterized by the channel base address
    blocks: list[str] = []
    type_tmpl: dict[str, str] = {}
    for t in types:
        ttmpl = names.safe(tmpl.rstrip("_") + t.name + "_", svd_name)
        type_tmpl[t.name] = ttmpl
        tbody: list[str] = []
        idents: set[str] = set()
        ref = t.members[0]
        for n, r in sorted(t.regs[ref], key=lambda x: (x[1].offset, x[0])):
            if n in skipped:
                continue
            rov = lookup(ctx.regs_ov, n)
            resets = []
            for ch in t.members:
                own = next(rr for nn, rr in t.regs[ch] if nn == n)
                resets += reset_values(own, rov, instances, where_of(n))
            tbody += gen_register(r, n, r.offset - (base0 + ref * stride), resets, ctx, idents, False)
        if tbody and tbody[-1] == "":
            tbody.pop()
        blocks += [f"/// {svd_name} {t.name} (channels {t.members[0]}..{t.members[-1]}), Base = channel base address",
                   "template<uintptr_t Base>", f"struct {ttmpl}", "{"] + tbody + ["};", ""]

    # Peripheral-level registers
    body: list[str] = []
    reg_idents: set[str] = set()
    for rname, r in sorted(top, key=lambda x: (x[1].offset, x[0])):
        if rname in skipped:
            continue
        resets = reset_values(r, lookup(ctx.regs_ov, rname), instances, where_of(rname))
        body += gen_register(r, rname, r.offset, resets, ctx, reg_idents, True)

    if types:
        alias = chan_cfg.get("alias", "CH")
        all_ch = sorted(ch for t in types for ch in t.members)
        body.append("    // Channels: fixed aliases, and ch<N> for an index given as template argument")
        for t in types:
            for ch in t.members:
                cident = names.safe(f"{alias}{ch}", svd_name, reg_idents | RESERVED_MEMBERS)
                body.append(f"    using {cident} = {type_tmpl[t.name]}<Base + {base0 + ch * stride:#05x}u>;")
        def in_range(lo: int, hi: int) -> str:
            # N is unsigned: "N >= 0" would trigger -Wtype-limits
            return f"N <= {hi}" if lo == 0 else f"N >= {lo} && N <= {hi}"

        sel = None
        for t in reversed(types):
            texpr = f"{type_tmpl[t.name]}<Base + {base0:#05x}u + N * {stride:#x}u>"
            sel = texpr if sel is None else f"std::conditional_t<({in_range(t.members[0], t.members[-1])}), {texpr}, {sel}>"
        body += [
            "",
            "    template<uint8_t N>",
            "    struct ChannelAt_",
            "    {",
            f"        static_assert({in_range(all_ch[0], all_ch[-1])}, \"{svd_name}: channel index out of range\");",
            f"        using type = {sel};",
            "    };",
            "",
            "    template<uint8_t N>",
            "    using ch = typename ChannelAt_<N>::type;",
        ]
    if body and body[-1] == "":
        body.pop()

    guard = f"HWREG_{ns.upper()}_{inst.upper()}_HPP_"
    out = [
        "// GENERATED FILE - DO NOT EDIT.",
        f"// {header_info}",
        f"// Peripheral: {', '.join(p.name for _, p in instances)} - {per.description}",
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
    ]
    if ctx.enum_out:
        out += [f"namespace {enum_ns}", "{"] + ctx.enum_out
        if out[-1] == "":
            out.pop()
        out += [f"}} // namespace {enum_ns}", ""]
    out += blocks
    tparams = ["uintptr_t Base"] + [f"uint32_t {p}" for p in ctx.reset_params]
    out += [f"template<{', '.join(tparams)}>", f"struct {tmpl}", "{"] + body
    out += [
        "};",
        "} // namespace detail",
        "",
    ]
    for k, (alias_name, p) in enumerate(instances):
        twin = find_twin(p.name, peripherals)
        base_expr = f"{p.base:#010x}u"
        if twin:
            base_expr = f"hwreg::secure ? {twin.base:#010x}u : {base_expr}"
        targs = [base_expr] + [f"{v:#010x}u" for v in ctx.reset_args[k]]
        out += [
            f"/// {p.name}: {p.description}",
            f"using {alias_name} = detail::{tmpl}<{', '.join(targs)}>;",
        ]
    out += [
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

    # The device SVD plus optional hand-written SVDs for parts it does not
    # describe (e.g. core peripherals such as the MPU).
    peripherals: dict[str, SvdPeripheral] = {}
    sources: dict[str, str] = {}
    for p in [dev["svd"]] + list(dev.get("extra_svds", [])):
        path = (here / p).resolve()
        root, found = load_svd(path)
        for n, per in found.items():
            if n in peripherals:
                die(f"{path.name}: peripheral {n} is already defined in {sources[n]}")
            peripherals[n] = per
            sources[n] = f"{path.name} (SVD version {root.findtext('version')})"
    names = NameChecker(read_macros([(here / p).resolve() for p in dev.get("cmsis_headers", [])]))

    stale = []
    generated: set[Path] = set()
    for svd_name, cfg in overlay.items():
        header_info = f"Source: {sources.get(svd_name, '?')} + {ov_path.name}, generator: {GENERATOR}"
        inst, text = generate_peripheral(svd_name, cfg, peripherals, names, ns, header_info)
        target = out_dir / f"{inst}.hpp"
        if target in generated:
            die(f"[{svd_name}]: header {target.name} is generated twice, set 'header'")
        generated.add(target)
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

    # Headers that the overlay no longer produces (e.g. after renaming) are not
    # deleted automatically, they might be in use: report them instead.
    orphans = sorted(set(out_dir.glob("*.hpp")) - generated) if out_dir.exists() else []
    for o in orphans:
        print(f"ORPHAN     {o} - not produced by the overlay any more, delete it", file=sys.stderr)
    if args.check:
        stale += orphans
    if stale:
        for s in stale:
            print(f"OUT OF DATE {s}", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
