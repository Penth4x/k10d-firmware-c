#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_entry_mgr_264.h"
#include "sensor_sync_ctx.h"
#include "prime_jpeg_codec_driver.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "rtos_alarm.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"
#include "rtos_semaphore.h"
#include "service_registry.h"

/* @k10d clear_two_object_flags @ 0x1050019c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

uint32_t clear_two_object_flags(cls_105d4c70 *param_1)

{
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(param_1->field_0x14 + 0x10),0);
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(param_1->field_0x14 + 0x11),0);
  return 1;
}

/* @k10d cls_105d4c70_delete @ 0x10500086
 * name: verified (structural evidence: stores vtable 0x105d4c70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4c70 (vtable 0x105d4c70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4c70 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

void cls_105d4c70_delete(cls_105d4c70 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4c70 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105d4c70/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)(&DAT_105d4ca8/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[3] = (uint32_t)(&DAT_105d4cd0/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,2);
    rtos_alarm_delete((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]),0);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d4c70_new @ 0x104fffee
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105d4c70; returns param_1)
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4c70 (vtable 0x105d4c70, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105d4c70; returns param_1
 * @end */

uint32_t * cls_105d4c70_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x44), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)(param_1 + 1));
    rtos_alarm_new((RtosAlarm *)(param_1 + 3));
    *param_1 = (uintptr_t)(&DAT_105d4c70/*ROM*/);
    param_1[1] = (uintptr_t)(&DAT_105d4ca8/*ROM*/);
    param_1[4] = (uintptr_t)(&DAT_105d4cd0/*ROM*/);
    param_1[5] = 0;
    param_1[6] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 7));
    *(uint16_t *)(param_1 + 0xd) = 0;
    *(uint16_t *)((int)param_1 + 0x36) = 0;
    param_1[0xe] = 2;
    param_1[0xf] = 0;
    *(uint8_t *)(param_1 + 0x10) = 0;
    *(uint8_t *)((int)param_1 + 0x41) = 0;
    *(uint8_t *)((int)param_1 + 0x42) = 0;
  }
  return param_1;
}

/* @k10d configure_object_with_mode_flags @ 0x10500502
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object's sub-structure and applies a series of configuration calls based
 *   on flags in a parameter struct.
 * summary:
 *   The function calls set_pointer_and_clear_flag to initialize a sub-structure at offset
 *   0x1c, clears a field at 0x3c, and invokes a series of functions at 0x10452xxx that take
 *   the pointer at offset 0x14 as an argument. It interprets flags at offsets 0x24-0x28 of
 *   param_3 to determine specific configuration values (0-3) passed to 0x10452ce6. Finally,
 *   it branches based on the value at param_3+0x28 to call either
 *   configure_sensor_readout_params_10500602 or toggle_pointer_field_flags.
 * @end */

uint32_t configure_object_with_mode_flags(int param_1,int param_2,void *param_3)

