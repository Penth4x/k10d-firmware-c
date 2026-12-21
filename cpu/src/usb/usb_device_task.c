#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "usb_device_cb_base.h"
#include "usb_mode_registry.h"
#include "scsi_handler_base.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include "usb_ep0_pipe.h"
#include "usb_device_task.h"

/* @k10d cls_105b7f68_new @ 0x104b3214
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105b7f68; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7f68 (vtable 0x105b7f68, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105b7f68; returns param_1
 * @end */
UsbDeviceTask *usb_device_task_new(UsbDeviceTask *self)
{
  if ((self != (UsbDeviceTask *)0x0) ||
     (self = (UsbDeviceTask *)heap_alloc((void *)sizeof(UsbDeviceTask)), self != (UsbDeviceTask *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(&self->vtable));
    rtos_task_new((RtosTask *)self->task_base);
    scsi_handler_base_new((ScsiHandlerBase *)&self->vtable_18);
    usb_device_cb_base_new((UsbDeviceCbBase *)(uintptr_t)((cls_105b82fc *)&self->vtable_1c));
    self->vtable = 0x105b7f68/*ROM*/;
    self->vtable_14 = 0x105b8068/*ROM*/;
    self->vtable_18 = 0x105b8080/*ROM*/;
    self->vtable_1c = 0x105b8108/*ROM*/;
    self->bus_state = 0xff;
    self->hdc_ctrl = (void *)0x0;
    self->ep0_pipe = (UsbEp0Pipe *)0x0;
    self->msc_pipe = (UsbMscDataPipe *)0x0;
    self->ptp_pipe = (UsbPtpDataPipe *)0x0;
    self->mode_ring = (void *)0x0;
    self->cur_mode = 0;
    self->pending_speed = 0;
    self->cur_speed = 0;
    self->evt_flag = (void *)0x0;
    self->event_cb = (void *)0x0;
  }
  return self;
}

/* @k10d cls_105b7f68_delete @ 0x104b32bc
 * name: verified (structural evidence: stores vtable 0x105b7f68 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7f68 (vtable 0x105b7f68): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7f68 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_device_task_delete(UsbDeviceTask *self, uint param_2)
{
  if (self != (UsbDeviceTask *)0x0) {
    self->vtable = 0x105b7f68/*ROM*/;
    self->vtable_14 = 0x105b8068/*ROM*/;
    self->vtable_18 = 0x105b8080/*ROM*/;
    self->vtable_1c = 0x105b8108/*ROM*/;
    usb_device_cb_base_delete((UsbDeviceCbBase *)(uintptr_t)((cls_105b82fc *)&self->vtable_1c), 0);
    scsi_handler_base_delete((ScsiHandlerBase *)&self->vtable_18, 0);
    rtos_task_delete((RtosTask *)self->task_base, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d allocate_and_init_subobject_104b333a @ 0x104b333a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a new object, stores it at offset 0x44, and initializes it with two helper
 *   calls.
 * summary:
 *   Calls cls_105a2af8_new(0) to allocate a new object. Stores the resulting pointer at
 *   param_1 + 0x44. If allocation succeeds, calls wait_flg_obj on the new object and
 *   rtos_task_alloc_and_create with parameters derived from param_1. Returns true if
 *   allocation succeeded.
 * @end */
bool usb_device_task_alloc(UsbDeviceTask *self)

{
  void *pvVar1;
  
  pvVar1 = (void *)rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)0x0));
  self->evt_flag = pvVar1;
  if (pvVar1 != 0) {
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(pvVar1), 0);
    rtos_task_alloc_and_create((RtosTask *)self->task_base,0x13,0x2000,4);
  }
  return pvVar1 != 0;
}

/* @k10d check_and_invoke_subobject @ 0x104b337c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x44 and, if set, invokes virtual slot 3 of the object at
 *   offset 0x24.
 * summary:
 *   The function first calls eventflag_clr_flg with the value at param_1+0x44 and -1. If
 *   that returns 0, it returns 0. Otherwise, it checks if the pointer at param_1+0x24 is
 *   non-null. If so, it performs a virtual call to slot 3 (offset 0x1c) of that sub-object
 *   with argument 0. If the virtual call returns 0, the function returns 0; otherwise, it
 *   returns 1. The specific role of eventflag_clr_flg and the sub-object is unknown.
 * @end */
