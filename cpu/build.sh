#!/bin/bash
# build.sh — build the recompiled K10D MAIN-CPU firmware entirely from the C in this repo.
# SELF-CONTAINED: needs only (1) the SOFTUNE FR toolchain and (2) a copy of the original 1.31
# firmware (FWDC162B.BIN) to harvest the non-code data (rodata / data / jump tables) from. The
# recompiled CODE is packed at 0x10622400; code/vtables/crt0 are overlaid onto a copy of the
# original, which supplies every non-code byte. No catalog or build database required.
#
#   SOFTUNE=/path/to/softune  FW131=/path/to/FWDC162B.BIN  bash cpu/build.sh
#   -> out/firmware.abs (linked) and out/candidate_FWDC162B.BIN (flashable image)
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; ROOT="$(dirname "$HERE")"
: "${SOFTUNE:?set SOFTUNE to the dir containing BIN/fcc911s.exe (FR toolchain)}"
: "${FW131:?set FW131 to a copy of the original FWDC162B.BIN (1.31) to harvest non-code data}"
# Wine needs DISPLAY set for GUI apps (assembler/linker)
export DISPLAY=${DISPLAY:-:0}
# -KLONGADDRESS: force 32-bit (LDI:32) address loads. fcc defaults to short (LDI:20, 20-bit) data/code
# address loads, which OVERFLOW for this target's real address space (ROM 0x105xxxxx, RAM 0x6A00xxxx /
# 0x8xxxxxxx, packed code 0x106-0x107xxxxx) -> E4329L "value out of range" at LINK, silently for days.
# J caps parallel wine compiles. Running one fcc/FASM per core OVERSUBSCRIBES wine: at full nproc its
# ntdll loader_section lock times out (60s waits), which the compile then reports as a failure. Use
# nproc/2 (each wine process is itself multi-threaded, so half the cores keeps them busy without the
# loader contention); scales across machines instead of a magic constant. Floor of 1.
CPU=MB91F128; COPT=${COPT:--O1 -KSIZE -B -KLONGADDRESS}; J=${J:-$(( $(nproc) / 2 ))}; [ "$J" -lt 1 ] && J=1; CODEBASE=0x10840000
# wine needs XDG_RUNTIME_DIR; when it is unset (cron/detached/after a wineserver purge) FLNK crashes
# at FINALIZATION with "XDG_RUNTIME_DIR is invalid or not set" -- AFTER an 8-minute link, writing no
# .abs. Guarantee it up front so no expensive step is wasted on this trivial env gap.
: "${XDG_RUNTIME_DIR:=/tmp/xdg-$(id -u)}"; mkdir -p "$XDG_RUNTIME_DIR" && chmod 700 "$XDG_RUNTIME_DIR"; export XDG_RUNTIME_DIR
OUT="$HERE/out"; OBJ="$OUT/obj"; mkdir -p "$OBJ"; : > "$OUT/warnings.txt"
PERMFAIL="$OUT/permfail.txt"; : > "$PERMFAIL"   # files with a REAL fcc compile error (not retried)
INC="-I Z:${HERE//\//\\}\\include"
w(){ echo "Z:${1//\//\\}"; }
# fasm <src.asm> <out.obj>: assemble ONE file in a PRIVATE scratch dir, then move the obj into place.
# FASM911S writes its scratch files (_STa<id>, _DSTa<id>) NEXT TO THE OUTPUT obj, named by the wine
# process id. Every pool prefix has its own wineserver and identically-warmed prefixes hand out the
# same small ids, so concurrent FASMs writing into the shared out/obj used the SAME scratch names and
# clobbered each other: terminate_task_by_id_100114c0.obj came out holding test_task_state_bit's
# module (truncated) — a "valid" obj (0xfa terminator) of the WRONG function, caught only as an
# E4312L at link. Isolation removes the collision; the source check makes any recurrence fatal.
# FASM_TIMEOUT: a FASM under wine can HANG (not crash) in a wedged prefix — d338 one job sat 13 min
# and stalled the whole parallel phase. Each attempt is time-boxed; on timeout/failure the prefix's
# wineserver is killed (clears the wedge) and the file retried, up to 3 attempts, then a loud failure.
fasm(){ local src="$1" out="$2" d rc=1 try; d=$(mktemp -d "$(dirname "$out")/.fasm.XXXXXX") || return 1
  for try in 1 2 3; do
    rm -f "$d/x.obj"
    if timeout -k 5 "${FASM_TIMEOUT:-90}" bash "$HERE/../scripts/sfwine.sh" --out "$d/x.obj" --obj -- "$SOFTUNE/BIN/FASM911S.EXE" -cpu $CPU -o "$(w "$d/x.obj")" "$(w "$src")" >/dev/null 2>&1; then rc=0; break; fi
    echo "   FASM attempt $try failed/timed out: $(basename "$src")" >&2
    wineserver -k 2>/dev/null; sleep 1
  done
  # the obj records the path of the source it was assembled from: it must be OUR source
  [ $rc -eq 0 ] && { grep -aqF "$(basename "$src")" "$d/x.obj" || { echo "   FASM CROSSTALK: $(basename "$out") does not name $(basename "$src")" >&2; rc=1; }; }
  [ $rc -eq 0 ] && mv -f "$d/x.obj" "$out"
  rm -rf "$d"; return $rc; }