{
  char cVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  *(uint32_t *)(param_1 + 0x3c) = 0;
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  if (*(char *)((int)param_3 + 0x24) == '\0') {
    prime_jpeg_dma_10452ce6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
    uVar2 = 0;
  }
  else {
    cVar1 = *(char *)((int)param_3 + 0x25);
    if (cVar1 == '\x02') {
      uVar2 = *(uint32_t *)(param_1 + 0x14);
      uVar3 = 1;
    }
    else if (cVar1 == '\x04') {
      uVar2 = *(uint32_t *)(param_1 + 0x14);
      uVar3 = 2;
    }
    else {
      uVar2 = *(uint32_t *)(param_1 + 0x14);
      if (cVar1 == '\b') {
        uVar3 = 3;
      }
      else {
        uVar3 = 0;
      }
    }
    prime_jpeg_dma_10452ce6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(uVar2)), (int)(uVar3));
    uVar2 = 1;
  }
  prime_jpeg_dma_10452f4a((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(uVar2));
  prime_jpeg_dma_10452e22((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_dma_10452d86((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452eae((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  if (*(int *)((int)param_3 + 0x28) == 1) {
    prime_jpeg_dma_10452bc4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
    configure_sensor_readout_params_10500602(param_1,param_3);
  }
  else if (*(int *)((int)param_3 + 0x28) == 2) {
    prime_jpeg_dma_10452bc4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(2));
    configure_sensor_readout_params_10500602(param_1,param_3);
  }
  else {
    toggle_pointer_field_flags(param_1);
  }
  return 0;
}

/* @k10d configure_sensor_readout_params_10500602 @ 0x10500602
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */

void configure_sensor_readout_params_10500602(int param_1,uint32_t *param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar2 = (uint)param_2[6] >> 9 & 0xffff;
  if (0x7fff < uVar2) {
    uVar2 = 0x7fff;
  }
  prime_jpeg_dma_10453098((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(uVar2));
  prime_jpeg_dma_1045302c((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(*param_2));
  prime_jpeg_dma_10453050((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[1]));
  prime_jpeg_dma_10453074((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[2]));
  prime_jpeg_dma_104530cc((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[3]));
  prime_jpeg_dma_10452f92((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_jpeg_dma_10452fb4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)((int)(uint)*(ushort *)(param_2 + 4) >> 1));
  prime_jpeg_dma_10452fd6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_jpeg_dma_10452ff8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)((int)param_2 + 0x12)));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 != 0) {
    iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x10),1);
  iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 == 0) {
    iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_104531a2((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  prime_jpeg_core_104534a8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453384((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  if (param_2[10] == 1) {
    uVar3 = 1;
  }
  else {
    uVar3 = 2;
  }
  prime_jpeg_core_104532f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(uVar3));
  prime_jpeg_core_1045342e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  initialize_white_balance_tables(param_1,param_2[8]);
  prime_jpeg_core_104535dc((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(*(uint16_t *)(param_2 + 5)));
  if (*(char *)(param_2 + 9) == '\0') {
    prime_jpeg_core_10453606((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(*(uint16_t *)((int)param_2 + 0x12)));
    iVar1 = *(int *)(param_1 + 0x14);
    uVar2 = (uint)*(ushort *)(param_2 + 4);
  }
  else {
    iVar1 = prime_jpeg_dma_10452d50((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
    if (iVar1 == 1) {
      uVar2 = 2;
    }
    else {
      iVar1 = prime_jpeg_dma_10452d50((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
      if (iVar1 == 2) {
        uVar2 = 4;
      }
      else {
        iVar1 = prime_jpeg_dma_10452d50((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
        uVar2 = 8;
        if (iVar1 != 3) {
          uVar2 = 1;
        }
      }
    }
    prime_jpeg_core_10453606((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(*(ushort *)((int)param_2 + 0x12) / uVar2));
    iVar1 = *(int *)(param_1 + 0x14);
    uVar2 = *(ushort *)(param_2 + 4) / uVar2;
  }
  prime_jpeg_core_10453630((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(iVar1 + 0x11)), (uint32_t)(uVar2));
  prime_jpeg_core_104533f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(*(char *)(param_2 + 0xb) != '\0'));
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0x2000);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0xff);
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),1);
  return;
}

/* @k10d dispatch_apex_mode_events @ 0x105001fe
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * purpose:
 *   Handles APEX mode change and parameter update events by updating state flags and
 *   calling subsystem helpers.
 * summary:
 *   The function branches on specific event IDs (param_2) and flags (param_3) to manage
 *   camera state. It updates bytes at offsets 0x40-0x42 of the object, calls
 *   toggle_pointer_field_flags and invoke_virtual_slot_two_104272e4 with various codes
 *   (0xe00001-0xe00004), and invokes functions at 0x1045xxxx which likely handle lens or
 *   exposure subsystem communication. The logic appears to coordinate mode transitions and
 *   parameter synchronization.
 * @end */

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

uint32_t dispatch_apex_mode_events(cls_105d4c70 *param_1,int param_2,uint param_3)

{
  uint32_t uVar1;
  uint16_t uVar3;
  int iVar2;
  
  if ((param_2 == -0x7ffffff2) && ((param_3 & 0x4000) != 0)) {
    if (param_1->field_0x3c == 2) {
      param_1->field_0x40 = '\0';
      param_1->field_0x41 = '\0';
      param_1->field_0x42 = '\0';
      toggle_pointer_field_flags((int)(param_1));
      async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,0xe00004,0x10);
    }
    if (param_1->field_0x3c == 1) {
      rtos_alarm_start((RtosAlarm *)&((uint32_t *)&(param_1->field_0x4))[2],5);
    }
  }
  if ((param_2 == -0x7ffffff1) && ((param_3 & 0x80) != 0)) {
    if (param_1->field_0x3c == 0) {
      prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)), (int)(1));
      uVar1 = call_virtual_slot_2_with_offset((int)param_1);
      async_listener_slot_notify((AsyncListenerSlot *)&param_1->field_0x1c,0xe00001,uVar1);
      prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(param_1->field_0x14 + 0x10),0);
      prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14)), (int)(0));
      prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)), (int)(1));
      param_1->field_0x40 = '\0';
      param_1->field_0x41 = '\0';
      param_1->field_0x42 = '\0';
    }
    else {
      param_1->field_0x40 = '\x01';
    }
  }
  if (param_2 == -0x7ffffff0) {
    if ((param_3 & 4) != 0) {
      param_1->field_0x40 = '\0';
      param_1->field_0x41 = '\0';
      param_1->field_0x42 = '\0';
      toggle_pointer_field_flags((int)(param_1));
      async_listener_slot_notify((AsyncListenerSlot *)&param_1->field_0x1c,0xe00004,0x10);
      rtos_alarm_stop((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
    }
    if ((param_3 & 8) != 0) {
      uVar3 = prime_jpeg_core_1045361a((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)));
      param_1->field_0x36 = uVar3;
      uVar3 = prime_jpeg_core_10453644((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)));
      param_1->field_0x34 = uVar3;
      iVar2 = prime_jpeg_core_1045334e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)));
      if (iVar2 == 0) {
        uVar1 = 0;
      }
      else if (iVar2 == 1) {
        uVar1 = 1;
      }
      else {
        uVar1 = 2;
        if (iVar2 != 2) {
          uVar1 = 3;
        }
      }
      param_1->field_0x38 = uVar1;
      toggle_pointer_field_flags((int)(param_1));
      uVar1 = call_virtual_slot_2_with_offset((int)param_1);
      async_listener_slot_notify((AsyncListenerSlot *)&param_1->field_0x1c,0xe00002,uVar1);
    }
    if ((param_3 & 0x20) != 0) {
      param_1->field_0x40 = '\0';
      param_1->field_0x41 = '\0';
      param_1->field_0x42 = '\0';
      toggle_pointer_field_flags((int)(param_1));
      rtos_alarm_stop((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
      async_listener_slot_notify((AsyncListenerSlot *)&param_1->field_0x1c,0xe00004,0xd);
    }
    if ((param_3 & 0x40) != 0) {
      param_1->field_0x41 = '\x01';
    }
    if ((param_3 & 0x80) != 0) {
      param_1->field_0x42 = '\x01';
    }
  }
  if ((param_1->field_0x40 != '\0') &&
     ((param_1->field_0x41 != '\0' || (param_1->field_0x42 != '\0')))) {
    prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)), (int)(1));
    prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(param_1->field_0x14 + 0x11),0);
    prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14)), (int)(0));
    prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(param_1->field_0x14 + 0x11)), (int)(1));
    param_1->field_0x40 = '\0';
    param_1->field_0x41 = '\0';
    param_1->field_0x42 = '\0';
    uVar1 = clamp_index_to_fifteen_105015dc((int)(param_1));
    async_listener_slot_notify((AsyncListenerSlot *)&param_1->field_0x1c,0xe00003,uVar1);
    rtos_alarm_stop((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
  }
  return 0;
}

