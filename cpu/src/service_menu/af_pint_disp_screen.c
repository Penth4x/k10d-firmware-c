/* ---------------------------------------------------------------------------
 * af_pint_disp_screen.c — AfPintDispScreen (vtable 0x105b2ed8, 8 methods, Unit 180)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "service_ctrl.h"
#include "ura2_menu_screen.h"
#include "af_pint_disp_screen.h"

/* @k10d af_pint_disp_screen_new @ 0x10486a96
 * name: verified (structural evidence: heap_alloc(0x74) when NULL; stores vtable 0x105b2ed8; returns param_1)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b2ed8 (vtable 0x105b2ed8, 0x74 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x74) when NULL; stores vtable 0x105b2ed8; returns param_1
 * @end */
AfPintDispScreen *af_pint_disp_screen_new(AfPintDispScreen *self)
{
  if ((self != (AfPintDispScreen *)0x0) ||
      (self = (AfPintDispScreen *)heap_alloc((void *)sizeof(AfPintDispScreen)),
       self != (AfPintDispScreen *)0x0)) {
    svc_screen_base_new(&self->base);
    rtos_task_new((RtosTask *)(&self->task));
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b2ed8/*ROM*/;
    *(uint32_t *)((char *)self + 0x5c) = (uint32_t)(uintptr_t)&DAT_105b2f08/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)(&self->wake_flg));
    self->monitor_done = 0;
    self->exit_mode = 0;
    self->next_screen = 0;
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&self->wake_flg), 0);
    rtos_task_alloc_and_create((RtosTask *)(&self->task), 0x10, 0x1000, 4);
  }
  return self;
}

/* @k10d af_pint_disp_screen_delete @ 0x10486b1e
 * name: verified (structural evidence: stores vtable 0x105b2ed8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b2ed8 (vtable 0x105b2ed8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b2ed8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void af_pint_disp_screen_delete(AfPintDispScreen *self, uint flags)
{
  if (self != (AfPintDispScreen *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b2ed8/*ROM*/;
    *(uint32_t *)((char *)self + 0x5c) = (uint32_t)(uintptr_t)&DAT_105b2f08/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&self->wake_flg), 2);
    rtos_task_delete((RtosTask *)(&self->task), 0);
    svc_screen_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d af_pint_disp_screen_get_instance @ 0x10486b7c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_once_class_object)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a class object once using a flag latch and returns its pointer.
 * summary:
 *   Checks the flag at 0x800489b4; if zero, sets it to 1, constructs an object of class
 *   cls_105b2ed8 at 0x80048940, and calls prepend_to_singly_linked_list with 0x800102fc.
 *   Returns the pointer 0x80048940. The specific role of the object (e.g., menu) is not
 *   verifiable from the pseudocode alone.
 * @end */
AfPintDispScreen *af_pint_disp_screen_get_instance(void)
{
  if (_DAT_800489b4 == 0) {
    _DAT_800489b4 = 1;
    af_pint_disp_screen_new((AfPintDispScreen *)0x80048940/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800102fc/*SDRAM*/);
  }
  return (AfPintDispScreen *)0x80048940/*SDRAM*/;
}

/* @k10d af_pint_disp_screen_on_event @ 0x10486bae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 4 on an object pointer and updates state fields based on the
 *   result.
 * summary:
 *   The function branches on param_2. If 2, it calls virtual slot 4 of the object at
 *   param_3 with argument 0x17. If the call returns non-zero, it sets a flag at offset
 *   0x31, calls set_flag_at_offset_0x12, and conditionally stores the result of
 *   ura2_menu_get_instance or 0 into offset 0x1c. If param_2 is 1, it clears
 *   offset 0x1c, sets the flag, and calls set_flag_at_offset_0x12. Finally, it may redirect
 *   param_1 to the value at offset 0x1c if a byte at 0x1a is non-zero.
 * @end */
