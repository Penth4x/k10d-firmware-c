#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"
#include "rtos_semaphore.h"
#include "service_registry.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"
#include "prime_sensor_readout_ctrl.h"

/* @k10d cls_105f91c0_delete_4 @ 0x104f3ad0
 * name: verified (structural evidence: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f91c0 (vtable 0x105f91c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f91c0_delete_4(int param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != 0) {
    *(void **)(param_1 + 0x208) = &DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)cls_105f91c0_elem_b_delete,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(param_1 + 8,0x10,0x10,(void *)cls_105f91c0_elem_a_delete,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d cls_105f91c0_elem_a_new @ 0x104f3b3a
 * name: verified (16-byte element constructor for cls_105f91c0 array A)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void cls_105f91c0_elem_a_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d cls_105f91c0_elem_a_delete @ 0x104f3b64
 * name: verified (16-byte element deleting destructor for cls_105f91c0 array A)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void cls_105f91c0_elem_a_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105f91c0_elem_b_new @ 0x104f3b7c
 * name: verified (16-byte element constructor for cls_105f91c0 array B)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void cls_105f91c0_elem_b_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d cls_105f91c0_elem_b_delete @ 0x104f3ba4
 * name: verified (16-byte element deleting destructor for cls_105f91c0 array B)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void cls_105f91c0_elem_b_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d prime_sensor_readout_ctrl_new @ 0x104f3bbc
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105c3a34; returns self)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Constructor of PrimeSensorReadoutCtrl (cls_105c3a34, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises base/irq_slot/handles/listener_slot, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105c3a34; returns self
 * @end */

PrimeSensorReadoutCtrl * prime_sensor_readout_ctrl_new(PrimeSensorReadoutCtrl *self)

{
  if ((self != (PrimeSensorReadoutCtrl *)0x0) ||
     (self = (PrimeSensorReadoutCtrl *)heap_alloc((void *)0x30), self != (PrimeSensorReadoutCtrl *)0x0)) {
    subsystem_base_new(&self->base);
    irq_source_slot_new(&self->irq_slot);
    self->base.vtable = 0x105c3a34/*ROM*/;
    self->irq_slot.vtable = 0x105c3a64/*ROM*/;
    self->sensor_fe = 0;
    self->b2y_lut = 0;
    self->irq_dispatcher = 0;
    async_listener_slot_new(&self->listener_slot);
  }
  return self;
}

/* @k10d prime_sensor_readout_ctrl_delete @ 0x104f3c20
 * name: verified (structural evidence: stores vtable 0x105c3a34 to *this; heap_free(this) under (flags & 1))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of PrimeSensorReadoutCtrl (cls_105c3a34): resets vtables,
 *   destroys listener_slot/irq_slot/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c3a34 to *this; heap_free(this) under (flags & 1)
 * @end */

void prime_sensor_readout_ctrl_delete(PrimeSensorReadoutCtrl *self,uint flags)

{
  if (self != (PrimeSensorReadoutCtrl *)0x0) {
    self->base.vtable = (uint32_t)((void *)0x105c3a34/*ROM*/);
    self->irq_slot.vtable = (uint32_t)((void *)0x105c3a64/*ROM*/);
    async_listener_slot_delete(&self->listener_slot,2);
    irq_source_slot_delete(&self->irq_slot,0);
    subsystem_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d prime_sensor_readout_ctrl_init @ 0x104f3c7c
 * name: verified (looks up sensor FE 0xb9 & B2Y LUT 0xba in ServiceRegistry, creates listener semaphore, registers IRQ slot)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

uint32_t prime_sensor_readout_ctrl_init(PrimeSensorReadoutCtrl *self)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xb9);
  self->sensor_fe = (uint32_t)(puVar2);
  puVar2 = (void *)service_registry_lookup(pvVar1,0xba);
  self->b2y_lut = (uint32_t)(puVar2);
  rtos_semaphore_create_auto(&self->listener_slot.sem, 1, 1);
  iVar3 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry*)(iVar3))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry*)(iVar3))[3].adj,&self->irq_slot,0x80000001/*SDRAM*/)
  ;
  return 1;
}

