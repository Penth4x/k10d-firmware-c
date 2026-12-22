/* ---------------------------------------------------------------------------
 * prime_isp_sub_27a8_driver.h — PRIME RAW Lossless Codec 0x40090000 Driver (18 fns)
 *
 * PrimeIspSub27a8Driver (cls_105a27a8, 0x10 B, inherits IrqSourceDriverBase;
 * primary vtable 0x105a27a8, secondary vtable 0x105a27d8, svc 0xca).
 * Controls MMIO block 0x40090000..0x40090034 (RAW DPCM/Huffman codec).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_ISP_SUB_27A8_DRIVER_H
#define K10D_PRIME_ISP_SUB_27A8_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeIspSub27a8Driver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a27a8 / 0x105a27d8 */
} PrimeIspSub27a8Driver;
_Static_assert(sizeof(PrimeIspSub27a8Driver) == 0x10, "PrimeIspSub27a8Driver size");
_Static_assert(offsetof(PrimeIspSub27a8Driver, base) == 0x00, "PrimeIspSub27a8Driver.base");

PrimeIspSub27a8Driver *prime_isp_sub27a8_new(PrimeIspSub27a8Driver *self);
void     prime_isp_sub27a8_delete(PrimeIspSub27a8Driver *self, uint32_t flags);
uint32_t prime_isp_sub27a8_vslot2_ok(void);
uint32_t prime_isp_sub27a8_vslot3_ok(void);
uint32_t prime_isp_sub27a8_vslot4_noop(uint32_t self_raw);
void     prime_isp_sub27a8_dispatch_irq(PrimeIspSub27a8Driver *self, uint32_t irq_arg);

void     prime_isp_sub27a8_set_reset(PrimeIspSub27a8Driver *self, int assert_rst);
void     prime_isp_sub27a8_set_mode_bits(PrimeIspSub27a8Driver *self, int16_t mode);
void     prime_isp_sub27a8_set_direction(PrimeIspSub27a8Driver *self, int decode);
uint32_t prime_isp_sub27a8_get_status(PrimeIspSub27a8Driver *self);
void     prime_isp_sub27a8_set_width(PrimeIspSub27a8Driver *self, uint16_t width);
void     prime_isp_sub27a8_set_height(PrimeIspSub27a8Driver *self, uint16_t height);
void     prime_isp_sub27a8_set_src_addr(PrimeIspSub27a8Driver *self, uint32_t addr);
void     prime_isp_sub27a8_set_dst_addr(PrimeIspSub27a8Driver *self, uint32_t addr);
void     prime_isp_sub27a8_set_table_cfg(PrimeIspSub27a8Driver *self, uint16_t cfg);
void     prime_isp_sub27a8_set_huff_table(PrimeIspSub27a8Driver *self, const int16_t *entries);
void     prime_isp_sub27a8_set_max_bytes(PrimeIspSub27a8Driver *self, uint32_t max_bytes);
uint32_t prime_isp_sub27a8_get_out_bytes(PrimeIspSub27a8Driver *self);

#endif /* K10D_PRIME_ISP_SUB_27A8_DRIVER_H */
