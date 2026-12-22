"""k10d_headers.py — the ONE canonical reader of @k10d origVA declarations and C functions.

A source file declares the original function(s) it implements in its leading comment block
or above each function in a consolidated class .c file:

    /* @k10d name @ 0x1000e6ac          (C)
    ; @k10d name @ 0x1000ea00           (asm)

Post-consolidation, a single .c file holds an entire C++ class (many functions, each with
its own top-level `/* @k10d <orig_name> @ 0x<VA> ... @end */` header and potentially a
renamed C definition name). Every tool that reads cpu/src/*/*.c MUST iterate per-function
via `iter_c_functions()` / `all_c_functions()` instead of assuming 1 function per file.

A byte-faithful asm harvest of a function the catalog over-split declares its ROOT entry first,
then every INTERIOR entry it subsumes (fall-through fragments, call-return sites, extra entry
points of hand-written kernel code), each with its own exported label in the body. All of them
are real symbols at real original addresses, so every consumer (fnptr relocation, syms pruning,
asmdiff, trace mapping) must see all of them, not just the first.
"""
import collections, glob, os, re, sys

# The source tree whose @k10d anchors name the functions.  K10D_SRC_ROOT points it at the tree being checked
# (run_gnu_gate.sh sets it to the repo that built the candidate), so a newer copy of these scripts -- e.g.
# master's etr.py via K10D_ETR -- reads that tree's names instead of its own: a worktree whose renames are
# not on master yet otherwise misses every renamed function in the trace (irq24 aligned 3 of 39300).
ROOT = os.environ.get('K10D_SRC_ROOT') or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR = re.compile(r'@k10d\s+([A-Za-z0-9_]+)\s+@\s+0x([0-9a-fA-F]+)')
C_DECL_HDR = re.compile(r'^/\*\s*@k10d\s+([A-Za-z0-9_]+)\s+@\s+0x([0-9a-fA-F]+)', re.M)

ROM_BASE = 0x10000000
ROM_END = 0x10800000
STOCK_ROM_RE = re.compile(r'\(stock:\s*flash\s+0x([0-9a-fA-F]+)')
IDENT_END_RE = re.compile(r'([A-Za-z_][A-Za-z0-9_]*)\s*$')
C_KEYWORDS = frozenset({
    'if', 'for', 'while', 'switch', 'else', 'return', 'sizeof',
    'typeof', '__typeof__', '__attribute__', '_Static_assert', 'do',
})

CFunction = collections.namedtuple(
    'CFunction',
    ['orig_name', 'c_name', 'orig_va', 'rom_va', 'path', 'text'],
)


def header_text(path):
    out = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            s = line.strip()
            if not s or s.startswith((';', '/*', '*', '//')) or s.endswith('*/'):
                out.append(line)
                continue
            break
    return ''.join(out)


def entries(path):
    """[(name, origVA), ...] — root first.

    For .asm files, scans only the leading comment block (matching interior entries).
    For .c files, scans both the leading comment block and any top-level `/* @k10d name @ 0xVA`
    function headers so multi-function class .c files work identically to 1-func-per-file.
    """
    if path.endswith('.c'):
        txt = open(path, encoding="utf-8", errors="replace").read()
        out = []
        seen = set()
        lead = []
        for line in txt.splitlines(True):
            s = line.strip()
            if not s or s.startswith(('/*', '*', '//')) or s.endswith('*/'):
                lead.append(line)
                continue
            break
        for m in HDR.finditer(''.join(lead)):
            item = (m.group(1), int(m.group(2), 16))
            if item not in seen:
                seen.add(item)
                out.append(item)
        for m in C_DECL_HDR.finditer(txt):
            item = (m.group(1), int(m.group(2), 16))
            if item not in seen:
                seen.add(item)
                out.append(item)
        return out
    return [(m.group(1), int(m.group(2), 16)) for m in HDR.finditer(header_text(path))]


def iter_functions(path):
    """Yield (name, origVA, func_text) for each @k10d function in a C file.

    For a single-function .c file, yields one tuple with the full file text.
    For a multi-function class .c file, slices at each top-level `/* @k10d ...` header.
    """
    txt = open(path, encoding="utf-8", errors="replace").read()
    matches = list(C_DECL_HDR.finditer(txt))
    if len(matches) <= 1:
        ents = entries(path)
        if ents:
            yield (ents[0][0], ents[0][1], txt)
        return
    for i, m in enumerate(matches):
        start = m.start()
        end = matches[i + 1].start() if i + 1 < len(matches) else len(txt)
        yield (m.group(1), int(m.group(2), 16), txt[start:end])


