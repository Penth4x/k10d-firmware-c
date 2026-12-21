/* ---------------------------------------------------------------------------
 * prime_b2y_lut_driver.h — PrimeB2yLutDriver (cls_105a2010, 0x14 B, 102 methods)
 *
 * Milbeaut PRIME 0x40100000..0x4010c000 Bayer-to-YCbCr & Color LUT/CCM controller.
 * Inherits IrqSourceDriverBase (0x10 B) + 4-byte embedded sub-object at +0x10.
 * --------------------------------------------------------------------------- */
#ifndef PRIME_B2Y_LUT_DRIVER_H
#define PRIME_B2Y_LUT_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"

typedef struct PrimeB2yLutDriver {
    IrqSourceDriverBase base;   /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
    uint32_t lut_sub_0x10;      /* +0x10..+0x13: embedded 4-byte sub-object handle */
} PrimeB2yLutDriver;

_Static_assert(offsetof(PrimeB2yLutDriver, base) == 0x00, "PrimeB2yLutDriver.base");
_Static_assert(offsetof(PrimeB2yLutDriver, base.base.service_id) == 0x00, "PrimeB2yLutDriver.service_id");
_Static_assert(offsetof(PrimeB2yLutDriver, base.base.vtable) == 0x04, "PrimeB2yLutDriver.vtable");
_Static_assert(offsetof(PrimeB2yLutDriver, base.irq_slot) == 0x08, "PrimeB2yLutDriver.irq_slot");
_Static_assert(offsetof(PrimeB2yLutDriver, base.irq_slot.vtable) == 0x08, "PrimeB2yLutDriver.irq_slot.vtable");
_Static_assert(offsetof(PrimeB2yLutDriver, lut_sub_0x10) == 0x10, "PrimeB2yLutDriver.lut_sub_0x10");
_Static_assert(sizeof(PrimeB2yLutDriver) == 0x14, "PrimeB2yLutDriver size");

PrimeB2yLutDriver *prime_b2y_lut_new(PrimeB2yLutDriver *self);
void prime_b2y_lut_delete(PrimeB2yLutDriver *self, uint flags);
uint32_t prime_b2y_lut_init_noop(void);
uint32_t prime_b2y_lut_start_noop(void);
uint32_t prime_b2y_lut_shutdown_noop(uint32_t param_1);
void prime_b2y_lut_dispatch_irq(PrimeB2yLutDriver *self, uint32_t irq_arg);
void prime_b2y_lut_set_reg_0000(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0002(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0002_2(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0100(uint32_t param_1,ushort param_2,int param_3);
void prime_b2y_lut_set_reg_0102(uint32_t param_1,ushort param_2,int param_3);
void prime_b2y_lut_set_reg_0104(uint32_t param_1,ushort param_2,int param_3);
void prime_b2y_lut_set_reg_0106(uint32_t param_1,ushort param_2,int param_3);
void prime_b2y_lut_set_reg_0140(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0142(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0144(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0146(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0300(uint32_t param_1,uint16_t param_2,short param_3,ushort param_4,short param_5, ushort param_6);
void prime_b2y_lut_set_ccm_ctrl(uint32_t param_1,uint16_t param_2);
void prime_b2y_lut_set_ccm_matrix(uint32_t param_1,ushort *param_2);
void prime_b2y_lut_set_reg_0700(uint32_t param_1,short param_2,ushort param_3);
void prime_b2y_lut_set_reg_0800(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0800_2(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0802(uint32_t param_1,ushort *param_2);
void prime_b2y_lut_set_reg_080e(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_080e_2(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0900(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0900_2(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0900_3(uint32_t param_1,ushort *param_2);
void prime_b2y_lut_set_reg_0a00(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0a00_2(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0a00_3(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0a02(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0a04(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0a06(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_chroma_enable(uint32_t param_1,int param_2);
void prime_b2y_lut_set_chroma_matrix(uint32_t param_1,ushort *param_2);
void prime_b2y_lut_set_reg_0d00(uint32_t reserved, int enable_bit15);
void prime_b2y_lut_set_reg_0d00_2(uint32_t unused_reg, short shifted_field, ushort low_field);
void prime_b2y_lut_set_reg_0d02(uint32_t unused_base, ushort *src_a, ushort *src_b);
void prime_b2y_lut_set_reg_0e00(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0e00_2(uint32_t param_1,ushort param_2);
volatile void * prime_b2y_lut_set_reg_3000(uint32_t param_x0);
volatile void * prime_b2y_lut_set_reg_4000(uint32_t param_x0);
volatile void * prime_b2y_lut_set_reg_5000(uint32_t param_x0);
volatile void * prime_b2y_lut_set_reg_b000(uint32_t param_x0);
volatile void * prime_b2y_lut_set_reg_c000(uint32_t param_x0);
void prime_b2y_lut_set_reg_0200(uint32_t param_1,short param_2);
void prime_b2y_lut_set_reg_0200_2(uint32_t param_1,short param_2);
void prime_b2y_lut_set_reg_0200_3(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0200_4(uint32_t param_1,short param_2);
void prime_b2y_lut_set_reg_0202(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0206(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0208(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0204(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_020a(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_020e(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0210(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_020c(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0212(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0214(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0218(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_021a(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0216(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0500(uint32_t param_1,ushort *param_2);
void prime_b2y_lut_set_reg_0520(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5);
void prime_b2y_lut_set_reg_0528(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5);
void prime_b2y_lut_set_reg_0530(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5);
void prime_b2y_lut_set_reg_0538(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5);
void prime_b2y_lut_set_reg_0540(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6);
void prime_b2y_lut_set_reg_0544(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6);
void prime_b2y_lut_set_reg_0548(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6);
void prime_b2y_lut_set_reg_054c(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6);
void prime_b2y_lut_set_reg_0560(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0580(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_05a0(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_05c0(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_05e0(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0600(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0620(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0640(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0660(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0680(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_06a0(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_06c0(uint32_t param_1,ushort *param_2,ushort *param_3);
void prime_b2y_lut_set_reg_0c00(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c04(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c04_2(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0c04_3(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0c04_4(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0c06(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c06_2(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c06_3(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0c06_4(uint32_t param_1,ushort param_2);
void prime_b2y_lut_set_reg_0c06_5(uint32_t param_1,ushort param_2);
volatile void * prime_b2y_lut_set_reg_6000(uint32_t param_x0);
void prime_b2y_lut_set_reg_0c00_2(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c00_3(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c00_4(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c00_5(uint32_t param_1,int param_2);
void prime_b2y_lut_set_reg_0c00_6(uint32_t param_1,ushort param_2,ushort param_3);
void prime_b2y_lut_set_reg_0c02(uint32_t param_1,short param_2,ushort param_3);

#endif /* PRIME_B2Y_LUT_DRIVER_H */
