/* ---------------------------------------------------------------------------
 * prime_isp_sub_20cc_driver.h — PRIME IMGP Master Control/Arbiter Driver (13 fns)
 *
 * PrimeIspSub20ccDriver (cls_105a20cc, 0x10 B, inherits IrqSourceDriverBase;
 * primary vtable 0x105a20cc, secondary vtable 0x105a20fc, svc 0xbc).
 * Controls MMIO block 0x40060000..0x4006002c (master reset/enable + 35 arbiter
 * nibble slots 0..0x22).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_ISP_SUB_20CC_DRIVER_H
#define K10D_PRIME_ISP_SUB_20CC_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeIspSub20ccDriver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a20cc / 0x105a20fc */
} PrimeIspSub20ccDriver;
_Static_assert(sizeof(PrimeIspSub20ccDriver) == 0x10, "PrimeIspSub20ccDriver size");
_Static_assert(offsetof(PrimeIspSub20ccDriver, base) == 0x00, "PrimeIspSub20ccDriver.base");

PrimeIspSub20ccDriver *prime_isp_sub20cc_new(PrimeIspSub20ccDriver *self);
void     prime_isp_sub20cc_delete(PrimeIspSub20ccDriver *self, uint32_t flags);
uint32_t prime_isp_sub20cc_vslot2_ok(void);
uint32_t prime_isp_sub20cc_vslot3_start(PrimeIspSub20ccDriver *self);
uint32_t prime_isp_sub20cc_vslot4_noop(uint32_t self_raw);
void     prime_isp_sub20cc_dispatch_irq(PrimeIspSub20ccDriver *self, uint32_t irq_arg);

void prime_isp_sub20cc_set_master_rst(PrimeIspSub20ccDriver *self, int assert_rst);
bool prime_isp_sub20cc_is_master_rst(void);
void prime_isp_sub20cc_set_ctrl_bit6(PrimeIspSub20ccDriver *self, int enable);
bool prime_isp_sub20cc_get_ctrl_bit6(PrimeIspSub20ccDriver *self);
void prime_isp_sub20cc_set_arb_slot(PrimeIspSub20ccDriver *self, uint32_t slot, uint32_t val);
int  prime_isp_sub20cc_get_arb_2a_hi(void);
void prime_isp_sub20cc_set_arb_mask(PrimeIspSub20ccDriver *self, uint16_t mask);

#endif /* K10D_PRIME_ISP_SUB_20CC_DRIVER_H */
