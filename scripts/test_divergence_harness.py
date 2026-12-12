#!/usr/bin/env python3
"""Offline unit tests for scripts/divergence_harness.py (no emulator or live tree needed)."""
import os
import sys
import tempfile
import unittest
from unittest import mock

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


class TestTryFixSubmitGate(unittest.TestCase):
    def setUp(self):
        self.td = tempfile.TemporaryDirectory()
        self.root = self.td.name
        self.work = os.path.join(self.root, 'work')
        os.makedirs(os.path.join(self.root, 'cpu', 'src', 'g0'), exist_ok=True)
        os.makedirs(self.work, exist_ok=True)
        self.rel = 'cpu/src/g0/foo.c'
        self.fpath = os.path.join(self.root, self.rel)
        with open(self.fpath, 'w') as fh:
            fh.write('int foo(void) { return 1; }\n')

    def tearDown(self):
        self.td.cleanup()

    def _run_try(self, case, *, build_ok=True, diff='', crash=None, screen_now=None):
        s = dh.Session(case)
        s.touched.add(self.rel)
        s.t_compile = lambda fn: 'compiles'
        fake_frames = mock.MagicMock()
        fake_frames.describe.return_value = (4, 'screen desc')
        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'WORK', self.work), \
             mock.patch.object(dh, 'build', return_value=(build_ok, [], '')), \
             mock.patch.object(dh, 'run_scenario', return_value={'out': 'PASS'}), \
             mock.patch.object(dh, 'snapshot_map', return_value='try.map'), \
             mock.patch.object(dh, 'sh', return_value=(0, diff)), \
             mock.patch.object(dh, 'crash_of', return_value=crash), \
             mock.patch.object(dh, 'crash_tail', return_value=(None, '')), \
             mock.patch.object(dh, 'screen_sig', return_value=screen_now), \
             mock.patch.dict(sys.modules, {'frames': fake_frames}):
            out = s.t_try_fix()
        return s, out

    def _submit(self, s):
        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'WORK', self.work):
            return s.t_submit('B-1', 'summary', 'evidence')

    def test_screen_unchanged_blocks_submit_until_edited(self):
        case = {'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': '', 'screen_sig': [4, 19126], 'contexts': [], 'crash': None}
        s, out = self._run_try(case, screen_now=(4, 19126))
        self.assertIn('SCREEN unchanged', out)
        self.assertEqual(s.last_try_info['verdict'], 'unchanged')

        res = self._submit(s)
        self.assertTrue(res.startswith('NOT SUBMITTED:'))
        self.assertIsNone(s.submitted)

        # Hot reload preserves last_try_info and still blocks submit when files did not change
        s2 = dh.Session(case)
        s2.touched = set(s.touched)
        s2.last_try_info = dict(s.last_try_info)
        s2.t_compile = lambda fn: 'compiles'
        self.assertTrue(self._submit(s2).startswith('NOT SUBMITTED:'))

        # Changing the touched file invalidates the stale try_fix block
        with open(self.fpath, 'w') as fh:
            fh.write('int foo(void) { return 2; }\n')
        res2 = self._submit(s)
        self.assertTrue(res2.startswith('submitted;'))
        self.assertIsNotNone(s.submitted)

    def test_screen_regression_blocks_and_progress_allows(self):
        case = {'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': '', 'screen_sig': [4, 19126], 'contexts': [], 'crash': None}
        s_worse, _ = self._run_try(case, screen_now=(4, 25000))
        self.assertEqual(s_worse.last_try_info['verdict'], 'worse')
        self.assertTrue(self._submit(s_worse).startswith('NOT SUBMITTED:'))

        s_better, _ = self._run_try(dict(case), screen_now=(4, 1000))
        self.assertEqual(s_better.last_try_info['verdict'], 'better')
        self.assertTrue(self._submit(s_better).startswith('submitted;'))

        s_fixed, _ = self._run_try(dict(case), screen_now=None)
        self.assertEqual(s_fixed.last_try_info['verdict'], 'fixed')
        self.assertTrue(self._submit(s_fixed).startswith('submitted;'))

    def test_non_screen_crash_regression_unchanged_and_progress(self):
        base_diff = 't2: stock 100 calls, cand 100 calls, first divergence at call #50\n'
        case = {'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': base_diff, 'contexts': ['t2'], 'crash': None}

        # Unchanged
        s_same, _ = self._run_try(dict(case), diff=base_diff)
        self.assertEqual(s_same.last_try_info['verdict'], 'unchanged')
        self.assertTrue(self._submit(s_same).startswith('NOT SUBMITTED:'))

        # New crash
        s_crash, _ = self._run_try(dict(case), diff=base_diff, crash={'text': '[BADPC] pc=0x0', 'pc_fn': 'foo+0x0'})
        self.assertEqual(s_crash.last_try_info['verdict'], 'crashed')
        self.assertTrue(self._submit(s_crash).startswith('NOT SUBMITTED:'))

        # Regression (diverges earlier)
        s_reg, _ = self._run_try(dict(case), diff='t2: stock 100 calls, cand 100 calls, first divergence at call #20\n')
        self.assertEqual(s_reg.last_try_info['verdict'], 'worse')
        self.assertTrue(self._submit(s_reg).startswith('NOT SUBMITTED:'))

        # Progress (diverges later)
        s_ok, _ = self._run_try(dict(case), diff='t2: stock 100 calls, cand 100 calls, first divergence at call #90\n')
        self.assertEqual(s_ok.last_try_info['verdict'], 'better')
        self.assertTrue(self._submit(s_ok).startswith('submitted;'))

    def test_submit_without_prior_try_fix_is_allowed(self):
        case = {'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': '', 'contexts': [], 'crash': None}
        s = dh.Session(case)
        s.touched.add(self.rel)
        s.t_compile = lambda fn: 'compiles'
        self.assertTrue(self._submit(s).startswith('submitted;'))

    def test_hand_reverted_edit_back_to_head_is_refused(self):
        import subprocess
        git = lambda *args: subprocess.run(['git', *args], cwd=self.root, check=True, capture_output=True)
        git('init')
        git('config', 'user.name', 'Test')
        git('config', 'user.email', 'test@example.com')
        git('add', self.rel)
        git('commit', '-m', 'init')

        # Edit, get blocked by unchanged try_fix, then hand-revert back to HEAD
        with open(self.fpath, 'w') as fh:
            fh.write('int foo(void) { return 2; }\n')
        case = {'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': '', 'screen_sig': [4, 19126], 'contexts': [], 'crash': None}
        s, _ = self._run_try(case, screen_now=(4, 19126))
        self.assertTrue(self._submit(s).startswith('NOT SUBMITTED:'))

        with open(self.fpath, 'w') as fh:
            fh.write('int foo(void) { return 1; }\n')
        res = self._submit(s)
        self.assertTrue(res.startswith('NOT SUBMITTED:'))
        self.assertIn('reverted back to HEAD', res)
        self.assertIsNone(s.submitted)


