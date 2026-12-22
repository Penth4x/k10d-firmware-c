#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_param_mgr.h"
#include "usb_event_task.h"
#include "rtos_task.h"
#include "usb_device_facade.h"
#include "settings_snapshot.h"
#include "settings_dispatcher_mgr.h"
#include "usb_msc_session.h"
#include "usb_task_mgr.h"
#include "camera_mode_ops_b.h"

/* @k10d get_sram_buffer_pointer @ 0x104b0288
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a fixed SDRAM address, initializing it once via two unknown helper calls.
 * summary:
 *   Checks the global flag iRam80049208; if zero, sets it to 1 and calls
 *   alloc_and_zero_small_struct_104b046c and prepend_to_singly_linked_list with SDRAM
 *   arguments. Always returns the constant SDRAM address 0x800491fc. The specific role of
 *   the buffer or the initialization helpers is not determinable from the provided
 *   pseudocode and unnamed callees.
 * @end */
UsbTaskMgr *usb_task_mgr_get_instance(void)
{
  if (iRam80049208 == 0) {
    iRam80049208 = 1;
    usb_task_mgr_new((UsbTaskMgr *)0x800491fc/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800106b0/*SDRAM*/);
  }
  return (UsbTaskMgr *)0x800491fc/*SDRAM*/;
}

/* @k10d init_object_with_two_ids_104b02ba @ 0x104b02ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a new object instance and registers it with a parent container using two
 *   identifier values.
 * summary:
 *   The function allocates a new object via cls_105b7994_new and stores the pointer in
 *   param_1. It calls a virtual method on an object obtained from
 *   get_or_create_singleton_object_104ea7f6, passing param_2. It then invokes two functions
 *   at 0x104afcb2 with arguments 1 and 2, respectively, passing values derived from puVar1
 *   and piVar2. Finally, it calls call_helper_on_field_at_offset_0x40 on piVar2.
 * @end */
void usb_task_mgr_init(UsbTaskMgr *self, uint32_t cfg)
{
  UsbMscSession *msc;
  int *piVar2;
  UsbEventTask *task;
  uint32_t uVar4;
  uint32_t uVar5;

  msc = usb_msc_session_get_instance();
  piVar2 = (int *)get_or_create_singleton_object_104ea7f6();
  usb_msc_session_init(msc, cfg);
  (((vtbl_entry *)(*piVar2))[2].fn)((int)((vtbl_entry *)(*piVar2))[2].adj + (int)(uintptr_t)piVar2, cfg);
  usb_task_mgr_init_vendor_ctx(self);
  task = usb_event_task_new((UsbEventTask *)0x0, 2);
  self->event_task = task;
  (((vtbl_entry *)(uintptr_t)task->vtable)[3].fn)((int)(uintptr_t)task + ((vtbl_entry *)(uintptr_t)task->vtable)[3].adj, 0);
  usb_event_task_register_mode(self->event_task, 1, (UsbFsmBase *)msc->bot_fsm, (void *)0x0);
  task = self->event_task;
  uVar4 = FUN_104eac02((int)(uintptr_t)piVar2);
  uVar5 = FUN_104eabfc((int)(uintptr_t)piVar2);
  usb_event_task_register_mode(task, 2, (UsbFsmBase *)(uintptr_t)uVar4, (void *)(uintptr_t)uVar5);
  usb_device_facade_get_instance();
  uVar4 = usb_device_facade_get_hdc_iface();
  usb_msc_session_set_transport(msc, (void *)(uintptr_t)uVar4);
  FUN_104eab7a((int)(uintptr_t)piVar2, (uint32_t)(uintptr_t)(self->event_task == (UsbEventTask *)0x0 ? (void *)0x0 : (void *)&self->event_task->vtable_1c));
  call_helper_on_field_at_offset_0x40(piVar2, cfg);
  return;
}

/* @k10d invoke_virtual_slot_with_zero @ 0x104b03a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helpers then invokes virtual slot 3 of an object with argument 0.
 * summary:
 *   The function first calls get_or_init_sram_buffer_104af136 and
 *   call_three_init_routines_104af1dc. It then loads a pointer from offset 0x10 of the
 *   object in param_1 and performs a virtual call to slot 3 (offset 0x24) with a this-
 *   adjustment from offset 0x20 and a single argument of 0. The specific subsystem is not
 *   identifiable from the available callees.
 * @end */
void usb_task_mgr_start(UsbTaskMgr *self, uint32_t param_x1)
{
  int iVar1;

  (void)param_x1;
  usb_msc_session_start(usb_msc_session_get_instance());
  iVar1 = (int)self->event_task->vtable;
  (((vtbl_entry *)iVar1)[4].fn)((int)(uintptr_t)self->event_task + (int)((vtbl_entry *)iVar1)[4].adj, 0);
  return;
}

/* @k10d invoke_virtual_slot_two_and_call_two_helpers @ 0x104b03d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object if non-null, then calls two unnamed helper
 *   functions.
 * summary:
 *   Reads the first pointer from param_1; if non-null, performs a Cfront-style virtual call
 *   to slot 2 (offset 0x10 in the vtable pointer, slot index (0xc-4)/8=1? actually
 *   (0xc-4)/8=1, wait: offset 0xc in vtable means slot (0xc-4)/8 = 1, but the this-adjust
 *   is from offset 8. Let me re-read: `(**(code **)(*(int *)(iVar1 + 0x10) + 0xc))` -
 *   vtable ptr at iVar1+0x10, entry at +0xc. Slot = (0xc - 4)/8 = 1. So it's slot 1, not 2.
 *   The this-adjust is `*(short *)(*(int *)(iVar1 + 0x10) + 8)`. It passes 3 as the second
 *   argument. Then calls get_or_init_sram_buffer_104af136 and release_three_object_handles
 *   unconditionally. The callees are unnamed, so the subsystem is unclear.
 * @end */
