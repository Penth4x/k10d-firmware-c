/* ---------------------------------------------------------------------------
 * prime_isp_sub_2524_driver.h — PRIME ISP Sub-Block 0x400e0000 Driver (23 fns)
 *
 * PrimeIspSub2524Driver (cls_105a2524, 0x10 B, inherits IrqSourceDriverBase;
 * primary vtable 0x105a2524, secondary vtable 0x105a2554, svc 0xc9).
 * Controls MMIO block 0x400e0000..0x400e0012 (4-channel status/value readout).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_ISP_SUB_2524_DRIVER_H
#define K10D_PRIME_ISP_SUB_2524_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeIspSub2524Driver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a2524 / 0x105a2554 */
} PrimeIspSub2524Driver;
_Static_assert(sizeof(PrimeIspSub2524Driver) == 0x10, "PrimeIspSub2524Driver size");
_Static_assert(offsetof(PrimeIspSub2524Driver, base) == 0x00, "PrimeIspSub2524Driver.base");

PrimeIspSub2524Driver *prime_isp_sub2524_new(PrimeIspSub2524Driver *self);
void     prime_isp_sub2524_delete(PrimeIspSub2524Driver *self, uint32_t flags);
uint32_t prime_isp_sub2524_vslot2_ok(void);
uint32_t prime_isp_sub2524_vslot3_ok(void);
uint32_t prime_isp_sub2524_vslot4_noop(uint32_t self_raw);
void     prime_isp_sub2524_dispatch_irq(PrimeIspSub2524Driver *self, uint32_t irq_arg);

void     prime_isp_sub2524_set_reset(PrimeIspSub2524Driver *self, int assert_rst);
void     prime_isp_sub2524_set_mode_bits(PrimeIspSub2524Driver *self, int16_t mode);
void     prime_isp_sub2524_set_ctrl_bit8_inv(PrimeIspSub2524Driver *self, int clear_bit);
void     prime_isp_sub2524_set_ctrl_bit1_inv(PrimeIspSub2524Driver *self, int clear_bit);
void     prime_isp_sub2524_set_ctrl_bit0_inv(PrimeIspSub2524Driver *self, int clear_bit);

int      prime_isp_sub2524_get_stat0_hi(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_stat0_lo(PrimeIspSub2524Driver *self);
int      prime_isp_sub2524_get_stat1_hi(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_stat1_lo(PrimeIspSub2524Driver *self);
int      prime_isp_sub2524_get_stat2_hi(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_stat2_lo(PrimeIspSub2524Driver *self);
int      prime_isp_sub2524_get_stat3_hi(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_stat3_lo(PrimeIspSub2524Driver *self);

uint16_t prime_isp_sub2524_get_val0(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_val1(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_val2(PrimeIspSub2524Driver *self);
uint16_t prime_isp_sub2524_get_val3(PrimeIspSub2524Driver *self);

#endif /* K10D_PRIME_ISP_SUB_2524_DRIVER_H */
