/* ---------------------------------------------------------------------------
 * prime_imgp_a_driver.h — PRIME Image Processor Engine A Driver (22 functions)
 *
 * PrimeImgpADriver (cls_105a2a34, 0x10 B, inherits IrqSourceDriverBase;
 * primary vtable 0x105a2a34, secondary vtable 0x105a2a64, svc 0xbd).
 * Controls MMIO registers 0x40060080..0x4006009c and 0x40060400 table base.
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_IMGP_A_DRIVER_H
#define K10D_PRIME_IMGP_A_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeImgpADriver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a2a34 / 0x105a2a64 */
} PrimeImgpADriver;
_Static_assert(sizeof(PrimeImgpADriver) == 0x10, "PrimeImgpADriver size");
_Static_assert(offsetof(PrimeImgpADriver, base) == 0x00, "PrimeImgpADriver.base");

PrimeImgpADriver *prime_imgp_a_new(PrimeImgpADriver *self);
void     prime_imgp_a_delete(PrimeImgpADriver *self, uint32_t flags);
uint32_t prime_imgp_a_vslot2_ok(void);
uint32_t prime_imgp_a_vslot3_ok(void);
uint32_t prime_imgp_a_vslot4_noop(uint32_t self_raw);
void     prime_imgp_a_dispatch_irq(PrimeImgpADriver *self, uint32_t irq_arg);

PrimeImgpADriver *prime_imgp_a_start(PrimeImgpADriver *self, int run);
void     prime_imgp_a_set_op_mode(PrimeImgpADriver *self, uint16_t mode_bits);
void     prime_imgp_a_set_ctrl_low(PrimeImgpADriver *self, uint16_t val);
void     prime_imgp_a_set_f82_hi(PrimeImgpADriver *self, uint16_t val);
void     prime_imgp_a_set_f82_lo(PrimeImgpADriver *self, uint16_t val);
void     prime_imgp_a_set_w84(PrimeImgpADriver *self, uint32_t val);
void     prime_imgp_a_set_w88(PrimeImgpADriver *self, uint32_t val);
void     prime_imgp_a_set_stride0(PrimeImgpADriver *self, uint16_t stride);
void     prime_imgp_a_set_stride1(PrimeImgpADriver *self, uint16_t stride);
void     prime_imgp_a_set_size0(PrimeImgpADriver *self, uint16_t width);
void     prime_imgp_a_set_size1(PrimeImgpADriver *self, uint16_t height);
void     prime_imgp_a_set_addr0(PrimeImgpADriver *self, uint32_t addr);
void     prime_imgp_a_set_addr1(PrimeImgpADriver *self, uint32_t addr);
void     prime_imgp_a_set_opt(PrimeImgpADriver *self, int enable);
uint8_t  prime_imgp_a_get_opt(PrimeImgpADriver *self);
uint32_t prime_imgp_a_get_lut_base(PrimeImgpADriver *self);

#endif /* K10D_PRIME_IMGP_A_DRIVER_H */
