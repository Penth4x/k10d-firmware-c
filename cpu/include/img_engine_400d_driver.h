/* ---------------------------------------------------------------------------
 * img_engine_400d_driver.h — ImgEngine400dDriver (cls_105a1e3c, 0x10 B, 50 methods)
 *
 * Milbeaut M-4 0x400d0000..0x400d007b image-engine MMIO controller (service 0xc2).
 * Pure IrqSourceDriverBase subclass (0x10 bytes, zero derived fields).
 * --------------------------------------------------------------------------- */
#ifndef IMG_ENGINE_400D_DRIVER_H
#define IMG_ENGINE_400D_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"

typedef struct ImgEngine400dDriver {
    IrqSourceDriverBase base;   /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
} ImgEngine400dDriver;

_Static_assert(offsetof(ImgEngine400dDriver, base) == 0x00, "ImgEngine400dDriver.base");
_Static_assert(offsetof(ImgEngine400dDriver, base.base.service_id) == 0x00, "ImgEngine400dDriver.service_id");
_Static_assert(offsetof(ImgEngine400dDriver, base.base.vtable) == 0x04, "ImgEngine400dDriver.vtable");
_Static_assert(offsetof(ImgEngine400dDriver, base.irq_slot) == 0x08, "ImgEngine400dDriver.irq_slot");
_Static_assert(offsetof(ImgEngine400dDriver, base.irq_slot.vtable) == 0x08, "ImgEngine400dDriver.irq_slot.vtable");
_Static_assert(sizeof(ImgEngine400dDriver) == 0x10, "ImgEngine400dDriver size");

ImgEngine400dDriver *img_engine_400d_new(ImgEngine400dDriver *self);
void img_engine_400d_delete(ImgEngine400dDriver *self, uint flags);
uint32_t img_engine_400d_init_noop(void);
uint32_t img_engine_400d_start_noop(void);
uint32_t img_engine_400d_shutdown_noop(uint32_t param_1);
void img_engine_400d_dispatch_irq(ImgEngine400dDriver *self, uint32_t irq_arg);
void img_engine_400d_set_enable(uint32_t param_1,int param_2);
bool img_engine_400d_is_enabled(uint32_t param_x0);
void img_engine_400d_set_ctrl02_field_a(uint32_t param_1,int param_2);
void img_engine_400d_set_ctrl02_field_b(uint32_t param_1,int param_2);
void img_engine_400d_set_ctrl02_mode(uint32_t param_1,ushort param_2);
void img_engine_400d_set_ctrl02_field_c(uint32_t param_1,int param_2);
void img_engine_400d_set_ctrl02_field_d(uint32_t param_1,int param_2);
void img_engine_400d_start_trigger(uint32_t param_x0);
void img_engine_400d_stop_trigger(uint32_t param_x0);
void img_engine_400d_set_reg_0010(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0012(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0014(uint32_t param_1,uint param_2);
void img_engine_400d_set_reg_0018(uint32_t param_1,uint param_2);
void img_engine_400d_set_reg_0020(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0024(uint32_t param_1,uint param_2);
void img_engine_400d_set_reg_0028(uint32_t param_1,uint param_2);
void img_engine_400d_set_reg_002c(uint32_t param_1,uint param_2);
void img_engine_400d_set_reg_0040(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0042(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0044(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0046(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0048(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_004a(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_004c(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_004e(uint32_t param_1,ushort param_2);
void img_engine_400d_set_reg_0050(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_0052(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_0060(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_0062(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_0064(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_0066(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_0068(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_006a(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_006c(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_reg_006e(uint32_t param_1,uint16_t param_2);
void img_engine_400d_set_regs_0070_0072(uint32_t param_1,ushort param_2,short param_3,short param_4,byte param_5);
void img_engine_400d_set_reg_0074(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_0078(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_0075(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_0079(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_0076(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_007a(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_0077(uint32_t param_1,uint8_t param_2);
void img_engine_400d_set_reg_007b(uint32_t param_1,uint8_t param_2);

#endif /* IMG_ENGINE_400D_DRIVER_H */
