#!/usr/bin/env python3
"""review_traces.py -- triage the live sweep reasoning traces to find guidance-fixable mistakes.

The cleanup sweep writes, per function, a live thinking trace cleanup/<unit>__<fn>.think.txt
(reasoning_content + answer) and a report cleanup/<unit>__<fn>.md. Mistakes and "agonizing" hide
in functions that PRODUCED A FINDING (a clean de-soup with `- none` is usually fine) and in LONG
reasoning (the model went in circles). This ranks recent traces by that signal so a review cycle
reads the few high-signal ones instead of every function.

  review_traces.py [--since MIN] [--top N] [--findings-only]
"""
import os, re, glob, time, argparse

CLEAN = "/home/memorai/k10d-firmware-c/cleanup"

def reasoning_of(tf):
    try: t = open(tf, errors="ignore").read()
    except OSError: return ""
    # concatenate every REASONING block (one per self-heal round)
    return "\n".join(re.findall(r'REASONING \(reasoning_content\) ==========\n(.*?)\n+========== ANSWER', t, re.S))

def findings_of(tf):
    """findings count + category tags from the matching report .md (fall back to the trace answer)."""
    md = tf[:-len(".think.txt")] + ".md"
    txt = ""
    if os.path.exists(md):
        txt = open(md, errors="ignore").read()
        m = re.search(r'## FINDINGS.*?\n(.*?)\n## ', txt, re.S)
        body = m.group(1).strip() if m else ""
    else:
        a = re.search(r'ANSWER \(content\).*?### FINDINGS\s*(.*?)###', open(tf,errors="ignore").read(), re.S)
        body = a.group(1).strip() if a else ""
    # Real findings are tagged bullet lines `- [B-12s] ...`, `- [type] ...`, `- [none] ...`.
    # Plain `- none` and the model's explanatory `- ` prose bullets are NOT findings -- count only
    # lines of the form `- [tag]` (a `[none]` tag is a soft observation; a plain `- none` is zero).
    finds = re.findall(r'^\s*-\s*\[([A-Za-z0-9\- ]+)\]', body, re.M)
    hard = [c for c in finds if c.strip().lower() != "none"]
    return len(finds), finds, len(hard)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--since", type=float, default=0, help="only traces modified in the last N minutes")
    ap.add_argument("--top", type=int, default=20)
    ap.add_argument("--findings-only", action="store_true")
    a = ap.parse_args()
    now = time.time()
    rows = []
    for tf in glob.glob(os.path.join(CLEAN, "*.think.txt")):
        mt = os.path.getmtime(tf)
        if a.since and (now - mt) / 60 > a.since:
            continue
        r = reasoning_of(tf)
        if not r:
            continue                         # pre-reasoning-fix trace (empty)
        nf, cats, hard = findings_of(tf)
        if a.findings_only and nf == 0:
            continue
        # signal = hard findings (B-*/type), then any tagged findings, then reasoning length (agonizing)
        rows.append((hard, nf, len(r), mt, os.path.basename(tf)[:-len(".think.txt")], cats))
    rows.sort(key=lambda x: (x[0], x[1], x[2]), reverse=True)
    print(f"{'hard':>4} {'tagged':>6} {'reason_chars':>12} {'age_min':>7}  function  [tags]")
    for hard, nf, rc, mt, name, cats in rows[:a.top]:
        print(f"{hard:>4} {nf:>6} {rc:>12} {int((now-mt)/60):>7}  {name}  {cats if cats else ''}")
    print(f"\n{len(rows)} reasoning-captured traces" + (f" in last {a.since}min" if a.since else "")
          + f"; {sum(1 for r in rows if r[0]>0)} with hard findings, "
          + f"{sum(1 for r in rows if r[1]>0)} with any tagged")

if __name__ == "__main__":
    main()