/* @k10d empty_stub_105001ce @ 0x105001ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 264_settings_entry_manager (address-natural: after clear_two_object_flags 0x1050019c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_105001ce(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d init_object_with_three_calls_105001d0 @ 0x105001d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

void init_object_with_three_calls_105001d0(cls_105d4c70 *param_1)

{
  toggle_pointer_field_flags((uint32_t)param_1);
  rtos_alarm_stop((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
  async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,0xe00004,9);
  return;
}

/* @k10d init_object_with_virtual_calls_105000fa @ 0x105000fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

uint32_t init_object_with_virtual_calls_105000fa(cls_105d4c70 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  cls_1059e408 *pcVar3;
  int iVar4;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xc0);
  param_1->field_0x14 = uVar2;
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  pcVar3 = (cls_1059e408 *)&param_1->field_0x4;
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,pcVar3,0x8000000e/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,pcVar3,0x8000000f/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,pcVar3,0x80000010/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x1c))[1]), 1, 1);
  rtos_alarm_create((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
  return 1;
}

/* @k10d initialize_white_balance_tables @ 0x10500964
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * purpose:
 *   Populates white balance gain tables and computes scaled coefficients based on a
 *   sensitivity parameter.
 * summary:
 *   The function writes fixed lookup tables to memory offsets 4-11 relative to a base
 *   pointer derived from param_1. It then calculates scaled values from ROM tables at
 *   0x105d4a50 and 0x105d4a90 using a divisor derived from param_2 (likely ISO or
 *   sensitivity), clamping results to 1-255. Finally, it invokes three unknown functions at
 *   0x104534d2, 0x1045350a, and 0x10453546 to apply or commit these settings.
 * @end */

