/* ---------------------------------------------------------------------------
 * prime_isp_sub_2260_driver.h — PrimeIspSub2260Driver (cls_105a2260, 0x10 B, 6 methods)
 *
 * Service 200 (0xc8) Milbeaut M-4 PRIME ISP sub-block driver.
 * Inherits IrqSourceDriverBase (primary vtable 0x105a2260, secondary 0x105a2290).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_ISP_SUB_2260_DRIVER_H
#define K10D_PRIME_ISP_SUB_2260_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeIspSub2260Driver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a2260 / 0x105a2290 */
} PrimeIspSub2260Driver;

_Static_assert(sizeof(PrimeIspSub2260Driver) == 0x10, "PrimeIspSub2260Driver size");
_Static_assert(offsetof(PrimeIspSub2260Driver, base) == 0x00, "PrimeIspSub2260Driver.base");

PrimeIspSub2260Driver *prime_isp_sub2260_new(PrimeIspSub2260Driver *self);
void                   prime_isp_sub2260_delete(PrimeIspSub2260Driver *self, uint32_t flags);
uint32_t               prime_isp_sub2260_vslot2_ok(void);
uint32_t               prime_isp_sub2260_vslot3_ok(void);
uint32_t               prime_isp_sub2260_vslot4_noop(uint32_t self_raw);
void                   prime_isp_sub2260_on_irq(PrimeIspSub2260Driver *self, uint32_t irq_mask);

#endif /* K10D_PRIME_ISP_SUB_2260_DRIVER_H */
