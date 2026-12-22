#!/bin/bash
# with_gate_slot.sh -- run a heavy gate holding one of K10D_GATE_SLOTS slot locks.
#
#   scripts/with_gate_slot.sh bash scripts/run_gnu_gate.sh gnu-out/candidate_inplace.BIN <label>
#
# replaces the single global lock
#
#   flock /tmp/k10d_heavy_gate.lock bash scripts/run_gnu_gate.sh ...
#
# Slot 0 IS /tmp/k10d_heavy_gate.lock, so jobs still queued the old way share the same budget:
# at most K10D_GATE_SLOTS gates run at once, whichever way they were started.  A gate is not
# single-core (check_clang_tidy_gate.py runs 16 jobs, etr.py fdiff has been seen at ~14 GB), so
# keep the slot count small; the default is 2.
#
# Two gates writing the same output directory (/dev/shm/gate_<label>, or GATE_OUTDIR) would
# corrupt each other once they can run concurrently, so a gate whose output directory is already
# held by another helper-run gate is refused (exit 75) instead of queued.
#
# Environment:
#   K10D_GATE_SLOTS  number of slots (default 3; safe with 21s/0.5GB cached fdiff)
#   K10D_GATE_LOCK   lock-path prefix (default /tmp/k10d_heavy_gate): slot 0 = <prefix>.lock,
#                    slot i = <prefix>_<i>.lock, output-directory locks = <prefix>_out_<name>.lock
#
#   scripts/with_gate_slot.sh --self-test     checks the concurrency bound and the duplicate refusal
set -u

PREFIX="${K10D_GATE_LOCK:-/tmp/k10d_heavy_gate}"
SLOTS="${K10D_GATE_SLOTS:-3}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
export K10D_ETR="${K10D_ETR:-$SCRIPT_DIR/etr.py}"

slot_path() { if [ "$1" -eq 0 ]; then echo "$PREFIX.lock"; else echo "${PREFIX}_$1.lock"; fi; }