AfPintDispScreen *af_pint_disp_screen_on_event(AfPintDispScreen *self, int event_type, int *key_rec)
{
  int pressed;

  if (event_type == 2) {
    pressed = (((vtbl_entry *)(*key_rec))[4].fn)((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x17, key_rec);
    if (pressed != 0) {
      self->base.event_ready = 1;
      svc_af_pint_monitor_cancel((ServiceCtrl *)self->base.svc_ctrl);
      if (self->exit_mode == 0) {
        self->next_screen = (uint32_t)(uintptr_t)ura2_menu_get_instance();
      }
      else {
        self->next_screen = 0;
      }
    }
    if (self->monitor_done != '\0') {
      self = (AfPintDispScreen *)(uintptr_t)self->next_screen;
    }
  }
  else if (event_type == 1) {
    self->next_screen = 0;
    self->base.event_ready = 1;
    svc_af_pint_monitor_cancel((ServiceCtrl *)self->base.svc_ctrl);
  }
  return self;
}

/* @k10d af_pint_disp_screen_on_enter @ 0x10486c30
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Initializes the upper fields of a 0x74-byte object by calling two helpers and zeroing
 *   offsets 0x68 and 0x70.
 * summary:
 *   Takes an object pointer, calls svc_screen_reset_repeat and svc_screen_enable_display on it,
 *   then sets the 4-byte field at offset 0x70 to 0 and the 1-byte field at offset 0x68 to
 *   0. It also calls set_flg_obj on the 4-byte field at offset 0x60. Returns the original
 *   pointer. The callees' specific roles are unknown, but the function clearly performs
 *   partial object initialization or state reset.
 * @end */
AfPintDispScreen *af_pint_disp_screen_on_enter(AfPintDispScreen *self)
{
  svc_screen_reset_repeat(&self->base);
  svc_screen_enable_display(&self->base);
  self->next_screen = 0;
  self->monitor_done = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->wake_flg), 0x1);
  return self;
}

/* @k10d af_pint_disp_screen_on_exit @ 0x10486c68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions sequentially with the same object pointer argument.
 * summary:
 *   This function is a thin wrapper that passes its single parameter to
 *   svc_screen_clear_osd and then svc_screen_disable_display. It is
 *   virtual method slot 4 of class cls_105b2ed8. No side effects are visible beyond the
 *   calls to the two unnamed callees.
 * @end */
void af_pint_disp_screen_on_exit(AfPintDispScreen *self)
{
  svc_screen_clear_osd(&self->base);
  svc_screen_disable_display(&self->base);
}

/* @k10d af_pint_disp_screen_task_loop @ 0x10486c86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Polls a flag via helper calls until it is set, then invokes a handler and sets a status
 *   byte.
 * summary:
 *   The function enters an infinite loop that repeatedly calls eventflag_wai_flg and
 *   eventflag_clr_flg on a sub-structure at offset 0x18 of the object until a bit in the
 *   local variable uStack_c becomes set. Once the condition is met, it calls
 *   af_pint_disp_screen_run_monitor with the object pointer and sets the byte at
 *   offset 0x1a to 1 before repeating the cycle. The specific roles of the helper functions
 *   and the object class are not identified in the provided context.
 * @end */
void af_pint_disp_screen_task_loop(AfPintDispScreen *self)
{
  uint flg_bits = 0;

  do {
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)&self->wake_flg), 1, (uint32_t *)(void *)(&flg_bits), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->wake_flg), flg_bits);
    } while ((flg_bits & 1) == 0);
    af_pint_disp_screen_run_monitor(self);
    self->monitor_done = 1;
  } while (true);
}

/* @k10d af_pint_disp_screen_run_monitor @ 0x10486cd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
AfPintDispScreen *af_pint_disp_screen_run_monitor(AfPintDispScreen *self)
{
  char ready;

  self->base.event_ready = 0;
  svc_af_pint_offset_monitor((ServiceCtrl *)self->base.svc_ctrl);
  ready = (char)self->base.event_ready;
  while (ready == '\0') {
    ready = (char)self->base.event_ready;
  }
  return self;
}
