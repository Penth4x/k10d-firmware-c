/* ---------------------------------------------------------------------------
 * prime_imgp_c_driver.h — PrimeImgpCDriver (cls_105a22e4, 0x10 B, 28 methods)
 *
 * PRIME Image Processor Engine C hardware driver (MMIO 0x400600c0..0x400600fe).
 * Pure IrqSourceDriverBase subclass (primary vtable 0x105a22e4, secondary
 * IrqSourceSlot vtable 0x105a2314).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_IMGP_C_DRIVER_H
#define K10D_PRIME_IMGP_C_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeImgpCDriver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a22e4 / 0x105a2314 */
} PrimeImgpCDriver;

_Static_assert(sizeof(PrimeImgpCDriver) == 0x10, "PrimeImgpCDriver size");
_Static_assert(offsetof(PrimeImgpCDriver, base) == 0x00, "PrimeImgpCDriver.base");

/* Lifecycle & vtable slots */
PrimeImgpCDriver *prime_imgp_c_driver_new(PrimeImgpCDriver *self);
void     prime_imgp_c_driver_delete(PrimeImgpCDriver *self, uint32_t flags);
uint32_t prime_imgp_c_driver_vslot2_ret1(void);
uint32_t prime_imgp_c_driver_vslot3_ret1(void);
uint32_t prime_imgp_c_driver_vslot_noop_10451c28(uint32_t self_raw);
void     prime_imgp_c_driver_handle_irq(PrimeImgpCDriver *self, uint32_t arg);

/* Engine C MMIO control & geometry programming (0x400600c0..0x400600fe) */
void     prime_imgp_c_driver_set_run(PrimeImgpCDriver *self, int32_t enable);
void     prime_imgp_c_driver_set_mode_bits(PrimeImgpCDriver *self, uint16_t mode_bits);
void     prime_imgp_c_driver_set_reg_c2(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_reg_c4(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_reg_c6(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_reg_c8(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_reg_ca(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_addr_cc(PrimeImgpCDriver *self, uint32_t addr);
void     prime_imgp_c_driver_set_addr_d0(PrimeImgpCDriver *self, uint32_t addr);
void     prime_imgp_c_driver_set_addr_d4(PrimeImgpCDriver *self, uint32_t addr);
void     prime_imgp_c_driver_set_mode_d8(PrimeImgpCDriver *self, int32_t mode_idx);
void     prime_imgp_c_driver_set_reg_da(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_reg_e2(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_quad_da(PrimeImgpCDriver *self, uint16_t v0, uint16_t v1, uint16_t v2, uint16_t v3);
void     prime_imgp_c_driver_set_quad_e2(PrimeImgpCDriver *self, uint16_t v0, uint16_t v1, uint16_t v2, uint16_t v3);
void     prime_imgp_c_driver_set_reg_ea(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_reg_ec(PrimeImgpCDriver *self, uint16_t val);
void     prime_imgp_c_driver_set_flag_f0(PrimeImgpCDriver *self, int32_t enable);
void     prime_imgp_c_driver_set_flag_f2(PrimeImgpCDriver *self, int32_t enable);
uint16_t prime_imgp_c_driver_read_reg_f4(PrimeImgpCDriver *self);
uint16_t prime_imgp_c_driver_read_flag_f6(PrimeImgpCDriver *self);
void     prime_imgp_c_driver_set_coeffs_f8(PrimeImgpCDriver *self, const uint16_t *coeffs);

#endif /* K10D_PRIME_IMGP_C_DRIVER_H */
