"""c_args.py — split a C parameter / argument list at top-level commas (nesting-aware).

Shared by the source fixers (formerly imported from k10d-re harness2/emit_tree.py)."""

def split_args(arg_str):
    """Top-level comma split of a parameter or argument list; '' / 'void' -> []."""
    s = arg_str.strip()
    if not s or s == 'void': return []
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in '([{': depth += 1
        elif ch in ')]}': depth -= 1
        if ch == ',' and depth == 0:
            out.append(''.join(cur).strip()); cur = []
        else:
            cur.append(ch)
    out.append(''.join(cur).strip())
    return out