uint32_t usb_device_task_start(UsbDeviceTask *self)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = rtos_event_flag_clear((RtosEventFlag *)(void *)((void*)(self->evt_flag)), 0xffffffff);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = (int)(uintptr_t)self->hdc_ctrl;
    if ((iVar1 != 0) &&
       (iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                          (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1,0), iVar1 == 0)) {
      return 0;
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d release_object_at_offset_0x44 @ 0x104b33c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases the object pointer stored at offset 0x44 by calling a helper and a virtual
 *   method.
 * summary:
 *   Checks if the pointer at param_1+0x44 is non-null. If so, calls eventflag_clr_flg with
 *   that pointer and -1. Then, if the pointer is still non-null, invokes virtual slot 1 of
 *   the object at that pointer with argument 3. This appears to be a cleanup or release
 *   operation for a sub-object.
 * @end */
void usb_device_task_teardown(UsbDeviceTask *self)

{
  void *pvVar1;
  
  if (self->evt_flag != 0) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(self->evt_flag)), (uint)(0xffffffff));
    pvVar1 = (void *)(self->evt_flag);
    if (pvVar1 != 0) {
      (((vtbl_entry*)(*(int *)((int)pvVar1 + 4)))[1].fn)
                ((int)*(short *)(*(int *)((int)pvVar1 + 4) + 8) + (int)pvVar1,3);
    }
  }
  return;
}

/* @k10d store_value_and_set_flag_104b33fe @ 0x104b33fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_040000(UsbDeviceTask *self,uint32_t param_2)

{
  self->pending_speed = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x40000);
  return;
}

/* @k10d set_flag_on_nested_object_104b3418 @ 0x104b3418
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_080000(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x80000);
  return;
}

/* @k10d set_flag_on_nested_object_104b342e @ 0x104b342e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_100000(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x100000);
  return;
}

/* @k10d store_value_and_set_flag_104b3446 @ 0x104b3446
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_200000(UsbDeviceTask *self,uint32_t param_2)

{
  self->pending_speed = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x200000);
  return;
}

/* @k10d call_helper_and_set_flag_104b3462 @ 0x104b3462
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_400000(UsbDeviceTask *self)

{
  usb_device_task_abort_pipes(self);
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x400000);
  return;
}

/* @k10d set_flag_on_nested_object_104b3482 @ 0x104b3482
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000001(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x1);
  return;
}

/* @k10d set_flag_on_nested_object_104b3496 @ 0x104b3496
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000002(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x2);
  return;
}

/* @k10d set_flag_on_nested_object_104b34aa @ 0x104b34aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000004(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x4);
  return;
}

/* @k10d set_flag_on_nested_object_104b34be @ 0x104b34be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000008(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x8);
  return;
}

/* @k10d set_flag_on_nested_object_104b34d2 @ 0x104b34d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000010(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x10);
  return;
}

/* @k10d set_flag_on_nested_object_104b34e6 @ 0x104b34e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000020(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x20);
  return;
}

/* @k10d call_subobject_if_flag_set @ 0x104b34fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on a sub-object pointer if a status field is non-zero, then sets a
 *   flag on another object.
 * summary:
 *   Checks if the integer at offset 0x2c of the input object is non-zero. If so, it calls
 *   store_result_at_offset_0x14_104b2e32 with that value and the other parameters. If that
 *   call returns non-zero, it calls set_flg_obj on the pointer at offset 0x44. Returns true
 *   if the flag was set, false otherwise.
 * @end */
bool usb_device_task_msc_stage_ctrl(UsbDeviceTask *self,uint32_t *param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((self->msc_pipe != 0) &&
     (iVar1 = usb_msc_data_pipe_stage_buf((UsbMscDataPipe *)(uintptr_t)(self->msc_pipe),param_2,param_3), iVar1 != 0)) {
    bVar2 = rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x40);
  }
  return bVar2;
}

