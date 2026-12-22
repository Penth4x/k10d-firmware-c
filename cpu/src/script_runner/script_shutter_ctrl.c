#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "settings_snapshot.h"
#include "settings_dispatcher_mgr.h"
#include "script_shutter_ctrl.h"

/* @k10d initialize_sram_object_once_104b743a @ 0x104b743a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Performs a one-time initialization of a SDRAM object at 0x800495c0 guarded by a flag.
 * summary:
 *   Checks the global flag iRam80049e34; if zero, sets it to 1, calls cls_105b8a04_new to
 *   construct an object at 0x800495c0, and calls prepend_to_singly_linked_list with
 *   0x80010778. Returns the pointer 0x800495c0. The role of the constructed object and the
 *   second callee is not determinable from the provided information.
 * @end */
ScriptShutterCtrl *script_shutter_ctrl_get_instance(void)
{
  if (iRam80049e34 == 0) {
    iRam80049e34 = 1;
    script_shutter_ctrl_new((ScriptShutterCtrl *)0x800495c0/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)(0x80010778/*SDRAM*/));
  }
  return (ScriptShutterCtrl *)0x800495c0/*SDRAM*/;
}

/* @k10d call_subroutine_with_offset_104b746c @ 0x104b746c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Calls a single subroutine with the first argument offset by 0x10.
 * summary:
 *   The function takes a single integer parameter and immediately calls
 *   settings_snap_clear_words with the value of param_1 plus 0x10. It acts as a thin wrapper or
 *   thunk that adjusts the pointer or value before delegating to the callee. No other
 *   operations or side effects are visible in this function itself.
 * @end */
void script_shutter_ctrl_clear_words(ScriptShutterCtrl *self)
{
  settings_snap_clear_words(&self->snap);
  return;
}

/* @k10d camera_shutter_trigger @ 0x104b7480
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed forward_three_args_with_offset)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Forwards three arguments to a callee, adding 0x10 to the first argument.
 * summary:
 *   This function is a thin wrapper that calls settings_snap_set_word with param_1 +
 *   0x10, param_2, and param_3. It performs no other operations or side effects. The prior
 *   analysis suggesting this is a shutter trigger is not supported by the pseudocode, which
 *   shows only a single indirect call with an offset adjustment.
 * @end */
/* FIRES THE SHUTTER (interval engine core). */

void script_shutter_ctrl_set_word(ScriptShutterCtrl *self, uint32_t val, int idx)
{
  settings_snap_set_word(&self->snap, val, idx);
  return;
}

/* @k10d read_state_at_offset_16 @ 0x104b7494
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
uint32_t script_shutter_ctrl_get_word(ScriptShutterCtrl *self, int idx)
{
  uint32_t uVar1;

  uVar1 = settings_snap_get_word(&self->snap, idx);
  return uVar1;
}

/* @k10d read_field_at_offset_0x10_104b74a8 @ 0x104b74a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from a structure field at offset 0x10 via a helper.
 * summary:
 *   Takes a pointer in param_1, adds 0x10 to it, and passes the resulting address to
 *   settings_snap_data_ptr. Returns the value produced by that callee. The callee's role is
 *   unknown, so the specific data being accessed cannot be determined.
 * @end */
uint32_t *script_shutter_ctrl_data_ptr(ScriptShutterCtrl *self)
{
  return settings_snap_data_ptr(&self->snap);
}

