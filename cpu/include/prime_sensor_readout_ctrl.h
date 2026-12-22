/* prime_sensor_readout_ctrl.h - PrimeSensorReadoutCtrl (cls_105c3a34, 0x30 B)
 * PRIME Sensor Front-End (FE) + B2Y LUT readout controller.
 */

#ifndef K10D_PRIME_SENSOR_READOUT_CTRL_H
#define K10D_PRIME_SENSOR_READOUT_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include <stddef.h>
#include <stdint.h>

/* PrimeSensorReadoutCtrl (cls_105c3a34, vtable 0x105c3a34, secondary vtable 0x105c3a64): 0x30 bytes */
typedef struct PrimeSensorReadoutCtrl {
  SubsystemBase     base;           /* +0x00 (0x04 B): SubsystemBase (vtable 0x105c3a34) */
  IrqSourceSlot     irq_slot;       /* +0x04 (0x08 B): IrqSourceSlot (vtable 0x105c3a64) */
  uint32_t          sensor_fe;      /* +0x0c (0x04 B): PrimeSensorFeDriver handle (registry 0xb9) */
  uint32_t          b2y_lut;        /* +0x10 (0x04 B): PrimeB2yLutDriver handle (registry 0xba) */
  uint32_t          irq_dispatcher; /* +0x14 (0x04 B): IRQ dispatcher handle */
  AsyncListenerSlot listener_slot;  /* +0x18 (0x18 B): completion listener + RtosSemaphore @+0x1c */
} PrimeSensorReadoutCtrl;

_Static_assert(sizeof(PrimeSensorReadoutCtrl) == 0x30, "PrimeSensorReadoutCtrl size");
_Static_assert(offsetof(PrimeSensorReadoutCtrl, base) == 0x00, "PrimeSensorReadoutCtrl.base");
_Static_assert(offsetof(PrimeSensorReadoutCtrl, irq_slot) == 0x04, "PrimeSensorReadoutCtrl.irq_slot");
_Static_assert(offsetof(PrimeSensorReadoutCtrl, sensor_fe) == 0x0c, "PrimeSensorReadoutCtrl.sensor_fe");
_Static_assert(offsetof(PrimeSensorReadoutCtrl, b2y_lut) == 0x10, "PrimeSensorReadoutCtrl.b2y_lut");
_Static_assert(offsetof(PrimeSensorReadoutCtrl, irq_dispatcher) == 0x14, "PrimeSensorReadoutCtrl.irq_dispatcher");
_Static_assert(offsetof(PrimeSensorReadoutCtrl, listener_slot) == 0x18, "PrimeSensorReadoutCtrl.listener_slot");

/* Lifecycle & virtual methods (vtable 0x105c3a34) */
PrimeSensorReadoutCtrl *prime_sensor_readout_ctrl_new(PrimeSensorReadoutCtrl *self);
void prime_sensor_readout_ctrl_delete(PrimeSensorReadoutCtrl *self, uint flags);
uint32_t prime_sensor_readout_ctrl_init(PrimeSensorReadoutCtrl *self);
uint32_t prime_sensor_readout_ctrl_reset_hw(PrimeSensorReadoutCtrl *self);
void prime_sensor_readout_ctrl_unregister_irq(PrimeSensorReadoutCtrl *self);
uint32_t prime_sensor_readout_ctrl_on_irq(PrimeSensorReadoutCtrl *self, int source, uint flags);

/* Readout & parameter configuration methods */
void prime_sensor_readout_ctrl_start_readout(PrimeSensorReadoutCtrl *self, void *listener, uint32_t *cfg);
void prime_sensor_readout_ctrl_stop_readout(PrimeSensorReadoutCtrl *self);
void prime_sensor_readout_ctrl_set_b2y_tables(PrimeSensorReadoutCtrl *self, int *params);
void prime_sensor_readout_ctrl_set_b2y_gains(PrimeSensorReadoutCtrl *self, uint16_t *gains);
void prime_sensor_readout_ctrl_set_fe_offset_a(PrimeSensorReadoutCtrl *self, uint16_t *vals);
void prime_sensor_readout_ctrl_set_fe_offset_b(PrimeSensorReadoutCtrl *self, uint16_t *vals);
void prime_sensor_readout_ctrl_start_sub_readout(PrimeSensorReadoutCtrl *self, void *listener, uint32_t *cfg);

/* Companion helpers in ae_spi_transfer.c (cls_105f91c0 array teardown + timing block init) */
void cls_105f91c0_delete_4(int param_1, uint param_2);
void cls_105f91c0_elem_a_new(uint32_t *param_1);
void cls_105f91c0_elem_a_delete(int param_1, uint param_2);
void cls_105f91c0_elem_b_new(uint32_t *param_1);
void cls_105f91c0_elem_b_delete(int param_1, uint param_2);
void prime_sensor_timing_block_init(uint32_t *block);

#endif /* K10D_PRIME_SENSOR_READOUT_CTRL_H */