/* @k10d set_flag_on_nested_object_104b352e @ 0x104b352e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000080(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x80);
  return;
}

/* @k10d set_flag_on_nested_object_104b3542 @ 0x104b3542
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_000100(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x100);
  return;
}

/* @k10d call_subobject_then_set_flag @ 0x104b3558
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on a sub-object pointer if present, then sets a flag on another sub-
 *   object.
 * summary:
 *   Checks if the field at offset 0x30 is non-null. If so, it calls
 *   store_result_at_offset_0x14_104b31b6 with that pointer, param_2, and param_3. If the
 *   helper returns non-zero, it calls set_flg_obj on the object pointer at offset 0x44.
 *   Returns true if the flag was set, false otherwise.
 * @end */
bool usb_device_task_ptp_stage_ctrl(UsbDeviceTask *self,uint32_t *param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((self->ptp_pipe != 0) &&
     (iVar1 = usb_ptp_data_pipe_stage_buf((UsbPtpDataPipe *)(uintptr_t)(self->ptp_pipe),param_2,param_3), iVar1 != 0)) {
    bVar2 = rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x200);
  }
  return bVar2;
}

/* @k10d FUN_104b358e @ 0x104b358e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_subobject_then_set_flag 0x104b3558)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_device_task_set_hdc(UsbDeviceTask *self, void *event_cb)

{
  if (event_cb != (void *)0x0) {
    self->event_cb = event_cb;
  }
  return event_cb != (void *)0x0;
}

/* @k10d FUN_104b359e @ 0x104b359e
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t usb_device_task_set_desc_mgr(UsbDeviceTask *self, void *hdc_ctrl)

{
  self->hdc_ctrl = hdc_ctrl;
  *(uint32_t *)((uint8_t *)hdc_ctrl + 0x10) = (uint32_t)(uintptr_t)&self->vtable_18;
  return 1;
}

/* @k10d call_two_object_helpers_104b35ae @ 0x104b35ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on fields at offsets 0x2c and 0x44 of a struct passed in
 *   param_1.
 * summary:
 *   The function dereferences param_1 and passes the 32-bit value at offset 0x2c to
 *   lazy_init_field_at_offset_0x18. It then passes the pointer value at offset 0x44 to
 *   set_flg_obj. No other operations or side effects are visible in the pseudocode.
 * @end */
/* virtual method; forwards its incoming r5..r7 to usb_msc_data_pipe_prep_rx ((UsbMscDataPipe *)(uintptr_t)(stock never sets them)) */
void usb_device_task_msc_rx(UsbDeviceTask *self,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  usb_msc_data_pipe_prep_rx((UsbMscDataPipe *)(uintptr_t)(self->msc_pipe),param_2,param_3,param_4);
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x400);
  return;
}

/* @k10d release_and_set_flag_on_object_104b35d6 @ 0x104b35d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a field at offset 0x2c and sets a flag on a pointer at offset 0x44.
 * summary:
 *   The function takes a single object pointer. It dereferences the 4-byte value at offset
 *   0x2c and passes it to check_and_set_flag_if_zero_104b2c9a. It then dereferences the
 *   pointer at offset 0x44 and passes it to set_flg_obj. The role of
 *   check_and_set_flag_if_zero_104b2c9a is unknown, and the specific flag set by
 *   set_flg_obj is not identifiable from the provided context.
 * @end */
void usb_device_task_msc_tx(UsbDeviceTask *self,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  usb_msc_data_pipe_prep_tx((UsbMscDataPipe *)(uintptr_t)(self->msc_pipe),param_2,param_3,param_4);
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x800);
  return;
}

/* @k10d set_flag_on_object_field_104b35fe @ 0x104b35fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_001000(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x1000);
  return;
}

/* @k10d set_flag_on_object_field_104b3614 @ 0x104b3614
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_002000(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x2000);
  return;
}

/* @k10d call_two_object_helpers_104b362a @ 0x104b362a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on fields at offsets 0x30 and 0x44 of the object passed in
 *   param_1.
 * summary:
 *   The function dereferences the pointer in param_1, passes the 32-bit value at offset
 *   0x30 to init_object_if_flag_zero, and passes the pointer at offset 0x44 to set_flg_obj.
 *   It performs no other operations and returns void. The specific roles of the object
 *   fields and the callees are not determinable from the provided pseudocode and callee
 *   list.
 * @end */
