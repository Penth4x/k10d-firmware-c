#ifndef K10D_CORE_BENCH_H
#define K10D_CORE_BENCH_H

#include <stdint.h>

#ifdef K10D_CORE_BENCH
/* Run Milbeaut M-4 (FR60) cached-ROM core benchmark suite (Sections A..G).
 *   filter:   NULL or "all", or prefix ("A", "B", "C", "D", "E", "F", "G")
 *   sd_path:  optional SD output CSV path (e.g. "C:\\BENCH.CSV"), NULL = USB CDC only
 *   scale_div: 1 for full silicon 200-600ms precision; >=100 for fast QEMU certification
 * Returns number of CSV rows emitted (>= 0). */
int k10d_core_bench_run(const char *filter, const char *sd_path, uint32_t scale_div);
const char *k10d_core_bench_get_csv(uint32_t *len_out);
#endif

#endif /* K10D_CORE_BENCH_H */