class TestCandidateAsmFreshness(unittest.TestCase):
    def setUp(self):
        self.td = tempfile.TemporaryDirectory()
        self.root = self.td.name
        self.work = os.path.join(self.root, 'work')
        os.makedirs(os.path.join(self.root, 'cpu', 'src', 'g0'), exist_ok=True)
        os.makedirs(os.path.join(self.root, 'cpu', 'out', 'obj'), exist_ok=True)
        os.makedirs(os.path.join(self.root, 'cpu', 'include'), exist_ok=True)
        os.makedirs(os.path.join(self.work, 'check_obj'), exist_ok=True)
        self.rel = 'cpu/src/g0/foo.c'
        self.src = os.path.join(self.root, self.rel)
        self.obj = os.path.join(self.root, 'cpu', 'out', 'obj', 'foo.asm')
        self.chk = os.path.join(self.work, 'check_obj', 'foo.asm')
        self.fh = os.path.join(self.root, 'cpu', 'include', 'funcs.h')
        with open(self.src, 'w') as f:
            f.write('/* @k10d foo @ 0x10400000 @end */\nint foo(void) { return 1; }\n')
        with open(self.obj, 'w') as f:
            f.write('_foo:\n  LDI:8 #-44, R4\n  RET\n')
        with open(self.fh, 'w') as f:
            f.write('int foo(void);\n')
        os.utime(self.obj, (100, 100))
        os.utime(self.src, (100, 100))
        os.utime(self.fh, (100, 100))

    def tearDown(self):
        self.td.cleanup()

    def test_untouched_reads_full_build_obj(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s.t_compile = mock.MagicMock(side_effect=AssertionError('should not compile'))
        with mock.patch.object(dh, 'ROOT', self.root), mock.patch.object(dh, 'WORK', self.work):
            out = s.t_candidate_asm('foo')
        self.assertIn('from last full build', out)
        self.assertIn('-0x2c', out)

    def test_touched_prefers_fresh_check_obj(self):
        os.utime(self.src, (200, 200))
        with open(self.chk, 'w') as f:
            f.write('_foo:\n  LDI:8 #212, R4\n  RET\n')
        os.utime(self.chk, (201, 201))
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s.touched.add(self.rel)
        s.t_compile = mock.MagicMock(side_effect=AssertionError('should reuse fresh check_obj'))
        with mock.patch.object(dh, 'ROOT', self.root), mock.patch.object(dh, 'WORK', self.work):
            out = s.t_candidate_asm('foo')
        self.assertIn('from latest edit', out)
        self.assertIn('0xd4', out)
        self.assertNotIn('-0x2c', out)

    def test_touched_without_check_obj_compiles_fresh(self):
        os.utime(self.src, (200, 200))
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s.touched.add(self.rel)

        def fake_compile(fn):
            with open(os.path.join(self.work, 'compile_check.asm'), 'w') as f:
                f.write('_foo:\n  LDI:8 #16, R4\n  RET\n')
            return 'compiles'

        s.t_compile = mock.MagicMock(side_effect=fake_compile)
        with mock.patch.object(dh, 'ROOT', self.root), mock.patch.object(dh, 'WORK', self.work):
            out = s.t_candidate_asm('foo')
        s.t_compile.assert_called_once_with('foo')
        self.assertIn('from latest edit', out)
        self.assertIn('0x10', out)

    def test_funcs_h_touched_recompiles_caller(self):
        os.utime(self.fh, (250, 250))
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s.touched.add('cpu/include/funcs.h')

        def fake_compile(fn):
            with open(self.chk, 'w') as f:
                f.write('_foo:\n  MOV R5, R4\n  RET\n')
            os.utime(self.chk, (251, 251))
            return 'compiles'

        s.t_compile = mock.MagicMock(side_effect=fake_compile)
        with mock.patch.object(dh, 'ROOT', self.root), mock.patch.object(dh, 'WORK', self.work):
            out = s.t_candidate_asm('foo')
        s.t_compile.assert_called_once_with('foo')
        self.assertIn('from latest edit', out)
        self.assertIn('MOV R5, R4', out)

    def test_compile_failure_reports_error_instead_of_stale_asm(self):
        os.utime(self.src, (200, 200))
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s.touched.add(self.rel)
        s.t_compile = mock.MagicMock(return_value='COMPILE FAILED\nE1234: syntax error')
        with mock.patch.object(dh, 'ROOT', self.root), mock.patch.object(dh, 'WORK', self.work):
            out = s.t_candidate_asm('foo')
        self.assertIn('does not compile', out)
        self.assertNotIn('-0x2c', out)

    def test_newer_full_build_obj_takes_precedence(self):
        os.utime(self.src, (200, 200))
        os.utime(self.obj, (300, 300))
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s.touched.add(self.rel)
        s.t_compile = mock.MagicMock(side_effect=AssertionError('obj is newer than edit'))
        with mock.patch.object(dh, 'ROOT', self.root), mock.patch.object(dh, 'WORK', self.work):
            out = s.t_candidate_asm('foo')
        self.assertIn('from last full build', out)


class TestFindCallsAndCallsUX(unittest.TestCase):
    def _make_session(self):
        # 80 calls with icounts 1000, 2000, ..., 80000
        names = {
            0x10400000: 'alpha_init',
            0x10400100: 'imgp_a_program_and_start',
            0x10400200: 'wai_flg',
        }
        fns = [0x10400100 if i % 10 == 3 else (0x10400200 if i % 10 == 4 else 0x10400000) for i in range(80)]
        seq = [(fn, 0, ((i + 1) * 1000, 't14', 0x20, fn, 0, 0, 0, 0, 0, ()), i, None)
               for i, fn in enumerate(fns)]
        s = dh.Session({'stock': 'fake_s', 'cand': 'fake_c'})
        s._seq = lambda side: {'t14': seq}
        fake_m = mock.MagicMock()
        fake_m.name = names
        s._row = lambda side, j, e: '#%-6d %10d %s' % (j, e[2][0], names[e[0]])
        return s, fake_m

    def test_calls_clamps_with_footer_and_start_is_required(self):
        s, fake_m = self._make_session()
        with mock.patch.object(dh, 'maps_for', return_value=fake_m):
            out = s.t_calls('stock', 't14', start=0, count=80)
        self.assertIn('80 total calls', out)
        self.assertIn('count=80 clamped to 60', out)
        calls_spec = next(spec for spec in dh.TOOLS_SPEC if spec[0] == 'calls')
        self.assertIn('start', calls_spec[3])

    def test_find_calls_by_pattern_and_around_icount(self):
        s, fake_m = self._make_session()
        with mock.patch.object(dh, 'maps_for', return_value=fake_m):
            out = s.t_find_calls('stock', 't14', pattern='imgp_a_program', around_icount=54000, count=3)
        self.assertIn('3 closest to icount 54000', out)
        # Matches at indexes 3,13,23,33,43,53,63,73 (icounts 4k,14k,...,54k,64k,74k)
        # Closest 3 to 54000 are #43 (44k), #53 (54k), #63 (64k), shown in chronological order
        lines = [l for l in out.splitlines() if l.startswith('#')]
        idxs = [int(l.split()[0][1:]) for l in lines[1:]]
        self.assertEqual(idxs, [43, 53, 63])

    def test_find_calls_by_icount_only_and_pattern_only(self):
        s, fake_m = self._make_session()
        with mock.patch.object(dh, 'maps_for', return_value=fake_m):
            ic_out = s.t_find_calls('stock', 't14', around_icount=50000, count=4)
            pat_out = s.t_find_calls('stock', 't14', pattern='wai_flg', count=3)
        self.assertIn('around icount 50000', ic_out)
        self.assertIn('#49', ic_out)
        self.assertIn('8 matches for \'wai_flg\'', pat_out)
        self.assertIn('5 more matches', pat_out)
        self.assertIn('find_calls', dh.READ_ONLY)


class TestCompactNotes(unittest.TestCase):
    def test_notes_attached_to_last_message_only_keeping_prefix_stable(self):
        msgs = [
            {'role': 'system', 'content': 'sys'},
            {'role': 'user', 'content': 'case'},
            {'role': 'assistant', 'content': 'a1'},
            {'role': 'tool', 'content': 'res1', 'sig': 's1'},
        ]
        v1 = dh.compact(msgs, ['fact A'])
        v2 = dh.compact(msgs, ['fact A', 'fact B'])
        # Prefix messages 0..-2 are byte-identical regardless of notes growth
        self.assertEqual(v1[:-1], v2[:-1])
        self.assertNotIn('ESTABLISHED NOTES', v1[0]['content'])
        self.assertNotIn('ESTABLISHED NOTES', v1[1]['content'])
        self.assertIn('fact A', v1[-1]['content'])
        self.assertIn('fact B', v2[-1]['content'])
        # Original msgs not mutated
        self.assertEqual(msgs[-1]['content'], 'res1')

    def test_notes_bounded_keeping_newest(self):
        msgs = [
            {'role': 'system', 'content': 'sys'},
            {'role': 'user', 'content': 'case'},
            {'role': 'tool', 'content': 'res'},
        ]
        many = ['note %03d: ' % i + ('x' * 200) for i in range(40)]
        v = dh.compact(msgs, many)
        self.assertIn('showing newest', v[-1]['content'])
        self.assertIn('note 039:', v[-1]['content'])
        self.assertNotIn('note 000:', v[-1]['content'])


class TestStockExtentByVA(unittest.TestCase):
    def test_renamed_and_disambiguated_functions_resolve_exact_va_extent(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        # mode_ctrl_on_status_h has TWO distinct functions in stock_functions.tsv (0x10432030 and 0x104329b0);
        # VA lookup must return ONLY the exact function's extent, not the other duplicate-named function.
        ext1 = s._stock_extent('mode_ctrl_on_status_h_104329b0')
        ext2 = s._stock_extent('mode_ctrl_on_status_h_10432030')
        ext3 = s._stock_extent('eventflag_wai_flg')
        self.assertEqual(ext1, [(0x104329b0, 0x10432a9b)])
        self.assertEqual(ext2, [(0x10432030, 0x10432045)])
        self.assertEqual(ext3, [(0x10459708, 0x10459759)])

    def test_name_fallback_when_no_source_va(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        with mock.patch.object(dh, 'stock_va', return_value=None):
            ext = s._stock_extent('wai_flg_obj')
        self.assertEqual(ext, [(0x10459708, 0x10459759)])


class TestEditFriction(unittest.TestCase):
    def test_write_source_auto_strips_leading_k10d_header(self):
        with tempfile.TemporaryDirectory() as root:
            os.makedirs(os.path.join(root, 'cpu', 'src', 'g0'), exist_ok=True)
            rel = 'cpu/src/g0/bar.c'
            fpath = os.path.join(root, rel)
            orig_hdr = '/* @k10d bar @ 0x10400000\n * orig\n * @end */\n'
            with open(fpath, 'w') as fh:
                fh.write(orig_hdr + 'int bar(void) { return 0; }\n')
            s = dh.Session({'stock': 's', 'cand': 'c'})
            s.t_check_compiled = lambda fn: 'compiles.'
            code_with_hdr = '/* @k10d bar @ 0x10400000\n * model copied header\n * @end */\n\nint bar(void) { return 42; }\n'
            with mock.patch.object(dh, 'ROOT', root):
                out = s.t_write_source('bar', code_with_hdr)
            self.assertTrue(out.startswith('written.'))
            with open(fpath) as fh:
                written = fh.read()
            self.assertEqual(written, orig_hdr + 'int bar(void) { return 42; }\n')
            self.assertIn(rel, s.touched)

    def test_revert_file_restores_head_clears_state_and_refuses_outside_src(self):
        with tempfile.TemporaryDirectory() as root:
            os.makedirs(os.path.join(root, 'cpu', 'src', 'g0'), exist_ok=True)
            os.makedirs(os.path.join(root, 'cpu', 'include'), exist_ok=True)
            os.makedirs(os.path.join(root, 'scripts'), exist_ok=True)
            rel = 'cpu/src/g0/bar.c'
            fpath = os.path.join(root, rel)
            orig = '/* @k10d bar @ 0x10400000\n * @end */\nint bar(void) { return 1; }\n'
            with open(fpath, 'w') as fh:
                fh.write(orig)
            with open(os.path.join(root, 'cpu', 'include', 'funcs.h'), 'w') as fh:
                fh.write('int bar(void);\n')
            with open(os.path.join(root, 'scripts', 'x.py'), 'w') as fh:
                fh.write('pass\n')
            import subprocess
            subprocess.check_call(['git', 'init', '-q'], cwd=root)
            subprocess.check_call(['git', 'config', 'user.email', 't@t'], cwd=root)
            subprocess.check_call(['git', 'config', 'user.name', 't'], cwd=root)
            subprocess.check_call(['git', 'add', '.'], cwd=root)
            subprocess.check_call(['git', 'commit', '-q', '-m', 'init'], cwd=root)
            # Dirty the file
            with open(fpath, 'w') as fh:
                fh.write(orig.replace('return 1', 'return 999'))
            s = dh.Session({'stock': 's', 'cand': 'c'})
            s.touched.add(rel)
            s.last_try_info = {'verdict': 'WORSE', 'text': 'regressed'}
            with mock.patch.object(dh, 'ROOT', root):
                # Refuses non-cpu/src paths
                self.assertIn('refused', s.t_revert_file('cpu/include/funcs.h'))
                self.assertIn('refused', s.t_revert_file('scripts/x.py'))
                self.assertIn('refused', s.t_revert_file('../outside.c'))
                self.assertIn(rel, s.touched)
                # Reverts cpu/src file by function name
                out = s.t_revert_file('bar')
            self.assertIn('reverted cpu/src/g0/bar.c to git HEAD', out)
            self.assertNotIn(rel, s.touched)
            self.assertIsNone(s.last_try_info)
            with open(fpath) as fh:
                self.assertEqual(fh.read(), orig)

    def test_frame_struct_packs_font_expand_plane_and_mode_ctrl_layouts(self):
        import subprocess
        repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        # 1. Pre-sweep font_expand_plane.c from git e8328051 (uStack_88..uStack_24) -- reverse arg order also accepted
        src1 = subprocess.check_output(
            ['git', '-C', repo_root, 'show', 'e8328051:cpu/src/096_sr_debug_menu/font_expand_plane.c'],
            text=True,
        )
        new1, rep1, err1 = dh._build_frame_struct(src1, 'uStack_24', 'uStack_88', root=repo_root)
        self.assertIsNone(err1)
        self.assertIn('0x68 bytes', rep1)
        self.assertIn('+0x00 ( 4 B): uint32_t uStack_88', rep1)
        self.assertIn('+0x04 ( 4 B): void *pvStack_84', rep1)
        self.assertIn('+0x48 ( 4 B): uint16_t *puStack_40', rep1)
        self.assertIn('+0x58 ( 4 B): uint32_t uStack_30', rep1)
        self.assertIn('+0x64 ( 4 B): uint32_t uStack_24', rep1)
        self.assertIn('_cfg_20.puStack_1c = &_cfg_88.uStack_88;', new1)
        self.assertIn('_cfg_88.uStack_30 = 0x10599c94/*ROM*/;', new1)
        # Existing _cfg_20 struct must stay untouched; requesting iStack_20 inside it is refused
        self.assertIn('} _cfg_20;', new1)
        _, _, err_nested = dh._build_frame_struct(src1, 'iStack_20', 'uStack_c', root=repo_root)
        self.assertIn('already inside an existing struct', err_nested)

        # 2. Pre-fix mode_ctrl_process_event.c from git 67fd1ac9^ (matches accepted 0x34 layout + 3-byte pad)
        src2 = subprocess.check_output(
            ['git', '-C', repo_root, 'show', '67fd1ac9^:cpu/src/116_mode_event_manager/mode_ctrl_process_event.c'],
            text=True,
        )
        new2, rep2, err2 = dh._build_frame_struct(src2, 'cStack_3c', 'pvStack_c', root=repo_root)
        self.assertIsNone(err2)
        self.assertIn('0x34 bytes', rep2)
        self.assertIn('+0x00 (20 B): cls_1059f170 cStack_3c', rep2)
        self.assertIn('+0x14 (20 B): cls_1059f170 cStack_28', rep2)
        self.assertIn('+0x28 ( 4 B): uint32_t uStack_14', rep2)
        self.assertIn('+0x2c ( 1 B): char cStack_10', rep2)
        self.assertIn('+0x2d ( 3 B): uint8_t _pad_2d[3]', rep2)
        self.assertIn('+0x30 ( 4 B): void *pvStack_c', rep2)
        self.assertIn('read_first_word_10433098(&_cfg_3c.cStack_3c.field_0x0)', new2)
        self.assertIn('if (_cfg_3c.cStack_10 == \'\\0\')', new2)
        self.assertIn('mode_ctrl_on_status_h_104329b0(param_1,_cfg_3c.pvStack_c)', new2)

    def test_frame_struct_tool_dry_run_apply_and_refusals(self):
        with tempfile.TemporaryDirectory() as root:
            os.makedirs(os.path.join(root, 'cpu', 'src', 'g0'), exist_ok=True)
            rel = 'cpu/src/g0/foo.c'
            fpath = os.path.join(root, rel)
            orig = (
                '/* @k10d foo @ 0x10400000\n * @end */\n'
                'void foo(void) {\n'
                '  uint32_t uStack_10;\n'
                '  uint8_t uStack_c;\n'
                '  uint32_t uStack_8;\n'
                '  uStack_10 = 1;\n'
                '  uStack_c = 2;\n'
                '  uStack_8 = 3;\n'
                '}\n'
            )
            with open(fpath, 'w') as fh:
                fh.write(orig)
            s = dh.Session({'stock': 's', 'cand': 'c'})
            s.t_check_compiled = lambda fn: 'compiles.'
            with mock.patch.object(dh, 'ROOT', root):
                dry = s.t_frame_struct('foo', 'uStack_10', 'uStack_8', apply=False)
                self.assertIn('dry run', dry)
                self.assertIn('_pad_05[3]', dry)
                self.assertNotIn(rel, s.touched)
                with open(fpath) as fh:
                    self.assertEqual(fh.read(), orig)
                applied = s.t_frame_struct('foo', 'uStack_10', 'uStack_8', apply=True)
                self.assertIn('applied (cpu/src/g0/foo.c).', applied)
                self.assertIn('compiles.', applied)
                self.assertIn(rel, s.touched)
            with open(fpath) as fh:
                written = fh.read()
            self.assertIn('_cfg_10.uStack_10 = 1;', written)
            self.assertIn('uint8_t _pad_05[3];', written)
            # Refusal on misaligned member
            bad = '/* @k10d b @ 0x1\n * @end */\nvoid b(void) {\n  uint8_t uStack_10;\n  uint32_t uStack_f;\n  uStack_10 = 1; uStack_f = 2;\n}\n'
            _, _, err_align = dh._build_frame_struct(bad, 'uStack_10', 'uStack_f', root=root)
            self.assertIn('misaligned', err_align)

    def test_note_handles_empty_finding_and_dedups(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        self.assertIn('nothing noted', s.t_note(''))
        self.assertIn('nothing noted', s.t_note())
        self.assertEqual(s.notes, [])
        self.assertIn('1 notes', s.t_note('alpha'))
        self.assertIn('1 notes', s.t_note('alpha'))
        self.assertEqual(s.notes, ['alpha'])


class TestToolOutputClarity(unittest.TestCase):
    def test_candidate_asm_annotates_fcc_delay_slots(self):
        lines = [
            '_mbx_send_message:',
            '\tLDI:32\t#0x10010c18, R12',
            '\tCALL32:D\t___trap_insert_into_timeout_queue_10010c18, R12',
            '\tMOV\tR8, R5',
            '\tCMP\t#0x0, R4',
            '\tBNE32:D\tL_2, R12',
            '\tLDI:8\t#0x1, R4',
            '\tRET',
        ]
        out = dh._annotate_fcc_delay_slots(lines)
        self.assertIn('[delay slot: runs BEFORE the call/branch above]', out[3])
        self.assertNotIn('[delay slot:', out[4])
        self.assertIn('[delay slot: runs BEFORE the call/branch above]', out[6])
        self.assertNotIn('[delay slot:', out[7])

    def test_try_fix_explicitly_reports_unchanged_lead_context(self):
        with tempfile.TemporaryDirectory() as root:
            work = os.path.join(root, 'work')
            os.makedirs(os.path.join(root, 'cpu', 'src', 'g0'), exist_ok=True)
            os.makedirs(work, exist_ok=True)
            rel = 'cpu/src/g0/foo.c'
            with open(os.path.join(root, rel), 'w') as fh:
                fh.write('int foo(void) { return 1; }\n')
            base_diff = (
                't13: stock 300 calls, cand 251 calls, first divergence at call #251\n'
                't2: stock 100 calls, cand 100 calls, first divergence at call #50\n'
            )
            after_diff = (
                't13: stock 300 calls, cand 251 calls, first divergence at call #251\n'
                't2: stock 100 calls, cand 100 calls, first divergence at call #80\n'
            )
            case = {'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': base_diff, 'contexts': ['t13', 't2'], 'crash': None}
            s = dh.Session(case)
            s.touched.add(rel)
            with mock.patch.object(dh, 'ROOT', root), \
                 mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'run_scenario', return_value={'out': 'PASS'}), \
                 mock.patch.object(dh, 'snapshot_map', return_value='try.map'), \
                 mock.patch.object(dh, 'sh', return_value=(0, after_diff)), \
                 mock.patch.object(dh, 'crash_of', return_value=None):
                out = s.t_try_fix()
            self.assertIn('t13 (THE LEAD context): UNCHANGED -- still diverges at the same point:', out)
            self.assertIn('first divergence at call #251', out)

    def test_last_writer_headers_and_hwst_clarified(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s._seq = lambda side: {'t2': [(0, 0, (0, 't2', 0x20, 0, 0, 0, 0, 0, 0, ()), 100, None)]}
        fake_m = mock.MagicMock()
        fake_m.fn.return_value = (0x1000d320, 0)
        fake_m.name = {0x1000d320: 'empty_kernel_stub_1000d320'}
        with mock.patch.object(dh, 'maps_for', return_value=fake_m):
            s._last_stores = lambda *a, **kw: ([], None)
            empty_out = s.t_last_writer('candidate', '0x8084c0e4', 't2', 0)
            self.assertIn('searched back to record 0', empty_out)
            hw_rec = (199688192, 't0', 0x26, 1, 0x8084c0e4, 0xff)
            s._last_stores = lambda *a, **kw: ([(hw_rec, 1, 0x1000d320, 1253)], None)
            hw_out = s.t_last_writer('stock', '0x8084c0e4', 't2', 0)
            self.assertIn('4-byte query only', hw_out)
            self.assertIn('may fire asynchronously', hw_out)
            self.assertNotIn('calls / effects / compare_call take this index', hw_out)

    def test_stock_disasm_defaults_to_full_extent_for_named_function(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        seen_span = []
        s._disasm = lambda side, a, b: (seen_span.append((a, b)) or ['10459708: ret'])
        s._M = mock.MagicMock()
        s._M.fn.return_value = (None, 0)
        s.t_stock_disasm('eventflag_wai_flg')
        self.assertEqual(seen_span, [(0x10459708, 0x10459759 + 2)])

    def test_diff_detail_clamps_lines_to_40(self):
        s = dh.Session({'stock': 's', 'cand': 'c'})
        s._seq = lambda side: {'t29': [(0, 0, (), 0, None)]}
        seen_cmd = []
        def fake_sh(cmd, **kw):
            seen_cmd.append(cmd)
            return 0, 't29: stock 10 calls, cand 5 calls, first divergence at call #5\n'
        with mock.patch.object(dh, 'sh', side_effect=fake_sh):
            s.t_diff_detail('t29', lines=100)
        self.assertIn('40', seen_cmd[0])
        self.assertNotIn('100', seen_cmd[0])

    def test_frames_describe_labels_framebuffer_addresses(self):
        import frames as FR
        with open(FR.__file__) as fh:
            src = fh.read()
        self.assertIn('framebuffer byte ADDRESSES of (%d, %d) (addresses, not values):', src)

    def test_guidance_includes_anti_misconception_guards_without_char_contradiction(self):
        g = dh.guidance()
        self.assertIn('_10xxxxxx', g)
        self.assertIn('short-circuits', g)
        self.assertIn('RESCON', g)
        with open(os.path.join(dh.ROOT, 'docs', 'FR_ARCHITECTURE.md')) as fh:
            fr = fh.read()
        self.assertNotIn('(int)*(char*)', fr)
        self.assertIn('(int)*(signed char*)', fr)


class TestSourceKindTagging(unittest.TestCase):
    def test_real_repo_suffixed_c_vs_gen_asm_classification(self):
        # All 4 functions Qwen wrongly dismissed in Run 15 are editable C in cpu/src/
        for fn in ('imgp_a_program_and_start_104fe398', 'imgp_a_program_and_start_104fe526',
                   'submit_image_processor_job_104fd2c8', 'configure_sensor_readout_params_10505030'):
            kind, rel = dh.source_kind(fn)
            self.assertEqual(kind, 'C', fn)
            self.assertTrue(rel.startswith('cpu/src/') and rel.endswith('.c'), rel)
            self.assertEqual(dh.source_tag(fn), '[C]')
            self.assertIn('(C source, editable: cpu/src/', dh.source_banner(fn))
        # Kernel wrapper in cpu/gen/ is assembly
        kind, rel = dh.source_kind('allocate_kernel_object_10010fe0')
        self.assertEqual(kind, 'asm')
        self.assertEqual(rel, 'cpu/gen/allocate_kernel_object_10010fe0.asm')
        self.assertEqual(dh.source_tag('allocate_kernel_object_10010fe0'), '[asm]')
        self.assertEqual(dh.source_banner('allocate_kernel_object_10010fe0'),
                         '(ASSEMBLY, cpu/gen/allocate_kernel_object_10010fe0.asm)')

    def test_tools_tag_c_vs_asm_and_accept_paths(self):
        with tempfile.TemporaryDirectory() as root:
            os.makedirs(os.path.join(root, 'cpu', 'src', 'u0'), exist_ok=True)
            os.makedirs(os.path.join(root, 'cpu', 'gen'), exist_ok=True)
            os.makedirs(os.path.join(root, 'cpu', 'out', 'obj'), exist_ok=True)
            c_rel = 'cpu/src/u0/foo_104fe398.c'
            with open(os.path.join(root, c_rel), 'w') as fh:
                fh.write('/* @k10d foo_104fe398 @ 0x104fe398\n * @end */\nint foo_104fe398(void) { return 1; }\n')
            with open(os.path.join(root, 'cpu', 'gen', 'kern_10010fe0.asm'), 'w') as fh:
                fh.write('_kern_10010fe0:\n\tRET\n')
            with open(os.path.join(root, 'cpu', 'out', 'obj', 'foo_104fe398.asm'), 'w') as fh:
                fh.write('_foo_104fe398:\n\tRET\n')
            s = dh.Session({'stock': 's', 'cand': 'c'})
            s.t_check_compiled = lambda fn: 'compiles.'
            with mock.patch.object(dh, 'ROOT', root):
                rs_c = s.t_read_source('foo_104fe398')
                rs_asm = s.t_read_source('kern_10010fe0')
                ca_c = s.t_candidate_asm('foo_104fe398')
                ca_asm = s.t_candidate_asm('kern_10010fe0')
                # edit_source and write_source accept both bare name and cpu/src/... path
                ed = s.t_edit_source(c_rel, 'return 1;', 'return 2;')
                wr = s.t_write_source('_foo_104fe398', 'int foo_104fe398(void) { return 3; }\n')
                self.assertTrue(rs_c.startswith('(C source, editable: %s)\n' % c_rel))
                self.assertTrue(rs_asm.startswith('(ASSEMBLY, cpu/gen/kern_10010fe0.asm)\n'))
                self.assertIn('(C source, editable: %s)' % c_rel, ca_c)
                self.assertIn('(ASSEMBLY, cpu/gen/kern_10010fe0.asm)', ca_asm)
                self.assertTrue(ed.startswith('edited.'))
                self.assertTrue(wr.startswith('written.'))
                # _row tags [C] vs [asm]
                fake_m = mock.MagicMock()
                fake_m.name = {0x104fe398: 'foo_104fe398', 0x10010fe0: 'kern_10010fe0'}
                fake_m.fn.side_effect = lambda a, c=False: (a, 0)
                fake_m.label.side_effect = lambda a, c=False, entry=False: hex(a)
                with mock.patch.object(dh, 'maps_for', return_value=fake_m):
                    r_c = s._row('stock', 10, (0x104fe398, 0, (1000, 't14', 0x20, 0x104fe398, 0x1000, 0, 0, 0, 0, ())))
                    r_a = s._row('stock', 11, (0x10010fe0, 0, (1000, 't14', 0x20, 0x10010fe0, 0x1000, 0, 0, 0, 0, ())))
                self.assertIn('[C]', r_c)
                self.assertIn('[asm]', r_a)


class TestDiffDetailArgAndStoreFallback(unittest.TestCase):
    def _make_seq(self, r5_val, r6_val=0, stk_ptr=0x801f82a8):
        # 0: parent (depth 0), 1: cross-task stack arg call (depth 1), 2: value setter (depth 1)
        return [
            (0x10505030, 0, (1000, 't14', 0x20, 0x10505030, 0x100, 0x8052c29c, 0x1, 0, 0, (0x801ec000,)), 10, None),
            (0x104fd514, 1, (1000, 't14', 0x20, 0x104fd514, 0x100, 0x8052bd38, stk_ptr, 0, 0, (0x801ec000,)), 20, None),
            (0x1045763a, 1, (1000, 't14', 0x20, 0x1045763a, 0x100, 0x80550ad4, r5_val, r6_val, 0, (0x801ec000,)), 30, None),
        ]

    def test_diff_detail_surfaces_r5_arg_diff_when_call_names_and_r4_match(self):
        with tempfile.TemporaryDirectory() as tmp:
            stock_etr = os.path.join(tmp, 's.etr')
            with open(stock_etr[:-4] + '.arity', 'w') as fh:
                # 104fd514 reads r4,r5 (mask 3); 1045763a reads r4,r5 (mask 3)
                fh.write('104fd514 2 3 10\n1045763a 2 3 10\n')
            s = dh.Session({'stock': stock_etr, 'cand': os.path.join(tmp, 'c.etr')})
            # t2 has stack page 0x801f8000 so cross-task stack pointer in call #1 compares equal
            t2_dummy = [(0x10400000, 0, (500, 't2', 0x20, 0x10400000, 0, 0, 0, 0, 0, (0x801f8000,)), 5, None)]
            s._seq = lambda side: {
                't2': t2_dummy,
                't14': self._make_seq(0x80840800, stk_ptr=0x801f82a8) if side == 'stock'
                       else self._make_seq(0x8001cf94, stk_ptr=0x801f82a4),
            }
            fake_m = mock.MagicMock()
            fake_m.name = {
                0x10505030: 'configure_sensor_readout_params_10505030',
                0x104fd514: 'submit_image_processor_job_104fd514',
                0x1045763a: 'write_masked_value_to_object_field_1045763a',
            }
            fake_m.fn.side_effect = lambda a, c=False: (a, 0)
            fake_m.label.side_effect = lambda a, c=False, entry=False: hex(a)
            with mock.patch.object(dh, 'maps_for', return_value=fake_m), \
                 mock.patch.object(dh, 'sh', return_value=(0, 't14: 3 calls identical\n')):
                out = s.t_diff_detail('t14', lines=20)
            self.assertNotIn('identical or absent', out)
            self.assertIn('live r4..r7 ARGUMENTS', out)
            self.assertIn('call #2', out)
            self.assertIn('configure_sensor_readout_params_10505030', out)
            self.assertIn('r5: S=0x80840800 C=0x8001cf94', out)

    def test_diff_detail_falls_back_to_fdiff_store_divergence_when_args_match(self):
        s = dh.Session({'stock': 'no_arity_s.etr', 'cand': 'no_arity_c.etr'})
        seq = self._make_seq(0x120)
        s._seq = lambda side: {'t14': seq}
        calls_seen = []
        def fake_sh(cmd, **kw):
            calls_seen.append(cmd)
            if 'fdiff' in cmd:
                return 0, 't14: first STORE divergence in matched call #0 CALL foo\n     stock only: ST8 400f0480=0xff\n     cand  only: ST8 400f0480=0x0\n'
            return 0, 't14: 3 calls identical\n'
        with mock.patch.object(dh, 'sh', side_effect=fake_sh):
            out = s.t_diff_detail('t14', lines=20)
        self.assertIn('NON-STACK STORES diverge', out)
        self.assertIn('400f0480=0xff', out)
        self.assertTrue(any('--task' in c and 't14' in c for c in calls_seen))

    def test_diff_detail_distinguishes_absent_vs_truly_identical(self):
        s = dh.Session({'stock': 'no_arity_s.etr', 'cand': 'no_arity_c.etr'})
        seq = self._make_seq(0x120)
        s._seq = lambda side: {'t14': seq} if side == 'stock' else {}
        with mock.patch.object(dh, 'sh', return_value=(0, '')):
            absent_out = s.t_diff_detail('t14', lines=10)
        self.assertIn('absent from candidate', absent_out)
        s._seq = lambda side: {'t14': seq}
        with mock.patch.object(dh, 'sh', return_value=(0, 't14: 3 calls identical\n')):
            eq_out = s.t_diff_detail('t14', lines=10)
        self.assertIn('all 3 calls match', eq_out)
        self.assertIn('not absent', eq_out)


class TestHwstArmingResolution(unittest.TestCase):
    def _build_trace(self, path, records):
        """write a minimal ETR1 binary trace with the given raw record bytes"""
        with open(path, 'wb') as fh:
            fh.write(b'ETR1')
            for b in records:
                fh.write(b)

    def _rec_ic(self, ic):
        import struct
        return struct.pack('<BQ', 0x31, ic)

    def _rec_task(self, tid):
        import struct
        return struct.pack('<BH', 0x32, tid)

    def _rec_call(self, tg, rt=0x1000, r4=0, r5=0, r6=0, r7=0):
        import struct
        return struct.pack('<B6I', 0x20, tg, rt, r4, r5, r6, r7)

    def _rec_ret(self, to=0x1000, r4=0):
        import struct
        return struct.pack('<B2I', 0x21, to, r4)

    def _rec_st16(self, addr, val):
        import struct
        return struct.pack('<B2I', 0x12, addr, val)

    def _rec_st32(self, addr, val):
        import struct
        return struct.pack('<B2I', 0x14, addr, val)

    def _rec_hwst8(self, addr, val):
        import struct
        return struct.pack('<BB2I', 0x26, 1, addr, val)

    def test_last_writer_resolves_rescon1_and_imgp_a_arming_and_dst_calls(self):
        with tempfile.TemporaryDirectory() as tmp:
            tr_path = os.path.join(tmp, 's.etr')
            work = os.path.join(tmp, 'work')
            os.makedirs(work, exist_ok=True)
            # Sequence:
            # t14 calls configure_rescon (0x10505030) -> write_dst (0x1045763a) writing 0x400f1008 = 0x00840800 (out0)
            # and unused channel 1 0x400f1010 = 0x0; then set_mode (0x10505500) -> trigger (0x10457502) writing 0x400f1000 = 0x406c.
            # Later t0 idle runs empty_stub (0x1000d320) while RESCON1 async HWST8 writes 0x8084c0e4 = 0xff.
            # Also IMGP-A: t14 calls imgp_prog (0x104fe398) -> set_addr1 (0x10459100) writing 16-bit split 0x40060098/0x4006009a = 0x00869480,
            # then imgp_start (0x10459008) writing 0x40060080 = 0x4780 -> HWST8 0x80869480 = 0x80.
            # Finally t2 runs copy_line (0x103fe9ec).
            recs = [
                self._rec_ic(1000), self._rec_task(14),
                self._rec_call(0x10505030),
                self._rec_call(0x1045763a),
                self._rec_st32(0x400f1008, 0x00840800),
                self._rec_st32(0x400f1010, 0x00000000),
                self._rec_ret(),
                self._rec_ret(),
                self._rec_call(0x10505500),
                self._rec_call(0x10457502),
                self._rec_st16(0x400f1000, 0x406c),
                self._rec_ret(),
                self._rec_ret(),
                self._rec_ic(2000), self._rec_task(0),
                self._rec_call(0x1000d320),
                self._rec_hwst8(0x8084c0e4, 0xff),
                self._rec_ret(),
                self._rec_ic(3000), self._rec_task(14),
                self._rec_call(0x104fe398),
                self._rec_call(0x10459100),
                self._rec_st16(0x40060098, 0x0086),
                self._rec_st16(0x4006009a, 0x9480),
                self._rec_ret(),
                self._rec_call(0x10459008),
                self._rec_st16(0x40060080, 0x4780),
                self._rec_hwst8(0x80869480, 0x80),
                self._rec_ret(),
                self._rec_ret(),
                self._rec_ic(4000), self._rec_task(2),
                self._rec_call(0x103fe9ec),
                self._rec_ret(),
            ]
            self._build_trace(tr_path, recs)
            fake_m = mock.MagicMock()
            fake_m.traps = set()
            fake_m.name = {
                0x10505030: 'configure_sensor_readout_params_10505030',
                0x1045763a: 'write_masked_value_to_object_field_1045763a',
                0x10505500: 'set_object_mode_flags',
                0x10457502: 'set_flag_bit_in_object_field_10457502',
                0x1000d320: 'empty_kernel_stub_1000d320',
                0x104fe398: 'imgp_a_program_and_start_104fe398',
                0x10459100: 'imgp_a_set_addr1',
                0x10459008: 'imgp_a_start',
                0x103fe9ec: 'copy_sensor_line_buffer',
            }
            fake_m.fn.side_effect = lambda a, c=False: (a, 0)
            s = dh.Session({'stock': tr_path, 'cand': tr_path})
            with mock.patch.object(dh, 'WORK', work), mock.patch.object(dh, 'maps_for', return_value=fake_m):
                out_rc = s.t_last_writer('stock', '0x8084c0e4', 't2', 0)
                out_img = s.t_last_writer('stock', '0x80869480', 't2', 0)
            self.assertIn('RESCON1 @ 0x400f0000', out_rc)
            self.assertIn('armed by t14 #3 set_flag_bit_in_object_field_10457502', out_rc)
            self.assertIn('in #2 set_object_mode_flags', out_rc)
            self.assertIn('dst 0x80840800 set in t14 #0 configure_sensor_readout_params_10505030 [C]', out_rc)
            self.assertIn('IMGP-A @ 0x40060000', out_img)
            self.assertIn('armed by t14 #6 imgp_a_start', out_img)
            self.assertIn('in #4 imgp_a_program_and_start_104fe398 [C]', out_img)
            self.assertIn('dst 0x80869480', out_img)


class TestCompareArgsStackStruct(unittest.TestCase):
    def test_compare_args_dereferences_stack_struct_arguments(self):
        s = dh.Session({'stock': 's.etr', 'cand': 'c.etr'})
        # Call #0 parent (depth 0), call #1 child (depth 1) with r7 pointing into stack page 0x801ec000
        es_seq = [
            (0x10505000, 0, (1000, 't14', 0x20, 0x10505000, 0, 0, 0, 0, 0, (0x801ec000,)), 10, None),
            (0x10505030, 1, (1000, 't14', 0x20, 0x10505030, 0, 0x8052c29c, 1, 0, 0x801eca58, (0x801ec000,)), 20, None),
        ]
        ec_seq = [
            (0x10505000, 0, (1000, 't14', 0x20, 0x10505000, 0, 0, 0, 0, 0, (0x801ec000,)), 10, None),
            (0x10505030, 1, (1000, 't14', 0x20, 0x10505030, 0, 0x8052c29c, 1, 0, 0x801eca50, (0x801ec000,)), 20, None),
        ]
        s._pairs = lambda ctx, k: (es_seq, ec_seq, [(0, 0), (1, 1)])
        class FakeMem:
            def __init__(self, data):
                self._data = data
            def at(self, pos):
                return self
            def words(self, addr, n):
                return self._data.get(addr, [None] * n)[:n]
        ms = FakeMem({0x8052c29c: [1, 2, 3, 4], 0x801eca58: [0x16, 0, 0x120, 0x89f97000]})
        mc = FakeMem({0x8052c29c: [1, 2, 3, 4], 0x801eca50: [0x16, 0, 0x8000000, 0x80684d14]})
        s._mem = lambda side: ms if side == 'stock' else mc
        fake_m = mock.MagicMock()
        fake_m.name = {0x10505000: 'build_and_send_structured_packet',
                       0x10505030: 'configure_sensor_readout_params_10505030'}
        fake_m.fn.side_effect = lambda a, c=False: (a, 0)
        with mock.patch.object(dh, 'maps_for', return_value=fake_m):
            out = s.t_compare_args('t14', 1, words=4)
        self.assertIn('stack struct, different addresses', out)
        self.assertIn('contents DIFFER:', out)
        self.assertIn('+0x08: 0x120', out)
        self.assertIn('0x8000000', out)
        self.assertIn('called by stock call #0 build_and_send_structured_packet [C]', out)

    def test_compare_call_prints_entry_args_and_param_offset_annotations(self):
        s = dh.Session({'stock': 's.etr', 'cand': 'c.etr'})
        seq = [
            (0x103fe9ec, 0, (1000, 't2', 0x20, 0x103fe9ec, 0x100, 0x8001cdbc, 0x80550a84, 0, 0, (0x801f8000,)), 10, None),
        ]
        s._pairs = lambda ctx, k: (seq, seq, [(0, 0)])
        own_recs = [
            ('LD16', 0x8001cdc8, 0x280, 0x8001cdc8, 11),
            ('LD32', 0x8001cde4, 0x8087dac0, 0x8001cde4, 12),
            ('ST16', 0x80550a90, 0x1, 0x80550a90, 13),
        ]
        s._own = lambda side, ctx, entry, cap=2000: list(own_recs)
        fake_m = mock.MagicMock()
        fake_m.name = {0x103fe9ec: 'copy_sensor_line_buffer'}
        s._M = fake_m
        out = s.t_compare_call('t2', 0)
        self.assertIn('entry args (both): r4=0x8001cdbc r5=0x80550a84 r6=0x0 r7=0x0', out)
        self.assertIn('LD16 0x8001cdc8=0x280 @(param_1+0xc)', out)
        self.assertIn('LD32 0x8001cde4=0x8087dac0 @(param_1+0x28)', out)
        self.assertIn('ST16 0x80550a90=0x1 @(param_2+0xc)', out)

    def test_compare_call_shows_and_diffs_nested_call_live_args(self):
        with tempfile.TemporaryDirectory() as tmp:
            stock_etr = os.path.join(tmp, 's.etr')
            with open(stock_etr[:-4] + '.arity', 'w') as fh:
                fh.write('1045763a 2 3 10\n')
            s = dh.Session({'stock': stock_etr, 'cand': os.path.join(tmp, 'c.etr')})
            seq = [
                (0x10505030, 0, (1000, 't14', 0x20, 0x10505030, 0x100, 0x8052c29c, 1, 0x8052bd3c, 0x801eca58, (0x801ec000,)), 10, None),
            ]
            s._pairs = lambda ctx, k: (seq, seq, [(0, 0)])
            own_s = [['CALL', 0x1045763a, 'write_masked_value_to_object_field_1045763a', 0x80550ad4, (0x80550ad4, 0x80840800, 0, 0), (0x801ec000,)]]
            own_c = [['CALL', 0x1045763a, 'write_masked_value_to_object_field_1045763a', 0x80550ad4, (0x80550ad4, 0x8001cf94, 0, 0), (0x801ec000,)]]
            s._own = lambda side, ctx, entry, cap=2000: list(own_s if side == 'stock' else own_c)
            fake_m = mock.MagicMock()
            fake_m.name = {0x10505030: 'configure_sensor_readout_params_10505030', 0x1045763a: 'write_masked_value_to_object_field_1045763a'}
            fake_m.fn.side_effect = lambda a, c=False: (a, 0)
            s._M = fake_m
            out = s.t_compare_call('t14', 0)
            self.assertIn('!= CALL write_masked_value_to_object_field_1045763a(0x80550ad4, 0x80840800)', out)
            self.assertIn('CALL write_masked_value_to_object_field_1045763a(0x80550ad4, 0x8001cf94)', out)
            self.assertIn('SUMMARY: 1 differing rows; nested calls with differing args: write_masked_value_to_object_field_1045763a (r5: 0x80840800 vs 0x8001cf94)', out)

    def test_compare_call_flags_null_pointer_and_elides_equal_runs(self):
        s = dh.Session({'stock': 's.etr', 'cand': 'c.etr'})
        seq = [(0x10505030, 0, (1000, 't14', 0x20, 0x10505030, 0x100, 0x8052c29c, 1, 0, 0, (0x801ec000,)), 10, None)]
        s._pairs = lambda ctx, k: (seq, seq, [(0, 0)])
        # 50 matching loads followed by a low-address read (0x91) in candidate
        own_s = [('LD16', 0x80840000 + 2 * i, 0, 0x80840000 + 2 * i, 20 + i) for i in range(50)] + [
            ('LD8', 0x10599c94, 0, 0x10599c94, 80),
        ]
        own_c = [('LD16', 0x80840000 + 2 * i, 0, 0x80840000 + 2 * i, 20 + i) for i in range(50)] + [
            ('LD8', 0x00000091, 0, 0x00000091, 80),
        ]
        s._own = lambda side, ctx, entry, cap=2000: list(own_s if side == 'stock' else own_c)
        fake_m = mock.MagicMock()
        fake_m.name = {0x10505030: 'configure_sensor_readout_params_10505030'}
        s._M = fake_m
        out = s.t_compare_call('t14', 0)
        self.assertIn('!! candidate reads address 0x91 (< 0x1000: a null/garbage pointer', out)
        self.assertIn('matching rows elided', out)
        self.assertIn('LD8 0x00000091=0x0', out)

    def test_llm_sets_reasoning_effort_medium(self):
        captured = {}
        class FakeResp:
            def __enter__(self): return self
            def __exit__(self, *a): pass
            def __iter__(self):
                yield b'data: {"choices":[{"delta":{"content":"ok"}}]}\n'
                yield b'data: [DONE]\n'
        def fake_urlopen(req, timeout=None):
            captured['payload'] = dh.json.loads(req.data.decode())
            return FakeResp()
        with mock.patch.object(dh.urllib.request, 'urlopen', side_effect=fake_urlopen), \
             mock.patch.object(dh, 'live', lambda s: None):
            msg = dh.llm([{'role': 'user', 'content': 'hi'}], turn=0)
        self.assertEqual(msg['content'], 'ok')
        self.assertEqual(captured['payload']['chat_template_kwargs'],
                         {'enable_thinking': True, 'reasoning_effort': 'medium'})
        self.assertEqual(captured['payload']['temperature'], 1.0)

    def test_llm_raises_connection_error_on_truncated_sse_stream(self):
        class TruncatedResp:
            def __enter__(self): return self
            def __exit__(self, *a): pass
            def __iter__(self):
                yield b'data: {"choices":[{"delta":{"reasoning_content":"half a thought..."}}]}\n'
                # EOF without data: [DONE] (e.g. llama-server crash mid-stream)
        with mock.patch.object(dh.urllib.request, 'urlopen', return_value=TruncatedResp()), \
             mock.patch.object(dh, 'live', lambda s: None):
            with self.assertRaises(ConnectionError) as ctx:
                dh.llm([{'role': 'user', 'content': 'hi'}], turn=20)
        self.assertIn('[DONE]', str(ctx.exception))

    def test_compare_args_surfaces_one_sided_writes_and_unwritten_ram_targets(self):
        s = dh.Session({'stock': 's.etr', 'cand': 'c.etr'})
        es_seq = [
            (0x104fcde8, 0, (1000, 't14', 0x20, 0x104fcde8, 0, 0, 0, 0, 0, (0x801ec000,)), 10, None),
            (0x104fd968, 1, (1000, 't14', 0x20, 0x104fd968, 0, 0, 0x801f81e4, 0, 0, (0x801ec000,)), 20, None),
        ]
        ec_seq = [
            (0x104fcde8, 0, (1000, 't14', 0x20, 0x104fcde8, 0, 0, 0, 0, 0, (0x801ec000,)), 10, None),
            (0x104fd968, 1, (1000, 't14', 0x20, 0x104fd968, 0, 0, 0x801f8214, 0, 0, (0x801ec000,)), 20, None),
        ]
        s._pairs = lambda ctx, k: (es_seq, ec_seq, [(0, 0), (1, 1)])
        class FakeMem:
            def __init__(self, data):
                self._data = data
            def at(self, pos):
                return self
            def words(self, addr, n):
                return self._data.get(addr, [None] * n)[:n]
        # +0x00: both None (unknown); +0x04: stock written, cand None (one-sided diff);
        # +0x08: different RAM ptrs with unwritten stock target vs written cand target (diff);
        # +0x0c: different heap ptrs with identical contents (equal);
        # +0x10: same RAM ptr with unwritten target on both sides (equal).
        ms = FakeMem({
            0x801f81e4: [None, 0x80840800, 0x80840800, 0x89f8cc00, 0x80841000],
            0x80840800: [None, None, None, None],
            0x89f8cc00: [1, 2, 3, 4],
            0x80841000: [None, None, None, None],
        })
        mc = FakeMem({
            0x801f8214: [None, None, 0x8001cf94, 0x89f8d000, 0x80841000],
            0x8001cf94: [0x1059a294, 0x80895000, 0x80840800, 0x8052bd38],
            0x89f8d000: [1, 2, 3, 4],
            0x80841000: [None, None, None, None],
        })
        s._mem = lambda side: ms if side == 'stock' else mc
        fake_m = mock.MagicMock()
        fake_m.name = {0x104fcde8: 'dispatch_image_processor_event',
                       0x104fd968: 'submit_image_processor_job_104fd968'}
        fake_m.fn.side_effect = lambda a, c=False: (a, 0)
        with mock.patch.object(dh, 'maps_for', return_value=fake_m):
            out = s.t_compare_args('t14', 1, words=5)
        self.assertIn('[unknown, never written in the trace: +0x00]', out)
        self.assertIn('+0x04: 0x80840800', out)
        self.assertIn('never written', out)
        self.assertIn('+0x08: 0x80840800', out)
        self.assertIn('0x8001cf94', out)
        self.assertNotIn('+0x0c:', out)
        self.assertNotIn('+0x10:', out)


class TestJudgeScreenTaskRegression(unittest.TestCase):
    def _run_judge(self, orig_diff, after_diff, sig_before, sig_after, post_try_diff=None):
        with tempfile.TemporaryDirectory() as work:
            case = {
                'step': 10,
                'step_text': 'screen 4',
                'diff': post_try_diff if post_try_diff is not None else orig_diff,
            }
            if post_try_diff is not None:
                case['diff_orig'] = orig_diff
            state = {
                'att': 0,
                'case': case,
                'sc': {'reached': 10, 'fail_step': None, 'passed': True, 'screen': list(sig_before)},
                'before_sig': '\n'.join(dh.summary_lines(orig_diff)),
                'prior': '',
                'touched': ['cpu/src/g0/foo.c'],
                'submitted': {'class_id': 'B-1', 'summary': 'fix', 'evidence': 'ev'},
            }
            args = mock.MagicMock(commit=False)
            reverted = []
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'gate', return_value=(True, {})), \
                 mock.patch.object(dh, 'run_scenario', return_value={'reached': 10, 'passed': True, 'frames': 'f'}), \
                 mock.patch.object(dh, 'screen_check', return_value=(sig_after[0] if sig_after else None, '', sig_after)), \
                 mock.patch.object(dh, 'case_for_step', return_value={'diff': after_diff}), \
                 mock.patch.object(dh, 'revert', side_effect=lambda t: reverted.append(list(t))), \
                 mock.patch.object(dh, 'sh', return_value=(0, '')), \
                 mock.patch.object(dh, 'log', lambda *a: None), \
                 mock.patch('subprocess.run', return_value=mock.MagicMock(stdout='', stderr='')):
                ok = dh.judge(state, ['s'] * 12, args)
            return ok, state, reverted

    def test_screen_improved_but_task_newly_diverges_is_rejected(self):
        orig = 't2: stock 25000 calls, cand 25000 calls, identical\nt14: stock 13649 calls, cand 13649 calls, identical\n'
        after = 't2: stock 25000 calls, cand 25000 calls, identical\nt14: stock 13649 calls, cand 13649 calls, first divergence at call #7946\n'
        ok, state, reverted = self._run_judge(orig, after, (4, 19126), (4, 5000))
        self.assertFalse(ok)
        self.assertTrue(reverted)
        self.assertIn('task context regression despite screen improvement', state['prior'])
        self.assertIn('t14', state['prior'])

    def test_screen_fixed_but_earlier_task_divergence_uses_diff_orig_and_rejects(self):
        orig = 't2: stock 25000 calls, cand 25000 calls, first divergence at call #23483\n'
        after = 't2: stock 25000 calls, cand 25000 calls, first divergence at call #10000\n'
        # Simulate try_fix having already overwritten state['case']['diff'] with `after`
        ok, state, reverted = self._run_judge(orig, after, (4, 19126), None, post_try_diff=after)
        self.assertFalse(ok)
        self.assertTrue(reverted)
        self.assertIn('diverges EARLIER (#10000, was #23483)', state['prior'])

    def test_screen_improved_with_no_task_regression_is_accepted(self):
        orig = 't2: stock 25000 calls, cand 25000 calls, first divergence at call #23483\nt14: stock 13649 calls, cand 13649 calls, identical\n'
        after = 't2: stock 25000 calls, cand 25000 calls, first divergence at call #24500\nt14: stock 13649 calls, cand 13649 calls, identical\n'
        ok, state, reverted = self._run_judge(orig, after, (4, 19126), (4, 4000))
        self.assertTrue(ok)
        self.assertFalse(reverted)
        ok2, _, reverted2 = self._run_judge(orig, orig, (4, 19126), None)
        self.assertTrue(ok2)
        self.assertFalse(reverted2)

    def test_judge_reject_does_not_overwrite_case_cand_trace(self):
        with tempfile.TemporaryDirectory() as tmp:
            work = os.path.join(tmp, 'work'); traces = os.path.join(tmp, 'traces')
            os.makedirs(work); os.makedirs(traces)
            cand_case = os.path.join(work, 'cand_case.etr')
            with open(cand_case, 'wb') as fh:
                fh.write(b'ORIGINAL_CASE_TRACE')
            with open(cand_case + '.map', 'w') as fh:
                fh.write('ORIGINAL_MAP\n')
            orig_diff = 't14: stock 13649 calls, cand 13649 calls, identical\n'
            reg_diff = 't14: stock 13649 calls, cand 13649 calls, first divergence at call #7946\n'
            state = {
                'att': 0,
                'case': {'step': 1, 'step_text': 'screen 4', 'cand': cand_case, 'cand_map': cand_case + '.map', 'diff': orig_diff},
                'sc': {'reached': 1, 'fail_step': None, 'passed': True, 'screen': [4, 19126]},
                'before_sig': '\n'.join(dh.summary_lines(orig_diff)),
                'prior': '',
                'touched': ['cpu/src/g0/foo.c'],
                'submitted': {'class_id': 'B-1', 'summary': 'hack', 'evidence': 'ev'},
            }
            def fake_run_scenario(script, out_prefix, trace=None, image=None, frames=None, extra_env=None):
                if trace:
                    with open(trace, 'wb') as fh:
                        fh.write(b'REJECTED_OR_STOCK_TRACE')
                return {'reached': 1, 'passed': True, 'frames': frames or 'f', 'out': ''}
            def fake_snapshot_map(trace):
                with open(trace + '.map', 'w') as fh:
                    fh.write('JUDGE_MAP\n')
                return trace + '.map'
            def fake_sh(cmd, **kw):
                if 'etr.py' in ' '.join(cmd):
                    return 0, reg_diff
                return 0, ''
            args = mock.MagicMock(commit=False)
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'TRACES', traces), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'gate', return_value=(True, {})), \
                 mock.patch.object(dh, 'run_scenario', side_effect=fake_run_scenario), \
                 mock.patch.object(dh, 'snapshot_map', side_effect=fake_snapshot_map), \
                 mock.patch.object(dh, 'screen_check', return_value=(4, '', (4, 5000))), \
                 mock.patch.object(dh, 'revert', lambda t: None), \
                 mock.patch.object(dh, 'sh', side_effect=fake_sh), \
                 mock.patch.object(dh, 'log', lambda *a: None), \
                 mock.patch('subprocess.run', return_value=mock.MagicMock(stdout='', stderr='')):
                ok = dh.judge(state, ['step0', 'step1'], args)
            self.assertFalse(ok)
            self.assertTrue(os.path.exists(os.path.join(work, 'judge_case.etr')))
            with open(cand_case, 'rb') as fh:
                self.assertEqual(fh.read(), b'ORIGINAL_CASE_TRACE')
            with open(cand_case + '.map') as fh:
                self.assertEqual(fh.read(), 'ORIGINAL_MAP\n')
            self.assertEqual(state['case']['cand'], cand_case)


class TestFrameClusterAndDeadStoreNotes(unittest.TestCase):
    def test_read_source_appends_frame_local_cluster_note_and_clears_after_wrap(self):
        with tempfile.TemporaryDirectory() as tmp:
            src_dir = os.path.join(tmp, 'cpu', 'src', 'g0')
            os.makedirs(src_dir)
            p = os.path.join(src_dir, 'font_expand_plane.c')
            sample = (
                '/* @k10d font_expand_plane @ 0x1040bada\n * @end */\n'
                'void font_expand_plane(int param_1) {\n'
                '  uint16_t auStack_a8[16];\n'
                '  uint32_t uStack_88;\n'
                '  void *pvStack_84;\n'
                '  uint16_t uStack_80;\n'
                '  uint16_t uStack_7e;\n'
                '  struct {\n'
                '    int iStack_20;\n'
                '    uint32_t *puStack_1c;\n'
                '  } _cfg_20;\n'
                '  uStack_88 = 0xe;\n'
                '  pvStack_84 = (void *)0;\n'
                '  uStack_80 = 1;\n'
                '  uStack_7e = 2;\n'
                '  _cfg_20.iStack_20 = param_1;\n'
                '  _cfg_20.puStack_1c = &uStack_88;\n'
                '  send(&_cfg_20.iStack_20, &auStack_a8[0]);\n'
                '}\n'
            )
            with open(p, 'w') as fh:
                fh.write(sample)
            s = dh.Session({'stock': 's.etr', 'cand': 'c.etr'})
            with mock.patch.object(dh, 'ROOT', tmp), \
                 mock.patch.object(dh, 'src_path', return_value=p):
                out_fn = s.t_read_source('font_expand_plane')
                out_rel = s.t_read_source('cpu/src/g0/font_expand_plane.c')
            for out in (out_fn, out_rel):
                self.assertIn('frame-local cluster: &uStack_88 is taken (passed via _cfg_20.puStack_1c)', out)
                self.assertIn('3 loose locals pvStack_84..uStack_7e sit at the addresses right after it', out)
                self.assertIn('frame_struct("font_expand_plane", "uStack_88", "uStack_7e")', out)
                self.assertNotIn('frame-local cluster: &auStack_a8', out)
            # After wrapping with _build_frame_struct, the note disappears
            wrapped, _, err = dh._build_frame_struct(sample, 'uStack_88', 'uStack_7e', root=tmp)
            self.assertIsNone(err)
            self.assertEqual(dh._frame_cluster_notes(wrapped, 'font_expand_plane', root=tmp), [])

    def test_read_source_frame_cluster_note_quiet_on_negatives(self):
        # 1. Addressed loose local with no adjacent loose locals
        no_adj = (
            'void f1(void) {\n'
            '  uint32_t uStack_10;\n'
            '  foo(&uStack_10);\n'
            '}\n'
        )
        self.assertEqual(dh._frame_cluster_notes(no_adj, 'f1'), [])
        # 2. Addressed loose local with a large gap to the next loose local
        big_gap = (
            'void f2(void) {\n'
            '  uint32_t uStack_40;\n'
            '  uint32_t uStack_10;\n'
            '  foo(&uStack_40);\n'
            '  uStack_10 = 1;\n'
            '}\n'
        )
        self.assertEqual(dh._frame_cluster_notes(big_gap, 'f2'), [])
        # 3. Addressed loose local followed only by an existing wrapped struct
        only_wrapped = (
            'void f3(void) {\n'
            '  uint32_t uStack_24;\n'
            '  struct {\n'
            '    uint32_t uStack_20;\n'
            '    uint32_t uStack_1c;\n'
            '  } _cfg_20;\n'
            '  foo(&uStack_24);\n'
            '  _cfg_20.uStack_20 = 1;\n'
            '}\n'
        )
        self.assertEqual(dh._frame_cluster_notes(only_wrapped, 'f3'), [])
        # 4. Bitwise AND, *(&x), and sizeof(&x) do not count as escaping addresses
        non_escape = (
            'void f4(uint32_t a) {\n'
            '  uint32_t uStack_18;\n'
            '  uint32_t uStack_14;\n'
            '  uStack_14 = a & uStack_18;\n'
            '  uStack_14 += *(&uStack_18) + (uint32_t)sizeof(&uStack_18);\n'
            '}\n'
        )
        self.assertEqual(dh._frame_cluster_notes(non_escape, 'f4'), [])
        # 5. `return auStack_14[0];` must NOT be parsed as a frame-local declaration
        ret_stmt = (
            'int f5(int *p) {\n'
            '  int iStack_20;\n'
            '  int *piStack_1c;\n'
            '  int auStack_14[2];\n'
            '  iStack_20 = 0;\n'
            '  piStack_1c = p;\n'
            '  if (!p) {\n'
            '    return auStack_14[0];\n'
            '  }\n'
            '  return *(int *)((int)&iStack_20 + 4);\n'
            '}\n'
        )
        _, _, _, _, top_locs, _, _, _ = dh._scan_frame_locals(ret_stmt)
        self.assertEqual([L['name'] for L in top_locs], ['iStack_20', 'piStack_1c', 'auStack_14'])
        self.assertTrue(all(L['ty'] != 'return' for L in top_locs))
        new_ret, _, err_ret = dh._build_frame_struct(ret_stmt, 'iStack_20', 'auStack_14')
        self.assertIsNone(err_ret)
        self.assertIn('return _cfg_20.auStack_14[0];', new_ret)

    def test_read_source_frame_cluster_note_handles_embedded_struct_subobject(self):
        with tempfile.TemporaryDirectory() as tmp:
            inc = os.path.join(tmp, 'cpu', 'include')
            os.makedirs(inc)
            with open(os.path.join(inc, 'structs.h'), 'w') as fh:
                fh.write('typedef struct cls_sub { uint32_t w[5]; } cls_sub;\n')
            src = (
                'void mode_ev(int p) {\n'
                '  cls_sub cStack_3c;\n'
                '  cls_sub cStack_28;\n'
                '  uint32_t uStack_14;\n'
                '  char cStack_10;\n'
                '  void *pvStack_c;\n'
                '  cls_sub_new(&cStack_3c);\n'
                '  cls_sub_new(&cStack_28);\n'
                '  uStack_14 = 0;\n'
                '  cStack_10 = 0;\n'
                '  pvStack_c = (void *)0;\n'
                '  clone_rec(p, &cStack_3c);\n'
                '}\n'
            )
            notes = dh._frame_cluster_notes(src, 'mode_ev', root=tmp)
            self.assertEqual(len(notes), 1)
            self.assertIn('&cStack_3c is taken (passed to cls_sub_new)', notes[0])
            self.assertIn('4 loose locals cStack_28..pvStack_c', notes[0])
            self.assertIn('frame_struct("mode_ev", "cStack_3c", "pvStack_c")', notes[0])

    def test_asmdiff_dead_stores_hint_triggers_on_orig_ge_4_rec_0(self):
        ad_hit = (
            '!! font_expand_plane @ 0x1040bada FIDELITY FLAGS:\n'
            '     [width] write16 orig=66 rec=0\n'
            '     [width] write8 orig=12 rec=0\n'
        )
        out = dh._annotate_asmdiff_dead_stores(ad_hit, 'font_expand_plane')
        self.assertIn('DEAD-STORED WRITES (write16 orig=66 rec=0, write8 orig=12 rec=0)', out)
        self.assertIn('dead-store elimination of unaddressed loose *Stack_* locals', out)
        self.assertIn('read_source("font_expand_plane")', out)
        self.assertIn('frame_struct', out)
        # Negative cases stay quiet: orig < 4, rec > 0, or read* flags
        for quiet in (
            '     [width] write16 orig=3 rec=0\n',
            '     [width] write16 orig=66 rec=1\n',
            '     [width] read16 orig=20 rec=0\n',
        ):
            self.assertEqual(dh._annotate_asmdiff_dead_stores(quiet, 'foo'), quiet)

    def test_check_compiled_surfaces_asmdiff_dead_stores_hint(self):
        with tempfile.TemporaryDirectory() as tmp:
            asm_path = os.path.join(tmp, 'compile_check.asm')
            with open(asm_path, 'w') as fh:
                fh.write('_font_expand_plane:\n  RET\n.END\n')
            s = dh.Session({'stock': 's.etr', 'cand': 'c.etr'})
            s.t_compile = lambda fn: 'compiles.'
            s._stock_extent = lambda fn: [(0x1040bada, 0x1040bae0)]
            s._disasm = lambda side, a, b: []
            fake_ad = (
                '!! font_expand_plane @ 0x1040bada FIDELITY FLAGS:\n'
                '     [width] write16 orig=66 rec=0\n'
            )
            with mock.patch.object(dh, 'WORK', tmp), \
                 mock.patch('subprocess.run', return_value=mock.MagicMock(stdout=fake_ad, stderr='')):
                out = s.t_check_compiled('font_expand_plane')
            self.assertIn('DEAD-STORED WRITES (write16 orig=66 rec=0)', out)
            self.assertIn('frame_struct', out)

    def test_read_source_detects_both_clusters_on_font_expand_alpha_and_quiet_on_fixed_mode_ctrl(self):
        import subprocess
        fa_src = subprocess.check_output(
            ['git', '-C', dh.ROOT, 'show', 'e8328051:cpu/src/096_sr_debug_menu/font_expand_alpha.c'],
            text=True,
        )
        mc_path = os.path.join(dh.ROOT, 'cpu', 'src', '116_mode_event_manager', 'mode_ctrl_process_event.c')
        notes = dh._frame_cluster_notes(fa_src, 'font_expand_alpha', root=dh.ROOT)
        self.assertEqual(len(notes), 2)
        self.assertIn('frame_struct("font_expand_alpha", "uStack_bc", "uStack_8c")', notes[0])
        self.assertIn('&_cfg_88.uStack_74', notes[1])
        self.assertIn('12 loose locals uStack_28..uStack_10', notes[1])
        self.assertIn('frame_struct("font_expand_alpha", "uStack_74", "uStack_10")', notes[1])
        with open(mc_path, errors='replace') as fh:
            mc_src = fh.read()
        self.assertEqual(dh._frame_cluster_notes(mc_src, 'mode_ctrl_process_event', root=dh.ROOT), [])
        # Fixed working-tree font_expand_alpha.c also stays quiet
        with open(os.path.join(dh.ROOT, 'cpu', 'src', '096_sr_debug_menu', 'font_expand_alpha.c'), errors='replace') as fh:
            self.assertEqual(dh._frame_cluster_notes(fh.read(), 'font_expand_alpha', root=dh.ROOT), [])

    def test_frame_struct_extends_existing_struct_preserving_existing_offsets(self):
        import subprocess
        fa_src = subprocess.check_output(
            ['git', '-C', dh.ROOT, 'show', 'e8328051:cpu/src/096_sr_debug_menu/font_expand_alpha.c'],
            text=True,
        )
        _, _, _, _, _, _, _, sbs0 = dh._scan_frame_locals(fa_src, root=dh.ROOT)
        orig_cfg88 = [sb for sb in sbs0 if sb['var'] == '_cfg_88'][0]
        orig_offsets = dict(orig_cfg88['member_offsets'])
        # Extend upward must be refused
        _, _, err_up = dh._build_frame_struct(fa_src, 'uStack_74', 'uStack_bc', root=dh.ROOT)
        self.assertIsNotNone(err_up)
        self.assertIn('cannot extend _cfg_88 upward', err_up)
        # Step 1 + Step 2: wrap uStack_bc..uStack_8c and extend _cfg_88 with uStack_28..uStack_10
        fa_1, _, err1 = dh._build_frame_struct(fa_src, 'uStack_bc', 'uStack_8c', root=dh.ROOT)
        self.assertIsNone(err1)
        fa_2, rep2, err2 = dh._build_frame_struct(fa_1, 'uStack_74', 'uStack_10', root=dh.ROOT)
        self.assertIsNone(err2)
        self.assertIn('extended existing struct _cfg_88', rep2)
        self.assertIn('_cfg_88.uStack_1c = 0x1059a094', fa_2)
        self.assertIn('&uStack_c', fa_2)
        _, _, _, _, _, _, _, sbs1 = dh._scan_frame_locals(fa_2, root=dh.ROOT)
        new_cfg88 = [sb for sb in sbs1 if sb['var'] == '_cfg_88'][0]
        for k, v in orig_offsets.items():
            self.assertEqual(new_cfg88['member_offsets'][k], v, 'existing field %s moved' % k)
        self.assertEqual(new_cfg88['member_offsets']['uStack_28'], 0x60)
        self.assertEqual(new_cfg88['member_offsets']['uStack_1c'], 0x6c)
        self.assertEqual(new_cfg88['member_offsets']['uStack_10'], 0x78)
        self.assertEqual(dh._frame_cluster_notes(fa_2, 'font_expand_alpha', root=dh.ROOT), [])

    def test_frames_compare_change_reports_pixel_delta_and_new_glyph_contrast(self):
        import frames as FR
        def write_ppm(d, n, pixels):
            os.makedirs(d, exist_ok=True)
            with open(os.path.join(d, 'frame_%04d.ppm' % n), 'wb') as fh:
                fh.write(('P6 %d %d 255\n' % (FR.W, FR.H)).encode() + bytes(pixels))
        with tempfile.TemporaryDirectory() as tmp:
            sd = os.path.join(tmp, 'stock'); bd = os.path.join(tmp, 'before'); ad = os.path.join(tmp, 'after')
            base = bytearray([100, 100, 100] * (FR.W * FR.H))
            ps = bytearray(base); pb = bytearray(base); pa = bytearray(base)
            # Area x=40..80, y=20..40: stock has bright glyph stripes (240) on 100 bg;
            # before is flat darkened (50); after has glyph stripes drawn at half brightness (120 on 50 bg).
            for y in range(20, 41):
                for x in range(40, 81):
                    o = (y * FR.W + x) * 3
                    is_fg = ((x + y) % 3 == 0)
                    if is_fg:
                        ps[o:o + 3] = bytes([240, 240, 240])
                        pa[o:o + 3] = bytes([120, 120, 120])
                    else:
                        pa[o:o + 3] = bytes([50, 50, 50])
                    pb[o:o + 3] = bytes([50, 50, 50])
            write_ppm(sd, 4, ps); write_ppm(bd, 4, pb); write_ppm(ad, 4, pa)
            txt = FR.compare_change(sd, bd, ad, 4)
            self.assertIsNotNone(txt)
            self.assertIn('SCREEN CHANGE on screen 4', txt)
            self.assertIn('moved closer to stock RGB', txt)
            self.assertIn('detail/glyphs now drawn where before was flatter', txt)
            self.assertIn('remaining differences are in alpha/colour/brightness', txt)

    def test_try_fix_multi_bug_screen_reports_live_arg_progress_and_keeps_submit_strict(self):
        import frames as FR
        with tempfile.TemporaryDirectory() as work:
            case = {
                'stock': os.path.join(work, 'stock.etr'),
                'cand': os.path.join(work, 'cand.etr'),
                'cand_map': os.path.join(work, 'cand.etr.map'),
                'diff': 't14: stock 13649 calls, cand 13649 calls, identical\n',
                'script': 'step',
                'contexts': [],
                'screen_sig': (4, 19126),
            }
            s = dh.Session(case)
            s.touched.add('cpu/src/096_sr_debug_menu/font_expand_plane.c')
            s._edit_sig = lambda: 'sig1'
            s._has_net_diff = lambda: True
            live_calls = [{'t14': 7912}, {'t14': 8240}]
            s._live_arg_divs = lambda ctxs=None, cand_path=None, cand_map=None: live_calls.pop(0)
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'run_scenario', return_value={'out': ''}), \
                 mock.patch.object(dh, 'snapshot_map', return_value=os.path.join(work, 'try.map')), \
                 mock.patch.object(dh, 'sh', return_value=(0, case['diff'])), \
                 mock.patch.object(dh, 'screen_sig', return_value=(4, 21658)), \
                 mock.patch.object(FR, 'compare_change', return_value='SCREEN CHANGE on screen 4: detail/glyphs now drawn'), \
                 mock.patch.object(FR, 'describe', return_value=(4, 'SCREEN 4 differs')):
                out = s.t_try_fix()
            self.assertIn('PARTIAL PROGRESS (task live-arg divergence moved later: t14 #7912->#8240', out)
            self.assertIn("keep this edit and look for the second bug (run diff_detail('t14') on this trace", out)
            self.assertIn('SCREEN CHANGE on screen 4: detail/glyphs now drawn', out)
            self.assertIn('t14: live-arg divergence MOVED LATER (#7912 -> #8240)', out)
            self.assertNotIn('SCREEN REGRESSION', out)
            self.assertNotIn('pixel count is unreliable', out)
            # Submit gate remains strict (judge still requires screen improvement)
            self.assertEqual(s.last_try_info['verdict'], 'worse')
            self.assertIsNotNone(s._try_fix_blocks_submit())

    def test_try_fix_screen_without_live_arg_progress_still_flags_regression(self):
        import frames as FR
        with tempfile.TemporaryDirectory() as work:
            case = {
                'stock': os.path.join(work, 'stock.etr'),
                'cand': os.path.join(work, 'cand.etr'),
                'diff': 't14: stock 13649 calls, cand 13649 calls, identical\n',
                'script': 'step',
                'contexts': [],
                'screen_sig': (4, 19126),
            }
            s = dh.Session(case)
            s.touched.add('cpu/src/g0/foo.c')
            s._edit_sig = lambda: 'sig2'
            s._live_arg_divs = lambda ctxs=None, cand_path=None, cand_map=None: {'t14': 7912}
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'run_scenario', return_value={'out': ''}), \
                 mock.patch.object(dh, 'snapshot_map', return_value=os.path.join(work, 'try.map')), \
                 mock.patch.object(dh, 'sh', return_value=(0, case['diff'])), \
                 mock.patch.object(dh, 'screen_sig', return_value=(4, 21658)), \
                 mock.patch.object(FR, 'compare_change', return_value=None), \
                 mock.patch.object(FR, 'describe', return_value=(4, 'SCREEN 4 differs')):
                out = s.t_try_fix()
            self.assertIn('SCREEN REGRESSION: screen 4 differs in MORE pixels (21658, was 19126)', out)

    def test_screen_sig_returns_none_pixels_when_candidate_missing_screen(self):
        with tempfile.TemporaryDirectory() as tmp:
            sd = os.path.join(tmp, 'stock'); cd = os.path.join(tmp, 'cand')
            os.makedirs(sd); os.makedirs(cd)
            with open(os.path.join(sd, 'frames.txt'), 'w') as fh:
                fh.write('0000 100 aaaa a=8fc00000\n0001 200 bbbb a=8fc00000\n')
            with open(os.path.join(cd, 'frames.txt'), 'w') as fh:
                fh.write('0000 100 aaaa a=8fc00000\n')
            self.assertEqual(dh.screen_sig(sd, cd), (1, None))

    def test_missing_screen_is_regression_in_try_fix_and_blocks_submit(self):
        import frames as FR
        for missing_sig in ((4, None), (4, -1)):
            with tempfile.TemporaryDirectory() as work:
                case = {
                    'stock': os.path.join(work, 'stock.etr'),
                    'cand': os.path.join(work, 'cand.etr'),
                    'diff': 't14: stock 13649 calls, cand 13649 calls, identical\n',
                    'script': 'step',
                    'contexts': [],
                    'screen_sig': (4, 19126),
                }
                s = dh.Session(case)
                s.touched.add('cpu/src/g0/foo.c')
                s._edit_sig = lambda: 'sig_hang'
                s._has_net_diff = lambda: True
                live_calls = [{'t14': 7912}, {'t14': 8240}]
                s._live_arg_divs = lambda ctxs=None, cand_path=None, cand_map=None: live_calls.pop(0)
                with mock.patch.object(dh, 'WORK', work), \
                     mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                     mock.patch.object(dh, 'run_scenario', return_value={'out': ''}), \
                     mock.patch.object(dh, 'snapshot_map', return_value=os.path.join(work, 'try.map')), \
                     mock.patch.object(dh, 'sh', return_value=(0, case['diff'])), \
                     mock.patch.object(dh, 'screen_sig', return_value=missing_sig), \
                     mock.patch.object(FR, 'compare_change', side_effect=AssertionError('must not call compare_change')), \
                     mock.patch.object(FR, 'describe', return_value=(4, 'SCREEN 4: candidate NEVER shows another screen')):
                    out = s.t_try_fix()
                self.assertIn('SCREEN REGRESSION: candidate never shows screen 4: it stopped drawing (hang/crash', out)
                self.assertNotIn('SCREEN progress', out)
                self.assertNotIn('PARTIAL PROGRESS', out)
                self.assertEqual(s.last_try_info['verdict'], 'worse')
                self.assertIsNotNone(s._try_fix_blocks_submit())

    def test_missing_screen_is_rejected_in_judge(self):
        orig = 't14: stock 13649 calls, cand 13649 calls, identical\n'
        for missing_sig in ((4, None), (4, -1)):
            ok, state, reverted = TestJudgeScreenTaskRegression()._run_judge(
                orig, orig, (4, 19126), missing_sig)
            self.assertFalse(ok)
            self.assertTrue(reverted)
            self.assertIn('candidate never shows screen 4: it stopped drawing', state['prior'])

    def test_frames_compare_change_returns_none_when_after_screen_missing(self):
        import frames as FR
        with tempfile.TemporaryDirectory() as tmp:
            sd = os.path.join(tmp, 's'); bd = os.path.join(tmp, 'b'); ad = os.path.join(tmp, 'a')
            os.makedirs(sd); os.makedirs(bd); os.makedirs(ad)
            ppm = ('P6 %d %d 255\n' % (FR.W, FR.H)).encode() + bytes(FR.W * FR.H * 3)
            with open(os.path.join(sd, 'frame_0004.ppm'), 'wb') as fh: fh.write(ppm)
            with open(os.path.join(bd, 'frame_0004.ppm'), 'wb') as fh: fh.write(ppm)
            # ad lacks frame_0004.ppm
            self.assertIsNone(FR.compare_change(sd, bd, ad, 4))