/* @k10d prime_sensor_readout_ctrl_reset_hw @ 0x104f3ce6
 * name: verified (resets Sensor FE & B2Y LUT registers and clears camera state flag 3)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

uint32_t prime_sensor_readout_ctrl_reset_hw(PrimeSensorReadoutCtrl *self)

{
  struct {
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_18;
  void *pvVar1;
  prime_sensor_fe_set_reg_8202(self->sensor_fe,0);
  prime_b2y_lut_set_reg_0002(self->b2y_lut,0);
  prime_b2y_lut_set_reg_0d00(self->b2y_lut,0);
  prime_b2y_lut_set_reg_0d00_2(self->b2y_lut,1,1);
  _cfg_18.uStack_18 = 0;
  _cfg_18.uStack_16 = 0;
  _cfg_18.uStack_14 = 0;
  _cfg_18.uStack_12 = 0;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0;
  _cfg_18.uStack_c = 0;
  _cfg_18.uStack_a = 0;
  prime_b2y_lut_set_reg_0d02(self->b2y_lut,&_cfg_18.uStack_18,&_cfg_18.uStack_18);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,3,0);
  return 1;
}

/* @k10d prime_sensor_readout_ctrl_unregister_irq @ 0x104f3d6a
 * name: verified (unregisters irq_slot from irq_dispatcher via vslot[4])
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_unregister_irq(PrimeSensorReadoutCtrl *self)

{
  int iVar1;
  
  iVar1 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry*)(iVar1))[4].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry*)(iVar1))[4].adj,&self->irq_slot);
  return;
}

/* @k10d prime_sensor_readout_ctrl_on_irq @ 0x104f3d8e
 * name: verified (IRQ callback on source 0x80000001; notifies listener_slot on bits 0x100/0x200)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

uint32_t prime_sensor_readout_ctrl_on_irq(PrimeSensorReadoutCtrl *self,int source,uint flags)

{
  if (source == -0x7fffffff) {
    if ((flags & 0x100) != 0) {
      async_listener_slot_notify(&self->listener_slot,0x200001,1);
    }
    if ((flags & 0x200) != 0) {
      async_listener_slot_notify(&self->listener_slot,0x200001,0);
    }
  }
  return 0;
}

/* @k10d prime_sensor_readout_ctrl_start_readout @ 0x104f3de0
 * name: verified (configures Sensor FE + B2Y LUT geometry/window/chroma/LUT and starts readout)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_start_readout(PrimeSensorReadoutCtrl *self,void *listener,uint32_t *cfg)

{
  uint blocks_;
  struct {
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_18;
  short sVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  uint uVar5;
  uint uVar6;
  uint32_t uVar7;
  async_listener_slot_attach(&self->listener_slot,listener);
  pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar4,3,1);
  prime_sensor_fe_set_reg_8202(self->sensor_fe,0);
  sVar1 = *(short *)(cfg + 10);
  uVar5 = (uint)*(ushort *)((int)cfg + 0x26);
  uVar3 = (int)uVar5 >> 10;
  iVar2 = uVar5 + uVar3 * -0x400 + 0x3f;
  if (*(char *)(cfg + 0xe) != '\0') {
    uVar5 = (uint)*(ushort *)(cfg + 0x12);
  }
  blocks_ = (int)(((uint)(iVar2 >> 5) >> 0x1a) + iVar2) >> 6 & 0xffffU;
  if (blocks_ == 0) {
    if ((int)uVar3 <= 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = uVar3 - 1;
    }
    uVar3 = uVar3 & 0xffff;
  }
  prime_sensor_fe_set_reg_810c(self->sensor_fe, (short)(uVar3), (short)(blocks_));
  prime_sensor_fe_set_reg_810e(self->sensor_fe, (ushort)(0x10));
  prime_sensor_fe_set_reg_8110(self->sensor_fe, (ushort)(sVar1 + 0x10));
  uVar6 = 0x400;
  if (uVar5 <= uVar3 * 0x400 && uVar3 * 0x400 - uVar5 != 0) {
    do {
      uVar6 = uVar6 - 0x80 & 0xffff;
    } while ((int)uVar5 <= (int)(uVar6 * uVar3) && uVar6 * uVar3 - uVar5 != 0);
  }
  uVar5 = uVar5 - uVar6 * uVar3 & 0xffff;
  if (uVar5 == 0) {
    if (uVar3 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = uVar3 - 1;
    }
    uVar3 = uVar3 & 0xffff;
    uVar5 = uVar6;
  }
  prime_sensor_fe_set_reg_8212(self->sensor_fe, (ushort)(uVar6), (short)(uVar3), (ushort)(uVar5));
  prime_sensor_fe_set_reg_8102(self->sensor_fe, (int)(*cfg));
  prime_sensor_fe_set_reg_8100_2(self->sensor_fe, (int)(cfg[1]));
  prime_sensor_fe_set_reg_8108_2(self->sensor_fe, (short)(0));
  switch(cfg[1]) {
  case 0:
    uVar7 = 0x300;
    break;
  case 1:
  case 2:
    uVar7 = 0x200;
    break;
  case 3:
  case 4:
    uVar7 = 0;
    break;
  case 5:
    uVar7 = 0x10;
    break;
  default:
    goto LAB_104f3f5e;
  case 7:
    uVar7 = 0x10;
  }
  prime_b2y_lut_set_reg_0002_2(self->b2y_lut,uVar7);
LAB_104f3f5e:
  prime_sensor_fe_set_reg_8302(self->sensor_fe,*(uint8_t *)((int)cfg + 0xd));
  if (*(char *)((int)cfg + 0xd) == '\0') {
    prime_sensor_fe_set_reg_8104((int)self->sensor_fe,cfg[4]);
  }
  else {
    prime_sensor_fe_set_reg_8304((int)self->sensor_fe + 0x10,cfg[0xb]);
    prime_sensor_fe_set_reg_8308((int)self->sensor_fe + 0x10,cfg[0xc]);
    prime_sensor_fe_set_reg_830c((int)self->sensor_fe + 0x10,cfg[0xd]);
  }
  prime_sensor_fe_set_reg_8108(self->sensor_fe,*(uint16_t *)(cfg + 5));
  prime_sensor_fe_set_reg_810a(self->sensor_fe,*(uint16_t *)((int)cfg + 0x16));
  prime_sensor_fe_set_reg_8204(self->sensor_fe,cfg[6]);
  prime_sensor_fe_set_reg_8208(self->sensor_fe,cfg[7]);
  prime_sensor_fe_set_reg_820c(self->sensor_fe,cfg[8]);
  prime_sensor_fe_set_reg_8210(self->sensor_fe,*(uint16_t *)(cfg + 9));
  if (*(char *)(cfg + 3) == '\0') {
    prime_b2y_lut_set_chroma_enable(self->b2y_lut,0);
    prime_sensor_fe_set_reg_8202_2(self->sensor_fe,0);
    uVar7 = 0;
LAB_104f4070:
    prime_b2y_lut_set_reg_0e00(self->b2y_lut,uVar7);
    uVar7 = 0x122;
  }
  else {
    prime_b2y_lut_set_chroma_enable((uint32_t)self,0x0);
    prime_sensor_fe_set_reg_8202_2(self->sensor_fe,cfg[2]);
    iVar2 = cfg[2];
    if (iVar2 != 2) {
      if (iVar2 == 1) {
        uVar7 = 1;
      }
      else {
        if (iVar2 != 0) goto LAB_104f40b0;
        uVar7 = 0;
      }
      goto LAB_104f4070;
    }
    prime_b2y_lut_set_reg_0e00(self->b2y_lut,1);
    uVar7 = 0x101;
  }
  prime_b2y_lut_set_reg_0e00_2(self->b2y_lut,uVar7);
LAB_104f40b0:
  prime_b2y_lut_set_reg_0d00(self->b2y_lut,0);
  prime_b2y_lut_set_reg_0d00_2(self->b2y_lut,1,1);
  _cfg_18.uStack_18 = 0;
  _cfg_18.uStack_16 = 0;
  _cfg_18.uStack_14 = 0;
  _cfg_18.uStack_12 = 0;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0;
  _cfg_18.uStack_c = 0;
  _cfg_18.uStack_a = 0;
  prime_b2y_lut_set_reg_0d02(self->b2y_lut,&_cfg_18.uStack_18,&_cfg_18.uStack_18);
  if (((*(char *)(cfg + 0xe) != '\0') && (cfg[0x10] != 0)) && (cfg[0x11] != 0)) {
    prime_b2y_lut_set_reg_0d00(self->b2y_lut, *(uint8_t *)(cfg + 0xe));
    prime_b2y_lut_set_reg_0d00_2(self->b2y_lut,*(uint16_t *)((int)cfg + 0x3a),
                 *(uint16_t *)(cfg + 0xf));
    prime_b2y_lut_set_reg_0d02(self->b2y_lut,(ushort *)(cfg[0x10]),(ushort *)(cfg[0x11]));
  }
  aeev_set_irq_enable_bit((int)self->irq_dispatcher,-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(self->sensor_fe,1);
  prime_b2y_lut_set_reg_0000(self->b2y_lut,1);
  prime_sensor_fe_set_reg_8100(self->sensor_fe,1);
  return;
}

/* @k10d prime_sensor_readout_ctrl_stop_readout @ 0x104f4184
 * name: verified (masks IRQs, disables Sensor FE & B2Y LUT, clears camera state flag 3, detaches listener)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_stop_readout(PrimeSensorReadoutCtrl *self)

{
  void *pvVar1;
  
  aeev_set_irq_mask_by_channel((int)self->irq_dispatcher,-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(self->sensor_fe,0);
  prime_sensor_fe_set_reg_8100(self->sensor_fe,0);
  prime_b2y_lut_set_reg_0000(self->b2y_lut,0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,3,0);
  async_listener_slot_detach(&self->listener_slot);
  return;
}

/* @k10d prime_sensor_readout_ctrl_set_b2y_tables @ 0x104f41f0
 * name: verified (writes FE mode + 5 sets of 4 B2Y LUT 0x0100..0x0106 table entries)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_set_b2y_tables(PrimeSensorReadoutCtrl *self,int *params)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint32_t uVar4;
  uint16_t uVar5;
  uint uVar6;
  int iStack_14;
  
  iVar2 = *params;
  if (iVar2 == 0) {
    uVar4 = 0;
  }
  else if (iVar2 == 0x10) {
    uVar4 = 0x10;
  }
  else if (iVar2 == 0x20) {
    uVar4 = 0x20;
  }
  else {
    if (iVar2 != 0x30) goto LAB_104f4234;
    uVar4 = 0x30;
  }
  prime_sensor_fe_set_reg_8102_2(self->sensor_fe, (ushort)(uVar4));
LAB_104f4234:
  iStack_14 = 5;
  uVar6 = 0;
  do {
    uVar3 = uVar6 & 0xffff;
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)params + uVar3 * 2 + 4);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0100(self->b2y_lut, (ushort)(uVar5), (int)(uVar3));
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)params + uVar3 * 2 + 0xe);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0102(self->b2y_lut, (ushort)(uVar5), (int)(uVar3));
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)params + uVar3 * 2 + 0x18);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0104(self->b2y_lut, (ushort)(uVar5), (int)(uVar3));
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)params + uVar3 * 2 + 0x22);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0106(self->b2y_lut, (ushort)(uVar5), (int)(uVar3));
    iVar2 = iStack_14 + -1;
    bVar1 = 0 < iStack_14;
    uVar6 = uVar6 + 1;
    iStack_14 = iVar2;
  } while (bVar1 && iVar2 != 0);
  return;
}

/* @k10d prime_sensor_readout_ctrl_set_b2y_gains @ 0x104f42ec
 * name: verified (writes 4 B2Y LUT channel gain registers 0x0140/0144/0146/0142)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_set_b2y_gains(PrimeSensorReadoutCtrl *self,uint16_t *gains)

{
  prime_b2y_lut_set_reg_0140(self->b2y_lut, (ushort)(*gains));
  prime_b2y_lut_set_reg_0144(self->b2y_lut, (ushort)(gains[1]));
  prime_b2y_lut_set_reg_0146(self->b2y_lut, (ushort)(gains[2]));
  prime_b2y_lut_set_reg_0142(self->b2y_lut, (ushort)(gains[3]));
  return;
}

/* @k10d prime_sensor_readout_ctrl_set_fe_offset_a @ 0x104f4338
 * name: verified (writes 3 Sensor FE offset registers 0x8320/8322/8324)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_set_fe_offset_a(PrimeSensorReadoutCtrl *self,uint16_t *vals)

{
  prime_sensor_fe_set_reg_8320((uint32_t)((int)self->sensor_fe + 0x10), (ushort)(*vals));
  prime_sensor_fe_set_reg_8322((uint32_t)((int)self->sensor_fe + 0x10), (ushort)(vals[1]));
  prime_sensor_fe_set_reg_8324((uint32_t)((int)self->sensor_fe + 0x10), (ushort)(vals[2]));
  return;
}

/* @k10d prime_sensor_readout_ctrl_set_fe_offset_b @ 0x104f437c
 * name: verified (writes 3 Sensor FE offset registers 0x8326/8328/832a)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_set_fe_offset_b(PrimeSensorReadoutCtrl *self,uint16_t *vals)

{
  prime_sensor_fe_set_reg_8326((uint32_t)((int)self->sensor_fe + 0x10), (ushort)(*vals));
  prime_sensor_fe_set_reg_8328((uint32_t)((int)self->sensor_fe + 0x10), (ushort)(vals[1]));
  prime_sensor_fe_set_reg_832a((uint32_t)((int)self->sensor_fe + 0x10), (ushort)(vals[2]));
  return;
}

/* @k10d prime_sensor_readout_ctrl_start_sub_readout @ 0x104f43c0
 * name: verified (configures Sensor FE sub-window/crop/chroma + B2Y LUT and starts readout)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_readout_ctrl_start_sub_readout(PrimeSensorReadoutCtrl *self,void *listener,uint32_t *cfg)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;
  uint uVar6;
  
  async_listener_slot_attach(&self->listener_slot,listener);
  prime_sensor_fe_set_reg_8202(self->sensor_fe,1);
  prime_sensor_fe_set_reg_8302(self->sensor_fe,0);
  uVar1 = (uint)*(ushort *)((int)cfg + 0x1e);
  uVar4 = 0x400;
  uVar3 = (int)uVar1 >> 10;
  uVar6 = uVar1 + uVar3 * -0x400 & 0xffff;
  while (0x400 < uVar6) {
    uVar4 = uVar4 - 0x80 & 0xffff;
    uVar3 = uVar1 / uVar4;
    uVar6 = uVar1 % uVar4;
  }
  if (uVar6 == 0) {
    if (uVar3 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = uVar3 - 1;
    }
    uVar3 = uVar3 & 0xffff;
    uVar6 = uVar4;
  }
  prime_sensor_fe_set_reg_8212(self->sensor_fe, (ushort)(uVar4), (short)(uVar3), (ushort)(uVar6));
  prime_sensor_fe_set_reg_8102(self->sensor_fe, (int)(*cfg));
  switch(cfg[1]) {
  case 0:
    uVar5 = 0x300;
    break;
  case 1:
  case 2:
    uVar5 = 0x200;
    break;
  case 3:
  case 4:
    uVar5 = 0;
    break;
  case 5:
    uVar5 = 0x10;
    break;
  default:
    goto LAB_104f4532;
  case 7:
    uVar5 = 0x10;
  }
  prime_b2y_lut_set_reg_0002_2(self->b2y_lut,uVar5);
LAB_104f4532:
  prime_sensor_fe_set_reg_8204(self->sensor_fe,cfg[4]);
  prime_sensor_fe_set_reg_8208(self->sensor_fe,cfg[5]);
  prime_sensor_fe_set_reg_820c(self->sensor_fe,cfg[6]);
  prime_sensor_fe_set_reg_8210(self->sensor_fe,*(uint16_t *)(cfg + 7));
  if (*(char *)(cfg + 3) == '\0') {
    prime_b2y_lut_set_chroma_enable(self->b2y_lut, 0);
    prime_sensor_fe_set_reg_8202_2(self->sensor_fe,0);
    uVar5 = 0;
    goto LAB_104f45c2;
  }
  prime_b2y_lut_set_chroma_enable(self->b2y_lut, *(uint8_t *)(cfg + 3));
  prime_sensor_fe_set_reg_8202_2(self->sensor_fe,cfg[2]);
  iVar2 = cfg[2];
  if (iVar2 == 2) {
    prime_b2y_lut_set_reg_0e00(self->b2y_lut,1);
    uVar5 = 0x101;
LAB_104f45f6:
    prime_b2y_lut_set_reg_0e00_2(self->b2y_lut,uVar5);
  }
  else {
    if (iVar2 == 1) {
      uVar5 = 1;
LAB_104f45c2:
      prime_b2y_lut_set_reg_0e00(self->b2y_lut,uVar5);
      uVar5 = 0x122;
      goto LAB_104f45f6;
    }
    if (iVar2 == 0) {
      uVar5 = 0;
      goto LAB_104f45c2;
    }
  }
  prime_sensor_fe_set_reg_8120((int)self->sensor_fe + 0x11,*(uint8_t *)(cfg + 8));
  prime_sensor_fe_set_reg_8120_2((int)self->sensor_fe + 0x11,*(uint8_t *)((int)cfg + 0x21));
  prime_sensor_fe_set_reg_8120_3((int)self->sensor_fe + 0x11,*(uint16_t *)((int)cfg + 0x22));
  iVar2 = cfg[9];
  if (iVar2 == 0) {
    uVar5 = 0;
  }
  else if (iVar2 == 1) {
    uVar5 = 1;
  }
  else if (iVar2 == 2) {
    uVar5 = 2;
  }
  else {
    if (iVar2 != 3) goto LAB_104f466e;
    uVar5 = 3;
  }
  prime_sensor_fe_set_reg_8120_4((int)self->sensor_fe + 0x11,uVar5);
LAB_104f466e:
  prime_sensor_fe_set_reg_8124((int)self->sensor_fe + 0x11,*(uint16_t *)(cfg + 10));
  prime_sensor_fe_set_reg_8126((int)self->sensor_fe + 0x11,*(uint16_t *)((int)cfg + 0x2a));
  prime_sensor_fe_set_reg_8128((int)self->sensor_fe + 0x11,*(uint16_t *)(cfg + 0xb));
  prime_sensor_fe_set_reg_812a((int)self->sensor_fe + 0x11,*(uint16_t *)((int)cfg + 0x2e));
  prime_sensor_fe_set_reg_8280((int)self->sensor_fe + 0x11,*(uint8_t *)(cfg + 0xc));
  prime_sensor_fe_set_reg_8282((int)self->sensor_fe + 0x11,*(uint16_t *)((int)cfg + 0x32),
               *(uint16_t *)(cfg + 0xd));
  aeev_set_irq_enable_bit((int)self->irq_dispatcher,-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(self->sensor_fe,1);
  prime_b2y_lut_set_reg_0000(self->b2y_lut,1);
  prime_sensor_fe_set_reg_8100(self->sensor_fe,1);
  return;
}

/* @k10d prime_sensor_timing_block_init @ 0x104f4722
 * name: verified (initializes 0x44-byte timing parameter block with 64000/32000/32000/96000 + zeros)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void prime_sensor_timing_block_init(uint32_t *block)

{
  if ((block != (uint32_t *)0x0) ||
     (block = (uint32_t *)heap_alloc((void *)0x44), block != (uint32_t *)0x0)) {
    *(uint8_t *)(block + 0x10) = 0;
    *block = 64000;
    block[1] = 32000;
    block[2] = 32000;
    block[3] = 96000;
    block[4] = 0;
    block[8] = 0;
    block[0xc] = 0;
    block[5] = 0;
    block[9] = 0;
    block[0xd] = 0;
    block[6] = 0;
    block[10] = 0;
    block[0xe] = 0;
    block[7] = 0;
    block[0xb] = 0;
    block[0xf] = 0;
  }
  return;
}
