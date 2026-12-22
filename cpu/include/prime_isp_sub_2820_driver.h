/* ---------------------------------------------------------------------------
 * prime_isp_sub_2820_driver.h — PRIME ISP Sub-Block 0x1000 Driver (20 fns)
 *
 * PrimeIspSub2820Driver (cls_105a2820, 0x14 B, inherits IrqSourceDriverBase;
 * primary vtable 0x105a2820, secondary vtable 0x105a2850).
 * Instantiated twice by CameraHwSubsystemMgr:
 *   - svc 0xc3 @ regs = 0x40020000 (+0x1000..+0x1036)
 *   - svc 0xc5 @ regs = 0x400f0000 (+0x1000..+0x1036)
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_ISP_SUB_2820_DRIVER_H
#define K10D_PRIME_ISP_SUB_2820_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeIspSub2820Driver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a2820 / 0x105a2850 */
    uintptr_t           regs; /* +0x10: MMIO base (0x40020000 or 0x400f0000) */
} PrimeIspSub2820Driver;
_Static_assert(sizeof(PrimeIspSub2820Driver) == 0x14, "PrimeIspSub2820Driver size");
_Static_assert(offsetof(PrimeIspSub2820Driver, base) == 0x00, "PrimeIspSub2820Driver.base");
_Static_assert(offsetof(PrimeIspSub2820Driver, regs) == 0x10, "PrimeIspSub2820Driver.regs");

PrimeIspSub2820Driver *prime_isp_sub2820_new(PrimeIspSub2820Driver *self);
void     prime_isp_sub2820_delete(PrimeIspSub2820Driver *self, uint32_t flags);
uint32_t prime_isp_sub2820_vslot2_ok(void);
uint32_t prime_isp_sub2820_vslot3_ok(void);
uint32_t prime_isp_sub2820_vslot4_noop(uint32_t self_raw);
void     prime_isp_sub2820_dispatch_irq(PrimeIspSub2820Driver *self, uint32_t irq_arg);

void prime_isp_sub2820_set_run(PrimeIspSub2820Driver *self, int enable);
void prime_isp_sub2820_set_mode_bits(PrimeIspSub2820Driver *self, uint16_t mode_bits);
void prime_isp_sub2820_set_ctrl_bit0(PrimeIspSub2820Driver *self, int enable);
void prime_isp_sub2820_set_plane_sel(PrimeIspSub2820Driver *self, uint16_t p3, uint16_t p2, uint16_t p1, uint16_t p0);
void prime_isp_sub2820_set_addr0_lo(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr1_lo(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr2_lo(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr3_lo(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr0_hi(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr1_hi(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr2_hi(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_addr3_hi(PrimeIspSub2820Driver *self, uint32_t addr);
void prime_isp_sub2820_set_stride_dim0(PrimeIspSub2820Driver *self, uint16_t stride, uint16_t dim);
void prime_isp_sub2820_set_stride_dim1(PrimeIspSub2820Driver *self, uint16_t stride, uint16_t dim);

#endif /* K10D_PRIME_ISP_SUB_2820_DRIVER_H */