class TestHwModeAndCaching(unittest.TestCase):
    def test_default_hw_mode_is_full_and_stub_disables_companion_cpu(self):
        self.assertEqual(dh.HW_MODE, 'full')
        qe = dh.qemu_env()
        self.assertEqual(qe.get('FRN_COMPANION'), '1')
        self.assertEqual(qe.get('FRN_CAP_MODEL'), '1')
        self.assertEqual(qe.get('FRN_INPUT_IDLE_IGNORE'), '2,5,6,23')
        with mock.patch.object(dh, 'HW_MODE', 'stub'):
            self.assertEqual(dh.qemu_env().get('FRN_COMPANION'), '0')
            self.assertNotIn('FRN_INPUT_IDLE_IGNORE', dh.qemu_env())

    def test_all_qemu_entry_points_pass_frn_companion_in_full_mode(self):
        steps = ['idle=10:mark', 'idle=20:mark']
        with tempfile.TemporaryDirectory() as tmp:
            traces = os.path.join(tmp, 'traces')
            work = os.path.join(tmp, 'work')
            os.makedirs(traces)
            os.makedirs(work)
            seen_envs = []

            def fake_sh(cmd, timeout=None, cwd=None, env=None):
                cmd_str = cmd if isinstance(cmd, str) else ' '.join(cmd)
                if 'qemu-system-frn' in cmd_str or 'input_run.py' in cmd_str:
                    seen_envs.append((cmd_str, dict(env or {})))
                if 'stock_share.py' in cmd_str:
                    return 0, 'stock share: (0.20%)'
                if 'etr.py' in cmd_str:
                    return 0, 't0: 10 calls identical\n'
                if 'input_run.py' in cmd_str:
                    return 0, '[input] step 0 ic=100\nRESULT: PASS\n'
                return 0, ''

            with mock.patch.object(dh, 'TRACES', traces), \
                 mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'HW_MODE', 'full'), \
                 mock.patch.object(dh, 'sh', side_effect=fake_sh), \
                 mock.patch.object(dh, 'snapshot_map', return_value=os.path.join(work, 'x.map')), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')):
                # 1. gate() -> boot_trace() (stock + cand)
                ok, _ = dh.gate()
                self.assertTrue(ok)
                # 2. run_scenario()
                dh.run_scenario(steps, os.path.join(work, 'sc'))
                # 3. case_for_step() (stock + arity + cand)
                case = dh.case_for_step(steps, 1)
                # 4. try_fix()
                s = dh.Session(dict(case, contexts=[], screen_sig=None))
                s.touched.add('cpu/src/g0/foo.c')
                s._edit_sig = lambda: 'sig'
                s.t_try_fix()
                # 5. judge()
                state = dict(
                    case=dict(case, step=1, step_text='idle=20:mark'),
                    sc=dict(reached=0, fail_step=1, passed=False, screen=None),
                    submitted=dict(class_id='B-1', summary='fix', evidence='ev'),
                    touched=[],
                    before_sig='',
                    prior='',
                    att=0,
                )
                args = mock.MagicMock(commit=False)
                with mock.patch.object(dh, 'screen_check', return_value=(None, '', None)):
                    dh.judge(state, steps, args)

            self.assertGreaterEqual(len(seen_envs), 9)
            for cmd_str, env in seen_envs:
                self.assertEqual(env.get('FRN_COMPANION'), '1', 'missing FRN_COMPANION=1 for: %s' % cmd_str)

    def test_stub_mode_turns_the_companion_cpu_off(self):
        seen_envs = []

        def fake_sh(cmd, timeout=None, cwd=None, env=None):
            seen_envs.append(dict(env or {}))
            return 0, 'RESULT: PASS\n'

        with mock.patch.object(dh, 'HW_MODE', 'stub'), \
             mock.patch.object(dh, 'sh', side_effect=fake_sh):
            dh.boot_trace('/fake/bin', '/fake/out.etr')
            dh.run_scenario(['idle=10:mark'], '/fake/pref')

        self.assertEqual(len(seen_envs), 2)
        for env in seen_envs:
            self.assertEqual(env.get('FRN_COMPANION'), '0')

    def test_stock_cache_artefacts_keyed_by_mode_and_script(self):
        steps_a = ['idle=10:mark', 'idle=20:mark']
        steps_b = ['idle=10:mark', 'idle=30:mark']

        self.assertNotEqual(dh.stock_cache_hash(steps_a, mode='full'),
                            dh.stock_cache_hash(steps_a, mode='stub'))
        self.assertNotEqual(dh.stock_cache_hash(steps_a, mode='full'),
                            dh.stock_cache_hash(steps_b, mode='full'))
        self.assertNotEqual(dh.stock_boot_path('full'), dh.stock_boot_path('stub'))

        with tempfile.TemporaryDirectory() as tmp:
            traces = os.path.join(tmp, 'traces')
            work = os.path.join(tmp, 'work')
            os.makedirs(traces)
            os.makedirs(work)

            def fake_run(steps, prefix, trace=None, image=None, extra_env=None, frames=None):
                if trace:
                    open(trace, 'wb').write(b'')
                if extra_env and extra_env.get('FRN_ARITY'):
                    open(extra_env['FRN_ARITY'], 'w').write('')
                if frames:
                    os.makedirs(frames, exist_ok=True)
                    open(os.path.join(frames, 'frames.txt'), 'w').write('0000 100 aaaa a=80000000\n')
                return dict(passed=True, reached=0, step_ic={0: 100}, frames=frames,
                            fail_step=None, badpc=False, out='RESULT: PASS\n')

            with mock.patch.object(dh, 'TRACES', traces), \
                 mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'run_scenario', side_effect=fake_run), \
                 mock.patch.object(dh, 'snapshot_map', return_value=os.path.join(work, 'c.map')), \
                 mock.patch.object(dh, 'sh', return_value=(0, 't0: 1 calls identical\n')):
                with mock.patch.object(dh, 'HW_MODE', 'full'):
                    fd_full, _ = dh.stock_frames(steps_a)
                    case_full = dh.case_for_step(steps_a, 1, frames=True)
                    gate_full = dh.stock_boot_path()
                with mock.patch.object(dh, 'HW_MODE', 'stub'):
                    fd_stub, _ = dh.stock_frames(steps_a)
                    case_stub = dh.case_for_step(steps_a, 1, frames=True)
                    gate_stub = dh.stock_boot_path()

            self.assertNotEqual(fd_full, fd_stub)
            self.assertTrue(os.path.exists(fd_full + '.steps.json'))
            self.assertTrue(os.path.exists(fd_stub + '.steps.json'))
            self.assertNotEqual(case_full['stock'], case_stub['stock'])
            self.assertTrue(os.path.exists(case_full['stock'][:-4] + '.arity'))
            self.assertTrue(os.path.exists(case_stub['stock'][:-4] + '.arity'))
            self.assertTrue(os.path.exists(os.path.join(case_full['stock'] + '.frames', 'frames.txt')))
            self.assertTrue(os.path.exists(os.path.join(case_stub['stock'] + '.frames', 'frames.txt')))
            self.assertNotEqual(gate_full, gate_stub)

    def test_guidance_and_case_text_note_companion_cpu_in_full_mode_only(self):
        case = dict(step=0, step_text='idle=10:mark', contexts=[], diff='', stock='s.etr', cand='c.etr')
        s = dh.Session(case)
        with mock.patch.object(dh, 'HW_MODE', 'full'):
            g_full = dh.guidance()
            c_full = dh.case_text(case, s)
        with mock.patch.object(dh, 'HW_MODE', 'stub'):
            g_stub = dh.guidance()
            c_stub = dh.case_text(case, s)

        self.assertIn('companion CPU is emulated', g_full)
        self.assertIn('real CPUCOM traffic', g_full)
        self.assertIn('companion CPU is emulated', c_full)
        self.assertIn('real CPUCOM traffic', c_full)
        self.assertNotIn('companion CPU is emulated', g_stub)
        self.assertNotIn('companion CPU is emulated', c_stub)


