#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"
#include "rtos_semaphore.h"
#include "service_registry.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"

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
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_104f3ba4,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(param_1 + 8,0x10,0x10,(void *)free_heap_if_flag_set_104f3b64,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d alloc_and_zero_sixteen_bytes_104f3b3a @ 0x104f3b3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void alloc_and_zero_sixteen_bytes_104f3b3a(uint32_t *param_1)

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

/* @k10d free_heap_if_flag_set_104f3b64 @ 0x104f3b64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_104f3b64(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_sixteen_bytes_104f3b7c @ 0x104f3b7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void alloc_and_zero_sixteen_bytes_104f3b7c(uint32_t *param_1)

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

/* @k10d free_heap_if_flag_set_104f3ba4 @ 0x104f3ba4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_104f3ba4(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c3a34_new @ 0x104f3bbc
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105c3a34; returns param_1)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c3a34 (vtable 0x105c3a34, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105c3a34; returns param_1
 * @end */

uint32_t * cls_105c3a34_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105c3a34/*ROM*/;
    param_1[1] = 0x105c3a64/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 6)));
  }
  return param_1;
}

/* @k10d cls_105c3a34_delete @ 0x104f3c20
 * name: verified (structural evidence: stores vtable 0x105c3a34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c3a34 (vtable 0x105c3a34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c3a34 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105c3a34": ignoring multiple overlapping fields */

void cls_105c3a34_delete(cls_105c3a34 *param_1,uint param_2)

{
  if (param_1 != (cls_105c3a34 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c3a34/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105c3a64/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x18,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_state_104f3c7c @ 0x104f3c7c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Populates object fields with values from a global source and invokes a virtual method
 *   on a sub-object.
 * summary:
 *   The function retrieves a pointer from get_or_init_sram_buffer_104277bc and uses
 *   read_table_entry_field to fetch two values (indices 0xb9 and 0xba) into offsets 0xc and
 *   0x10 of the target object. It calls forward_three_args_to_helper_10459edc on offset
 *   0x1c and then performs a virtual call (slot 3) on the object located at offset 0x14,
 *   passing the current object and a flag 0x80000001. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */

/* WARNING: Struct "cls_105c3a34": ignoring multiple overlapping fields */

uint32_t initialize_object_state_104f3c7c(cls_105c3a34 *param_1)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xb9);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)service_registry_lookup(pvVar1,0xba);
  ((uint32_t *)&(param_1->field_0x4))[3] = (uint32_t)(puVar2);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x18))[1]), 1, 1);
  iVar3 = *(int *)(param_1->field_0x14 + 4);
  (((vtbl_entry*)(iVar3))[3].fn)
            (param_1->field_0x14 + 4 + (int)((vtbl_entry*)(iVar3))[3].adj,&param_1->field_0x4,0x80000001/*SDRAM*/)
  ;
  return 1;
}

/* @k10d initialize_object_subsystems_104f3ce6 @ 0x104f3ce6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Resets and configures two sub-objects within the class instance and initializes a local
 *   buffer.
 * summary:
 *   The function calls initialization routines on the pointers stored at offsets 0xc and
 *   0x10 of the object. It zeroes out a local 16-byte buffer and passes it to
 *   prime_b2y_lut_set_reg_0d02. Finally, it retrieves a pointer from
 *   get_or_init_singleton_object_1051d40e and passes it to update_camera_state_flags with
 *   arguments 3 and 0. The specific roles of the sub-objects and the final initialization
 *   step are not determinable from the provided callees.
 * @end */

/* WARNING: Struct "cls_105c3a34": ignoring multiple overlapping fields */

uint32_t initialize_object_subsystems_104f3ce6(cls_105c3a34 *param_1)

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
  prime_sensor_fe_set_reg_8202(((uint32_t *)&(param_1->field_0x4))[2],0);
  prime_b2y_lut_set_reg_0002(((uint32_t *)&(param_1->field_0x4))[3],0);
  prime_b2y_lut_set_reg_0d00(((uint32_t *)&(param_1->field_0x4))[3],0);
  prime_b2y_lut_set_reg_0d00_2(((uint32_t *)&(param_1->field_0x4))[3],1,1);
  _cfg_18.uStack_18 = 0;
  _cfg_18.uStack_16 = 0;
  _cfg_18.uStack_14 = 0;
  _cfg_18.uStack_12 = 0;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0;
  _cfg_18.uStack_c = 0;
  _cfg_18.uStack_a = 0;
  prime_b2y_lut_set_reg_0d02(((uint32_t *)&(param_1->field_0x4))[3],&_cfg_18.uStack_18,&_cfg_18.uStack_18);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,3,0);
  return 1;
}

