/* ---------------------------------------------------------------------------
 * prime_isp_sub_28b4_driver.h — PrimeIspSub28b4Driver (cls_105a28b4, 0x14 B, 36 methods)
 *
 * PRIME ISP Sub-Engine 28b4 hardware driver (instantiated at MMIO bases
 * 0x40020000 and 0x400f0000). Subclass of IrqSourceDriverBase with a single
 * 32-bit MMIO register base pointer at +0x10.
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_ISP_SUB_28B4_DRIVER_H
#define K10D_PRIME_ISP_SUB_28B4_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeIspSub28b4Driver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a28b4 / 0x105a28e4 */
    uintptr_t           regs; /* +0x10: MMIO base (0 in ctor; 0x40020000 or 0x400f0000) */
} PrimeIspSub28b4Driver;

_Static_assert(sizeof(PrimeIspSub28b4Driver) == 0x14, "PrimeIspSub28b4Driver size");
_Static_assert(offsetof(PrimeIspSub28b4Driver, base) == 0x00, "PrimeIspSub28b4Driver.base");
_Static_assert(offsetof(PrimeIspSub28b4Driver, regs) == 0x10, "PrimeIspSub28b4Driver.regs");

/* Lifecycle & vtable slots */
PrimeIspSub28b4Driver *prime_isp_sub28b4_new(PrimeIspSub28b4Driver *self);
void     prime_isp_sub28b4_delete(PrimeIspSub28b4Driver *self, uint32_t flags);
uint32_t prime_isp_sub28b4_vslot2_ret1(void);
uint32_t prime_isp_sub28b4_vslot3_stop_if_running(PrimeIspSub28b4Driver *self);
uint32_t prime_isp_sub28b4_vslot_noop_10457828(uint32_t self_raw);
void     prime_isp_sub28b4_handle_irq(PrimeIspSub28b4Driver *self, uint32_t arg);

/* Control register (+0x00) */
void     prime_isp_sub28b4_set_run(PrimeIspSub28b4Driver *self, int32_t enable);
bool     prime_isp_sub28b4_is_running(PrimeIspSub28b4Driver *self);
void     prime_isp_sub28b4_set_mode_bits(PrimeIspSub28b4Driver *self, uint16_t mode_bits);
void     prime_isp_sub28b4_set_ctrl_bit5(PrimeIspSub28b4Driver *self, int32_t enable);
void     prime_isp_sub28b4_set_ctrl_bit3(PrimeIspSub28b4Driver *self, int32_t enable);

/* Geometry & timing registers (+0x02..+0x0c) */
void     prime_isp_sub28b4_set_reg_02(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_04(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_06(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_08(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_0a(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_0c(PrimeIspSub28b4Driver *self, uint16_t val);

/* Channel mode register (+0x16, 4 nibbles) */
void     prime_isp_sub28b4_set_ch0_mode_16(PrimeIspSub28b4Driver *self, int32_t enable, uint16_t mode);
void     prime_isp_sub28b4_set_ch1_mode_16(PrimeIspSub28b4Driver *self, int32_t enable, uint16_t mode);
void     prime_isp_sub28b4_set_ch2_mode_16(PrimeIspSub28b4Driver *self, int32_t enable, uint16_t mode);
void     prime_isp_sub28b4_set_ch3_mode_16(PrimeIspSub28b4Driver *self, int32_t enable, uint16_t mode);

/* Filter / gain / offset registers (+0x20..+0x58) */
void     prime_isp_sub28b4_set_reg_20(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_22(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_24(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_26(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_reg_28(PrimeIspSub28b4Driver *self, uint16_t val);
void     prime_isp_sub28b4_set_pair_30(PrimeIspSub28b4Driver *self, uint16_t v0, uint16_t v1);
void     prime_isp_sub28b4_set_pair_34(PrimeIspSub28b4Driver *self, uint16_t v0, uint16_t v1);
void     prime_isp_sub28b4_set_matrix_16(PrimeIspSub28b4Driver *self, const uint16_t *coeffs);
void     prime_isp_sub28b4_set_matrix_12(PrimeIspSub28b4Driver *self, const uint16_t *coeffs);
void     prime_isp_sub28b4_set_matrix_9(PrimeIspSub28b4Driver *self, const uint16_t *coeffs);
void     prime_isp_sub28b4_set_reg_58(PrimeIspSub28b4Driver *self, uint16_t val);

/* LUT bank address accessors (regs + 0x400 / 0x500 / 0x600 / 0x700) */
uintptr_t prime_isp_sub28b4_lut_addr_400(PrimeIspSub28b4Driver *self);
uintptr_t prime_isp_sub28b4_lut_addr_500(PrimeIspSub28b4Driver *self);
uintptr_t prime_isp_sub28b4_lut_addr_600(PrimeIspSub28b4Driver *self);
uintptr_t prime_isp_sub28b4_lut_addr_700(PrimeIspSub28b4Driver *self);

#endif /* K10D_PRIME_ISP_SUB_28B4_DRIVER_H */
