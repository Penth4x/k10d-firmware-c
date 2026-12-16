#!/usr/bin/env python3
"""emit_units_mk.py — write cpu/out/units.mk: each compilation unit's relocatable and its obj
prerequisites, for the Makefile link (cpu/link.mk). A unit is cpu/src/<unit>/ or cpu/gen ('gen');
an obj with no known source lands in '_misc'. make then relinks a unit's .rel only when one of
its objs is newer (mtime) — the dependency-solving we were hand-rolling in bash.
"""
import os, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC  = os.path.join(ROOT, "cpu", "src")
GEN  = os.path.join(ROOT, "cpu", "gen")
OBJ  = os.path.join(ROOT, "cpu", "out", "obj")
OUTMK = os.path.join(ROOT, "cpu", "out", "units.mk")

def strip(bn):
    for ext in (".c.handasm", ".asm", ".c"):
        if bn.endswith(ext): return bn[:-len(ext)]
    return bn

# Map each function to its compilation unit. A harvested fn has both a .c.handasm in cpu/src/<unit>/
# and a .asm in cpu/gen; the .asm (gen) is mapped LAST so it wins — all gen/harvested objs live in
# the single "gen" unit. This is deliberate: pre-existing DUPLICATE symbols (a fn inlined into a
# harvested obj AND defined standalone) must land in the SAME unit so the -r link resolves them
# internally (W1327L, one def wins). Splitting them across units makes the final -a link fail to
# finalize. 'gen' is big but relinks only when a gen obj actually changes (rodata_fnptrs is now
# write-if-changed), so a no-op build still skips it.
unit = {}
# NOTE: include cpu/src/*.c ROOT files (e.g. __frv_stub.c), not just cpu/src/<unit>/ subdirs —
# a root .c otherwise maps to _misc AND is treated as source-less by the stale sweep (deleting its
# obj). Root files get unit "root".
for sf in (glob.glob(SRC + "/*.c") + glob.glob(SRC + "/*/*.c")
           + glob.glob(SRC + "/*/*.c.handasm") + glob.glob(GEN + "/*.asm")):
    d = os.path.basename(os.path.dirname(sf))
    unit[strip(os.path.basename(sf))] = "root" if d == "src" else d

# build-time aggregates (cpu/build.sh AGG=1): <module>_<AREA>.obj belongs to its members' module
for m in (glob.glob(os.path.join(ROOT, "cpu", "out", "agg", "*.members")) if os.environ.get("AGG") == "1" else []):
    first = open(m).readline().strip()
    if first: unit[os.path.basename(m)[:-8]] = os.path.basename(os.path.dirname(first))

# an aggregated member's own object (left from an AGG=0 build) is linked through its aggregate, never itself
# AGG_EXCLUDE="mod ...": those modules link their members' own objects instead of the aggregate (bisecting)
import re
excl = set(os.environ.get("AGG_EXCLUDE", "").split())
aggregated = set(); agg_off = set()
for m in (glob.glob(os.path.join(ROOT, "cpu", "out", "agg", "*.members")) if os.environ.get("AGG") == "1" else []):
    name = os.path.basename(m)[:-8]
    if re.sub(r"_(SEC0|BOOT|MLO|MHI|RAM)$", "", name) in excl: agg_off.add(name); continue
    aggregated.update(os.path.basename(s)[:-2] for s in open(m).read().split())

groups = {}
for o in glob.glob(OBJ + "/*.obj"):
    b = os.path.basename(o)[:-4]
    if b in aggregated: continue
    if re.match(r"^\d{3}_\w+_(SEC0|BOOT|MLO|MHI|RAM)$", b) and (os.environ.get("AGG") != "1" or b in agg_off
                                                               or not os.path.exists(os.path.join(ROOT, "cpu", "out", "agg", b + ".members"))):
        continue                                 # an aggregate not in use in this link
    u = unit.get(os.path.basename(o)[:-4], "_misc")
    groups.setdefault(u, []).append(os.path.abspath(o))

# Cap relocatable size: unit sizes are wildly uneven (e.g. 126_companion_spi_driver has ~1494
# functions), and one 1494-obj -r link burns ~16 min of CPU. Split any unit over CAP objs into
# <unit>.<n> chunks so the max -r link stays bounded and the chunks link in parallel. Chunks are
# a stable, deterministic slice of the unit's sorted objs, so make's per-chunk cache still holds
# (a change to one obj relinks only its chunk). Safe now that stale-orphan duplicates are swept.
# Default uncapped (one .rel per unit): this is the verified-correct config (candidate == flat
# baseline). Capping into smaller chunks speeds a full build but re-chunking renames .rel and
# invalidates the cache, and an incremental build relinks only changed units anyway (big units
# like companion stay cached). Set REL_CAP=<n> to opt into chunking once it's verified.
CAP = int(os.environ.get("REL_CAP", "100000000"))
RELDIR = os.path.join(ROOT, "cpu", "out", "rel")
# Membership guard: make rebuilds a .rel only when a prereq is NEWER — but when a function is
# harvested (.c -> .c.handasm + gen asm) its obj MOVES from its unit's .rel to gen.rel, i.e. a
# prereq is REMOVED, which make cannot see. The old .rel then keeps the obj and the final link
# gets a duplicate module (W1367L). Fix: record each rel's exact obj membership in a sidecar and
# delete ONLY the .rel whose membership changed, so make re-links it fresh (and nothing else).
os.makedirs(RELDIR, exist_ok=True)
invalidated = []
rels, rules = [], []
for u in sorted(groups):
    objs = sorted(groups[u])
    if len(objs) <= CAP:
        parts = [(u, objs)]
    else:
        parts = [("%s.%d" % (u, i // CAP), objs[i:i+CAP]) for i in range(0, len(objs), CAP)]
    for name, part in parts:
        rels.append("$(RELDIR)/%s.rel" % name)
        rules.append("$(RELDIR)/%s.rel: %s" % (name, " ".join(part)))
        members = "\n".join(sorted(os.path.basename(o) for o in part)) + "\n"
        side = os.path.join(RELDIR, name + ".members")
        relf = os.path.join(RELDIR, name + ".rel")
        prev = open(side).read() if os.path.exists(side) else None
        if prev is not None and prev != members and os.path.exists(relf):
            os.remove(relf); invalidated.append(name)   # membership changed -> stale, force relink
        open(side, "w").write(members)
# On the FIRST run of this guard there are no sidecars yet, so a pre-existing stale .rel (membership
# already drifted before the guard existed) is not caught here — those were removed once by hand,
# identified from the linker's W1367L "Duplicated Module" warnings. From now on the guard catches it.
if invalidated:
    print("units.mk: invalidated %d rel(s) whose membership changed: %s"
          % (len(invalidated), " ".join(invalidated)))
with open(OUTMK, "w") as f:
    f.write("# generated by scripts/emit_units_mk.py — do not edit\n")
    f.write("RELS := %s\n" % " ".join(rels))
    for r in rules: f.write(r + "\n")
print("units.mk: %d units -> %d relocatables (cap %d), %d objs"
      % (len(groups), len(rels), CAP, sum(len(v) for v in groups.values())))
