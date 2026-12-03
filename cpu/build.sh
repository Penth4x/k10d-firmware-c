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
CPU=MB91F128; COPT=${COPT:--O1 -KSIZE -B -KLONGADDRESS}; J=${J:-$(nproc)}; CODEBASE=0x10622400
# wine needs XDG_RUNTIME_DIR; when it is unset (cron/detached/after a wineserver purge) FLNK crashes
# at FINALIZATION with "XDG_RUNTIME_DIR is invalid or not set" -- AFTER an 8-minute link, writing no
# .abs. Guarantee it up front so no expensive step is wasted on this trivial env gap.
: "${XDG_RUNTIME_DIR:=/tmp/xdg-$(id -u)}"; mkdir -p "$XDG_RUNTIME_DIR" && chmod 700 "$XDG_RUNTIME_DIR"; export XDG_RUNTIME_DIR
OUT="$HERE/out"; OBJ="$OUT/obj"; mkdir -p "$OBJ"; : > "$OUT/warnings.txt"
PERMFAIL="$OUT/permfail.txt"; : > "$PERMFAIL"   # files with a REAL fcc compile error (not retried)
INC="-I Z:${HERE//\//\\}\\include"
w(){ echo "Z:${1//\//\\}"; }
export SOFTUNE CPU COPT INC OBJ HERE PERMFAIL
one(){ f="$1"; b=$(basename "$f" .c)
  asm="$OBJ/$b.asm"; obj="$OBJ/$b.obj"
  [ -s "$obj" ] && [ "$obj" -nt "$f" ] && return
  # fcc emits W1450B "long long nonstandard" on every 64-bit typedef, and funcs.h declares 60
  # uint64_t-returning functions so EVERY file pulls the type in — W1450B is therefore unavoidable
  # (fcc911s: no __int64, no per-message -w, no pragma) and pure noise. (The old USES_64_BIT gate was
  # removed: it only "worked" because cached .objs predated it; the 64-bit types are now unconditional.)
  # Strip ONLY W1450B; log every OTHER diagnostic to out/warnings.txt, surfaced prominently after the pass.
  cerr=$( wine "$SOFTUNE/BIN/fcc911s.exe" -S $COPT -cpu $CPU $INC -o "$(echo "Z:${asm//\//\\}")" "$(echo "Z:${f//\//\\}")" 2>&1 ); rc=$?
  echo "$cerr" | grep -v 'W1450B' | grep -F '***' | sed "s|^|[$b] |" >> "$(dirname "$OBJ")/warnings.txt"
  if [ $rc -ne 0 ]; then
    # A real fcc compile-error diagnostic (E#### ) is PERMANENT -- retrying it every pass is wasted;
    # record it so the driver fails fast. Anything else (wineserver contention, F9003B can't-open-file,
    # a dropped wine launch) is flaky and left to the low-parallelism retry.
    if echo "$cerr" | grep -qE 'E[0-9]{4}'; then
      printf '%s\t%s\n' "$b" "$(echo "$cerr" | grep -oE 'E[0-9]{4}[A-Z]?.*' | head -1)" >> "$PERMFAIL"
      echo "CC PERM $b"
    else
      echo "CC FAIL $b"
    fi
    return
  fi
  # Strip fcc's gratuitous (never-used) R14 frame pointer ONLY where the original Pentax compiler
  # also omitted it (decided per-function from the source's @k10d origVA vs the reference binary;
  # see scripts/strip_frameptr.py). Set NO_FPSTRIP=1 to disable.
  [ -n "$NO_FPSTRIP" ] || python3 "$HERE/../scripts/strip_frameptr.py" "$asm" --src "$f" >/dev/null 2>&1
  ( wine "$SOFTUNE/BIN/FASM911S.EXE" -cpu $CPU -o "Z:${obj}" "Z:${asm}" ) >/dev/null 2>&1
  # VALIDATE the object. FASM911S under wine can crash (ntdll loader_section timeout) yet exit 0 and
  # leave a TRUNCATED .obj; the staleness check (line 27) then accepts it as success, so the corrupt
  # obj persists silently and only FLNK catches it (F9033L "illegal file format") at link time -- after
  # a full ~15min link. A valid SOFTUNE object ends in the 0xfa module-terminator byte; if it doesn't,
  # delete it and report ASM FAIL so the low-parallelism retry pass re-assembles it.
  if [ ! -s "$obj" ] || [ "$(tail -c1 "$obj" 2>/dev/null | od -An -tx1 | tr -d ' \n')" != "fa" ]; then
    rm -f "$obj"; echo "ASM FAIL $b"
  fi; }
export -f one w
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
STALE_N=$(find "$HERE/src" -name '*.c' | while read f; do b=$(basename "$f" .c); { [ -s "$OBJ/$b.obj" ] && [ "$OBJ/$b.obj" -nt "$f" ]; } || echo x; done | wc -l)
if [ "$STALE_N" -le "${WP_MIN:-8}" ]; then
  # Few files: skip the pool AND go fully serial (J=1). The shared prefix only melts down under
  # PARALLEL wine; one-at-a-time is reliable, and a handful of files finishes in well under the
  # ~50s the pool would spend just cloning. (J=1 also means the xargs fallback adds no contention.)
  echo "   (only $STALE_N file(s) to (re)build -> skipping wine pool, serial compile)"
  WP_POOL=0; J=1
fi
# Cap the pool so its tmpfs footprint doesn't squeeze the on-box GPU inference server (:8841).
[ "$WP_POOL" -gt 24 ] && { echo "   (capping WP_POOL 24 to protect GPU-host RAM)"; WP_POOL=24; }
if [ "$WP_POOL" -gt 0 ]; then
  if [ ! -d "$GOLDEN/drive_c" ]; then
    echo "   (booting golden wine prefix once: $GOLDEN)"
    WINEPREFIX="$GOLDEN" WINEDLLOVERRIDES="mscoree,mshtml=" WINEDEBUG=-all wineboot -i >/dev/null 2>&1
    # Disable winedbg crash-launch: a crashing FASM/FLNK otherwise spawns winedbg, which grabs the
    # ntdll loader_section and deadlocks the whole prefix ("E1460 loader_section wait timed out").
    # Blank AeDebug\Debugger so NO debugger launches; clones inherit this from the golden prefix.
    WINEPREFIX="$GOLDEN" WINEDEBUG=-all wine reg add "HKCU\\Software\\Wine\\WineDbg" /v ShowCrashDialog /t REG_DWORD /d 0 /f >/dev/null 2>&1
    WINEPREFIX="$GOLDEN" WINEDEBUG=-all wine reg add "HKLM\\Software\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug" /v Debugger /t REG_SZ /d "" /f >/dev/null 2>&1
    WINEPREFIX="$GOLDEN" WINEDEBUG=-all wine reg add "HKLM\\Software\\Microsoft\\Windows NT\\CurrentVersion\\AeDebug" /v Auto /t REG_SZ /d 0 /f >/dev/null 2>&1
    WINEPREFIX="$GOLDEN" wineserver -w 2>/dev/null
  fi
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
find "$HERE/src" -name '*.c' | wp_run "$J" 2>&1 | grep -c FAIL | sed 's/^/   failures: /'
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
  miss=$(find "$HERE/src" -name '*.c' | while read f; do b=$(basename "$f" .c); { [ -s "$OBJ/$b.obj" ] && [ "$OBJ/$b.obj" -nt "$f" ]; } || echo "$f"; done)
  [ -z "$miss" ] && break
  n=$(echo "$miss" | wc -l); echo "   [1b pass $pass] retry $n missing at J=4"
  echo "$miss" | wp_run 4
done
# Gate the link on a COMPLETE object set — a partial link only floods unresolved-symbol errors.
STILL=$(find "$HERE/src" -name '*.c' | while read f; do b=$(basename "$f" .c); { [ -s "$OBJ/$b.obj" ] && [ "$OBJ/$b.obj" -nt "$f" ]; } || echo "$b"; done)
if [ -n "$STILL" ]; then echo "   ABORT: $(echo "$STILL"|wc -l) functions still fail to compile:"; echo "$STILL"|sed 's/^/     /'|head; exit 1; fi
# The remaining sequential wine steps (gen asm, link, S-records) need a reliable prefix. Use a pool
# slot if we have one, else the booted GOLDEN prefix directly (serial use => no contention) — NOT
# the default ~/.wine, which is the flaky shared prefix that caused the whole pool rework.
if [ -z "$WPDISABLED" ]; then export WINEPREFIX="$POOL/1"
elif [ -d "$GOLDEN/drive_c" ]; then export WINEPREFIX="$GOLDEN"; fi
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
echo "[2] assemble hand-written / harvested asm (crt0, vtables, syms, syscall_traps, + every cpu/gen/*.asm: hand-asm'd fcc-can't-recompile functions from scripts/harvest_asm.py)"
for g in "$HERE"/gen/*.asm; do a=$(basename "$g" .asm)
  # Skip unchanged asm (obj present, valid 0xfa terminator, newer than the .asm) -- phase [2] used to
  # re-assemble ALL ~50 gen files every build even when nothing changed. rodata_fnptrs.asm is
  # regenerated just above so it is always newer and re-assembled; the rest skip.
  if [ -s "$OBJ/$a.obj" ] && [ "$OBJ/$a.obj" -nt "$g" ] \
     && [ "$(tail -c1 "$OBJ/$a.obj" 2>/dev/null | od -An -tx1 | tr -d ' \n')" = "fa" ]; then continue; fi
  ( wine "$SOFTUNE/BIN/FASM911S.EXE" -cpu $CPU -o "$(w "$OBJ/$a.obj")" "$(w "$g")" ) >/dev/null 2>&1
  # same truncated-obj guard as the C path: a valid obj ends in the 0xfa terminator, else it is a
  # wine-crash partial -> delete + report so it is visibly missing (link gate catches the gap).
  if [ ! -s "$OBJ/$a.obj" ] || [ "$(tail -c1 "$OBJ/$a.obj" 2>/dev/null | od -An -tx1 | tr -d ' \n')" != "fa" ]; then
    rm -f "$OBJ/$a.obj"; echo "   ASM FAIL $a"
  fi
done
echo "[3] link (pack code at $CODEBASE)"
# FAIL FAST on a broken wine env BEFORE the ~8-minute link. FLNK crashing at finalization (e.g. a
# missing XDG_RUNTIME_DIR, a purged wineserver) otherwise burns the whole link and writes no .abs.
# A 1-second `cmd /c exit` in the SAME prefix FLNK will use catches it up front.
if ! ( wine cmd /c exit ) >/dev/null 2>&1; then
  echo "   ABORT: wine is unhealthy in this prefix (WINEPREFIX=${WINEPREFIX:-default}, XDG_RUNTIME_DIR=$XDG_RUNTIME_DIR)"
  echo "   -> fix the wine env (warm a wineserver / set XDG_RUNTIME_DIR) and re-run; not wasting the link."
  exit 1
fi
rm -f "$OUT/firmware.abs"          # force a stale abs to be ABSENT: never silently overlay old code
# PER-UNIT RELOCATABLE LINK (cached + parallel). A flat -a link of all ~13k objs opens 13k files
# in one FLNK run and F9998L-flakes (wine's intermittent "Can not open file ()") ~2/3 of the time,
# burning the whole ~9-min link. Instead each compilation UNIT (cpu/src/<unit>/ and cpu/gen->'gen')
# is -r-linked into a cached <unit>.rel (no address/map, fast, F9998 = 2s retry). A unit relinks
# only when a member .obj is newer than its .rel, so an incremental change relinks ONE unit in
# seconds. Stale units link in PARALLEL across the wine-prefix pool (serial fallback when off). The
# final -a link combines the ~300 unit .rel (few inputs -> no F9998) and places every section
# (CODE@CODEBASE, crt0 LOCATE, VT_/SYSTRAP/CONST) exactly as the flat link did. REL_NOCACHE=1 forces
# a full relink; the duplicate-symbol W1327L warnings are pre-existing (one def wins, as in -a).
RELDIR="$OUT/rel"; mkdir -p "$RELDIR"; [ -n "${REL_NOCACHE:-}" ] && rm -f "$RELDIR"/*.rel
declare -A UNITOF UOBJS
for sf in "$HERE"/src/*/*.c "$HERE"/src/*/*.c.handasm "$HERE"/gen/*.asm; do
  [ -e "$sf" ] || continue
  d=${sf%/*}; bn=${sf##*/}; bn=${bn%.asm}; bn=${bn%.handasm}; bn=${bn%.c}   # pure-bash, no subprocess
  UNITOF["$bn"]=${d##*/}
done
for o in "$OBJ"/*.obj; do bn=${o##*/}; bn=${bn%.obj}; u="${UNITOF[$bn]:-_misc}"; UOBJS["$u"]+="$o"$'\n'; done
relfiles=(); stale_units=()
for u in "${!UOBJS[@]}"; do
  rel="$RELDIR/$u.rel"; relfiles+=("$rel"); fresh=1; [ -s "$rel" ] || fresh=0
  if [ "$fresh" = 1 ]; then
    while IFS= read -r o; do [ -n "$o" ] && [ "$o" -nt "$rel" ] && { fresh=0; break; }; done <<< "${UOBJS[$u]}"
  fi
  [ "$fresh" = 0 ] && stale_units+=("$u")
done
link_unit(){ local u="$1" slot="$2" rel="$RELDIR/$u.rel" ropt="$RELDIR/$u.opt"
  { echo "-cpu $CPU"; echo "-r"; echo "-Xm"; echo "-o $(w "$rel")"
    while IFS= read -r o; do [ -n "$o" ] && echo "$(w "$o")"; done <<< "${UOBJS[$u]}"; } > "$ropt"
  local t; for t in 1 2 3 4; do rm -f "$rel"
    ( [ -n "$slot" ] && export WINEPREFIX="$POOL/$slot"; wine "$SOFTUNE/BIN/FLNK911S.EXE" -f "$(w $ropt)" ) > "$RELDIR/$u.log" 2>&1
    [ -s "$rel" ] && return 0
    grep -qi 'F9998' "$RELDIR/$u.log" && { sleep 1; continue; }; return 1
  done; return 1; }
# Parallelize across the compile pool when it is already warm (clean builds); else serial. The
# first full -r (empty cache) is a one-time serial cost; every later build relinks only the units
# whose objs changed, so serial is fine there. (A proper Makefile with `make -j` is the right home
# for parallel full relinks — this bash is the interim.)
LPOOL=""; nslots=0; [ -z "$WPDISABLED" ] && [ "${WP_POOL:-0}" -gt 0 ] && nslots=$WP_POOL
echo "   per-unit -r: ${#stale_units[@]} stale / ${#relfiles[@]} units ($([ "$nslots" -gt 0 ] && echo "parallel x$nslots" || echo serial))"
if [ "$nslots" -gt 0 ]; then
  si=0
  for u in "${stale_units[@]}"; do
    link_unit "$u" $(( si % nslots + 1 )) & si=$((si+1))
    while [ "$(jobs -r | wc -l)" -ge "$nslots" ]; do wait -n; done
  done; wait
else
  for u in "${stale_units[@]}"; do link_unit "$u" "" || { echo "   REL UNIT $u FAILED:"; head -4 "$RELDIR/$u.log"; exit 1; }; done
fi
for u in "${!UOBJS[@]}"; do [ -s "$RELDIR/$u.rel" ] || { echo "   REL UNIT $u MISSING (see $RELDIR/$u.log):"; head -4 "$RELDIR/$u.log"; exit 1; }; done
OPT="$OUT/link.opt"; { echo "-cpu $CPU"; echo "-a"; echo "-e _reset_entry"; echo "-sc CODE=$CODEBASE";
  # -dt + wide -pw: emit FULL (non-abbreviated) symbol names in the map. Long recompiled-function
  # names are otherwise truncated at the column width, which drops their origVA suffix and breaks
  # the packed->origVA mapping used by the trace reducer (harness2/fnseq.py) -> silent undercount.
  echo "-dt"; echo "-pw 1023"
  echo "-m $(w $OUT/firmware.map)"; echo "-o $(w $OUT/firmware.abs)"
  for r in "${relfiles[@]}"; do echo "$(w "$r")"; done; } > "$OPT"
for try in 1 2 3 4; do
  rm -f "$OUT/firmware.abs"; ( wine "$SOFTUNE/BIN/FLNK911S.EXE" -f "$(w $OPT)" ) > "$OUT/link.log" 2>&1
  [ -s "$OUT/firmware.abs" ] && break
  grep -qi 'F9998' "$OUT/link.log" && { sleep 2; continue; }
  break
done
if [ -n "$LPOOL" ]; then   # tear down the dedicated link-pool
  for p in $(ps -eo pid,comm 2>/dev/null | awk '/wineserver/{print $1}'); do
    grep -qzae "WINEPREFIX=$LPOOL" "/proc/$p/environ" 2>/dev/null && kill -9 "$p" 2>/dev/null; done
  rm -rf "$LPOOL"
fi
# FLNK can exit having written NO (or a partial) .abs while reporting real errors (E####L:
# unresolved / value-out-of-range). The old gate only checked the .abs EXISTED, so a left-over
# stale .abs sailed through and the candidate was built from OLD code with a FRESH map -> every
# downstream diff (codiff) was comparing against phantom code. Gate on: a fresh .abs AND no link
# errors in the log.
if [ ! -s "$OUT/firmware.abs" ] || grep -qiE 'E[0-9]+L:|unresolved' "$OUT/link.log"; then
  echo "   LINK FAILED — $(grep -ciE 'E[0-9]+L:' "$OUT/link.log") error(s) (see out/link.log):"
  grep -oE 'E[0-9]+L: [^(]*' "$OUT/link.log" | sort | uniq -c | sort -rn | head
  grep -iE 'E[0-9]+L:|unresolved' "$OUT/link.log" | head -8 | sed 's/^/     /'
  exit 1
fi
echo "   LINKED: $(stat -c%s $OUT/firmware.abs) bytes"
echo "[4] S-records + overlay onto a copy of the 1.31 firmware (harvest non-code data)"
( wine "$SOFTUNE/BIN/F2MS.EXE" -o "$(w $OUT/firmware.mhx)" "$(w $OUT/firmware.abs)" ) >/dev/null 2>&1
python3 "$ROOT/scripts/overlay_fr.py" "$OUT/firmware.mhx" "$FW131" 0x100f0000 0x100f0000 "$OUT/candidate_FWDC162B.BIN"
echo "   -> $OUT/candidate_FWDC162B.BIN"