void usb_device_task_ptp_rx(UsbDeviceTask *self, uint32_t param_2, uint32_t param_3)
{
  usb_ptp_data_pipe_prep_tx((UsbPtpDataPipe *)(uintptr_t)(self->ptp_pipe), (uint32_t)param_2, (uint32_t)param_3);
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x10000);
  return;
}

/* @k10d release_and_set_flag_on_object_104b3652 @ 0x104b3652
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_ptp_tx(UsbDeviceTask *self, uint32_t param_2, uint32_t param_3)
{
  usb_ptp_data_pipe_prep_rx((UsbPtpDataPipe *)(uintptr_t)(self->ptp_pipe), (uint32_t)param_2, (uint32_t)param_3);
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x8000);
  return;
}

/* @k10d store_value_and_set_flag_104b367a @ 0x104b367a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_40000000(UsbDeviceTask *self,uint32_t param_2)

{
  self->cur_speed = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x40000000);
  return;
}

/* @k10d set_flag_on_object_field_104b3696 @ 0x104b3696
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_sig_80000000(UsbDeviceTask *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x80000000);
  return;
}

/* @k10d store_two_values_and_set_flag_104b36ae @ 0x104b36ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_task_set_mode_speed(UsbDeviceTask *self,uint32_t param_2,uint32_t param_3)

{
  self->cur_mode = param_2;
  self->cur_speed = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)self->evt_flag), 0x20000000);
  return;
}

/* @k10d poll_and_process_queue_items @ 0x104b36ce
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops polling a queue at param_1+0x44, processing each item until the queue is empty.
 * summary:
 *   The function enters a loop that calls eventflag_wai_flg with the pointer at
 *   param_1+0x44, a -1 timeout, an output index (iStack_c), and a global DAT_105a2af0. If
 *   an item is found (iStack_c != 0) and eventflag_clr_flg returns 0, the loop breaks. If
 *   the poll returns true, dispatch_flagged_subtasks is called with param_1 and the item
 *   index. After the loop exits, return_one is called with param_1 as a finalization step.
 *   The pattern suggests a message queue or event list consumer.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void usb_device_task_run(UsbDeviceTask *self, uint32_t param_2)
{
  bool bVar2;
  int iVar1;
  int iStack_c;
  
  iVar1 = _DAT_105a2af0/*ROM*/;
  while( true ) {
    iStack_c = 0;
    bVar2 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(self->evt_flag)), (uint32_t)(0xffffffff), (uint32_t *)(void *)((uint32_t *)(&iStack_c)), (int)(iVar1));
    if ((iStack_c != 0) && (iVar1 = rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(self->evt_flag)), (uint)iStack_c), iVar1 == 0)) break;
    iVar1 = _DAT_105a2af0/*ROM*/;
    if (bVar2) {
      iVar1 = usb_device_task_dispatch_ctrl(self,(uint)(iStack_c));
    }
  }
  usb_device_task_stub_one(self);
  return;
}

/* @k10d return_one @ 0x104b3730
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_device_task_stub_one(UsbDeviceTask *self)

{
  return 1;
}

/* @k10d dispatch_flagged_subtasks @ 0x104b3734
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes up to five helper functions based on distinct bit ranges in a 32-bit flag word.
 * summary:
 *   The function reads a global value from DAT_105a2af0 and returns it. It checks param_2
 *   against five specific bit masks (0x3ff, 0x7c0000, 0x3fc00, 0xc0000000, 0x20000000) and
 *   calls corresponding helper functions (dispatch_bitmask_operations through
 *   dispatch_event_flag_0x20000000) if the bits are set. The first helper receives both
 *   param_1 and the masked lower bits, while the others receive only param_1.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_device_task_dispatch_ctrl(UsbDeviceTask *self,uint param_2)

{
  uint32_t uVar1;
  
  uVar1 = _DAT_105a2af0/*ROM*/;
  if ((param_2 & 0x3ff) != 0) {
    usb_device_task_dispatch_bus(self,param_2 & 0x3ff);
  }
  if ((param_2 & 0x7c0000) != 0) {
    usb_device_task_dispatch_vbus(self, param_2 & 0x7c0000);
  }
  if ((param_2 & 0x3fc00) != 0) {
    usb_device_task_dispatch_pipes(self, param_2 & 0x3fc00);
  }
  if ((param_2 & 0xc0000000) != 0) {
    usb_device_task_dispatch_mode(self, param_2 & 0xc0000000);
  }
  if ((param_2 & 0x20000000) != 0) {
    usb_device_task_dispatch_cfg(self, param_2 & 0x20000000);
  }
  return uVar1;
}

