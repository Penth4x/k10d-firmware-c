"""k10d_tree.py -- which source tree the checkers run on.

K10D_TREE=cpu (default): the main CPU's C (cpu/src, cpu/include) against data/stock_functions.tsv.
K10D_TREE=companion: the companion CPU's C (companion/src, companion/include) against
data/companion_functions.tsv, and frdis decodes the companion flash (VA 0xC0000 = image 0x800000).

Import this BEFORE loading frdis: frdis reads K10D_BASE when it is loaded.
"""
import os

TREE = os.environ.get('K10D_TREE', 'cpu')
if TREE not in ('cpu', 'companion'):
    raise SystemExit("K10D_TREE must be 'cpu' or 'companion', not %r" % TREE)
FUNCS_TSV = 'companion_functions.tsv' if TREE == 'companion' else 'stock_functions.tsv'
if TREE == 'companion':
    os.environ.setdefault('K10D_BASE', '-0x740000')