class TestBootGateStartupCase(unittest.TestCase):
    def test_startup_gate_failure_becomes_case_0_instead_of_sys_exit(self):
        badpc_out = (
            '\n[BADPC] *** call -> 0x00000000  (below firmware base 0x10000000 = NULL / wild pointer) ***\n'
            '        FROM pc=0x109cd4e8  rp=0x10a3bfa4  sp=0x801c635c\n'
            '        r4=00000000 r5=00000000 r6=00000000 r7=00000000 r8=00000000\n'
        )
        with tempfile.TemporaryDirectory() as tmp:
            work = os.path.join(tmp, 'work')
            os.makedirs(work)
            stock_et = os.path.join(tmp, 'stock_boot.etr')
            cand_et = os.path.join(work, 'cand_boot.etr')
            cand_map = cand_et + '.map'
            open(stock_et, 'wb').write(b'S')
            open(cand_et, 'wb').write(b'C')
            open(cand_map, 'w').write('M')
            scen = os.path.join(tmp, 's.txt')
            open(scen, 'w').write('idle=10:mark\n')

            gate_res = dict(
                settled=False, badpc=True, stock_share=0.2, identical=1,
                diverging=['t6: stock 20 calls, cand 5 calls, first divergence at call #5'],
                diff='t6: stock 20 calls, cand 5 calls, first divergence at call #5\n',
                stock=stock_et, cand=cand_et, cand_map=cand_map, out=badpc_out,
            )
            seen_states = []

            def fake_agent(state, turns):
                seen_states.append(dict(state))
                s = dh.Session(state['case'])
                s.submitted = dict(class_id='B-6', summary='fix boot crash', evidence='ev')
                state['submitted'] = s.submitted
                return s

            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'CASE_MEM', os.path.join(work, 'cm')), \
                 mock.patch.object(dh, 'check_reasoning_budget'), \
                 mock.patch.object(dh, 'dirty_files', return_value=set()), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'gate', return_value=(False, gate_res)), \
                 mock.patch.object(dh, 'cand_fn', return_value=('check_and_clear_two_flags', 0x1e, 'prev_fn')), \
                 mock.patch.object(dh, 'cand_fn_size', return_value=0x40), \
                 mock.patch.object(dh, 'agent', side_effect=fake_agent), \
                 mock.patch.object(dh, 'judge', return_value=True), \
                 mock.patch.object(sys, 'argv', ['divergence_harness.py', '--cases', '1', '--scenario', scen]):
                dh.main()

            self.assertEqual(len(seen_states), 1)
            case0 = seen_states[0]['case']
            self.assertTrue(case0['is_boot_gate'])
            self.assertEqual(case0['stock'], stock_et)
            self.assertEqual(case0['cand'], os.path.join(work, 'cand_case.etr'))
            self.assertTrue(os.path.exists(case0['cand']))
            self.assertEqual(case0['contexts'], ['t6'])
            self.assertIsNotNone(case0['crash'])
            self.assertEqual(case0['crash']['fn'], 'check_and_clear_two_flags')
            self.assertTrue(dh.case_key(case0).startswith('boot_t6_5'))

            # case_text renders boot-gate heading and crash details
            s = dh.Session(case0)
            s.t_align = lambda *a: '(align)'
            with mock.patch.object(dh, 'crash_tail', return_value=('t6', 'tail')), \
                 mock.patch.object(dh, 'HW_MODE', 'full'):
                txt = dh.case_text(case0, s)
            self.assertIn('CASE: boot regression gate failed', txt)
            self.assertIn('check_and_clear_two_flags+0x1e', txt)
            self.assertIn('companion CPU is emulated', txt)

    def test_boot_gate_try_fix_uses_boot_trace_and_judge_verdicts(self):
        with tempfile.TemporaryDirectory() as tmp:
            work = os.path.join(tmp, 'work')
            os.makedirs(work)
            case = dict(
                is_boot_gate=True, step=0, step_text='boot gate',
                stock=os.path.join(tmp, 'sb.etr'), cand=os.path.join(work, 'cand_case.etr'),
                cand_map=os.path.join(work, 'cand_case.etr.map'), script=[dh.BOOT_INPUT],
                diff='t6: stock 20 calls, cand 5 calls, first divergence at call #5\n',
                contexts=['t6'],
                crash=dict(text='[BADPC] *** call -> 0x00000000', kind='call', pc=0x109cd4e8,
                           pc_fn='check_and_clear_two_flags+0x1e', fn='check_and_clear_two_flags',
                           bare=False, culprit='check_and_clear_two_flags'),
                gate=dict(settled=False, badpc=True, stock_share=0.2, identical=1, diverging=['t6']),
            )
            s = dh.Session(case)
            s.touched.add('cpu/src/g0/foo.c')
            s._edit_sig = lambda: 'sig1'
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'boot_trace', return_value=(0, '')) as m_bt, \
                 mock.patch.object(dh, 'run_scenario', side_effect=AssertionError('must use boot_trace')), \
                 mock.patch.object(dh, 'snapshot_map', return_value=os.path.join(work, 'try.map')), \
                 mock.patch.object(dh, 'sh', return_value=(0, 't6: 20 calls identical\n')):
                out = s.t_try_fix()
            m_bt.assert_called_once()
            self.assertIn('did NOT crash', out)
            self.assertEqual(s.last_try_info['verdict'], 'better')

            # judge() accepts when gate() now passes
            state = dict(case=dict(case), sc=dict(reached=-1, fail_step=0, passed=False, screen=None),
                         submitted=dict(class_id='B-6', summary='fix', evidence='ev'),
                         touched=[], before_sig='', prior='', att=0)
            args = mock.MagicMock(commit=False)
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'gate', return_value=(True, dict(settled=True, badpc=False, stock_share=0.2, identical=2, diverging=[], diff='t6: 20 calls identical\n', out=''))):
                self.assertTrue(dh.judge(state, ['idle=10:mark'], args))

            # judge() rejects when crash and diff are unchanged
            same_badpc = (
                '[BADPC] *** call -> 0x00000000\n'
                '        FROM pc=0x109cd4e8  rp=0x10a3bfa4  sp=0x801c635c\n'
                '        r4=00000000 r5=00000000 r6=00000000 r7=00000000\n'
            )
            orig_diff = case['diff_orig']
            with mock.patch.object(dh, 'WORK', work), \
                 mock.patch.object(dh, 'build', return_value=(True, [], '')), \
                 mock.patch.object(dh, 'gate', return_value=(False, dict(settled=False, badpc=True, stock_share=0.2, identical=1, diverging=['t6'], diff=orig_diff, out=same_badpc))), \
                 mock.patch.object(dh, 'cand_fn', return_value=('check_and_clear_two_flags', 0x1e, 'prev')), \
                 mock.patch.object(dh, 'cand_fn_size', return_value=0x40), \
                 mock.patch.object(dh, 'sh', return_value=(0, '')), \
                 mock.patch.object(dh, 'revert'):
                self.assertFalse(dh.judge(state, ['idle=10:mark'], args))
                self.assertIn('boot regression gate still fails with no progress', state['prior'])