def _resolve_rom_va(va, header_slice):
    if ROM_BASE <= va < ROM_END:
        return va
    sm = STOCK_ROM_RE.search(header_slice)
    if sm:
        return int(sm.group(1), 16)
    if 0x8000044a <= va < 0x80001c00:
        return 0x10008156 + (va - 0x8000044a)
    return None


def strip_c_comments_and_pp(src):
    """Strip C comments (/*...*/, //...) and preprocessor directives (#...) line-preservingly."""
    s = re.sub(r'/\*[\s\S]*?\*/', ' ', src)
    s = re.sub(r'//[^\n]*', '', s)
    out = []
    in_pp = False
    for line in s.splitlines():
        if in_pp:
            in_pp = line.rstrip().endswith('\\')
            continue
        if line.lstrip().startswith('#'):
            in_pp = line.rstrip().endswith('\\')
            continue
        out.append(line)
    return '\n'.join(out)


def _extract_declarator_name(pre):
    """Extract declared function name from text preceding the outer `(params) {`.

    Handles normal declarations `ret_type name` and arbitrarily nested function-pointer-
    returning declarations `ret_type (*name(params))(ret_params)`.
    Returns (name, decl_prefix) or (None, None).
    """
    pre = pre.rstrip()
    im = IDENT_END_RE.search(pre)
    if im:
        return im.group(1), pre[:im.start()].rstrip()
    if pre.endswith(')'):
        pdepth = 1
        k = len(pre) - 2
        while k >= 0 and pdepth > 0:
            if pre[k] == ')':
                pdepth += 1
            elif pre[k] == '(':
                pdepth -= 1
            k -= 1
        if pdepth == 0:
            inner_start = k + 2
            inner = pre[inner_start:-1].strip().lstrip('*').strip()
            if inner.startswith('('):
                d2 = 1
                m = 1
                while m < len(inner) and d2 > 0:
                    if inner[m] == '(':
                        d2 += 1
                    elif inner[m] == ')':
                        d2 -= 1
                    m += 1
                if d2 == 0:
                    nm, _ = _extract_declarator_name(inner[:m])
                    if nm:
                        return nm, pre[:k + 1].rstrip()
            idx_lp = inner.find('(')
            if idx_lp != -1:
                head = inner[:idx_lp].strip().lstrip('*').strip()
                im2 = IDENT_END_RE.search(head)
                if im2:
                    return im2.group(1), pre[:k + 1].rstrip()
    return None, None


def extract_c_def_name(func_text, orig_name=None):
    """Extract the exported C function definition name from a single @k10d function slice.

    Linear-time O(N) top-level brace-depth-0 scanner (zero regex backtracking; handles
    nested function-pointer parameter lists, __attribute__((...)), and function-pointer-
    returning declarators). Prefers orig_name if present, else the first non-static top-
    level definition (skipping file-local static helpers), falling back to the first
    static definition if all defs in the slice are static. Returns None if none found.
    """
    m_end = func_text.find('@end */')
    after = func_text[m_end + 7:] if m_end != -1 else func_text
    cleaned = strip_c_comments_and_pp(after)
    cleaned = re.sub(r'__attribute__\s*\(\([^)]*\)\)', ' ', cleaned)

    candidates = []
    n = len(cleaned)
    depth = 0
    i = 0
    while i < n:
        ch = cleaned[i]
        if ch == '{':
            depth += 1
            i += 1
        elif ch == '}':
            if depth > 0:
                depth -= 1
            i += 1
        elif ch == '(' and depth == 0:
            pdepth = 1
            j = i + 1
            while j < n and pdepth > 0:
                cj = cleaned[j]
                if cj == '(':
                    pdepth += 1
                elif cj == ')':
                    pdepth -= 1
                elif cj in '{};':
                    pdepth = -1
                    break
                j += 1
            if pdepth == 0:
                k = j
                while k < n and cleaned[k] in ' \t\r\n':
                    k += 1
                if k < n and cleaned[k] == '{':
                    pre = cleaned[:i].rstrip()
                    name, before_name = _extract_declarator_name(pre)
                    if name and name not in C_KEYWORDS and not before_name.endswith(('=', ',', '(', 'return')):
                        stmt_start = max(before_name.rfind(';'), before_name.rfind('}'))
                        decl_spec = before_name[stmt_start + 1:]
                        is_static = bool(re.search(r'\bstatic\b', decl_spec))
                        candidates.append((name, is_static))
                i = j
            else:
                i += 1
        else:
            i += 1

    if not candidates:
        return None
    if orig_name:
        for nm, _ in candidates:
            if nm == orig_name:
                return nm
    for nm, is_static in candidates:
        if not is_static:
            return nm
    return candidates[0][0]