/* @k10d invoke_virtual_slot_4_on_nested_object_104f3d6a @ 0x104f3d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105c3a34": ignoring multiple overlapping fields */

void invoke_virtual_slot_4_on_nested_object_104f3d6a(cls_105c3a34 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x14 + 4);
  (((vtbl_entry*)(iVar1))[4].fn)
            (param_1->field_0x14 + 4 + (int)((vtbl_entry*)(iVar1))[4].adj,&param_1->field_0x4);
  return;
}

/* @k10d set_two_flags_on_object_104f3d8e @ 0x104f3d8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105c3a34": ignoring multiple overlapping fields */

uint32_t set_two_flags_on_object_104f3d8e(cls_105c3a34 *param_1,int param_2,uint param_3)

{
  if (param_2 == -0x7fffffff) {
    if ((param_3 & 0x100) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)&param_1->field_0x18,0x200001,1);
    }
    if ((param_3 & 0x200) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(void *)&param_1->field_0x18,0x200001,0);
    }
  }
  return 0;
}

/* @k10d configure_sensor_readout_params_104f3de0 @ 0x104f3de0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Configures sensor readout geometry and timing parameters from a settings struct.
 * summary:
 *   The function takes a settings struct (param_3) and writes numerous fields to two object
 *   pointers stored in param_1 (at offsets 0xc and 0x10). It calculates readout dimensions
 *   (width/height) from fields in param_3, handling alignment and offset calculations. It
 *   then calls a series of setter functions (FUN_1044dxxx, FUN_1044exxx) to apply these
 *   values, likely configuring the image sensor's readout window, binning, and timing. The
 *   final calls enable the configuration.
 * @end */

void configure_sensor_readout_params_104f3de0(int param_1,void *param_2,uint32_t *param_3)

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
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x18),param_2);
  pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar4,3,1);
  prime_sensor_fe_set_reg_8202(*(uint32_t *)(param_1 + 0xc),0);
  sVar1 = *(short *)(param_3 + 10);
  uVar5 = (uint)*(ushort *)((int)param_3 + 0x26);
  uVar3 = (int)uVar5 >> 10;
  iVar2 = uVar5 + uVar3 * -0x400 + 0x3f;
  if (*(char *)(param_3 + 0xe) != '\0') {
    uVar5 = (uint)*(ushort *)(param_3 + 0x12);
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
  prime_sensor_fe_set_reg_810c((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (short)(uVar3), (short)(blocks_));
  prime_sensor_fe_set_reg_810e((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(0x10));
  prime_sensor_fe_set_reg_8110((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(sVar1 + 0x10));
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
  prime_sensor_fe_set_reg_8212((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(uVar6), (short)(uVar3), (ushort)(uVar5));
  prime_sensor_fe_set_reg_8102((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(*param_3));
  prime_sensor_fe_set_reg_8100_2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(param_3[1]));
  prime_sensor_fe_set_reg_8108_2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (short)(0));
  switch(param_3[1]) {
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
  prime_b2y_lut_set_reg_0002_2(*(uint32_t *)(param_1 + 0x10),uVar7);
LAB_104f3f5e:
  prime_sensor_fe_set_reg_8302(*(uint32_t *)(param_1 + 0xc),*(uint8_t *)((int)param_3 + 0xd));
  if (*(char *)((int)param_3 + 0xd) == '\0') {
    prime_sensor_fe_set_reg_8104(*(int *)(param_1 + 0xc),param_3[4]);
  }
  else {
    prime_sensor_fe_set_reg_8304(*(int *)(param_1 + 0xc) + 0x10,param_3[0xb]);
    prime_sensor_fe_set_reg_8308(*(int *)(param_1 + 0xc) + 0x10,param_3[0xc]);
    prime_sensor_fe_set_reg_830c(*(int *)(param_1 + 0xc) + 0x10,param_3[0xd]);
  }
  prime_sensor_fe_set_reg_8108(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)(param_3 + 5));
  prime_sensor_fe_set_reg_810a(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)((int)param_3 + 0x16));
  prime_sensor_fe_set_reg_8204(*(uint32_t *)(param_1 + 0xc),param_3[6]);
  prime_sensor_fe_set_reg_8208(*(uint32_t *)(param_1 + 0xc),param_3[7]);
  prime_sensor_fe_set_reg_820c(*(uint32_t *)(param_1 + 0xc),param_3[8]);
  prime_sensor_fe_set_reg_8210(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)(param_3 + 9));
  if (*(char *)(param_3 + 3) == '\0') {
    prime_b2y_lut_set_chroma_enable(*(uint32_t *)(param_1 + 0x10),0);
    prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),0);
    uVar7 = 0;
LAB_104f4070:
    prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),uVar7);
    uVar7 = 0x122;
  }
  else {
    prime_b2y_lut_set_chroma_enable((uint32_t)param_1,0x0);
    prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),param_3[2]);
    iVar2 = param_3[2];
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
    prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),1);
    uVar7 = 0x101;
  }
  prime_b2y_lut_set_reg_0e00_2(*(uint32_t *)(param_1 + 0x10),uVar7);
