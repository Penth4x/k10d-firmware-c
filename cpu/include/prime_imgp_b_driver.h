/* ---------------------------------------------------------------------------
 * prime_imgp_b_driver.h — PRIME Image Processor Engine B Driver (14 functions)
 *
 * PrimeImgpBDriver (cls_105a2928, 0x10 B, inherits IrqSourceDriverBase;
 * primary vtable 0x105a2928, secondary vtable 0x105a2958, svc 0xbe).
 * Controls MMIO registers 0x40060100..0x40060112 (2D rotate/transpose/flip).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_IMGP_B_DRIVER_H
#define K10D_PRIME_IMGP_B_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeImgpBDriver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a2928 / 0x105a2958 */
} PrimeImgpBDriver;
_Static_assert(sizeof(PrimeImgpBDriver) == 0x10, "PrimeImgpBDriver size");
_Static_assert(offsetof(PrimeImgpBDriver, base) == 0x00, "PrimeImgpBDriver.base");

PrimeImgpBDriver *prime_imgp_b_new(PrimeImgpBDriver *self);
void     prime_imgp_b_delete(PrimeImgpBDriver *self, uint32_t flags);
uint32_t prime_imgp_b_vslot2_ok(void);
uint32_t prime_imgp_b_vslot3_ok(void);
uint32_t prime_imgp_b_vslot4_noop(uint32_t self_raw);
void     prime_imgp_b_dispatch_irq(PrimeImgpBDriver *self, uint32_t irq_arg);

void prime_imgp_b_start(PrimeImgpBDriver *self, int run);
void prime_imgp_b_set_mode(PrimeImgpBDriver *self, uint16_t mode);
void prime_imgp_b_set_addr0(PrimeImgpBDriver *self, uint32_t addr);
void prime_imgp_b_set_addr1(PrimeImgpBDriver *self, uint32_t addr);
void prime_imgp_b_set_stride0(PrimeImgpBDriver *self, uint16_t stride);
void prime_imgp_b_set_stride1(PrimeImgpBDriver *self, uint16_t stride);
void prime_imgp_b_set_width(PrimeImgpBDriver *self, uint16_t width);
void prime_imgp_b_set_height(PrimeImgpBDriver *self, uint16_t height);

#endif /* K10D_PRIME_IMGP_B_DRIVER_H */
