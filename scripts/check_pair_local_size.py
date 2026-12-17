#!/usr/bin/env python3
"""check_pair_local_size.py — HARD gate guard for undersized stack buffers,
shadowed _cfg_/frame_ locals, and pre-decrement off-by-4 copy loops.

Catches three static stack-corruption bug classes across all cpu/src/*/*.c:
  1. Undersized standalone local (<8B scalar passed by &var, or <8B array passed
     directly) given as arg0 to an 8-byte pair struct helper (or <16B to 16B).
  2. Pre-decrement (`idx -= 4;` / `idx += -4;`) immediately before a 32-bit
     reverse copy loop `*(uint32_t *)(...) = *(uint32_t *)(...)` (off-by-4 /
     4x pointer-scaling bug from LLM cleanup passes).
  3. Standalone local variable shadowing a `_cfg_*` / `frame_` struct member.

Exit 0 iff 0 findings; exit 1 otherwise.
"""
import glob, os, re, sys

PAIR_FNS_8 = (
    "return_first_word_1045c514",
    "read_first_word_1045bd4c",
    "store_value_to_pointer_1045c510",
    "store_word_to_pointer_1045bd48",
    "alloc_two_word_pair_1045bc2e",
    "alloc_two_word_pair_1045c3dc",
    "free_heap_block_if_flagged_1045bc54",
    "free_heap_if_flagged_1045c402",
    "read_struct_field_at_offset_4",
    "get_second_word_of_struct",
    "store_two_words_to_memory",
    "write_field_at_offset_four_1045bd50",
    "write_field_at_offset_four_1045c518",
    "copy_two_words_from_param2",
)
PAIR_FNS_16 = (
    "alloc_and_zero_16_bytes_10463790",
    "free_if_flag_set_104637cc",
)

ESIZE = {
    "uint8_t": 1, "int8_t": 1, "byte": 1, "char": 1,
    "uint16_t": 2, "int16_t": 2, "short": 2, "ushort": 2,
    "uint32_t": 4, "int32_t": 4, "int": 4, "uint": 4,
}

STRUCT_BLK_RE = re.compile(r"struct\s*\{.*?\}\s*(?:_cfg_\w+|frame_)\s*;", re.S)
DECL_RE = re.compile(
    r"^\s+(uint8_t|int8_t|byte|char|uint16_t|int16_t|short|ushort|uint32_t|int32_t|int|uint)\s+(\w+)\s*(?:\[\s*(\d+)\s*\])?\s*;",
    re.M,
)
FN8_RE = re.compile(r"\b(" + "|".join(PAIR_FNS_8) + r")\s*\(\s*(?:\([^)]*\)\s*)*(&?)([A-Za-z_]\w*)\b")
FN16_RE = re.compile(r"\b(" + "|".join(PAIR_FNS_16) + r")\s*\(\s*(?:\([^)]*\)\s*)*(&?)([A-Za-z_]\w*)\b")
SHADOW_DECL_RE_TMPL = r"^\s+(?:uint\d+_t|int\d*_t|uint|int|byte|char|short|ushort|void\s*\*|cls_\w+\s*\*)\s+\*?\b{mem}\b"


