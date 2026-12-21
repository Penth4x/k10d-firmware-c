/* ---------------------------------------------------------------------------
 * prime_sensor_fe_driver.h — PrimeSensorFeDriver (cls_105a1f0c, 0x14 B, 59 methods)
 *
 * Milbeaut PRIME 0x40128100..0x401283xx sensor readout / front-end MMIO controller.
 * Inherits IrqSourceDriverBase (0x10 B) + 4-byte embedded sub-object at +0x10.
 * --------------------------------------------------------------------------- */
#ifndef PRIME_SENSOR_FE_DRIVER_H
#define PRIME_SENSOR_FE_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"

typedef struct PrimeSensorFeDriver {
    IrqSourceDriverBase base;   /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
    uint32_t fe_sub_0x10;       /* +0x10..+0x13: embedded 4-byte sub-object handle */
} PrimeSensorFeDriver;

_Static_assert(offsetof(PrimeSensorFeDriver, base) == 0x00, "PrimeSensorFeDriver.base");
_Static_assert(offsetof(PrimeSensorFeDriver, base.base.service_id) == 0x00, "PrimeSensorFeDriver.service_id");
_Static_assert(offsetof(PrimeSensorFeDriver, base.base.vtable) == 0x04, "PrimeSensorFeDriver.vtable");
_Static_assert(offsetof(PrimeSensorFeDriver, base.irq_slot) == 0x08, "PrimeSensorFeDriver.irq_slot");
_Static_assert(offsetof(PrimeSensorFeDriver, base.irq_slot.vtable) == 0x08, "PrimeSensorFeDriver.irq_slot.vtable");
_Static_assert(offsetof(PrimeSensorFeDriver, fe_sub_0x10) == 0x10, "PrimeSensorFeDriver.fe_sub_0x10");
_Static_assert(sizeof(PrimeSensorFeDriver) == 0x14, "PrimeSensorFeDriver size");

PrimeSensorFeDriver *prime_sensor_fe_new(PrimeSensorFeDriver *self);
void prime_sensor_fe_delete(PrimeSensorFeDriver *self, uint flags);
uint32_t prime_sensor_fe_init_noop(void);
uint32_t prime_sensor_fe_start_noop(void);
uint32_t prime_sensor_fe_shutdown_noop(uint32_t param_1);
void prime_sensor_fe_dispatch_irq(PrimeSensorFeDriver *self, uint32_t irq_arg);
void prime_sensor_fe_set_reg_8102(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8102_2(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8100(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8100_2(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8104(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_8108(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8108_2(uint32_t param_1,short param_2);
void prime_sensor_fe_set_reg_810a(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_810c(uint32_t param_1,short param_2,short param_3);
void prime_sensor_fe_set_reg_810e(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8110(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8302(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8200(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8202(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8202_2(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8204(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_8208(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_820c(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_8210(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8212(uint32_t param_1,ushort param_2,short param_3,ushort param_4);
void prime_sensor_fe_set_reg_8304(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_8308(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_830c(uint32_t param_1,uint param_2);
void prime_sensor_fe_set_reg_8320(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8322(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8324(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8326(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8328(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_832a(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_832c(uint32_t param_1,int param_2,int param_3);
void prime_sensor_fe_set_reg_832e(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8330(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8332(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8334(uint32_t param_1,short param_2);
void prime_sensor_fe_set_reg_8334_2(uint32_t param_1,short param_2);
void prime_sensor_fe_set_reg_8334_3(uint32_t param_1,short param_2);
void prime_sensor_fe_set_reg_8334_4(uint32_t param_1,int param_2,int param_3,ushort param_4);
void prime_sensor_fe_set_reg_8336(uint32_t param_1,ushort param_2,ushort param_3);
void prime_sensor_fe_set_reg_833a(uint32_t param_1,ushort param_2,ushort param_3);
void prime_sensor_fe_set_reg_833e(uint32_t param_1,ushort param_2,ushort param_3);
void prime_sensor_fe_set_reg_8342(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4);
void prime_sensor_fe_set_reg_8348(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4);
void prime_sensor_fe_set_reg_834e(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4);
void prime_sensor_fe_set_reg_8120(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8120_2(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8120_3(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8120_4(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8124(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8126(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8128(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_812a(uint32_t param_1,ushort param_2);
void prime_sensor_fe_set_reg_8280(uint32_t param_1,int param_2);
void prime_sensor_fe_set_reg_8282(uint32_t param_1,short param_2,ushort param_3);

#endif /* PRIME_SENSOR_FE_DRIVER_H */