LAB_104f40b0:
  prime_b2y_lut_set_reg_0d00(*(uint32_t *)(param_1 + 0x10),0);
  prime_b2y_lut_set_reg_0d00_2(*(uint32_t *)(param_1 + 0x10),1,1);
  _cfg_18.uStack_18 = 0;
  _cfg_18.uStack_16 = 0;
  _cfg_18.uStack_14 = 0;
  _cfg_18.uStack_12 = 0;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0;
  _cfg_18.uStack_c = 0;
  _cfg_18.uStack_a = 0;
  prime_b2y_lut_set_reg_0d02(*(uint32_t *)(param_1 + 0x10),&_cfg_18.uStack_18,&_cfg_18.uStack_18);
  if (((*(char *)(param_3 + 0xe) != '\0') && (param_3[0x10] != 0)) && (param_3[0x11] != 0)) {
    prime_b2y_lut_set_reg_0d00(*(uint32_t *)(param_1 + 0x10), *(uint8_t *)(param_3 + 0xe));
    prime_b2y_lut_set_reg_0d00_2(*(uint32_t *)(param_1 + 0x10),*(uint16_t *)((int)param_3 + 0x3a),
                 *(uint16_t *)(param_3 + 0xf));
    prime_b2y_lut_set_reg_0d02((uint32_t)(*(uint32_t *)(param_1 + 0x10)),(ushort *)(param_3[0x10]),(ushort *)(param_3[0x11]));
  }
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x14),-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(*(uint32_t *)(param_1 + 0xc),1);
  prime_b2y_lut_set_reg_0000(*(uint32_t *)(param_1 + 0x10),1);
  prime_sensor_fe_set_reg_8100(*(uint32_t *)(param_1 + 0xc),1);
  return;
}

/* @k10d initialize_object_fields_104f4184 @ 0x104f4184
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Initializes several fields of a struct passed in param_1 by calling helper functions on
 *   each field.
 * summary:
 *   The function takes a pointer to a struct and initializes its members at offsets 0x14,
 *   0xc, 0x10, and 0x18. It calls set_irq_mask_by_channel on the field at 0x14 with
 *   specific parameters, calls set_dat_40128200_flag and set_bit14_in_dat_40128100 on the
 *   field at 0xc, calls prime_b2y_lut_set_reg_0000 on the field at 0x10, and finally calls
 *   delete_signal_semaphore on the field at 0x18. It also calls
 *   get_or_init_singleton_object_1051d40e and update_camera_state_flags, which appear to be
 *   related to some kind of resource or state management, but their exact purpose is
 *   unclear without more context. The overall pattern suggests this is an initialization
 *   routine for a complex object.
 * @end */

void initialize_object_fields_104f4184(int param_1)

{
  void *pvVar1;
  
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x14),-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(*(uint32_t *)(param_1 + 0xc),0);
  prime_sensor_fe_set_reg_8100(*(uint32_t *)(param_1 + 0xc),0);
  prime_b2y_lut_set_reg_0000(*(uint32_t *)(param_1 + 0x10),0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,3,0);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x18));
  return;
}