class TestPrototypeCallerCompilation(unittest.TestCase):
    def _setup_two_caller_tree(self, root):
        os.makedirs(os.path.join(root, 'cpu', 'include'), exist_ok=True)
        os.makedirs(os.path.join(root, 'cpu', 'src', '001_mod'), exist_ok=True)
        with open(os.path.join(root, 'cpu', 'include', 'funcs.h'), 'w') as fh:
            fh.write(
                'void other_fn(void);\n'
                'void target_fn(int a, int b);\n'
                'void caller_a(void);\n'
                'void caller_b(void);\n'
            )
        with open(os.path.join(root, 'cpu', 'src', '001_mod', 'target_fn.c'), 'w') as fh:
            fh.write('/* @k10d target_fn @ 0x10545140\n * @end */\nvoid target_fn(int a, int b, int c) {}\n')
        with open(os.path.join(root, 'cpu', 'src', '001_mod', 'caller_a.c'), 'w') as fh:
            fh.write('/* @k10d caller_a @ 0x10545200\n * @end */\nvoid caller_a(void) {\n  target_fn(1, 2);\n}\n')
        with open(os.path.join(root, 'cpu', 'src', '001_mod', 'caller_b.c'), 'w') as fh:
            fh.write('/* @k10d caller_b @ 0x10545300\n * @end */\nvoid caller_b(void) {\n  target_fn(3, 4);\n}\n')
        with open(os.path.join(root, 'cpu', 'src', '001_mod', 'comment_only.c'), 'w') as fh:
            fh.write('/* @k10d comment_only @ 0x10545400\n * mentions target_fn(1, 2)\n * @end */\nvoid comment_only(void) {}\n')

    def test_set_prototype_compiles_all_callers_and_submit_blocks_until_fixed(self):
        with tempfile.TemporaryDirectory() as root:
            self._setup_two_caller_tree(root)

            def fake_compile(fn):
                p = os.path.join(root, 'cpu', 'src', '001_mod', fn + '.c')
                body = open(p).read()
                if fn in ('caller_a', 'caller_b'):
                    # Require 3 arguments in every target_fn(...) call after prototype change
                    m = dh.re.search(r'target_fn\(([^)]*)\)', body)
                    if m and len([x for x in m.group(1).split(',') if x.strip()]) < 3:
                        return 'COMPILE FAILED: E4165B: too few arguments in function call'
                return 'compiles'

            s = dh.Session({'stock': 's.etr', 'cand': 'c.etr', 'diff': ''})
            s.t_compile = fake_compile
            s._has_net_diff = lambda: True

            with mock.patch.object(dh, 'ROOT', root), \
                 mock.patch.object(dh, 'sh', return_value=(1, '')):
                # 1. set_prototype checks BOTH callers and ignores comment_only.c
                out = s.t_set_prototype('target_fn', 'void target_fn(int a, int b, int c);')
                self.assertIn('CALLER COMPILE FAILURES (2 of 2 caller(s)', out)
                self.assertIn('caller_a', out)
                self.assertIn('caller_b', out)
                self.assertIn('target_fn(1, 2);', out)
                self.assertIn('target_fn(3, 4);', out)
                self.assertNotIn('comment_only', out)

                # 2. submit refuses while both callers fail
                sub1 = s.t_submit('B-3', 'add 3rd arg', 'stock pushes 3rd arg')
                self.assertTrue(sub1.startswith('NOT SUBMITTED:'))
                self.assertIn('caller_a', sub1)
                self.assertIn('caller_b', sub1)
                self.assertIsNone(s.submitted)

                # 3. fix caller_a only -> submit still refuses on caller_b
                with open(os.path.join(root, 'cpu', 'src', '001_mod', 'caller_a.c'), 'w') as fh:
                    fh.write('/* @k10d caller_a @ 0x10545200\n * @end */\nvoid caller_a(void) {\n  target_fn(1, 2, 0);\n}\n')
                s.touched.add('cpu/src/001_mod/caller_a.c')
                sub2 = s.t_submit('B-3', 'add 3rd arg', 'stock pushes 3rd arg')
                self.assertTrue(sub2.startswith('NOT SUBMITTED:'))
                self.assertNotIn('caller_a', sub2)
                self.assertIn('caller_b', sub2)
                self.assertIsNone(s.submitted)

                # 4. fix caller_b too -> submit succeeds
                with open(os.path.join(root, 'cpu', 'src', '001_mod', 'caller_b.c'), 'w') as fh:
                    fh.write('/* @k10d caller_b @ 0x10545300\n * @end */\nvoid caller_b(void) {\n  target_fn(3, 4, 0);\n}\n')
                s.touched.add('cpu/src/001_mod/caller_b.c')
                sub3 = s.t_submit('B-3', 'add 3rd arg', 'stock pushes 3rd arg')
                self.assertTrue(sub3.startswith('submitted'))
                self.assertIsNotNone(s.submitted)

    def test_submit_catches_funcs_h_change_from_git_diff_without_set_prototype(self):
        with tempfile.TemporaryDirectory() as root:
            self._setup_two_caller_tree(root)
            s = dh.Session({'stock': 's.etr', 'cand': 'c.etr', 'diff': ''})
            s.touched.add('cpu/include/funcs.h')
            s._has_net_diff = lambda: True
            s.t_compile = lambda fn: 'COMPILE FAILED: E4165B: too few arguments' if fn == 'caller_b' else 'compiles'

            fake_diff = (
                'diff --git a/cpu/include/funcs.h b/cpu/include/funcs.h\n'
                '--- a/cpu/include/funcs.h\n'
                '+++ b/cpu/include/funcs.h\n'
                '@@ -1,3 +1,3 @@\n'
                '-void target_fn(int a, int b);\n'
                '+void target_fn(int a, int b, int c);\n'
            )
            with mock.patch.object(dh, 'ROOT', root), \
                 mock.patch.object(dh, 'sh', return_value=(0, fake_diff)):
                sub = s.t_submit('B-3', 'add 3rd arg', 'ev')
            self.assertTrue(sub.startswith('NOT SUBMITTED:'))
            self.assertIn('caller_b', sub)
            self.assertIn('target_fn(3, 4);', sub)
            self.assertIsNone(s.submitted)


