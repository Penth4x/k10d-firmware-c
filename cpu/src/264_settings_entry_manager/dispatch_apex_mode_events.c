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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_jpeg_codec_driver.h"
#include "rtos_alarm.h"
#include "async_listener_slot.h"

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