/* @k10d dispatch_bitmask_operations @ 0x104b3792
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over set bits in param_2 and calls a corresponding callee with a pointer from
 *   param_1.
 * summary:
 *   The function acts as a bitmask dispatcher. It loops while param_2 is non-zero, checking
 *   each bit from 0 to 9. For specific bits, it clears the bit and calls one of eight
 *   distinct functions, passing either *(param_1 + 0x28), *(param_1 + 0x2c), or *(param_1 +
 *   0x30) as the argument. Bits 3 and 4 are cleared without invoking any callee. The role
 *   of the specific operations is unknown as the callees are unnamed.
 * @end */
/* WARNING: Instruction at (ram,0x104b37a6) overlaps instruction at (ram,0x104b37a4)
    */

void usb_device_task_dispatch_bus(UsbDeviceTask *self,uint param_2)

{
  bool bVar1;
  
  if (param_2 != 0) {
    do {
      if ((param_2 & 1) == 0) {
        if ((param_2 & 2) == 0) {
          if ((param_2 & 4) == 0) {
            if ((param_2 & 8) == 0) {
              if ((param_2 & 0x10) == 0) {
                if ((param_2 & 0x20) == 0) {
                  if ((param_2 & 0x40) == 0) {
                    if ((param_2 & 0x80) == 0) {
                      if ((param_2 & 0x100) == 0) {
                        if ((param_2 & 0x200) != 0) {
                          param_2 = param_2 & 0xfffffdff;
                          usb_ptp_data_pipe_notify_ctrl((UsbPtpDataPipe *)(uintptr_t)((int *)((uint32_t)(uintptr_t)self->ptp_pipe)));
                        }
                        bVar1 = param_2 == 0;
                      }
                      else {
                        param_2 = param_2 & 0xfffffeff;
                        usb_ptp_data_pipe_on_tx_done((UsbPtpDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->ptp_pipe));
                        bVar1 = param_2 == 0;
                      }
                    }
                    else {
                      param_2 = param_2 & 0xffffff7f;
                      usb_ptp_data_pipe_on_rx_done((UsbPtpDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->ptp_pipe));
                      bVar1 = param_2 == 0;
                    }
                  }
                  else {
                    param_2 = param_2 & 0xffffffbf;
                    usb_msc_data_pipe_notify_ctrl((UsbMscDataPipe *)(uintptr_t)((int *)((uint32_t)(uintptr_t)self->msc_pipe)));
                    bVar1 = param_2 == 0;
                  }
                }
                else {
                  param_2 = param_2 & 0xffffffdf;
                  usb_msc_data_pipe_on_tx_done((UsbMscDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->msc_pipe));
                  bVar1 = param_2 == 0;
                }
              }
              else {
                param_2 = param_2 & 0xffffffef;
                usb_msc_data_pipe_on_rx_done((UsbMscDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->msc_pipe));
                bVar1 = param_2 == 0;
              }
            }
            else {
              param_2 = param_2 & 0xfffffff7;
              bVar1 = param_2 == 0;
            }
          }
          else {
            param_2 = param_2 & 0xfffffffb;
            bVar1 = param_2 == 0;
          }
        }
        else {
          param_2 = param_2 & 0xfffffffd;
          usb_ep0_pipe_clear_stall((UsbEp0Pipe *)(uintptr_t)((uint32_t)(uintptr_t)self->ep0_pipe));
          bVar1 = param_2 == 0;
        }
      }
      else {
        param_2 = param_2 & 0xfffffffe;
        usb_ep0_pipe_stall((UsbEp0Pipe *)(uintptr_t)((uint32_t)(uintptr_t)self->ep0_pipe));
        bVar1 = param_2 == 0;
      }
    } while (!bVar1);
  }
  return;
}

