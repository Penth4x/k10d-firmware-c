#!/usr/bin/env python3
"""Permanent HARD gate for GNU candidate Bug Class #18:
Missing vtable dereference when loading a member-object pointer via `*(T *)&obj->field`.

Live repro: `b39_manual_wb_right_spot_calc` crashed with `[BADPC] call -> 0x0000000f`
when toggling Spot WB inside `045_settings_menu_init/dispatch_event_to_object_103a4926.c`.
Root cause: `param_1->field_0x2c` is a pointer to `cls_10564150` (a heap object whose
first word is its vtable pointer), NOT an embedded subobject whose first word sits at
`&param_1->field_0x2c`. A previous rewrite turned `**(int **)&param_1->field_0x2c` into
`*(int *)&param_1->field_0x2c` (= `param_1->field_0x2c` itself — only ONE load instead
of TWO), so `((vtbl_entry*)(iVar))[k].fn((int)param_1->field_0x2c + ...)` dereferenced
the object pointer itself as a vtable!

Universal invariant checked across all C files in `cpu/src/`:
  In any Cfront virtual call `(((vtbl_entry *)(V))[k].fn)(THIS, ...)`:
  If `V` is loaded from `*(T *)&X->F` (single deref = value of `X->F`), AND `THIS`
  passes `X->F` WITHOUT `&` (proving `X->F` is a pointer to another object, not an
  embedded subobject at `&X->F`), that is a missing-dereference vtable crash!
"""

import argparse
import glob
import os
import re
import sys

PAT_VCALL = re.compile(
    r'\(\s*\(\s*\(\s*vtbl_entry\s*\*\s*\)\s*\(([^)]+)\)\s*\)\s*\[\s*\d+\s*\]\s*\.fn\s*\)\s*\(([^;]{1,350})'
)
PAT_ADJ = re.compile(
    r'\(\s*\(\s*vtbl_entry\s*\*\s*\)\s*\([^)]+\)\s*\)\s*\[\s*\d+\s*\]\s*\.adj'
)
PAT_AMP = re.compile(
    r'^\s*(?:\([^)]+\)\s*)?\*\s*\(\s*(?:int|uint|uint32_t|uintptr_t)\s*\*\s*\)\s*\(?\s*&\s*([A-Za-z0-9_]+)->([A-Za-z0-9_]+)\s*\)?\s*$'
)


def scan_text(txt: str, path: str):
    hits = []
    if 'vtbl_entry' not in txt:
        return hits
    for m in PAT_VCALL.finditer(txt):
        vexpr = m.group(1).strip()
        args = m.group(2)
        ln = txt[:m.start()].count('\n') + 1
        first_arg = args.split(',')[0]
        this_only = PAT_ADJ.sub('', first_arg)

        # Case 1: inline `(((vtbl_entry*)(*(int *)&X->F))[k].fn)((int)X->F + ...)`
        ma = PAT_AMP.match(vexpr)
        if ma:
            base, fld = ma.group(1), ma.group(2)
            if f'{base}->{fld}' in this_only and f'&{base}->{fld}' not in this_only:
                hits.append((path, ln, vexpr, this_only.strip()))
            continue

        # Case 2: temp var `V = *(int *)&X->F;` followed by `(((vtbl_entry*)(V))[k].fn)((int)X->F + ...)`
        if re.match(r'^[A-Za-z_][A-Za-z0-9_]*$', vexpr):
            prev = txt[max(0, m.start() - 320):m.start()]
            assigns = list(re.finditer(rf'\b{re.escape(vexpr)}\s*=\s*([^;]+);', prev))
            if assigns:
                rhs = assigns[-1].group(1).strip()
                ma2 = PAT_AMP.match(rhs)
                if ma2:
                    base, fld = ma2.group(1), ma2.group(2)
                    if f'{base}->{fld}' in this_only and f'&{base}->{fld}' not in this_only:
                        hits.append((path, ln, f'{vexpr} = {rhs}', this_only.strip()))
    return hits


def self_test():
    bad_sample = """
    void f(cls_10564c80 *param_1) {
      int iVar2 = *(int *)&param_1->field_0x2c;
      (((vtbl_entry*)(iVar2))[2].fn)
                ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar2))[2].adj, 0x1120065, 0);
    }
    """
    good_ptr = """
    void f(cls_10564c80 *param_1) {
      int iVar2 = *(int *)(param_1->field_0x2c);
      (((vtbl_entry*)(iVar2))[2].fn)
                ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar2))[2].adj, 0x1120065, 0);
    }
    """
    good_embedded = """
    void f(cls_10557b38 *param_1) {
      (((vtbl_entry*)(*(int *)&param_1->field_0x14))[8].fn)
                ((int)&param_1->field_0x14 + (int)((vtbl_entry*)(*(int *)&param_1->field_0x14))[8].adj);
    }
    """
    assert len(scan_text(bad_sample, "<bad>")) == 1, "Failed to detect Bug #18 missing vtable deref!"
    assert len(scan_text(good_ptr, "<good_ptr>")) == 0, "False positive on valid pointer-member vtable load!"
    assert len(scan_text(good_embedded, "<good_emb>")) == 0, "False positive on valid embedded-subobject vptr!"
    print("check_vtable_missing_deref.py: self-test PASS")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--src", default=os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "cpu", "src"))
    args = ap.parse_args()

    if args.self_test:
        self_test()

    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(args.src)
    all_hits = []
    for f in files:
        all_hits.extend(scan_text(open(f).read(), os.path.relpath(f, os.path.dirname(os.path.dirname(args.src)))))

    if all_hits:
        print(f"FAIL: check_vtable_missing_deref.py found {len(all_hits)} missing-deref vtable load(s):")
        for path, ln, expr, this_arg in all_hits:
            print(f"  {path}:{ln}: {expr}  (this={this_arg})")
        sys.exit(1)

    print(f"PASS: check_vtable_missing_deref.py scanned {len(files)} files, 0 missing-deref vtable loads.")


if __name__ == "__main__":
    main()