/* @k10d write_five_parameter_sets @ 0x104f41f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void write_five_parameter_sets(int param_1,int *param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint32_t uVar4;
  uint16_t uVar5;
  uint uVar6;
  int iStack_14;
  
  iVar2 = *param_2;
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
  prime_sensor_fe_set_reg_8102_2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(uVar4));
LAB_104f4234:
  iStack_14 = 5;
  uVar6 = 0;
  do {
    uVar3 = uVar6 & 0xffff;
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)param_2 + uVar3 * 2 + 4);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0100((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar5), (int)(uVar3));
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)param_2 + uVar3 * 2 + 0xe);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0102((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar5), (int)(uVar3));
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)param_2 + uVar3 * 2 + 0x18);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0104((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar5), (int)(uVar3));
    if (uVar3 < 5) {
      uVar5 = *(uint16_t *)((int)param_2 + uVar3 * 2 + 0x22);
    }
    else {
      uVar5 = 0;
    }
    prime_b2y_lut_set_reg_0106((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar5), (int)(uVar3));
    iVar2 = iStack_14 + -1;
    bVar1 = 0 < iStack_14;
    uVar6 = uVar6 + 1;
    iStack_14 = iVar2;
  } while (bVar1 && iVar2 != 0);
  return;
}

/* @k10d dispatch_four_values_via_vtable @ 0x104f42ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Invokes four virtual methods on an object pointer, passing four consecutive 16-bit
 *   values from a parameter array.
 * summary:
 *   The function extracts a pointer from offset 0x10 of the first argument and uses it to
 *   call four distinct functions at fixed addresses (0x1044e56a, 0x1044e58a, 0x1044e59a,
 *   0x1044e57a). Each call passes the same object pointer and one of four 16-bit values
 *   from the second argument array. The specific roles of the target functions are unknown
 *   as they are not in the callee database.
 * @end */

void dispatch_four_values_via_vtable(int param_1,uint16_t *param_2)

{
  prime_b2y_lut_set_reg_0140((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*param_2));
  prime_b2y_lut_set_reg_0144((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(param_2[1]));
  prime_b2y_lut_set_reg_0146((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(param_2[2]));
  prime_b2y_lut_set_reg_0142((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(param_2[3]));
  return;
}

/* @k10d write_three_values_to_offset @ 0x104f4338
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void write_three_values_to_offset(int param_1,uint16_t *param_2)

{
  prime_sensor_fe_set_reg_8320((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(*param_2));
  prime_sensor_fe_set_reg_8322((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[1]));
  prime_sensor_fe_set_reg_8324((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[2]));
  return;
}

/* @k10d write_three_values_to_object @ 0x104f437c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void write_three_values_to_object(int param_1,uint16_t *param_2)

{
  prime_sensor_fe_set_reg_8326((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(*param_2));
  prime_sensor_fe_set_reg_8328((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[1]));
  prime_sensor_fe_set_reg_832a((uint32_t)(*(int *)(param_1 + 0xc) + 0x10), (ushort)(param_2[2]));
  return;
}

/* @k10d configure_sensor_readout_params_104f43c0 @ 0x104f43c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * @end */

void configure_sensor_readout_params_104f43c0(int param_1,void *param_2,uint32_t *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;
  uint uVar6;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x18),param_2);
  prime_sensor_fe_set_reg_8202(*(uint32_t *)(param_1 + 0xc),1);
  prime_sensor_fe_set_reg_8302(*(uint32_t *)(param_1 + 0xc),0);
  uVar1 = (uint)*(ushort *)((int)param_3 + 0x1e);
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
  prime_sensor_fe_set_reg_8212((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(uVar4), (short)(uVar3), (ushort)(uVar6));
  prime_sensor_fe_set_reg_8102((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(*param_3));
  switch(param_3[1]) {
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
  prime_b2y_lut_set_reg_0002_2(*(uint32_t *)(param_1 + 0x10),uVar5);
LAB_104f4532:
  prime_sensor_fe_set_reg_8204(*(uint32_t *)(param_1 + 0xc),param_3[4]);
  prime_sensor_fe_set_reg_8208(*(uint32_t *)(param_1 + 0xc),param_3[5]);
  prime_sensor_fe_set_reg_820c(*(uint32_t *)(param_1 + 0xc),param_3[6]);
  prime_sensor_fe_set_reg_8210(*(uint32_t *)(param_1 + 0xc),*(uint16_t *)(param_3 + 7));
  if (*(char *)(param_3 + 3) == '\0') {
    prime_b2y_lut_set_chroma_enable(*(uint32_t *)(param_1 + 0x10), 0);
    prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),0);
    uVar5 = 0;
    goto LAB_104f45c2;
  }
  prime_b2y_lut_set_chroma_enable(*(uint32_t *)(param_1 + 0x10), *(uint8_t *)(param_3 + 3));
  prime_sensor_fe_set_reg_8202_2(*(uint32_t *)(param_1 + 0xc),param_3[2]);
  iVar2 = param_3[2];
  if (iVar2 == 2) {
    prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),1);
    uVar5 = 0x101;
LAB_104f45f6:
    prime_b2y_lut_set_reg_0e00_2(*(uint32_t *)(param_1 + 0x10),uVar5);
  }
  else {
    if (iVar2 == 1) {
      uVar5 = 1;
LAB_104f45c2:
      prime_b2y_lut_set_reg_0e00(*(uint32_t *)(param_1 + 0x10),uVar5);
      uVar5 = 0x122;
      goto LAB_104f45f6;
    }
    if (iVar2 == 0) {
      uVar5 = 0;
      goto LAB_104f45c2;
    }
  }
  prime_sensor_fe_set_reg_8120(*(int *)(param_1 + 0xc) + 0x11,*(uint8_t *)(param_3 + 8));
  prime_sensor_fe_set_reg_8120_2(*(int *)(param_1 + 0xc) + 0x11,*(uint8_t *)((int)param_3 + 0x21));
  prime_sensor_fe_set_reg_8120_3(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x22));
  iVar2 = param_3[9];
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
  prime_sensor_fe_set_reg_8120_4(*(int *)(param_1 + 0xc) + 0x11,uVar5);