class TestCommitSubject(unittest.TestCase):
    def test_backticked_path_dropped_and_non_path_backticks_kept(self):
        sub = {
            'class_id': 'B-3c',
            'summary': (
                'In `cpu/src/038_settings_manager/cls_10562400_new.c`, '
                'the four calls to `call_single_helper_and_return` passed `__frv_reg_unset(4)` '
                'instead of `param_1`. Second sentence.'
            ),
        }
        subj = dh.commit_subject(sub, ['cpu/src/038_settings_manager/cls_10562400_new.c'])
        self.assertEqual(subj, 'cls_10562400_new: B-3c the four calls to call_single_helper_and_return')
        self.assertLessEqual(len(subj), 72)
        self.assertNotIn('`', subj)
        self.assertNotIn('cpu/src', subj)
        self.assertNotIn('In ,', subj)
        self.assertNotRegex(subj, r'[\s.,;:/(-]$')

    def test_parenthesized_path_and_leading_location_phrases_cleaned(self):
        sub = {
            'class_id': 'B-3c',
            'summary': (
                'In cls_10562400_new (cpu/src/038_settings_manager/cls_10562400_new.c), '
                'the four calls to call_single_helper_and_return were passed `__frv_reg_unset(4)` '
                'as their first argument, which fcc compiled to zero.'
            ),
        }
        subj = dh.commit_subject(sub, ['cpu/src/038_settings_manager/cls_10562400_new.c'])
        self.assertEqual(subj, 'cls_10562400_new: B-3c the four calls to call_single_helper_and_return')
        self.assertLessEqual(len(subj), 72)

        sub2 = {
            'class_id': 'B-1',
            'summary': 'In function foo in `foo.c`, pack `uStack_20` into a struct.',
        }
        subj2 = dh.commit_subject(sub2, ['cpu/src/001_mod/foo.c'])
        self.assertEqual(subj2, 'foo: B-1 pack uStack_20 into a struct')
        self.assertLessEqual(len(subj2), 72)

    def test_empty_first_sentence_with_address_paren_falls_through_to_next(self):
        sub = {
            'class_id': 'B-16',
            'summary': (
                'Fixed wait_for_flag_then_toggle_state (cpu/src/196_settings_event_handler/, @0x10492f28). '
                'The decompiler had DROPPED the tail.'
            ),
        }
        subj = dh.commit_subject(sub, ['cpu/src/196_settings_event_handler/wait_for_flag_then_toggle_state.c'])
        self.assertEqual(subj, 'wait_for_flag_then_toggle_state: B-16 The decompiler had DROPPED the')
        self.assertLessEqual(len(subj), 72)
        self.assertNotIn('@0x10492f28', subj)
        self.assertNotIn('(', subj)
        self.assertNotRegex(subj, r'[\s.,;:/(-]$')


