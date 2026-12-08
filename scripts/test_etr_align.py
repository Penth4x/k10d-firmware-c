#!/usr/bin/env python3
"""Known answers for etr.align_calls (`etr.py diff --timing`): timing differences are absorbed, real
divergences are not.   python3 scripts/test_etr_align.py"""
import os, sys, unittest
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr


def seq(*fns):
    return [(f,) for f in fns]


def polls(n, p=('poll', 'read_key', 'ret_idle')):
    return list(p) * n


class AlignCalls(unittest.TestCase):
    def test_identical(self):
        s = seq(*'ABCDEFGH')
        pairs, div, lock = etr.align_calls(s, list(s), True)
        self.assertIsNone(div); self.assertEqual(len(pairs), 8); self.assertIsNone(lock)

    def test_default_mode_is_index_aligned(self):
        s = seq(*(['boot'] + polls(5) + ['K', 'L'] + polls(3)))
        c = seq(*(['boot'] + polls(7) + ['K', 'L'] + polls(3)))
        pairs, div, lock = etr.align_calls(s, c, False)
        self.assertEqual(div, (16, 16))          # 'K' in stock vs another poll in the candidate

    def test_extra_polls_one_side_are_timing(self):
        # the candidate polls twice more before the key arrives, then both handle it identically
        s = seq(*(['boot'] + polls(5) + ['K', 'L', 'M', 'N', 'O', 'P'] + polls(3)))
        c = seq(*(['boot'] + polls(7) + ['K', 'L', 'M', 'N', 'O', 'P'] + polls(3)))
        pairs, div, lock = etr.align_calls(s, c, True)
        self.assertIsNone(div)
        self.assertEqual(lock, 16)               # arguments compare only before the resync

    def test_key_handled_a_few_polls_apart_both_sides(self):
        # an earlier key (so its handler is in recent history), then the next one lands at different polls
        h = ['K', 'L', 'M', 'N', 'O', 'P']
        s = seq(*(['boot'] + polls(4) + h + polls(6) + h + polls(3)))
        c = seq(*(['boot'] + polls(4) + h + polls(3) + h + polls(6)))
        pairs, div, lock = etr.align_calls(s, c, True)
        self.assertIsNone(div)

    def test_new_call_is_a_divergence(self):
        # the candidate calls a function it never called before (a wrong branch): not skippable
        s = seq(*(['boot'] + polls(5) + ['K', 'L', 'M', 'N', 'O', 'P'] + polls(3)))
        c = seq(*(['boot'] + polls(5) + ['WRONG', 'K', 'L', 'M', 'N', 'O', 'P'] + polls(3)))
        pairs, div, lock = etr.align_calls(s, c, True)
        self.assertEqual(div, (16, 16))

    def test_missing_call_is_a_divergence(self):
        # stock calls a new function the candidate never calls
        s = seq(*(['boot'] + polls(5) + ['K', 'SAVE', 'L', 'M', 'N', 'O', 'P'] + polls(3)))
        c = seq(*(['boot'] + polls(5) + ['K', 'L', 'M', 'N', 'O', 'P'] + polls(3)))
        pairs, div, lock = etr.align_calls(s, c, True)
        self.assertEqual(div, (17, 17))

    def test_tail_of_new_calls_is_a_divergence(self):
        # one side keeps going into calls it never made before: not a timing tail
        s = seq(*(['boot'] + polls(5)))
        c = seq(*(['boot'] + polls(5) + ['crash_path']))
        pairs, div, lock = etr.align_calls(s, c, True)
        self.assertEqual(div, (16, 16))

    def test_tail_of_repeats_is_timing(self):
        s = seq(*(['boot'] + polls(5)))
        c = seq(*(['boot'] + polls(8)))
        pairs, div, lock = etr.align_calls(s, c, True)
        self.assertIsNone(div)


if __name__ == '__main__':
    unittest.main()