/* @k10d dispatch_object_flags @ 0x104b38d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_task_dispatch_vbus(UsbDeviceTask *self,uint param_2)

{
  int iVar1;
  
  while (param_2 != 0) {
    if ((param_2 & 0x40000) != 0) {
      param_2 = param_2 & 0xfffbffff;
      usb_device_task_set_speed(self,self->pending_speed);
      iVar1 = *(int *)self->event_cb;
      (((vtbl_entry*)(iVar1))[3].fn)
                ((int)(uintptr_t)self->event_cb + (int)((vtbl_entry*)(iVar1))[3].adj,
                 self->pending_speed);
    }
    if ((param_2 & 0x80000) != 0) {
      param_2 = param_2 & 0xfff7ffff;
    }
    if ((param_2 & 0x100000) != 0) {
      param_2 = param_2 & 0xffefffff;
      usb_device_task_reset_all(self);
      iVar1 = *(int *)self->event_cb;
      (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->event_cb + (int)((vtbl_entry*)(iVar1))[2].adj);
    }
    if ((param_2 & 0x200000) != 0) {
      param_2 = param_2 & 0xffdfffff;
      usb_device_task_set_speed(self,self->pending_speed);
      iVar1 = *(int *)self->event_cb;
      (((vtbl_entry*)(iVar1))[1].fn)
                ((int)(uintptr_t)self->event_cb + (int)*(short *)(iVar1 + 8),
                 self->pending_speed);
    }
    if ((param_2 & 0x400000) != 0) {
      param_2 = param_2 & 0xffbfffff;
      iVar1 = *(int *)self->event_cb;
      (((vtbl_entry*)(iVar1))[3].fn)
                ((int)(uintptr_t)self->event_cb + (int)((vtbl_entry*)(iVar1))[3].adj,
                 self->pending_speed);
    }
  }
  return;
}

/* @k10d dispatch_subsystem_init_flags @ 0x104b39d6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally invokes six subsystem initialization routines based on bits in a flag
 *   word.
 * summary:
 *   The function takes a base pointer and a 32-bit flag parameter. It checks specific bits
 *   (0x400 through 0x10000) and calls corresponding helper functions, passing either the
 *   value at offset 0x2c or 0x30 of the base pointer as an argument. The callees are
 *   unnamed, so the specific subsystems being initialized are not identifiable from the
 *   provided context.
 * @end */
void usb_device_task_dispatch_pipes(UsbDeviceTask *self,uint param_2)

{
  if ((param_2 & 0x400) != 0) {
    usb_msc_data_pipe_start_rx((UsbMscDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->msc_pipe));
  }
  if ((param_2 & 0x800) != 0) {
    usb_msc_data_pipe_start_tx((UsbMscDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->msc_pipe));
  }
  if ((param_2 & 0x1000) != 0) {
    usb_msc_data_pipe_stall_rx((UsbMscDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->msc_pipe));
  }
  if ((param_2 & 0x2000) != 0) {
    usb_msc_data_pipe_stall_tx((UsbMscDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->msc_pipe));
  }
  if ((param_2 & 0x8000) != 0) {
    usb_ptp_data_pipe_start_rx((UsbPtpDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->ptp_pipe));
  }
  if ((param_2 & 0x10000) != 0) {
    usb_ptp_data_pipe_start_tx((UsbPtpDataPipe *)(uintptr_t)((uint32_t)(uintptr_t)self->ptp_pipe));
  }
  return;
}

/* @k10d dispatch_two_virtual_flags_104b3a5e @ 0x104b3a5e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Processes two flag bits in param_2, invoking virtual methods on objects stored in
 *   param_1.
 * summary:
 *   The function loops while param_2 is non-zero. If bit 30 (0x40000000) is set, it clears
 *   the bit and calls virtual slot 5 (offset 0x2c) on an object found at *(param_1+0x24)+4,
 *   passing a this-adjusted pointer and the value at param_1+0x40. If bit 31 (0x80000000)
 *   is set, it clears the bit, calls invoke_virtual_slot_and_clear_flags(param_1), and then
 *   calls virtual slot 2 (offset 0x14) on the object at *(param_1+0x48) with a this-
 *   adjusted pointer. The specific subsystem is not identifiable from the pseudocode alone.
 * @end */