def check_tree(root):
    files = sorted(
        glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))
        + glob.glob(os.path.join(root, "gnu-compat", "runtime", "*.c"))
    )
    findings = []
    files_with_hits = set()

    for p in files:
        txt = open(p, errors="replace").read()
        rel = os.path.relpath(p, root)
        stripped = STRUCT_BLK_RE.sub("", txt)

        # 1. Undersized standalone locals passed to 8B / 16B helpers
        locals_info = {}
        for m in DECL_RE.finditer(stripped):
            ty, name, cnt = m.group(1), m.group(2), m.group(3)
            is_arr = cnt is not None
            sz = ESIZE[ty] * (int(cnt) if is_arr else 1)
            locals_info[name] = (sz, is_arr, f"{ty}[{cnt}]" if is_arr else ty)

        seen = set()
        for rx, need in ((FN8_RE, 8), (FN16_RE, 16)):
            for m in rx.finditer(txt):
                fn, amp, var = m.group(1), m.group(2), m.group(3)
                if var not in locals_info:
                    continue
                sz, is_arr, desc = locals_info[var]
                # For scalars, only flag when address-of (&var) is passed (bare uint32_t may hold a pointer)
                if sz < need and (is_arr or amp == "&"):
                    key = (rel, var, need)
                    if key not in seen:
                        seen.add(key)
                        files_with_hits.add(rel)
                        findings.append(f"  {rel}: undersized local {var} ({desc}, {sz}B < {need}B) passed to {fn}")

        # 2. Pre-decrement -= 4 / += -4 immediately before *(uint32_t *) copy
        if "-= 4;" in txt or "+= -4;" in txt:
            lines = txt.splitlines()
            for i, line in enumerate(lines):
                if ("-= 4;" in line or "+= -4;" in line) and i + 1 < len(lines) and "*(uint32_t *)" in lines[i + 1]:
                    files_with_hits.add(rel)
                    findings.append(f"  {rel}:{i+1}: pre-decrement 32-bit copy loop: {line.strip()} | {lines[i+1].strip()}")

        # 3. Shadowed _cfg_ / frame_ struct members
        if "_cfg_" in txt or "frame_" in txt:
            members = set()
            for m in STRUCT_BLK_RE.finditer(txt):
                for fm in re.finditer(r"\b([A-Za-z_]\w*Stack_[0-9a-fA-F]+)\b", m.group(0)):
                    members.add(fm.group(1))
            for mem in sorted(members):
                if re.search(SHADOW_DECL_RE_TMPL.format(mem=re.escape(mem)), stripped, re.M):
                    files_with_hits.add(rel)
                    findings.append(f"  {rel}: shadow local {mem} duplicates _cfg_/frame_ member")

        # 4. Backwards-decrementing pointer into a small (<=64B) standalone stack array
        #    (catches split buffers like gnu-compat/runtime/format_value_into_buffer.c where
        #    local_52[6] was split from local_250[510] and %d/%x walked backwards smashing stack).
        if "+ -1;" in txt or "-= 1;" in txt:
            for nm, (sz, is_arr, desc) in locals_info.items():
                if not is_arr or sz > 64:
                    continue
                ptrs = set(re.findall(
                    rf"\b(\w+(?:\.\w+)?)\s*=\s*(?:\([^)]*\)\s*)?{re.escape(nm)}(?:\s*\+\s*(?:0x[0-9a-fA-F]+|\d+))?\s*;",
                    txt,
                ))
                for p1 in list(ptrs):
                    ptrs |= set(re.findall(rf"\b(\w+(?:\.\w+)?)\s*=\s*{re.escape(p1)}\s*;", txt))
                for pv in sorted(ptrs):
                    if re.search(rf"\b{re.escape(pv)}\s*=\s*{re.escape(pv)}\s*\+\s*-1\s*;", txt) or re.search(
                        rf"\b{re.escape(pv)}\s*-=\s*1\s*;", txt
                    ):
                        files_with_hits.add(rel)
                        findings.append(
                            f"  {rel}: backwards-decrementing pointer {pv} into small standalone array "
                            f"{nm} ({desc}, {sz}B) — must be grouped in frame_ struct with lower neighbor"
                        )

    print(
        f"check_pair_local_size: {len(findings)} stack-local hazard(s) in {len(files_with_hits)} file(s) across {len(files)} files"
    )
    for f in findings[:40]:
        print(f)
    if len(findings) > 40:
        print(f"  ... (+{len(findings) - 40} more)")
    return 1 if findings else 0


if __name__ == "__main__":
    root = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    sys.exit(check_tree(root))