export SOFTUNE CPU COPT INC OBJ HERE PERMFAIL
one(){ f="$1"; b=$(basename "$f" .c)
  asm="$OBJ/$b.asm"; obj="$OBJ/$b.obj"
  fresh_obj "$f" "$obj" && return
  # fcc emits W1450B "long long nonstandard" on every 64-bit typedef, and funcs.h declares 60
  # uint64_t-returning functions so EVERY file pulls the type in — W1450B is therefore unavoidable
  # (fcc911s: no __int64, no per-message -w, no pragma) and pure noise. (The old USES_64_BIT gate was
  # removed: it only "worked" because cached .objs predated it; the 64-bit types are now unconditional.)
  # Strip ONLY W1450B; log every OTHER diagnostic to out/warnings.txt, surfaced prominently after the pass.
  cerr=$( bash "$HERE/../scripts/sfwine.sh" --out "$asm" --asm -- "$SOFTUNE/BIN/fcc911s.exe" -S $COPT -cpu $CPU $INC -o "$(echo "Z:${asm//\//\\}")" "$(echo "Z:${f//\//\\}")" 2>&1 ); rc=$?
  echo "$cerr" | grep -v 'W1450B' | grep -F '***' | sed "s|^|[$b] |" >> "$(dirname "$OBJ")/warnings.txt"
  if [ $rc -ne 0 ]; then
    # A real fcc compile-error diagnostic is PERMANENT -- retrying it every pass is wasted; record it
    # so the driver fails fast. A real SOFTUNE error has the exact form `E####<letter>:` (e.g.
    # E4020B:) -- four digits, a severity letter, a colon. Match ONLY that: wine's own loader-timeout
    # stderr ("...loader_section wait timed out...", with bare digit runs like E53121460) is NOT a
    # compile error -- it is flaky contention that must fall through to the low-parallelism retry, not
    # be recorded as a permanent failure (doing so aborted the build on files that compile fine alone).
    if echo "$cerr" | grep -qE '[EF][0-9]{4}[A-Z]:'; then
      # third column: the line(s) fcc reports, 'file(LINE) E####X:' -- without it every error is a hunt
      printf '%s\t%s\tline %s\n' "$b" "$(echo "$cerr" | grep -oE '[EF][0-9]{4}[A-Z]:.*' | head -1 | tr -d '\r')" \
        "$(echo "$cerr" | grep -E '[EF][0-9]{4}[A-Z]:' | grep -oE '\(([0-9]+)\)' | tr -d '()' | sort -nu | tr '\n' ' ')" >> "$PERMFAIL"
      echo "CC PERM $b"
    else
      echo "CC FAIL $b"
    fi
    return
  fi
  # Strip fcc's gratuitous (never-used) R14 frame pointer ONLY where the original Pentax compiler
  # also omitted it (decided per-function from the source's @k10d origVA vs the reference binary;
  # see scripts/strip_frameptr.py). Set NO_FPSTRIP=1 to disable.
  if [ -z "$NO_FPSTRIP" ]; then
    case "$f" in "$AGGD"/*) python3 "$HERE/../scripts/strip_frameptr.py" "$asm" --members "${f%.c}.members" >/dev/null 2>&1;;
                 *) python3 "$HERE/../scripts/strip_frameptr.py" "$asm" --src "$f" >/dev/null 2>&1;; esac
  fi
  # sfwine.sh FAILS (non-zero) if FASM emits an E/F diagnostic OR leaves a missing/truncated obj
  # (FASM911S under wine can crash on an ntdll loader_section timeout yet exit 0 with a TRUNCATED
  # .obj; --obj requires the 0xfa module-terminator byte). On any such failure, delete the obj and
  # report ASM FAIL so the low-parallelism retry re-assembles it instead of linking a stale/corrupt
  # object silently. (The explicit terminator re-check is kept as a belt-and-braces backstop.)
  # an aggregate: per-function views of its .asm (out/obj/<function>.asm) for asmdiff and the divergence harness
  case "$f" in "$AGGD"/*) python3 "$HERE/../scripts/split_aggregate_asm.py" "$asm" "$OBJ" >/dev/null 2>&1;; esac
  if ! fasm "$asm" "$obj"; then
    rm -f "$obj"; echo "ASM FAIL $b"
  fi; }
export -f one w fasm
# Per-slot wrapper for GNU parallel: $1 = slot number ({%}), $2 = source file ({}). parallel
# re-parses nested `bash -c '...'` quoting (unlike xargs), which silently ate the filename; a plain
# exported function called as `parallel runone {%} {}` is the robust form.
runone(){ WINEPREFIX="$POOL/$1" WINEDLLOVERRIDES="winemenubuilder.exe=d" DISPLAY="$DISPLAY" one "$2"; }
export -f runone

# ---- wine-prefix pool: one WINEPREFIX (=> one wineserver) per parallel slot --------------------
# A single shared wineserver SERIALIZES and drops file opens under parallel load (measured: <=25%
# success at J>=4, ~0% at J=48), which is the entire source of the "ASM FAIL / CC FAIL" flakiness
# and the retry passes. Separate prefixes => independent wineservers => ~100% even under full load.
# Each slot gets its OWN FULL CLONE of a "golden" prefix in tmpfs (/dev/shm). fuse-overlayfs was
# tried and DEADLOCKS fcc (its many drive_c DLL loads serialize on the fuse daemon — fine for the
# small FASM, fatal for the compiler); a real tmpfs clone has no such layer and loads DLLs from RAM.
# Cost: WP_POOL * ~1.7G of RAM (we have plenty). Set WP_POOL=0 for the old shared-prefix behaviour.
WP_POOL=${WP_POOL:-$J}
GOLDEN="$OUT/wp_golden"; POOL="${WP_SHM:-/dev/shm/k10d_wp.$$}"
WPDISABLED=""
# Right-size the effort to the work: the pool costs ~50s of clone+warmup and WP_POOL*1.7G of RAM,
# which only pays off on a large rebuild. For a small incremental build (few stale .c), skip the
# pool entirely and compile serially on the shared prefix — no setup, and serial has no wineserver
# contention with only a handful of files. Threshold is WP_MIN (default 24); WP_POOL=0 forces off.
# named original-address data (scripts/named_data.txt) -> named_data.asm + named_data.h, then
# invalidate exactly the objects whose .c uses a header symbol that changed (staleness below is
# .c-vs-.obj mtime only and would otherwise never see a header edit).
python3 "$HERE/../scripts/gen_named_data.py" || { echo "   gen_named_data.py FAILED"; exit 1; }
python3 "$HERE/../scripts/header_deps.py" invalidate || { echo "   header_deps.py FAILED"; exit 1; }
# record the headers now, not after a clean compile: every affected source was just touched (newer than its
# object), so one that fails to compile is retried on timestamps alone -- waiting for a clean pass made every
# failed build re-touch ALL callers of every symbol changed since the last good one (1,327 files a round)
python3 "$HERE/../scripts/header_deps.py" snapshot
# ---- build-time aggregation (AGG=1, default) ---------------------------------------------------------
# The tree keeps one function per .c; the build compiles one generated file per module and flash area
# (scripts/gen_aggregates.py -> out/agg/<module>_<AREA>.c, members #included in stock-address order), so calls
# inside a module are same-file and FASM shortens them (CALL32 -> CALL). gen_aggregates.py rewrites a file only
# when its member list changed, so an untouched module keeps its mtime. Compiled per file: the RAM flasher (its
# own CODE=FLASHER transfer section) and the root cpu/src/*.c. AGG=0: one object per function, as before.
AGG=${AGG:-1}; AGGD="$OUT/agg"; export AGG AGGD
if [ "$AGG" = 1 ]; then
  mkdir -p "$AGGD"
  # AGG_EXCLUDE="mod1 mod2": modules compiled per file even with AGG=1 (bisecting an aggregation regression)
  python3 "$HERE/../scripts/gen_aggregates.py" cpu "$AGGD" --group module-area --exclude 000_ram_flasher \
    $(for m in ${AGG_EXCLUDE:-}; do echo "--exclude $m"; done) > "$AGGD/aggregates.txt" \
    || { echo "   gen_aggregates.py FAILED"; exit 1; }
fi
sources(){ if [ "$AGG" = 1 ]; then find "$HERE/src" -maxdepth 1 -name '*.c'; find "$HERE/src/000_ram_flasher" -name '*.c'; ls "$AGGD"/*.c
             for m in ${AGG_EXCLUDE:-}; do find "$HERE/src/$m" -name '*.c'; done
           else find "$HERE/src" -name '*.c'; fi; }
# an object is fresh when it is newer than its source -- and, for an aggregate, newer than every member
# (header_deps.py touched each member that uses a changed header symbol, so header edits arrive the same way)
fresh_obj(){ local f="$1" o="$2" m; [ -s "$o" ] && [ "$o" -nt "$f" ] || return 1
  case "$f" in "$AGGD"/*) while read -r m; do [ "$o" -nt "$m" ] || return 1; done < "${f%.c}.members";; esac; return 0; }
export -f fresh_obj
STALE_N=$(sources | while read f; do b=$(basename "$f" .c); fresh_obj "$f" "$OBJ/$b.obj" || echo x; done | wc -l)
# Also count gen asm needing re-assembly: phase [2] now parallelizes through the pool too, so a
# bulk asm rebuild (e.g. re-stamping all headers) must ARM the pool even when no .c changed —
# otherwise it falls back to serial J=1 and times out on hundreds of files.
GENSTALE_N=$(for g in "$HERE"/gen/*.asm; do a=$(basename "$g" .asm); { [ -s "$OBJ/$a.obj" ] && [ "$OBJ/$a.obj" -nt "$g" ] && [ "$(tail -c1 "$OBJ/$a.obj" 2>/dev/null | od -An -tx1 | tr -d ' \n')" = "fa" ]; } || echo x; done | wc -l)
STALE_N=$((STALE_N + GENSTALE_N))
if [ "$STALE_N" -le "${WP_MIN:-8}" ]; then
  # Few files: skip the pool AND go fully serial (J=1). The shared prefix only melts down under
  # PARALLEL wine; one-at-a-time is reliable, and a handful of files finishes in well under the
  # ~50s the pool would spend just cloning. (J=1 also means the xargs fallback adds no contention.)
  echo "   (only $STALE_N file(s) to (re)build -> skipping wine pool, serial compile)"
  WP_POOL=0; J=1
fi
# Cap the pool so its tmpfs footprint doesn't squeeze the on-box GPU inference server (:8841).
[ "$WP_POOL" -gt 24 ] && { echo "   (capping WP_POOL 24 to protect GPU-host RAM)"; WP_POOL=24; }
# No crash debugger in the golden prefix (pool clones inherit it): a crashing fcc/FASM/FLNK otherwise
# spawns winedbg, which grabs the ntdll loader_section and deadlocks the prefix ("E1460 loader_section
# wait timed out"), and holds the tool's stdout open so the build waits on it forever. The Softune tools
# are 32-bit, so they read the WOW64 view (Software\Wow6432Node\...\AeDebug), which keeps
# "winedbg --auto" unless it is blanked there too. Checked every build: the prefix is created only once.
golden_no_crash_debugger(){
  grep -A4 -F '\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug]' "$GOLDEN/system.reg" 2>/dev/null \
    | grep -q '"Debugger"="winedbg' || return 0
  echo "   (golden wine prefix: disabling the winedbg crash debugger, 64- and 32-bit views)"
  WINEPREFIX="$GOLDEN" WINEDEBUG=-all wine reg add "HKCU\\Software\\Wine\\WineDbg" /v ShowCrashDialog /t REG_DWORD /d 0 /f >/dev/null 2>&1
  for k in "HKLM\\Software\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug" \
           "HKLM\\Software\\Wow6432Node\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug"; do
    WINEPREFIX="$GOLDEN" WINEDEBUG=-all wine reg add "$k" /v Debugger /t REG_SZ /d "" /f >/dev/null 2>&1
    WINEPREFIX="$GOLDEN" WINEDEBUG=-all wine reg add "$k" /v Auto /t REG_SZ /d 0 /f >/dev/null 2>&1
  done
  WINEPREFIX="$GOLDEN" wineserver -w 2>/dev/null
  grep -A4 -F '\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug]' "$GOLDEN/system.reg" | grep -q '"Debugger"="winedbg' \
    && { echo "   ABORT: could not disable the winedbg crash debugger in $GOLDEN"; exit 1; }
  return 0
}
if [ "$WP_POOL" -gt 0 ]; then
  if [ ! -d "$GOLDEN/drive_c" ]; then
    echo "   (booting golden wine prefix once: $GOLDEN)"
    WINEPREFIX="$GOLDEN" WINEDLLOVERRIDES="mscoree,mshtml=" WINEDEBUG=-all wineboot -i >/dev/null 2>&1
  fi
  golden_no_crash_debugger
  wp_teardown(){
    # kill wineservers whose prefix is under the pool (wineserver argv lacks the prefix path, so
    # match via /proc/<pid>/environ), then drop the tmpfs clones.
    for p in $(ps -eo pid,comm | awk '/wineserver/{print $1}'); do
      grep -qzae "WINEPREFIX=$POOL" "/proc/$p/environ" 2>/dev/null && kill -9 "$p" 2>/dev/null
    done
    sleep 1; rm -rf "$POOL"
  }
  trap 'wp_teardown' EXIT
  # Reap orphan pools from builds that were SIGKILLed (trap didn't run): a pool is dead if the PID
  # in its name (k10d_wp.<pid>) is no longer a running process. Prevents tmpfs/swap exhaustion.
  for d in /dev/shm/k10d_wp.*; do [ -d "$d" ] || continue; opid=${d##*.}; kill -0 "$opid" 2>/dev/null || rm -rf "$d"; done
  rm -rf "$POOL"; mkdir -p "$POOL"
  echo "   (wine-prefix pool: cloning $WP_POOL prefixes into $POOL (tmpfs); warming up)"
  for i in $(seq 1 "$WP_POOL"); do
    cp -a "$GOLDEN" "$POOL/$i" || { echo "   (clone slot $i failed -> fallback to shared prefix)"; WPDISABLED=1; break; }
    WINEPREFIX="$POOL/$i" WINEDEBUG=-all WINEDLLOVERRIDES="winemenubuilder.exe=d" wine cmd /c exit >/dev/null 2>&1   # spawn this prefix's wineserver
  done
else
  WPDISABLED=1
fi
export POOL WP_POOL
# wp_run J-parallelism cmd: run `one` over stdin file-list, each job pinned to its slot's prefix.
wp_run(){ local jobs="$1"
  if [ -z "$WPDISABLED" ]; then
    parallel -j"$jobs" --line-buffer runone {%} {}
  else
    xargs -P"$jobs" -I{} env DISPLAY="$DISPLAY" bash -c 'one "$@"' _ {}
  fi; }

echo "[1] compile+assemble C (J=$J)"
sources | wp_run "$J" 2>&1 | grep -c FAIL | sed 's/^/   failures: /'
# FAIL FAST on real compile errors: a permanent fcc error (E#### ) won't fix itself on retry, so
# abort now with the diagnostics instead of burning three J=4 retry passes on them.
if [ -z "${NO_FAILFAST:-}" ] && [ -s "$PERMFAIL" ]; then
  echo "   ABORT: $(cut -f1 "$PERMFAIL" | sort -u | wc -l) functions have REAL compile errors (not retried):"
  sort -u "$PERMFAIL" | sed 's/^/     /' | head -30
  exit 1
fi
# Under heavy parallel wine, ~some compiles exit 0 but write no .obj (wineserver contention),
# not a real fcc error. Retry anything still missing an .obj at LOW parallelism to absorb that
# flakiness, so the object set is complete for the link.
for pass in 1 2 3; do
  # A silently-failed parallel-wine compile can leave a STALE .obj (exits 0, writes nothing),
  # which "-s" alone treats as present -> old code links, masking an edited source. Count an obj
  # that is NOT newer than its .c as missing too, so it gets retried / aborted on.
  miss=$(sources | while read f; do b=$(basename "$f" .c); fresh_obj "$f" "$OBJ/$b.obj" || echo "$f"; done)
  [ -z "$miss" ] && break
  n=$(echo "$miss" | wc -l); echo "   [1b pass $pass] retry $n missing at J=4"
  echo "$miss" | wp_run 4
done
# Gate the link on a COMPLETE object set — a partial link only floods unresolved-symbol errors.
STILL=$(sources | while read f; do b=$(basename "$f" .c); fresh_obj "$f" "$OBJ/$b.obj" || echo "$b"; done)
if [ -n "$STILL" ]; then echo "   ABORT: $(echo "$STILL"|wc -l) functions still fail to compile:"; echo "$STILL"|sed 's/^/     /'|head; exit 1; fi
python3 "$HERE/../scripts/header_deps.py" snapshot    # every object now matches the current headers
# The remaining sequential wine steps (gen asm, link, S-records) need a reliable prefix. Use a pool
# slot if we have one, else the booted GOLDEN prefix directly (serial use => no contention) — NOT
# the default ~/.wine, which is the flaky shared prefix that caused the whole pool rework.
if [ -z "$WPDISABLED" ]; then export WINEPREFIX="$POOL/1"
elif [ -d "$GOLDEN/drive_c" ]; then golden_no_crash_debugger; export WINEPREFIX="$GOLDEN"; fi
# Surface every non-W1450B compiler diagnostic PROMINENTLY (W1450B "long long" is suppressed as noise).
# Empty after a relink (nothing recompiled). A real warning/error here must not be ignored.
if [ -s "$OUT/warnings.txt" ]; then
  echo ""; echo "!!!!!!!!!!!!!!!!!!!!!! COMPILER WARNINGS / ERRORS (W1450B suppressed) !!!!!!!!!!!!!!!!!!!!!!"
  sort -u "$OUT/warnings.txt"
  echo "!!!!! $(sort -u "$OUT/warnings.txt" | wc -l) distinct line(s) above — full log: $OUT/warnings.txt"
  echo "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"; echo ""
fi
# Regenerate the rodata function-pointer relocation table from scripts/confirmed_fnptrs.txt BEFORE
# assembling cpu/gen/*.asm — otherwise an edit to confirmed_fnptrs.txt silently has no effect (the
# stale rodata_fnptrs.asm is assembled instead, so added fnptr redirects never land). Found d329.
python3 "$HERE/../scripts/gen_rodata_fnptrs.py" 2>/dev/null || echo "   (gen_rodata_fnptrs.py failed — rodata_fnptrs.asm may be stale)"
# Drop syms.asm .EQUs for functions an object now defines (else FLNK null-derefs on the dup).
python3 "$HERE/../scripts/prune_syms.py" || { echo "   prune_syms.py FAILED"; exit 1; }
echo "[2] assemble hand-written / harvested asm (parallel via wine pool, J=$J; crt0, vtables, syms, syscall_traps + every cpu/gen/*.asm)"
# one_asm: assemble ONE gen .asm, skipping if its obj is present, valid (0xfa terminator) and newer.
# Phase [2] used to be a SERIAL loop (one wine startup per file): fine when only a few asm change,
# but a bulk edit (e.g. re-stamping all ~307 @k10d headers) meant 307 serial wine startups (~1.5s
# each) — minutes, timing the build out. Now it runs through the SAME warm wine-prefix pool phase
# [1] built, J-parallel, so a full re-assemble is ~J× faster.
one_asm(){ local g="$1" a; a=$(basename "$g" .asm)
  if [ -s "$OBJ/$a.obj" ] && [ "$OBJ/$a.obj" -nt "$g" ] \
     && [ "$(tail -c1 "$OBJ/$a.obj" 2>/dev/null | od -An -tx1 | tr -d ' \n')" = "fa" ]; then return 0; fi
  if ! fasm "$g" "$OBJ/$a.obj"; then
    rm -f "$OBJ/$a.obj"; echo "   ASM FAIL $a"
  fi; }
export -f one_asm
runone_asm(){ WINEPREFIX="$POOL/$1" WINEDLLOVERRIDES="winemenubuilder.exe=d" DISPLAY="$DISPLAY" one_asm "$2"; }
export -f runone_asm
if [ -z "$WPDISABLED" ]; then
  printf '%s\n' "$HERE"/gen/*.asm | parallel -j"$J" --line-buffer runone_asm {%} {}
else
  printf '%s\n' "$HERE"/gen/*.asm | xargs -P"$J" -I{} env DISPLAY="$DISPLAY" WINEPREFIX="${WINEPREFIX:-$GOLDEN}" bash -c 'one_asm "$@"' _ {}
fi
# Sweep STALE ORPHAN objs: an obj whose source .c/.asm was deleted or renamed (duplicate .c
# placements removed, or .c -> .c.handasm at harvest) otherwise lingers in out/obj and is linked
# anyway, injecting phantom/DUPLICATE symbols (W1327L) that defeat the per-unit split. An obj is
# live iff cpu/src/*/<name>.c (compiles) or cpu/gen/<name>.asm (assembles) exists.
STALE=$(python3 - "$HERE" <<'PY'
import glob,os,sys
H=sys.argv[1]; live=set()
for f in glob.glob(H+"/src/*.c")+glob.glob(H+"/src/*/*.c"): live.add(os.path.basename(f)[:-2])
if os.environ.get("AGG") == "1":
    # an aggregate's object is live; its members' own objects stay too (kept for AGG=0 / AGG_EXCLUDE builds),
    # and emit_units_mk.py leaves them out of the link while their aggregate is in use
    for m in glob.glob(H+"/out/agg/*.members"): live.add(os.path.basename(m)[:-8])
for f in glob.glob(H+"/gen/*.asm"): live.add(os.path.basename(f)[:-4])
import re
for o in glob.glob(H+"/out/obj/*.obj"):     # aggregate objects (<NNN_module>_<AREA>) are kept: emit_units_mk.py chooses
    if re.match(r"^\d{3}_\w+_(SEC0|BOOT|MLO|MHI|RAM)$", os.path.basename(o)[:-4]): live.add(os.path.basename(o)[:-4])
n=0
for o in glob.glob(H+"/out/obj/*.obj"):
    if os.path.basename(o)[:-4] not in live: os.remove(o); n+=1
print(n)
PY
)
[ "${STALE:-0}" -gt 0 ] && echo "   swept $STALE stale orphan obj(s) (deleted/renamed source)"
echo "[3] link + overlay (per-unit relocatables via make -j)"
# Fail fast on a broken wine env before the link (a dead wineserver otherwise burns the link).
if ! ( wine cmd /c exit ) >/dev/null 2>&1; then
  echo "   ABORT: wine unhealthy (WINEPREFIX=${WINEPREFIX:-default}, XDG_RUNTIME_DIR=$XDG_RUNTIME_DIR)"; exit 1
fi
# Regenerate the unit->objs dependency file, then let make do the mtime dependency-solving:
# relink only the units whose objs changed, final -a link, F2MS, overlay. No-change build = no-op.
python3 "$ROOT/scripts/emit_units_mk.py"
# FLNK -r is CPU-bound and concurrency-safe on the shared golden prefix, so use ALL cores — the
# relocatable links are embarrassingly parallel and this is what makes the first/full build fast.
MKJ=${REL_J:-$(nproc)}; [ "$MKJ" -ge 1 ] 2>/dev/null || MKJ=8
if ! make -f "$HERE/link.mk" -j"$MKJ" SOFTUNE="$SOFTUNE" FW131="$FW131" CODEBASE="$CODEBASE"; then
  echo "   LINK FAILED (see out/firmware.abs.log + out/rel/*.log):"
  grep -iE 'E[0-9]+L:|unresolved' "$OUT/firmware.abs.log" 2>/dev/null | head -8 | sed 's/^/     /'
  exit 1
fi
echo "   -> $OUT/candidate_FWDC162B.BIN"