void usb_task_mgr_teardown(UsbTaskMgr *self)
{
  UsbEventTask *task;

  task = self->event_task;
  if (task != (UsbEventTask *)0x0) {
    (((vtbl_entry *)(uintptr_t)task->vtable)[1].fn)(*(short *)((uintptr_t)task->vtable + 8) + (int)(uintptr_t)task, 3);
  }
  usb_msc_session_teardown(usb_msc_session_get_instance());
  return;
}

/* @k10d call_single_helper_on_object_104b0406 @ 0x104b0406
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the first word of the passed object pointer.
 * summary:
 *   The function takes a pointer to an undefined4, dereferences it, and passes that value
 *   as the sole argument to rtos_task_start. It is called as virtual method slot 5 of
 *   class cls_105b8204. No other operations or side effects are visible in the pseudocode.
 * @end */
void usb_task_mgr_diag_stack(UsbTaskMgr *self)
{
  rtos_task_start((RtosTask *)self->event_task);
  return;
}

/* @k10d FUN_104b0416 @ 0x104b0416
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_task_mgr_set_callback(UsbTaskMgr *self, void *cb)
{
  self->event_task->status_cb = cb;
  return;
}

/* @k10d FUN_104b041e @ 0x104b041e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_task_mgr_set_transport(UsbTaskMgr *self, void *transport)
{
  self->event_task->transport_cb = transport;
  return;
}

/* @k10d FUN_104b0426 @ 0x104b0426
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void *usb_task_mgr_get_ep_iface(UsbTaskMgr *self)
{
  if (self->event_task == (UsbEventTask *)0x0) {
    return (void *)0x0;
  }
  return (void *)&self->event_task->vtable_18;
}

/* @k10d FUN_104b0436 @ 0x104b0436
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void *usb_task_mgr_get_vendor_iface(UsbTaskMgr *self)
{
  if (self->vendor_cmd_ctx == (void *)0x0) {
    return (void *)0x0;
  }
  return (void *)((uint8_t *)self->vendor_cmd_ctx + 4);
}

/* @k10d forward_params_to_unnamed_callee @ 0x104b0446
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an integer from get_or_init_sram_buffer_104af136 and forwards it with the
 *   caller's arguments to build_pointer_array_from_sources.
 * summary:
 *   This function acts as a thin wrapper. It calls get_or_init_sram_buffer_104af136 to
 *   obtain an integer value, then passes that value along with param_2, param_3, and
 *   param_4 to build_pointer_array_from_sources. No other side effects or memory operations
 *   are visible in the pseudocode.
 * @end */
void usb_task_mgr_init_luns(UsbTaskMgr *self, void **media_drvs, void **leds, int count)
{
  UsbMscSession *msc;

  (void)self;
  msc = usb_msc_session_get_instance();
  usb_msc_session_init_luns(msc, media_drvs, leds, count);
  return;
}

/* @k10d alloc_and_zero_small_struct_104b046c @ 0x104b046c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte heap block (or uses a provided pointer) and zeroes its three words.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(0xc) to obtain a 12-byte block; on success (or if
 *   a non-NULL pointer was passed) it writes 0 to the first three 32-bit words of the
 *   block. The allocated pointer is not returned to the caller, so the caller must already
 *   hold a reference or this is a fire-and-forget initialization helper. No camera-specific
 *   MMIO or subsystem behavior is visible.
 * @end */
void usb_task_mgr_new(UsbTaskMgr *self)
{
  if ((self != (UsbTaskMgr *)0x0) ||
     (self = (UsbTaskMgr *)heap_alloc((void *)sizeof(UsbTaskMgr)), self != (UsbTaskMgr *)0x0)) {
    self->event_task = (UsbEventTask *)0x0;
    self->settings_snap = (SettingsSnapshot *)0x0;
    self->vendor_cmd_ctx = (void *)0x0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104b0490 @ 0x104b0490
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_task_mgr_delete(UsbTaskMgr *self, uint param_2)
{
  if ((self != (UsbTaskMgr *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d init_object_with_two_ids_104b04a8 @ 0x104b04a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_task_mgr_init_vendor_ctx(UsbTaskMgr *self)
{
  SettingsDispatcherMgr *disp_mgr;
  uint32_t uVar3;
  SettingsSnapshot *snap;
  void *ctx;
  UsbMscSession *msc;

  disp_mgr = settings_disp_mgr_get_instance();
  uVar3 = *(uint32_t *)((uint8_t *)disp_mgr + 4);
  snap = settings_snap_new((SettingsSnapshot *)0x0);
  self->settings_snap = snap;
  ctx = (void *)(uintptr_t)cls_105d8b38_new(0);
  self->vendor_cmd_ctx = ctx;
  *(uint32_t *)((uint8_t *)ctx + 8) = (uint32_t)(uintptr_t)self->settings_snap;
  *(uint32_t *)((uint8_t *)self->vendor_cmd_ctx + 0x10) = uVar3;
  msc = usb_msc_session_get_instance();
  usb_msc_session_set_ext_arg(msc, (uint32_t)(uintptr_t)self->vendor_cmd_ctx);
  return;
}