# the output directory run_gnu_gate.sh will use for this command line, or empty if none
gate_outdir() {
    if [ -n "${GATE_OUTDIR:-}" ]; then echo "$GATE_OUTDIR"; return; fi
    local i=0 args=("$@")
    for ((i = 0; i < ${#args[@]}; i++)); do
        case "${args[$i]}" in
            */run_gnu_gate.sh|run_gnu_gate.sh) echo "/dev/shm/gate_${args[$((i + 2))]:-gnu}"; return ;;
        esac
    done
}

run() {
    [ $# -ge 1 ] || { echo "usage: $0 <command> [args...] | --self-test" >&2; exit 2; }
    [[ "$SLOTS" =~ ^[1-9][0-9]*$ ]] || { echo "[gate-slot] bad K10D_GATE_SLOTS='$SLOTS'" >&2; exit 2; }

    local out; out="$(gate_outdir "$@")"
    if [ -n "$out" ]; then
        local olock="${PREFIX}_out_$(printf '%s' "$out" | tr -c 'A-Za-z0-9._-' '_').lock"
        exec {ofd}>>"$olock" || exit 2
        if ! flock -n "$ofd"; then
            echo "[gate-slot] REFUSED: another gate already owns $out (lock $olock); one of them is a duplicate" >&2
            exit 75
        fi
    fi

    # First come, first served: every waiter files a ticket (its start time in ns + pid) and only
    # the oldest live ticket may take a slot.  It polls every 0.2s, so N free slots fill in about
    # 0.2s x N.  When the SLOTS oldest tickets all competed, whichever polled first after a release
    # won, and a gate could be passed over release after release (46 and 55 minute waits).
    local qdir="${PREFIX}_queue.d"
    mkdir -p "$qdir" 2>/dev/null
    local ticket; ticket="$qdir/$(date +%s%N).$$"
    : > "$ticket" || exit 2
    trap 'rm -f "$ticket"' EXIT
    local t0; t0=$(date +%s)
    while :; do
        local pos=-1 k=0 f
        for f in $(ls "$qdir" 2>/dev/null | sort); do
            if [ ! -d "/proc/${f##*.}" ]; then rm -f "$qdir/$f"; continue; fi   # its waiter is gone
            [ "$f" = "${ticket##*/}" ] && { pos=$k; break; }
            k=$((k + 1))
        done
        if [ "$pos" -eq 0 ]; then
            local i
            for ((i = 0; i < SLOTS; i++)); do
                local p; p="$(slot_path "$i")"
                exec {fd}>>"$p" || exit 2
                if flock -n "$fd"; then
                    rm -f "$ticket"; trap - EXIT
                    echo "[gate-slot] slot $i/$SLOTS ($p) after $(( $(date +%s) - t0 ))s: $*" >&2
                    "$@"
                    exit $?          # the lock fds close with the shell
                fi
                exec {fd}>&-
            done
        fi
        sleep 0.2
    done
}

self_test() {
    ST_DIR="$(mktemp -d)"; trap 'rm -rf "$ST_DIR"' EXIT
    local t="$ST_DIR"
    export K10D_GATE_LOCK="$t/gate" K10D_GATE_SLOTS=2
    local job="$t/job.sh"
    cat > "$job" <<'EOF'
#!/bin/bash
echo "$(date +%s.%N) +1" >> "$1"; sleep 1.5; echo "$(date +%s.%N) -1" >> "$1"
EOF
    chmod +x "$job"
    # burst: one old-style holder of slot 0 + 5 helper jobs; echo "<jobs> <peak concurrency>"
    burst() {
        local ev="$t/events.$1"; : > "$ev"
        ( flock "$K10D_GATE_LOCK.lock" "$job" "$ev" ) &
        sleep 0.2
        local k
        for k in 1 2 3 4 5; do GATE_OUTDIR="$t/out$1.$k" "$0" "$job" "$ev" 2>>"$t/log" & done
        wait
        echo "$(grep -c '+1' "$ev") $(sort -n "$ev" | awk '{c += $2; if (c > m) m = c} END {print m + 0}')"
    }
    local n peak
    read -r n peak < <(burst a)
    echo "self-test: $n jobs ran, peak concurrency $peak (limit 2, one held slot 0 the old way)"
    [ "$n" -eq 6 ] && [ "$peak" -eq 2 ] || { echo "self-test FAIL"; cat "$t/log"; exit 1; }
    # negative control: the same burst with 3 slots must measure 3, or the peak counter proves nothing
    read -r n peak < <(K10D_GATE_SLOTS=3 burst b)
    echo "self-test: control with 3 slots -> peak $peak (expect 3)"
    [ "$n" -eq 6 ] && [ "$peak" -eq 3 ] || { echo "self-test FAIL (control)"; cat "$t/log"; exit 1; }

    # a second gate on the same output directory is refused, not queued
    GATE_OUTDIR="$t/dup" "$0" sleep 2 2>/dev/null &
    sleep 0.3
    GATE_OUTDIR="$t/dup" "$0" true 2>/dev/null; local rc=$?
    wait
    echo "self-test: duplicate output directory -> exit $rc (expect 75)"
    [ "$rc" -eq 75 ] || { echo "self-test FAIL"; exit 1; }
    # and the label form of the same check
    "$0" bash -c 'sleep 2' run_gnu_gate.sh x.BIN lbl 2>/dev/null &
    sleep 0.3
    "$0" true run_gnu_gate.sh x.BIN lbl 2>/dev/null; rc=$?
    wait
    echo "self-test: duplicate label -> exit $rc (expect 75)"
    [ "$rc" -eq 75 ] || { echo "self-test FAIL"; exit 1; }

    # first come, first served: 1 slot held by an old-style job, 5 waiters filed 0.4 s apart
    # must start in filing order; a stale ticket of a dead waiter must not block the queue
    : > "$t/order"
    mkdir -p "${K10D_GATE_LOCK}_queue.d"; : > "${K10D_GATE_LOCK}_queue.d/0000000000000000001.999999999"
    ( K10D_GATE_SLOTS=1 flock "$K10D_GATE_LOCK.lock" sleep 1 ) &
    sleep 0.2
    for k in 1 2 3 4 5; do K10D_GATE_SLOTS=1 GATE_OUTDIR="$t/fifo$k" "$0" bash -c "echo $k >> '$t/order'; sleep 0.3" 2>/dev/null & sleep 0.4; done
    wait
    local order; order="$(tr '\n' ' ' < "$t/order")"
    echo "self-test: start order '$order' (expect '1 2 3 4 5 ') past a stale ticket"
    [ "$order" = "1 2 3 4 5 " ] || { echo "self-test FAIL (order)"; exit 1; }
    [ -z "$(ls "${K10D_GATE_LOCK}_queue.d")" ] || { echo "self-test FAIL (tickets left: $(ls "${K10D_GATE_LOCK}_queue.d"))"; exit 1; }
    # with several slots, releases must still go to the oldest waiter (not whichever polled first)
    : > "$t/order3"
    for i in 0 1 2; do   # the test's own locks: slot_path uses the real PREFIX
        if [ "$i" -eq 0 ]; then l="$K10D_GATE_LOCK.lock"; else l="${K10D_GATE_LOCK}_$i.lock"; fi
        ( flock "$l" sleep $((1 + i)) ) &
    done
    sleep 0.2
    for k in 1 2 3 4 5 6 7 8; do
        K10D_GATE_SLOTS=3 GATE_OUTDIR="$t/multi$k" "$0" bash -c "echo $k >> '$t/order3'; sleep 0.7" 2>/dev/null &
        sleep 0.15
    done
    wait
    order="$(tr '\n' ' ' < "$t/order3")"
    echo "self-test: start order '$order' (expect '1 2 3 4 5 6 7 8 ') with 3 slots"
    [ "$order" = "1 2 3 4 5 6 7 8 " ] || { echo "self-test FAIL (multi-slot order)"; exit 1; }
    echo "self-test PASS"
}

if [ "${1:-}" = "--self-test" ]; then self_test; else run "$@"; fi
