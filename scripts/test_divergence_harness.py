#!/usr/bin/env python3
"""Offline unit tests for scripts/divergence_harness.py (no emulator or live tree needed)."""
import os
import sys
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import divergence_harness as dh


def _fake_seq(fns):
    """Build minimal _seq entries: (fn_va, depth, rec, pos, tok)."""
    return [(fn, 0, (i * 10, 't0', 0x20, fn, 0, 0, 0, 0, 0, ()), i, None)
            for i, fn in enumerate(fns)]


def _session_with_seqs(stock_seqs, cand_seqs):
    s = dh.Session({'stock': 'fake_stock.etr', 'cand': 'fake_cand.etr'})
    s._seq = lambda side: stock_seqs if side == 'stock' else cand_seqs
    return s


class TestPairsAlignment(unittest.TestCase):
    def test_identical_repetitive_loop_stays_1_to_1(self):
        # Model of Run 14 t14: 13649 identical calls with a 738-call periodic job loop.
        loop = [0x10400000 + (i % 738) * 4 for i in range(13649)]
        s = _session_with_seqs({'t14': _fake_seq(loop)}, {'t14': _fake_seq(loop)})
        _, _, pairs = s._pairs('t14', 7401)
        by_s = {x: y for x, y in pairs if x is not None}
        self.assertEqual(by_s[7401], 7401)
        self.assertEqual(by_s[7449], 7449)
        self.assertEqual(by_s[7001], 7001)

    def test_straddling_first_divergence_inserts_cleanly(self):
        # Model of irq41: 12 identical calls, then candidate inserts 6 extra calls and resumes.
        prefix = [1, 2] * 6
        body = [100 + i for i in range(500)]
        stock = prefix + body
        cand = prefix + [1, 2, 1, 2, 1, 2] + body
        s = _session_with_seqs({'irq41': _fake_seq(stock)}, {'irq41': _fake_seq(cand)})
        _, _, pairs = s._pairs('irq41', 12)
        by_s = {x: y for x, y in pairs if x is not None}
        for i in range(12):
            self.assertEqual(by_s[i], i)
        self.assertEqual(by_s[12], 18)
        self.assertEqual(by_s[13], 19)
        unmatched_before_12 = [y for x, y in pairs[:pairs.index((12, 18))] if x is None]
        self.assertEqual(unmatched_before_12, [12, 13, 14, 15, 16, 17])

    def test_post_divergence_periodic_loop_keeps_nearest_shift(self):
        # Candidate inserts 5 extra calls early, then both run a 30-call periodic loop.
        period = [0x2000 + i for i in range(30)]
        stock = [0x1000 + i for i in range(10)] + period * 100
        cand = [0x1000 + i for i in range(10)] + [0x9999] * 5 + period * 100
        s = _session_with_seqs({'t1': _fake_seq(stock)}, {'t1': _fake_seq(cand)})
        _, _, pairs = s._pairs('t1', 1500)
        by_s = {x: y for x, y in pairs if x is not None}
        self.assertEqual(by_s[1500], 1505)

    def test_candidate_skipped_call_maps_to_none(self):
        stock = [1000 + i for i in range(500)]
        cand = stock[:250] + stock[251:]
        s = _session_with_seqs({'t2': _fake_seq(stock)}, {'t2': _fake_seq(cand)})
        _, _, pairs = s._pairs('t2', 250)
        by_s = {x: y for x, y in pairs if x is not None}
        self.assertEqual(by_s[249], 249)
        self.assertIsNone(by_s[250])
        self.assertEqual(by_s[251], 250)

    def test_trailing_candidate_calls_preserved_at_stock_end(self):
        # Model of irq48: stock has 600 calls, candidate has the same 600 + 20 extra at the end.
        base = [10 + (i % 5) for i in range(600)]
        cand = base + [10, 11, 12, 13, 14] * 4
        s = _session_with_seqs({'irq48': _fake_seq(base)}, {'irq48': _fake_seq(cand)})
        _, _, pairs = s._pairs('irq48', 599)
        by_s = {x: y for x, y in pairs if x is not None}
        self.assertEqual(by_s[599], 599)
        trailing = [y for x, y in pairs if x is None]
        self.assertEqual(trailing[:5], [600, 601, 602, 603, 604])


if __name__ == '__main__':
    unittest.main()