/* WARNING: Instruction at (ram,0x10500f86) overlaps instruction at (ram,0x10500f84)
    */

void initialize_white_balance_tables(int param_1,uint param_2)

{
  volatile uint8_t *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar8;
  
  puVar1 = (volatile uint8_t *)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(4));
  *puVar1 = 0;
  puVar1[1] = 1;
  puVar1[2] = 5;
  puVar1[3] = 1;
  puVar1[4] = 1;
  puVar1[5] = 1;
  puVar1[6] = 1;
  puVar1[7] = 1;
  puVar1[8] = 1;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1 = (volatile uint8_t *)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(5));
  *puVar1 = 0;
  puVar1[1] = 1;
  puVar1[2] = 2;
  puVar1[3] = 3;
  puVar1[4] = 4;
  puVar1[5] = 5;
  puVar1[6] = 6;
  puVar1[7] = 7;
  puVar1[8] = 8;
  puVar1[9] = 9;
  puVar1[10] = 10;
  puVar1[0xb] = 0xb;
  puVar1 = (volatile uint8_t *)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(6));
  *puVar1 = 0;
  puVar1[1] = 2;
  puVar1[2] = 1;
  puVar1[3] = 3;
  puVar1[4] = 3;
  puVar1[5] = 2;
  puVar1[6] = 4;
  puVar1[7] = 3;
  puVar1[8] = 5;
  puVar1[9] = 5;
  puVar1[10] = 4;
  puVar1[0xb] = 4;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 1;
  puVar1[0xf] = 0x7d;
  iVar2 = (int)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(7));
  iVar3 = 0xa2;
  do {
    iVar6 = iVar3 + -1;
    *(uint8_t *)(iVar6 + iVar2) = *(uint8_t *)(iVar3 + 0x105d4afd/*ROM*/);
    iVar3 = iVar6;
  } while (iVar6 != 0);
  puVar1 = (volatile uint8_t *)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(8));
  *puVar1 = 0;
  puVar1[1] = 3;
  puVar1[2] = 1;
  puVar1[3] = 1;
  puVar1[4] = 1;
  puVar1[5] = 1;
  puVar1[6] = 1;
  puVar1[7] = 1;
  puVar1[8] = 1;
  puVar1[9] = 1;
  puVar1[10] = 1;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1 = (volatile uint8_t *)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(9));
  *puVar1 = 0;
  puVar1[1] = 1;
  puVar1[2] = 2;
  puVar1[3] = 3;
  puVar1[4] = 4;
  puVar1[5] = 5;
  puVar1[6] = 6;
  puVar1[7] = 7;
  puVar1[8] = 8;
  puVar1[9] = 9;
  puVar1[10] = 10;
  puVar1[0xb] = 0xb;
  puVar1 = (volatile uint8_t *)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(10));
  *puVar1 = 0;
  puVar1[1] = 2;
  puVar1[2] = 1;
  puVar1[3] = 2;
  puVar1[4] = 4;
  puVar1[5] = 4;
  puVar1[6] = 3;
  puVar1[7] = 4;
  puVar1[8] = 7;
  puVar1[9] = 5;
  puVar1[10] = 4;
  puVar1[0xb] = 4;
  puVar1[0xc] = 0;
  puVar1[0xd] = 1;
  puVar1[0xe] = 2;
  puVar1[0xf] = 0x77;
  iVar2 = (int)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(0xb));
  iVar3 = 0xa2;
  do {
    iVar6 = iVar3 + -1;
    *(uint8_t *)(iVar6 + iVar2) = *(uint8_t *)(iVar3 + 0x105d4bcd/*ROM*/);
    iVar3 = iVar6;
  } while (iVar6 != 0);
  iVar3 = (int)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(0));
  iVar2 = (int)prime_jpeg_core_104536e2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (uint32_t)(1));
  if (param_2 < 0x1389) {
    uVar5 = 500000;
  }
  else {
    uVar5 = 10000 - param_2;
    param_2 = 0x32;
  }
  uVar5 = uVar5 / param_2;
  iVar6 = 0;
  iVar4 = 0xf;
  while( true ) {
    uVar8 = (*(byte *)(iVar6 + 0x105d4a50/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + iVar3) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a90/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + iVar2) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a51/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + 1 + iVar3) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a91/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + 1 + iVar2) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a52/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + 2 + iVar3) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a92/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + 2 + iVar2) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a53/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar6 + 3 + iVar3) = (char)uVar8;
    uVar8 = (*(byte *)(iVar6 + 0x105d4a93/*ROM*/) * uVar5 + 0x32) / 100;
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    *(char *)(iVar2 + iVar6 + 3) = (char)uVar8;
    iVar4 = iVar4 + -1;
    if (iVar4 < 0) break;
    iVar6 = iVar6 + 4;
  }
  iVar3 = *(int *)(param_1 + 0x14);
  prime_jpeg_core_104534d2((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(iVar3 + 0x11)), (byte)(0), (byte)(1), (byte)(1), (char)(1));   /* stack args: stock stores them at @(r15+3) */
  iVar3 = *(int *)(param_1 + 0x14);
  prime_jpeg_core_1045350a((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(iVar3 + 0x11)), (byte)(0), (byte)(1), (byte)(1), (byte)(1));   /* stack args: stock stores them at @(r15+3) */
  iVar3 = *(int *)(param_1 + 0x14);
  prime_jpeg_core_10453546((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(iVar3 + 0x11)), (byte)(0), (byte)(1), (byte)(1), (char)(1));   /* stack args: stock stores them at @(r15+3) */
  return;
}

/* @k10d toggle_pointer_field_flags @ 0x105004a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x14 of param_1 and issues a sequence of five calls to
 *   manipulate values at offsets 0x10 and 0x11 of that pointed-to structure.
 * summary:
 *   The function dereferences param_1 + 0x14 to obtain a base pointer. It then calls four
 *   distinct helper functions (0x10452b14, 0x104534a8, 0x104530f0, 0x10453156) with
 *   arguments derived from that base pointer and small integer constants (0, 1, 0x10,
 *   0x11). The pattern suggests initializing or resetting specific fields or flags within a
 *   structure located at the address stored in param_1 + 0x14. No camera-specific subsystem
 *   is identifiable from the mechanical operations alone.
 * @end */

void toggle_pointer_field_flags(int param_1)

{
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_core_104534a8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x10),0);
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  return;
}
