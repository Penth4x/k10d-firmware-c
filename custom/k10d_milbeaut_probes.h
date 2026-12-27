#ifndef K10D_MILBEAUT_PROBES_H
#define K10D_MILBEAUT_PROBES_H

#include <stddef.h>

/* Built-in Real-Silicon Milbeaut M-4 Hardware Truth Probes (read-only to NOR/EEPROM,
 * 16-byte-aligned Pool 0 SDRAM scratch, exact stock MMIO widths, ICR save/restore):
 *
 *   1. k10d_probe_400a():   Dormant 0x400A0000 8x8 2D-DCT spectral filter/denoiser engine
 *                           (P1_IDENTITY, P2_HALF_AC, P3_STOCK_ROM, P4_THR32_CORING,
 *                            plus writes exact 4096 B raw input+output to C:\DCTPROBE.BIN).
 *   2. k10d_probe_rescon(): RESCON0 (0x40020000) & RESCON1 (0x400F0000) 4x4 matrix signedness,
 *                           M*LUT(x) vs LUT(M*x) order, and dual-unit concurrency.
 *   3. k10d_probe_b2y():    B2Y (0x40100000) YNR/Edge/Gamma/12-sector register readback audit.
 */
int k10d_probe_400a(char *out_buf, size_t out_cap);
int k10d_probe_rescon(char *out_buf, size_t out_cap);
int k10d_probe_b2y(char *out_buf, size_t out_cap);
int k10d_bench_prime(char *out_buf, size_t out_cap);

#endif /* K10D_MILBEAUT_PROBES_H */