class TestCrashSourceReporting(unittest.TestCase):
    def setUp(self):
        self.td = tempfile.TemporaryDirectory()
        self.root = self.td.name
        self.work = os.path.join(self.root, 'work')
        os.makedirs(self.work)
        os.makedirs(os.path.join(self.root, 'cpu', 'src', '048_menu_item_builder'))
        dh._SRC_INDEX_CACHE.clear()

    def tearDown(self):
        dh._SRC_INDEX_CACHE.clear()
        self.td.cleanup()

    def _write_fn(self, name, body):
        p = os.path.join(self.root, 'cpu', 'src', '048_menu_item_builder', name + '.c')
        with open(p, 'w') as fh:
            fh.write(body)
        dh._SRC_INDEX_CACHE.clear()
        return p

    def test_try_fix_includes_crash_c_and_flags_reg_unset_even_under_long_diff(self):
        self._write_fn('edited_fn', 'void edited_fn(void) {}\n')
        self._write_fn(
            'toggle_bomb',
            '/* @k10d toggle_bomb @ 0x103ac416\n * @end */\n'
            'void toggle_bomb(int p) {\n'
            '  int x = menu_item_register(p + 8, __frv_reg_unset(5));\n'
            '  (*(void(**)(int))(x + 12))(x);\n'
            '}\n',
        )
        crash = {
            'text': '[BADPC] *** call -> 0x00000000\nFROM pc=0x10a10040 rp=0x10a10020 sp=0x801c0000\nr4=0',
            'kind': 'call', 'pc': 0x10a10040, 'pc_fn': 'toggle_bomb+0x24',
            'fn': 'toggle_bomb', 'bare': False, 'culprit': 'toggle_bomb',
        }
        case = {
            'stock': 's.etr', 'cand': 'c.etr', 'script': [], 'diff': '',
            'screen_sig': [11, None], 'contexts': [], 'crash': None,
        }
        s = dh.Session(case)
        s.touched.add('cpu/src/048_menu_item_builder/edited_fn.c')
        s.t_compile = lambda fn: 'compiles'
        fake_frames = mock.MagicMock()
        # Force a long pre-crash body so naive [:6000] truncation would have dropped the crash source
        fake_frames.describe.return_value = (11, 'FRAME_DIFF ' + ('X' * 2400))
        long_diff = '\n'.join('t%d: stock 50 calls, cand 10 calls, first divergence at call #%d' % (i, i)
                              for i in range(1, 35))
        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'WORK', self.work), \
             mock.patch.object(dh, 'build', return_value=(True, [], '')), \
             mock.patch.object(dh, 'run_scenario', return_value={'out': crash['text']}), \
             mock.patch.object(dh, 'snapshot_map', return_value='try.map'), \
             mock.patch.object(dh, 'sh', return_value=(0, long_diff)), \
             mock.patch.object(dh, 'crash_of', return_value=crash), \
             mock.patch.object(dh, 'crash_tail', return_value=('t4', '    icount  event\n      1000 call toggle_bomb')), \
             mock.patch.object(dh, 'screen_sig', return_value=(11, None)), \
             mock.patch.dict(sys.modules, {'frames': fake_frames}):
            out = s.t_try_fix()

        self.assertLessEqual(len(out), 6000)
        self.assertIn('NEW CRASH:', out)
        self.assertIn('WARNING: toggle_bomb contains 1 __frv_reg_unset(...)', out)
        self.assertIn('line 4: int x = menu_item_register(p + 8, __frv_reg_unset(5));', out)
        self.assertIn('--- C of toggle_bomb ---', out)
        self.assertIn('(*(void(**)(int))(x + 12))(x);', out)

    def test_case_text_includes_crash_c_and_reg_unset_even_with_earlier_lead(self):
        self._write_fn(
            'crash_with_bomb',
            '/* mentions __frv_reg_unset in comment only */\n'
            'void crash_with_bomb(int a) {\n'
            '  helper(a, __frv_reg_unset(5), __frv_reg_unset(6));\n'
            '}\n',
        )
        cr = {
            'text': '[BADPC] *** call -> 0x00000000',
            'kind': 'call', 'pc': 0x10a10040, 'pc_fn': 'crash_with_bomb+0x10',
            'fn': 'crash_with_bomb', 'bare': False, 'culprit': 'crash_with_bomb',
        }
        case = {
            'step': 18, 'step_text': 'press_ok', 'stock': 's.etr', 'cand': 'c.etr',
            'contexts': ['t4'],
            'diff': 't4: stock 20 calls, cand 5 calls, first divergence at call #3\n',
            'crash': cr,
        }
        s = dh.Session(case)
        s.t_align = lambda *a: '(align)'
        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'crash_tail', return_value=('t4', 'tail')):
            txt = dh.case_text(case, s)

        self.assertIn('SYMPTOM -- THE CANDIDATE CRASHED', txt)
        # Comment-only line 1 must NOT be counted; two occurrences on line 3 report 2 placeholders
        self.assertIn('WARNING: crash_with_bomb contains 2 __frv_reg_unset(...)', txt)
        self.assertIn('line 3: helper(a, __frv_reg_unset(5), __frv_reg_unset(6));', txt)
        self.assertIn('--- C of crash_with_bomb ---', txt)

    def test_crash_source_clean_culprit_and_bare_stub(self):
        self._write_fn(
            'real_culprit',
            '/* __frv_reg_unset in comment */\nvoid real_culprit(void) {\n  return;\n}\n',
        )
        s = dh.Session({})
        with mock.patch.object(dh, 'ROOT', self.root):
            # Wild ret at offset 0 of next_fn points culprit at real_culprit
            out = dh._format_crash_source(s, {
                'kind': 'ret', 'pc': 0x10a10100, 'pc_fn': 'next_fn+0x0',
                'fn': 'next_fn', 'bare': False, 'culprit': 'real_culprit',
            })
            self.assertIn('--- C of real_culprit ---', out)
            self.assertNotIn('WARNING:', out)
            # Bare stub has no culprit C to dump
            bare_out = dh._format_crash_source(s, {
                'kind': 'ret', 'pc': 0x10a10100, 'pc_fn': 'stub_fn+0x0',
                'fn': 'stub_fn', 'bare': True, 'culprit': None,
            })
            self.assertEqual(bare_out, '')