def iter_c_functions(path, strict=True):
    """Yield CFunction(orig_name, c_name, orig_va, rom_va, path, text) for every
    top-level /* @k10d ... */ function in a C file.

    Always slices strictly per-function from each /* @k10d ... */ to the next
    /* @k10d ... */ (or EOF), never leaking neighboring functions' bodies.
    When strict=True (default), raises ValueError if a slice with a C function body
    ('{') fails to parse a C definition name — preventing silent fallback to orig_name.
    """
    txt = open(path, encoding="utf-8", errors="replace").read()
    matches = list(C_DECL_HDR.finditer(txt))
    if not matches:
        return
    for i, m in enumerate(matches):
        start = m.start()
        end = matches[i + 1].start() if i + 1 < len(matches) else len(txt)
        ftxt = txt[start:end]
        orig_name = m.group(1)
        orig_va = int(m.group(2), 16)
        rom_va = _resolve_rom_va(orig_va, ftxt[:600])
        parsed_name = extract_c_def_name(ftxt, orig_name)
        if parsed_name is None:
            m_end = ftxt.find('@end */')
            body_part = ftxt[m_end + 7:] if m_end != -1 else ftxt
            if strict and '{' in strip_c_comments_and_pp(body_part):
                raise ValueError(
                    f"k10d_headers: failed to parse C definition name for @k10d {orig_name} "
                    f"@ 0x{orig_va:08x} in {path}"
                )
            parsed_name = orig_name
        yield CFunction(orig_name, parsed_name, orig_va, rom_va, path, ftxt)


def all_c_files(src_root=None):
    """Return sorted list of all cpu/src C source files at any nesting depth >= 1.

    Uses `cpu/src/*/**/*.c` (recursive) so 1-level logical dirs (`cpu/src/usb/*.c`),
    legacy `NNN_*` dirs, and 2+-level nested dirs (`cpu/src/gui/widgets/*.c`) are
    all covered uniformly while top-level non-compiled stubs (`cpu/src/__frv_stub.c`)
    are excluded — matching Makefile.gnu's `find cpu/src -mindepth 2 -name '*.c'`.
    """
    if src_root is None:
        src_root = os.path.join(ROOT, "cpu", "src")
    return sorted(glob.glob(os.path.join(src_root, "*", "**", "*.c"), recursive=True))


def all_c_functions(src_root=None, strict=True):
    """Yield CFunction across all cpu/src/*/**/*.c files in deterministic sorted order."""
    for path in all_c_files(src_root):
        yield from iter_c_functions(path, strict=strict)


def rom_va_bounds(src_root=None, include_asm=True, max_len=0x2000):
    """Return dict[rom_va -> (rom_va, end_va)] built from ALL C + asm @k10d entries."""
    vas = set()
    for fn in all_c_functions(src_root):
        if fn.rom_va is not None and ROM_BASE <= fn.rom_va < ROM_END:
            vas.add(fn.rom_va)
    if include_asm:
        for _, va, _ in all_entries(c=False, asm=True):
            if ROM_BASE <= va < ROM_END:
                vas.add(va)
    svas = sorted(vas)
    bounds = {}
    for i, va in enumerate(svas):
        nxt = svas[i + 1] if i + 1 < len(svas) else min(va + 0x1000, ROM_END)
        bounds[va] = (va, min(nxt, va + max_len))
    return bounds


def all_header_files(root=None):
    """Return sorted list of all cpu/include/*.h headers (funcs.h + per-class headers)."""
    r = root or ROOT
    return sorted(glob.glob(os.path.join(r, "cpu", "include", "*.h")))


