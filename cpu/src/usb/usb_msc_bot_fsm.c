#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sys_param_mgr.h"
#include "usb_fsm_base.h"
#include "usb_msc_bot_fsm.h"
#include "usb_msc_bot_cmd_ops.h"

/* @k10d cls_105b7838_new @ 0x104af6ea
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b7838; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7838 (vtable 0x105b7838, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b7838; returns param_1
 * @end */
UsbMscBotFsm *usb_msc_bot_fsm_new(UsbMscBotFsm *self)
{
  if ((self != (UsbMscBotFsm *)0x0) ||
     (self = (UsbMscBotFsm *)heap_alloc((void *)sizeof(UsbMscBotFsm)), self != (UsbMscBotFsm *)0x0)) {
    usb_fsm_base_new((UsbFsmBase *)(uintptr_t)((cls_105b7da4 *)self));
    self->vtable = 0x105b7838/*ROM*/;
    self->cmd_dispatcher = (void *)0x0;
  }
  return self;
}

/* @k10d cls_105b7838_delete @ 0x104af726
 * name: verified (structural evidence: stores vtable 0x105b7838 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7838 (vtable 0x105b7838): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7838 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_msc_bot_fsm_delete(UsbMscBotFsm *self, uint param_2)
{
  if (self != (UsbMscBotFsm *)0x0) {
    self->vtable = 0x105b7838/*ROM*/;
    usb_fsm_base_delete((UsbFsmBase *)(uintptr_t)((int)(uintptr_t)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d call_helper_if_field_c_nonzero @ 0x104af75e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls destroy_lens_update_objects when the object's field at offset 0xc is non-zero.
 * summary:
 *   Checks the 4-byte field at offset 0xc of the object passed in param_1. If that field is
 *   non-zero, it invokes the single callee destroy_lens_update_objects with no arguments.
 *   This is virtual slot 2 of cls_105b7838. No other side effects are visible in the
 *   pseudocode.
 * @end */
void usb_msc_bot_fsm_abort(UsbMscBotFsm *self)
{
  if (self->cmd_dispatcher != (void *)0x0) {
    usbot_destroy_lens_update_objects((int)(uintptr_t)self->cmd_dispatcher);
  }
  return;
}

/* @k10d allocate_buffer_if_null @ 0x104af774
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x80-byte buffer via dispatch_by_type_field_104af7e6 if the first field of
 *   the object is null, otherwise returns 0.
 * summary:
 *   Checks if the first 4-byte field of the object pointed to by param_1 is zero. If it is,
 *   it calls dispatch_by_type_field_104af7e6 with the object pointer, size 0x80, and flag
 *   0, returning the result. If the field is non-zero, it returns 0. This is virtual method
 *   slot 3 of class cls_105b7838.
 * @end */
uint32_t usb_msc_bot_fsm_start(UsbMscBotFsm *self)
{
  uint32_t uVar1;

  if (self->active == 0) {
    uVar1 = (uint32_t)usb_msc_bot_fsm_step(self, 0x80, 0);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d FUN_104af78c @ 0x104af78c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 213_settings_manager (address-natural: after allocate_buffer_if_null 0x104af774)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_msc_bot_fsm_stop(UsbMscBotFsm *self)
{
  int iVar1;

  iVar1 = self->active;
  if (iVar1 == 1) {
    self->active = 0;
  }
  return iVar1 != 1;
}

/* @k10d call_helper_with_fixed_args_104af79e @ 0x104af79e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the input pointer and two fixed constants.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   dispatch_by_type_field_104af7e6, passing the pointer as the first argument, 0x40 as the
 *   second, and 0 as the third. It returns void. The specific role of the helper is
 *   unknown, so the behavior is described mechanically.
 * @end */
void usb_msc_bot_fsm_on_reset(UsbMscBotFsm *self)
{
  usb_msc_bot_fsm_step(self, 0x40, 0);
  return;
}

/* @k10d call_helper_with_fixed_args_104af7aa @ 0x104af7aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the input pointer and two fixed constants.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   dispatch_by_type_field_104af7e6 with that pointer, the constant 0x20, and 0. It returns
 *   void. The specific role of the helper is unknown, so the behavior is described
 *   mechanically as a wrapper call.
 * @end */
void usb_msc_bot_fsm_on_suspend(UsbMscBotFsm *self)
{
  usb_msc_bot_fsm_step(self, 0x20, 0);
  return;
}

/* @k10d call_helper_with_one_and_param @ 0x104af7b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls dispatch_by_type_field_104af7e6 with param_1, the constant 1, and param_2.
 * summary:
 *   A one-line wrapper that forwards its two arguments to dispatch_by_type_field_104af7e6,
 *   inserting the literal 1 as the second argument. No other operations, side effects, or
 *   globals are touched. The role of the callee is unknown, so the subsystem cannot be
 *   determined.
 * @end */
void usb_msc_bot_fsm_on_rx(UsbMscBotFsm *self, uint32_t arg)
{
  usb_msc_bot_fsm_step(self, 1, arg);
  return;
}

/* @k10d call_helper_with_constant_two_104af7c2 @ 0x104af7c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing the first argument, the constant 2, and the
 *   second argument.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   dispatch_by_type_field_104af7e6, inserting the constant value 2 as the second argument.
 *   It performs no other operations, has no visible side effects beyond the callee's
 *   behavior, and returns void. The specific role of the callee is unknown, so the
 *   wrapper's purpose is purely mechanical forwarding.
 * @end */
void usb_msc_bot_fsm_on_tx_done(UsbMscBotFsm *self, uint32_t arg)
{
  usb_msc_bot_fsm_step(self, 2, arg);
  return;
}

/* @k10d call_helper_with_three_args_104af7ce @ 0x104af7ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the input pointer and constants 3 and 0.
 * summary:
 *   This function is a thin wrapper that invokes dispatch_by_type_field_104af7e6, passing
 *   param_1 as the first argument, the integer 3 as the second, and 0 as the third. It
 *   performs no other operations and returns immediately after the call.
 * @end */
void usb_msc_bot_fsm_on_rx_stall(UsbMscBotFsm *self)
{
  usb_msc_bot_fsm_step(self, 3, 0);
  return;
}

/* @k10d call_helper_with_fixed_args_104af7da @ 0x104af7da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the input pointer and two fixed integer arguments.
 * summary:
 *   This function is a thin wrapper that invokes dispatch_by_type_field_104af7e6, passing
 *   param_1 as the first argument, 4 as the second, and 0 as the third. It performs no
 *   other operations and returns immediately after the call. The specific role of the
 *   helper is unknown as it is not named.
 * @end */
void usb_msc_bot_fsm_on_tx_stall(UsbMscBotFsm *self)
{
  usb_msc_bot_fsm_step(self, 4, 0);
  return;
}

/* @k10d dispatch_by_type_field_104af7e6 @ 0x104af7e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
bool usb_msc_bot_fsm_step(UsbMscBotFsm *self, int event, uint32_t arg)
{
  int iVar1;
  uint uVar2;
  bool bVar3;

  iVar1 = self->state;
  if (iVar1 == 1) {
    uVar2 = usb_msc_bot_fsm_state_cbw(self, event, arg);
  }
  else if (iVar1 == 2) {
    uVar2 = usb_msc_bot_fsm_state_data(self, (uint32_t)event, arg);
  }
  else if (iVar1 == 3) {
    uVar2 = usb_msc_bot_fsm_state_csw(self, event);
  }
  else {
    bVar3 = usb_msc_bot_fsm_state_idle(self, event);
    uVar2 = (uint)bVar3;
  }
  bVar3 = usb_fsm_base_set_state((UsbFsmBase *)(uintptr_t)((int *)self), uVar2);
  return bVar3;
}

/* @k10d set_flag_on_param_0x80 @ 0x104af836
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets the first word of param_1 to 1 and calls two helpers on param_1[3] when param_2
 *   equals 0x80.
 * summary:
 *   Checks if param_2 is 0x80. If so, it calls release_system_parameter_entries and
 *   invoke_virtual_update_callback with param_1[3] as the argument, then sets *param_1 to
 *   1. Returns true if param_2 was 0x80, false otherwise. The specific roles of the callees
 *   and the data structure are unknown.
 * @end */
bool usb_msc_bot_fsm_state_idle(UsbMscBotFsm *self, int event)
{
  if (event == 0x80) {
    release_system_parameter_entries((uint32_t)(uintptr_t)self->cmd_dispatcher);
    usbot_invoke_virtual_update_callback((uint32_t)(uintptr_t)self->cmd_dispatcher);
    self->active = 1;
  }
  return event == 0x80;
}

/* @k10d dispatch_control_command @ 0x104af868
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_bot_fsm_state_cbw(UsbMscBotFsm *self, int event, uint32_t arg)
{
  uint32_t uVar1;

  if (event == 0) {
    self->active = 0;
    return 1;
  }
  if (event == 0x40) {
    if (self->active == 1) {
      usbot_invoke_virtual_update_callback((uint32_t)(uintptr_t)self->cmd_dispatcher);
      return 1;
    }
  }
  else {
    if (event != 0x20) {
      if (event != 1) {
        return 0;
      }
      uVar1 = usb_msc_bot_fsm_exec_cbw(self, arg);
      return uVar1;
    }
    if (self->active == 1) {
      usbot_invoke_virtual_update_callback((uint32_t)(uintptr_t)self->cmd_dispatcher);
      return 1;
    }
  }
  return 0;
}

/* @k10d dispatch_param_two_handler @ 0x104af8c8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches on param_2 to call one of two helpers or clear the first argument, returning
 *   a small status code.
 * summary:
 *   Switches on param_2: case 0 zeroes *param_1; cases 1-2 call
 *   check_and_handle_status(param_1); cases 3-4 call call_helper_and_return_three(param_1);
 *   case 0x40 calls usbot_invoke_virtual_update_callback(param_1[3]) only when *param_1==1 and
 *   returns 1, else 0. Default returns 2. No camera-specific behavior is evident from the
 *   pseudocode or callees.
 * @end */
uint32_t usb_msc_bot_fsm_state_data(UsbMscBotFsm *self, uint32_t event, uint32_t arg)
{
  uint32_t uVar1;

  uVar1 = 2;
  switch(event) {
  case 0:
    self->active = 0;
    break;
  case 1:
  case 2:
    uVar1 = usb_msc_bot_fsm_exec_data(self, arg);
    break;
  case 3:
  case 4:
    uVar1 = usb_msc_bot_fsm_finish_to_csw(self);
    break;
  case 0x40:
    if (self->active == 1) {
      usbot_invoke_virtual_update_callback((uint32_t)(uintptr_t)self->cmd_dispatcher);
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  default:
    break;
  }
  return uVar1;
}

/* @k10d handle_state_transition_request @ 0x104af910
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_bot_fsm_state_csw(UsbMscBotFsm *self, int event)
{
  uint32_t uVar1;

  uVar1 = 1;
  if (event == 0) {
    self->active = 0;
    uVar1 = 3;
  }
  else if ((event == 2) || (event == 0x40)) {
    if (self->active == 1) {
      usbot_invoke_virtual_update_callback((uint32_t)(uintptr_t)self->cmd_dispatcher);
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d call_subroutine_and_return_status @ 0x104af966
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on a field of param_1 and returns 2 or 3 based on the helper's result.
 * summary:
 *   The function passes the value at offset 0xc of param_1 and param_2 to
 *   select_lens_fw_update_entry. If select_lens_fw_update_entry returns 0, it calls
 *   call_with_offset_c_field_104af9be with param_1 and returns 3; otherwise it returns 2.
 *   The specific roles of the callees and the meaning of the return codes are not
 *   determinable from the provided information.
 * @end */
uint32_t usb_msc_bot_fsm_exec_cbw(UsbMscBotFsm *self, uint32_t arg)
{
  uint32_t uVar1;

  if (usbot_select_lens_fw_update_entry((uint32_t *)self->cmd_dispatcher, arg) == 0) {
    usb_msc_bot_fsm_send_csw(self);
    uVar1 = 3;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}

/* @k10d check_and_handle_status @ 0x104af98e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status value from a sub-object and conditionally calls a handler, returning a
 *   status code.
 * summary:
 *   The function reads an integer from offset 0xc of the input object and passes it to
 *   call_helper_with_field8. If the result is zero, it calls
 *   call_with_offset_c_field_104af9be with the object pointer and returns 3. Otherwise, it
 *   returns 2. The specific roles of the callees and the object structure are unknown.
 * @end */
uint32_t usb_msc_bot_fsm_exec_data(UsbMscBotFsm *self, uint32_t arg)
{
  int iVar1;
  uint32_t uVar2;

  iVar1 = usbot_call_helper_with_field8((int)(uintptr_t)self->cmd_dispatcher, arg);
  if (iVar1 == 0) {
    usb_msc_bot_fsm_send_csw(self);
    uVar2 = 3;
  }
  else {
    uVar2 = 2;
  }
  return uVar2;
}

/* @k10d call_helper_and_return_three @ 0x104af9b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_bot_fsm_finish_to_csw(UsbMscBotFsm *self)
{
  usb_msc_bot_fsm_send_csw(self);
  return 3;
}

/* @k10d call_with_offset_c_field_104af9be @ 0x104af9be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at offset 0xc of the object in param_1 and passes it to
 *   send_lens_fw_update_packet.
 * summary:
 *   A one-line wrapper that dereferences param_1 + 0xc and forwards that value as the sole
 *   argument to send_lens_fw_update_packet. No other side effects or state changes are
 *   visible in this function. The role of send_lens_fw_update_packet is unknown, so the
 *   camera subsystem cannot be inferred.
 * @end */
void usb_msc_bot_fsm_send_csw(UsbMscBotFsm *self)
{
  usbot_send_lens_fw_update_packet((uint32_t)(uintptr_t)self->cmd_dispatcher);
  return;
}