class TestWritableGlobalGuard(unittest.TestCase):
    def setUp(self):
        self.td = tempfile.TemporaryDirectory()
        self.root = self.td.name
        self.work = os.path.join(self.root, 'work')
        os.makedirs(self.work)
        os.makedirs(os.path.join(self.root, 'cpu', 'src', '001_mod'))
        dh._SRC_INDEX_CACHE.clear()

    def tearDown(self):
        dh._SRC_INDEX_CACHE.clear()
        self.td.cleanup()

    def _write_fn(self, name, body):
        p = os.path.join(self.root, 'cpu', 'src', '001_mod', name + '.c')
        with open(p, 'w') as fh:
            fh.write(body)
        dh._SRC_INDEX_CACHE.clear()
        return p

    def test_detector_distinguishes_writable_vs_const_and_extern(self):
        self.assertEqual(
            [(nm, sc) for _, nm, sc in dh._find_writable_static_or_global_vars(
                'static int s_a = 1;\n'
                'int g_b;\n'
                'const char *p_mut = "hi";\n'
                'const char * const p_ro = "hi";\n'
                'static const uint8_t tbl[2] = {1, 2};\n'
                'extern int ext_v;\n'
                'typedef struct { int x; } T;\n'
                'struct Tag { int x; };\n'
                'static int proto(int x);\n'
                'static void (*fp)(void) = 0;\n'
                'static void (* const cfp)(void) = 0;\n'
                'void f(void) {\n'
                '  static const int k = 1;\n'
                '  if (k) { static int cnt = 0; cnt++; }\n'
                '}\n'
            )],
            [('s_a', 'file'), ('g_b', 'file'), ('p_mut', 'file'), ('fp', 'file'), ('cnt', 'local')],
        )

    def test_write_and_edit_source_refuse_new_writable_globals_without_writing(self):
        orig = '/* @k10d foo @ 0x10100000\n * @end */\n#include "funcs.h"\nvoid foo(void) { return; }\n'
        p = self._write_fn('foo', orig)
        s = dh.Session({})
        s.t_check_compiled = lambda fn: 'compiles.'
        with mock.patch.object(dh, 'ROOT', self.root):
            # File-scope static refused
            r1 = s.t_write_source('foo', '#include "funcs.h"\nstatic int bad_flag = 0;\nvoid foo(void) { bad_flag = 1; }\n')
            self.assertIn('REFUSED', r1)
            self.assertIn('bad_flag', r1)
            self.assertIn('0x10A4xxxx', r1)
            with open(p) as fh:
                self.assertEqual(fh.read(), orig)
            self.assertEqual(s.touched, set())

            # Function-scope static refused by edit_source
            r2 = s.t_edit_source('foo', 'return;', 'static int calls = 0; calls++; return;')
            self.assertIn('REFUSED', r2)
            self.assertIn('calls', r2)
            self.assertIn('link.opt', r2)
            with open(p) as fh:
                self.assertEqual(fh.read(), orig)
            self.assertEqual(s.touched, set())

            # Read-only static const IS allowed
            r3 = s.t_write_source('foo', '#include "funcs.h"\nstatic const uint8_t ok_tbl[2] = {1, 2};\nvoid foo(void) { (void)ok_tbl[0]; }\n')
            self.assertTrue(r3.startswith('written.'))
            self.assertIn('cpu/src/001_mod/foo.c', s.touched)

    def test_preexisting_writable_global_allowed_while_new_one_refused(self):
        orig = '/* @k10d bar @ 0x10100010\n * @end */\nstatic int legacy_v = 0;\nvoid bar(void) { legacy_v = 1; }\n'
        p = self._write_fn('bar', orig)
        s = dh.Session({})
        s.t_check_compiled = lambda fn: 'compiles.'
        with mock.patch.object(dh, 'ROOT', self.root):
            # Editing body while keeping legacy_v untouched is allowed
            r_ok = s.t_edit_source('bar', 'legacy_v = 1;', 'legacy_v = 2;')
            self.assertTrue(r_ok.startswith('edited.'))
            # Adding a NEW writable global next to legacy_v is refused
            r_bad = s.t_edit_source('bar', 'static int legacy_v = 0;', 'static int legacy_v = 0;\nstatic int brand_new = 0;')
            self.assertIn('REFUSED', r_bad)
            self.assertIn('brand_new', r_bad)
            self.assertNotIn('legacy_v', r_bad)

    def test_compile_refuses_source_global_and_section_data_backstop(self):
        p = self._write_fn('baz', 'static int sneaky = 1;\nvoid baz(void) { sneaky++; }\n')
        s = dh.Session({})
        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'WORK', self.work), \
             mock.patch.object(dh, '_git_head_source', return_value='void baz(void) {}\n'), \
             mock.patch.object(dh, 'sh') as m_sh:
            out = s.t_compile('baz')
        self.assertIn('COMPILE FAILED', out)
        self.assertIn('sneaky', out)
        self.assertIn('0x10A4xxxx', out)
        m_sh.assert_not_called()

        # Assembler backstop: even if source looks clean (e.g. hidden via macro), .SECTION DATA/INIT is refused
        self._write_fn('baz', 'void baz(void) {}\n')
        asm_path = os.path.join(self.work, 'compile_check.asm')

        def fake_fcc(cmd, timeout=None, cwd=None, env=None):
            with open(asm_path, 'w') as fh:
                fh.write('\t.SECTION\tINIT, DATA, ALIGN=4\nLI_1:\n\t.DATAB.W 1, 7\n\t.SECTION\tCODE, CODE, ALIGN=2\n_baz:\n\tRET\n\t.END\n')
            return 0, ''

        fake_tl = mock.MagicMock(stdout='', returncode=0)
        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'WORK', self.work), \
             mock.patch.object(dh, '_git_head_source', return_value='void baz(void) {}\n'), \
             mock.patch.object(dh, 'sh', side_effect=fake_fcc), \
             mock.patch.object(dh.subprocess, 'run', return_value=fake_tl):
            out_asm = s.t_compile('baz')
        self.assertIn('COMPILE FAILED', out_asm)
        self.assertIn('DATA/INIT', out_asm)
        self.assertIn('0x10A4xxxx', out_asm)

        # .SECTION CONST, CONST compiles cleanly
        def fake_fcc_const(cmd, timeout=None, cwd=None, env=None):
            with open(asm_path, 'w') as fh:
                fh.write('\t.SECTION\tCONST, CONST, ALIGN=4\nLI_1:\n\t.DATAB.W 1, 7\n\t.SECTION\tCODE, CODE, ALIGN=2\n_baz:\n\tRET\n\t.END\n')
            return 0, ''

        with mock.patch.object(dh, 'ROOT', self.root), \
             mock.patch.object(dh, 'WORK', self.work), \
             mock.patch.object(dh, '_git_head_source', return_value='void baz(void) {}\n'), \
             mock.patch.object(dh, 'sh', side_effect=fake_fcc_const), \
             mock.patch.object(dh.subprocess, 'run', return_value=fake_tl):
            out_const = s.t_compile('baz')
        self.assertEqual(out_const, 'compiles')

    def test_guidance_warns_against_writable_globals(self):
        g = dh.guidance()
        self.assertIn('0x10A4xxxx', g)
        self.assertIn('static const', g)


class TestAddedGuards(unittest.TestCase):
    """submit refuses a test the stock function does not make (run 25: a NULL-vtable guard around the
    post-MENU crash in invoke_virtual_then_call_helper_10494188, whose stock code has no branch at all)"""
    HDR = '/* @k10d invoke_virtual_then_call_helper_10494188 @ 0x10494188\n * @end */\n'
    BODY = 'uint32_t f(int a, int b)\n{\n  %s\n  return 1;\n}\n'

    def test_c_tests_ignore_comments_and_strings(self):
        self.assertEqual(dh.c_tests('/* if (x) */ "a && b" x = y;'), 0)
        self.assertEqual(dh.c_tests('if (a && b) x = c ? 1 : 2;'), 3)

    def test_guard_where_stock_has_no_branch_is_refused(self):
        before = self.HDR + self.BODY % 'g(b);'
        after = self.HDR + self.BODY % 'if (b != 0) g(b);'
        self.assertIn('adds a test', dh.added_guards('x.c', before, after))

    def test_unchanged_test_count_passes(self):
        src = self.HDR + self.BODY % 'g(b);'
        self.assertEqual(dh.added_guards('x.c', src, src), '')

    def test_test_within_stocks_branches_passes(self):
        # set_flag_and_store_byte_1041b406 has one conditional branch in stock: a split by param_2 is faithful
        hdr = '/* @k10d set_flag_and_store_byte_1041b406 @ 0x1041b406\n * @end */\n'
        before = hdr + self.BODY % 'g(1);'
        after = hdr + self.BODY % 'if (b != 0) g(0x10); else g(2);'
        self.assertEqual(dh.added_guards('x.c', before, after), '')


class TestCandCenter(unittest.TestCase):
    """_pairs centres the candidate window on the matching MOMENT (screen anchors), not the same index"""
    def _sess(self, anch):
        s = dh.Session.__new__(dh.Session); s._anch = anch; s._cics = {}
        return s

    def _calls(self, ics):
        return [('f', 0, (ic,), 0, 0) for ic in ics]

    def test_maps_between_screens(self):
        # stock screens at 1000 and 2000, candidate's at 800 and 1800: stock ic 1500 <-> candidate ic 1300
        sess = self._sess([(0, 0), (1000, 800), (2000, 1800)])
        s = self._calls(range(0, 3000, 10))            # stock call k at ic 10k
        c = self._calls(range(0, 3000, 10))
        self.assertEqual(sess._cand_center('t2', s, c, 150), 130)

    def test_no_anchors_keeps_index(self):
        sess = self._sess([(0, 0)])
        s = self._calls(range(0, 1000, 10)); c = self._calls(range(0, 1000, 7))
        self.assertEqual(sess._cand_center('t2', s, c, 42), 42)



class TestNotACodeBug(unittest.TestCase):
    def _state(self):
        return dict(case=dict(step=0, screen_sig=[3, 0], script=['idle=1:mark'], diff='', contexts=[]),
                    prior='', att=0, submitted=dict(no_code='timing', class_id='NOT-CODE', summary='', evidence='e'),
                    touched=[], sc={})

    def test_confirmed_when_stock_differs_from_itself_at_or_before_the_screen(self):
        st = self._state()
        with mock.patch.object(dh, 'stock_frames', return_value=('/ref', {})), \
             mock.patch.object(dh, 'run_scenario', return_value={}), \
             mock.patch('frames.load', side_effect=lambda d: [(0, 0, 'a'), (1, 0, 'b'), (2, 0, 'c' if d == '/ref' else 'X')]), \
             mock.patch.object(dh, 'case_memory_save'), \
             mock.patch.dict(os.environ, {'FRN_SKIP_SCREENS': '11'}):
            self.assertTrue(dh.judge(st, ['idle=1:mark'], mock.MagicMock()))
            self.assertEqual(os.environ['FRN_SKIP_SCREENS'], '11,3')
        self.assertIn('NOT A CODE BUG (timing), verified', st['prior'])

    def test_refused_when_stock_is_stable(self):
        st = self._state()
        with mock.patch.object(dh, 'stock_frames', return_value=('/ref', {})), \
             mock.patch.object(dh, 'run_scenario', return_value={}), \
             mock.patch('frames.load', side_effect=lambda d: [(0, 0, 'a'), (1, 0, 'b'), (2, 0, 'c'), (3, 0, 'd')]), \
             mock.patch.object(dh, 'build') as b:
            self.assertFalse(dh.judge(st, ['idle=1:mark'], mock.MagicMock()))
            b.assert_not_called()
        self.assertIn('REFUSED', st['prior'])

    def test_tool_refuses_with_edits_and_unknown_kinds(self):
        s = dh.Session.__new__(dh.Session); s.touched = {'cpu/src/x/y.c'}; s.submitted = None
        with mock.patch.object(dh.Session, '_has_net_diff', return_value=True):
            self.assertTrue(s.t_not_a_code_bug('timing', 'e').startswith('NOT SUBMITTED'))
        self.assertTrue(s.t_not_a_code_bug('cosmic rays', 'e').startswith('NOT ACCEPTED'))
        s.touched = set()
        self.assertIn('NOT A CODE BUG', s.t_not_a_code_bug('timing', 'e'))
        self.assertEqual(s.submitted['no_code'], 'timing')


class TestTraceProgress(unittest.TestCase):
    """judge accepts an unchanged screen only when the case's lead task moved later and nothing regressed"""
    ORIG = ('t10: stock 1950 calls, cand 1949 calls, first divergence at call #56\n'
            't21: stock 1914 calls, cand 1185 calls, first divergence at call #399\n')

    def _tp(self, after):
        state = {'case': {'contexts': ['t10'], 'diff': self.ORIG}}
        with mock.patch.object(dh, 'case_for_step', return_value={'diff': after}):
            return dh.trace_progress(state, [], 5)

    def test_lead_moved_later_is_progress(self):
        self.assertIn('t10', self._tp(self.ORIG.replace('#56', '#1271')))

    def test_lead_matches_stock_is_progress(self):
        self.assertIn('t10', self._tp('t10: 1950 calls identical\n' + self.ORIG.splitlines(True)[1]))

    def test_only_other_task_moved_is_not(self):
        self.assertEqual(self._tp(self.ORIG.replace('#399', '#500')), '')

    def test_regression_elsewhere_blocks(self):
        self.assertEqual(self._tp(self.ORIG.replace('#56', '#1271').replace('#399', '#100')), '')

    def test_unchanged_is_not(self):
        self.assertEqual(self._tp(self.ORIG), '')

class TestNoOpEdit(unittest.TestCase):
    """try_fix must stop early when the edit compiles to the same machine code, and only then"""
    MAP = ('  10900000(ABS)  Addr.  CODE  _foo\n'
           '  10900010(ABS)  Addr.  CODE  _bar\n')

    def _run(self, new_foo):
        d = tempfile.mkdtemp()
        bin_ = os.path.join(d, 'c.BIN'); map_ = os.path.join(d, 'f.map')
        img = bytearray(0x900020); img[0x900000:0x900010] = b'\x11' * 16; img[0x900010:0x900020] = b'\x22' * 16
        open(bin_, 'wb').write(img); open(map_, 'w').write(self.MAP)
        os.utime(bin_, (1, 1))

        def fake_build():
            im = bytearray(open(bin_, 'rb').read()); im[0x900000:0x900010] = new_foo
            open(bin_, 'wb').write(im)
            return True, [], ''
        s = dh.Session({'stock': 'x.etr', 'cand': 'y.etr', 'script': []})
        s.touched = {'cpu/src/000_x/foo.c'}
        with mock.patch.object(dh, 'CAND_BIN', bin_), mock.patch.object(dh, 'MAP_LIVE', map_), \
             mock.patch.object(dh, 'build', fake_build), \
             mock.patch.object(dh, 'run_scenario', side_effect=RuntimeError('ran the scenario')):
            try:
                return s.t_try_fix()
            except RuntimeError as e:
                return str(e)

    def test_identical_code_is_refused_without_a_run(self):
        out = self._run(b'\x11' * 16)
        self.assertIn('NO EFFECT -- NOT RUN', out)
        self.assertIn('foo', out)

    def test_changed_code_goes_on_to_the_run(self):
        self.assertEqual(self._run(b'\x33' * 16), 'ran the scenario')

    def test_header_edit_is_not_judged(self):
        self.assertIsNone(dh.touched_code({'cpu/include/funcs.h'}))


class TestKeepSideFix(unittest.TestCase):
    """keep_side_fix refuses anything that is not one stock-backed file, before building anything"""
    def _s(self, changed):
        s = dh.Session({'stock': 'x', 'cand': 'y', 'script': []})
        s.touched = set(changed)
        return s

    def test_more_than_one_changed_file_is_refused(self):
        s = self._s(['cpu/src/u/a.c', 'cpu/src/u/b.c'])
        with mock.patch.object(dh, 'src_path', lambda f: os.path.join(dh.ROOT, 'cpu/src/u/a.c')), \
             mock.patch.object(dh, 'sh', lambda *a, **k: (1, '')), \
             mock.patch.object(dh, 'build', side_effect=AssertionError('built')):
            out = s.t_keep_side_fix('a', 'x', 'stock 0x10481580: ...')
        self.assertIn('NOT KEPT', out); self.assertIn('only changed file', out)

    def test_evidence_without_stock_addresses_is_refused(self):
        s = self._s(['cpu/src/u/a.c'])
        with mock.patch.object(dh, 'src_path', lambda f: os.path.join(dh.ROOT, 'cpu/src/u/a.c')), \
             mock.patch.object(dh, 'sh', lambda *a, **k: (1, '')), \
             mock.patch.object(dh, 'build', side_effect=AssertionError('built')):
            out = s.t_keep_side_fix('a', 'x', 'trust me')
        self.assertIn('NOT KEPT', out); self.assertIn('stock instructions', out)


if __name__ == '__main__':
    unittest.main()