LAB_104f466e:
  prime_sensor_fe_set_reg_8124(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)(param_3 + 10));
  prime_sensor_fe_set_reg_8126(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x2a));
  prime_sensor_fe_set_reg_8128(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)(param_3 + 0xb));
  prime_sensor_fe_set_reg_812a(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x2e));
  prime_sensor_fe_set_reg_8280(*(int *)(param_1 + 0xc) + 0x11,*(uint8_t *)(param_3 + 0xc));
  prime_sensor_fe_set_reg_8282(*(int *)(param_1 + 0xc) + 0x11,*(uint16_t *)((int)param_3 + 0x32),
               *(uint16_t *)(param_3 + 0xd));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x14),-0x7fffffff,0x300);
  prime_sensor_fe_set_reg_8200(*(uint32_t *)(param_1 + 0xc),1);
  prime_b2y_lut_set_reg_0000(*(uint32_t *)(param_1 + 0x10),1);
  prime_sensor_fe_set_reg_8100(*(uint32_t *)(param_1 + 0xc),1);
  return;
}

/* @k10d init_timing_parameter_block @ 0x104f4722
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x44-byte heap-allocated structure with fixed timing values (64000,
 *   32000, 96000) and zeroed fields.
 * summary:
 *   Allocates a 0x44-byte block via heap_alloc if param_1 is NULL, then writes specific
 *   constants to the first four words (64000, 32000, 32000, 96000) and zeros the remaining
 *   fields up to offset 0x40. The caller is a verified constructor for a large class
 *   object, suggesting this initializes a sub-structure or member block within that object.
 *   The specific values resemble timing or frame-related parameters but the exact subsystem
 *   is not determinable from the code alone.
 * @end */

void init_timing_parameter_block(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x44), param_1 != (uint32_t *)0x0)) {
    *(uint8_t *)(param_1 + 0x10) = 0;
    *param_1 = 64000;
    param_1[1] = 32000;
    param_1[2] = 32000;
    param_1[3] = 96000;
    param_1[4] = 0;
    param_1[8] = 0;
    param_1[0xc] = 0;
    param_1[5] = 0;
    param_1[9] = 0;
    param_1[0xd] = 0;
    param_1[6] = 0;
    param_1[10] = 0;
    param_1[0xe] = 0;
    param_1[7] = 0;
    param_1[0xb] = 0;
    param_1[0xf] = 0;
  }
  return;
}