void usb_device_task_dispatch_mode(UsbDeviceTask *self,uint param_2)

{
  int iVar1;
  
  while (param_2 != 0) {
    if ((param_2 & 0x40000000) != 0) {
      param_2 = param_2 & 0xbfffffff;
      iVar1 = *(int *)((int)(uintptr_t)self->hdc_ctrl + 4);
      (((vtbl_entry*)(iVar1))[5].fn)
                ((int)(uintptr_t)self->hdc_ctrl + (int)((vtbl_entry*)(iVar1))[5].adj,
                 self->cur_speed);
    }
    if ((param_2 & 0x80000000/*SDRAM*/) != 0) {
      param_2 = param_2 & 0x7fffffff;
      usb_device_task_reset_all(self);
      iVar1 = *(int *)self->event_cb;
      (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->event_cb + (int)((vtbl_entry*)(iVar1))[2].adj);
    }
  }
  return;
}

/* @k10d update_object_state_and_dispatch_104b3ade @ 0x104b3ade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_task_set_speed(UsbDeviceTask *self,int param_2)

{
  int iVar1;
  
  if (param_2 != (int)self->cur_speed) {
    self->cur_speed = (uint32_t)param_2;
    usb_mode_registry_switch((UsbModeRegistry *)(uintptr_t)((byte *)self->mode_ring),(ushort)(self->cur_mode),(short)(param_2));
  }
  usb_ep0_pipe_send_status((UsbEp0Pipe *)(uintptr_t)((int *)((uint32_t)(uintptr_t)self->ep0_pipe)));
  iVar1 = *(int *)self->msc_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->msc_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)self->ptp_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->ptp_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  return;
}

/* @k10d invoke_virtual_slot_and_clear_flags @ 0x104b3b3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_task_reset_all(UsbDeviceTask *self)

{
  int iVar1;
  
  iVar1 = *(int *)((int)(uintptr_t)self->hdc_ctrl + 4);
  (((vtbl_entry*)(iVar1))[6].fn)((int)(uintptr_t)self->hdc_ctrl + (int)((vtbl_entry*)(iVar1))[6].adj);
  self->pending_speed = 0;
  self->cur_speed = 0;
  return;
}

/* @k10d dispatch_event_flag_0x20000000 @ 0x104b3b6a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Checks bit 29 of param_2 and, if set, invokes a virtual method on an object stored at
 *   param_1+0x48.
 * summary:
 *   The function loops while param_2 is non-zero, but only acts when bit 29 (0x20000000) is
 *   set. It clears that bit and calls check_entry_condition_in_table with a pointer from
 *   param_1+0x34. If that call returns non-zero, it performs a virtual call (slot 4) on the
 *   object at param_1+0x48, passing arguments from param_1+0x38 and param_1+0x40. The role
 *   of the specific event or object is not determinable from the provided context.
 * @end */
void usb_device_task_dispatch_cfg(UsbDeviceTask *self,uint param_2)

{
  int iVar1;
  
  while (param_2 != 0) {
    if ((param_2 & 0x20000000) != 0) {
      param_2 = param_2 & 0xdfffffff;
      iVar1 = usb_mode_registry_switch((UsbModeRegistry *)(uintptr_t)((byte *)self->mode_ring),(ushort)(self->cur_mode),(short)(self->cur_speed));
      if (iVar1 != 0) {
        iVar1 = *(int *)self->event_cb;
        (((vtbl_entry*)(iVar1))[4].fn)
                  ((int)(uintptr_t)self->event_cb + (int)((vtbl_entry*)(iVar1))[4].adj,
                   self->cur_mode,self->cur_speed);
      }
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_two_on_two_objects_104b3bca @ 0x104b3bca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_task_abort_pipes(UsbDeviceTask *self)

{
  int iVar1;
  
  iVar1 = *(int *)self->msc_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->msc_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)self->ptp_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->ptp_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  return;
}