/* @k10d invoke_object_callback_and_store_result @ 0x104b74bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object and stores the return value in a struct field.
 * summary:
 *   The function writes two bytes from parameters to offsets 0x868 and 0x869 of the object.
 *   It then invokes a virtual function (slot 4) via the vtable pointer at offset 0xc. If
 *   the virtual call returns 1, it calls two helper functions and
 *   map_mode_bit_to_code_104b759a. The final result is stored at offset 0x86c and returned
 *   as a boolean.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool script_shutter_ctrl_dispatch(ScriptShutterCtrl *self, uint32_t slot_id, uint32_t flags)
{
  int iVar1;
  int iVar2;
  uint32_t uStack_c;

  settings_snap_clear_headers(&self->snap);
  self->snap.slot_id = (uint8_t)slot_id;
  self->snap.flags = (uint8_t)flags;
  settings_snap_set_header_a(&self->snap, self->arg_count);
  iVar2 = *(int *)self->disp_client;
  iVar1 = (((vtbl_entry *)(iVar2))[5].fn)
                    ((int)self->disp_client + (int)((vtbl_entry *)(iVar2))[5].adj, self, &self->snap);
  if (iVar1 == 1) {
    uStack_c = 0;
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 0x3f, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), uStack_c);
    iVar1 = script_shutter_ctrl_flag_to_code(self, uStack_c);
  }
  self->last_status = iVar1;
  return iVar1 != 0;
}

/* @k10d store_value_at_offset_0x870 @ 0x104b755a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
void script_shutter_ctrl_set_arg_count(ScriptShutterCtrl *self, uint32_t count)
{
  self->arg_count = count;
  return;
}

/* @k10d read_field_at_offset_0x86c @ 0x104b7562
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
uint32_t script_shutter_ctrl_get_last_status(ScriptShutterCtrl *self)
{
  return self->last_status;
}

/* @k10d set_flag_if_check_passes_104b756a @ 0x104b756a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
uint32_t script_shutter_ctrl_on_event(ScriptShutterCtrl *self, int ev_id, uint32_t code)
{
  int iVar1;

  if ((ev_id == 0x1000000) && (iVar1 = script_shutter_ctrl_code_to_flag(self, code), iVar1 != 0)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&self->evt_flag), iVar1);
  }
  return 0;
}

/* @k10d map_mode_bit_to_code_104b759a @ 0x104b759a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
uint32_t script_shutter_ctrl_flag_to_code(ScriptShutterCtrl *self, uint32_t flag_bits)
{
  uint32_t uVar1;

  (void)self;
  switch(flag_bits) {
  case 1:
    uVar1 = 0;
    break;
  case 2:
    uVar1 = 0x80;
    break;
  default:
    uVar1 = 0;
    break;
  case 4:
    uVar1 = 0x81;
    break;
  case 8:
    uVar1 = 0x82;
    break;
  case 0x10:
    uVar1 = 0x83;
    break;
  case 0x20:
    uVar1 = 0x84;
  }
  return uVar1;
}

/* @k10d map_mode_code_to_flag @ 0x104b75ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
uint32_t script_shutter_ctrl_code_to_flag(ScriptShutterCtrl *self, int code)
{
  uint32_t uVar1;

  (void)self;
  if (code == 0x81) {
    uVar1 = 4;
  }
  else if (code < 0x82) {
    if (code == 0) {
      uVar1 = 1;
    }
    else if (code == 1) {
      uVar1 = 0;
    }
    else {
      uVar1 = 2;
    }
  }
  else if (code == 0x82) {
    uVar1 = 8;
  }
  else if (code == 0x83) {
    uVar1 = 0x10;
  }
  else if (code == 0x84) {
    uVar1 = 0x20;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}

/* @k10d cls_105b8a04_new @ 0x104b761c
 * name: verified (structural evidence: heap_alloc(0x874) when NULL; stores vtable 0x105b8a04; returns param_1)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8a04 (vtable 0x105b8a04, 0x874 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x874) when NULL; stores vtable 0x105b8a04; returns param_1
 * @end */
ScriptShutterCtrl *script_shutter_ctrl_new(ScriptShutterCtrl *self)
{
  int iVar1;

  if ((self != (ScriptShutterCtrl *)0x0) ||
     (self = (ScriptShutterCtrl *)heap_alloc((void *)0x874), self != (ScriptShutterCtrl *)0x0)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105b8a04/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)(&self->evt_flag));
    self->disp_client = (void *)0x0;
    settings_snap_new(&self->snap);
    self->last_status = 0;
    self->arg_count = 0;
    iVar1 = (uint32_t)(uintptr_t)settings_disp_mgr_get_instance();
    self->disp_client = *(void **)(iVar1 + 4);
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 0);
  }
  return self;
}

/* @k10d cls_105b8a04_delete @ 0x104b7698
 * name: verified (structural evidence: stores vtable 0x105b8a04 to *this; heap_free(this) under (param_2 & 1))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8a04 (vtable 0x105b8a04): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8a04 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void script_shutter_ctrl_delete(ScriptShutterCtrl *self, uint param_2)
{
  if (self != (ScriptShutterCtrl *)0x0) {
    self->vtable = (uintptr_t)((void *)0x105b8a04/*ROM*/);
    settings_snap_delete(&self->snap, 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