def source_files(c=True, asm=True):
    fs = []
    if c: fs += all_c_files()
    if asm: fs += [p for p in glob.glob(os.path.join(ROOT, "cpu", "gen", "*.asm"))
                   if os.path.basename(p) != "syms.asm"]
    return sorted(fs)


def all_entries(c=True, asm=True):
    """[(name, origVA, path), ...] over the whole tree."""
    return [(n, va, p) for p in source_files(c, asm) for n, va in entries(p)]


def _self_test():
    import tempfile
    sample = """#include "foo.h"
static const int arr[] = { 1, 2, 3 };
/* @k10d old_fn_a @ 0x10400000
 * summary: first func
 * @end */
static int __attribute__((noinline)) renamed_fn_a(int (*cb)(int), int x)
{
    if (x) { return cb(x); }
    return 0;
}

/* @k10d old_fn_b @ 0x10400040
 * @end */
void
renamed_fn_b(void)
{
    return;
}

/* @k10d old_fn_c @ 0x10400080
 * @end */
static double local_helper(int x) { return (double)x; }
void (*exported_fnptr_ret(int n))(void)
{
    (void)local_helper(n);
    return 0;
}

/* @k10d old_fn_d @ 0x104000c0
 * @end */
int (*(*nested_fnptr_ret(int a))(int))(void)
{
    (void)a;
    return 0;
}
"""
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf:
        tf.write(sample)
        p = tf.name
    try:
        fns = list(iter_c_functions(p))
        assert len(fns) == 4, f"Expected 4 funcs, got {len(fns)}"
        assert (fns[0].orig_name, fns[0].c_name, fns[0].orig_va, fns[0].rom_va) == ("old_fn_a", "renamed_fn_a", 0x10400000, 0x10400000), fns[0]
        assert (fns[1].orig_name, fns[1].c_name, fns[1].orig_va, fns[1].rom_va) == ("old_fn_b", "renamed_fn_b", 0x10400040, 0x10400040), fns[1]
        assert (fns[2].orig_name, fns[2].c_name, fns[2].orig_va, fns[2].rom_va) == ("old_fn_c", "exported_fnptr_ret", 0x10400080, 0x10400080), fns[2]
        assert (fns[3].orig_name, fns[3].c_name, fns[3].orig_va, fns[3].rom_va) == ("old_fn_d", "nested_fnptr_ret", 0x104000c0, 0x104000c0), fns[3]
        assert "renamed_fn_b" not in fns[0].text
        assert "renamed_fn_a" not in fns[1].text
    finally:
        os.remove(p)

    bad_sample = "/* @k10d broken @ 0x10400100 @end */\n{ garbage_no_signature; }\n"
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf:
        tf.write(bad_sample)
        bp = tf.name
    try:
        raised = False
        try:
            list(iter_c_functions(bp, strict=True))
        except ValueError:
            raised = True
        assert raised, "strict=True failed to raise ValueError on unparseable C body!"
    finally:
        os.remove(bp)

    with tempfile.TemporaryDirectory() as td:
        os.makedirs(os.path.join(td, "sub1", "nested"), exist_ok=True)
        os.makedirs(os.path.join(td, "sub2"), exist_ok=True)
        open(os.path.join(td, "__top_stub.c"), "w").write("/* top-level stub */\n")
        open(os.path.join(td, "sub2", "one.c"), "w").write("/* @k10d a @ 0x10400000 @end */\nvoid a(void){}\n")
        open(os.path.join(td, "sub1", "nested", "two.c"), "w").write("/* @k10d b @ 0x10400010 @end */\nvoid b(void){}\n")
        found = [os.path.relpath(x, td) for x in all_c_files(td)]
        assert found == ["sub1/nested/two.c", "sub2/one.c"], f"all_c_files depth test failed: {found}"
        fns_td = [fn.c_name for fn in all_c_functions(td)]
        assert fns_td == ["b", "a"], f"all_c_functions depth test failed: {fns_td}"

    total = sum(1 for _ in all_c_functions(strict=True))
    print(f"k10d_headers --self-test: PASS (adversarial 6/6 + recursive depth + strict=True over all {total} C functions)")
    return 0


if __name__ == "__main__":
    if "--self-test" in sys.argv:
        sys.exit(_self_test())
