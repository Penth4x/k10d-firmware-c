/* ---------------------------------------------------------------------------
 * release_aging_screen.c — ReleaseAgingScreen (cls_105b3928, 8 methods, Units 184-185)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "service_ctrl.h"
#include "svc_screen_base.h"
#include "release_aging_screen.h"

/* @k10d release_aging_screen_new @ 0x10489a6c
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x105b3928; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3928 (vtable 0x105b3928, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x105b3928; returns param_1
 * @end */
ReleaseAgingScreen *release_aging_screen_new(ReleaseAgingScreen *self)
{
  if ((self != (ReleaseAgingScreen *)0x0) ||
      (self = (ReleaseAgingScreen *)heap_alloc((void *)sizeof(ReleaseAgingScreen)),
       self != (ReleaseAgingScreen *)0x0)) {
    svc_screen_base_new((SvcScreenBase *)self);
    rtos_task_new((RtosTask *)self->base.task_base);
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3928/*ROM*/;
    self->base.task_vtable = (uint32_t)(uintptr_t)&DAT_105b3958/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->base.wake_flg));
    self->base.done_flag = 0;
    self->fast_mode = 0;
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(self->base.wake_flg), 0);
    rtos_task_alloc_and_create((RtosTask *)self->base.task_base, 0x10, 0x1000, 4);
  }
  return self;
}

/* @k10d release_aging_screen_delete @ 0x10489af0
 * name: verified (structural evidence: stores vtable 0x105b3928 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3928 (vtable 0x105b3928): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3928 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void release_aging_screen_delete(ReleaseAgingScreen *self, uint flags)
{
  if (self != (ReleaseAgingScreen *)0x0) {
    self->base.vtable = (uint32_t)(uintptr_t)&DAT_105b3928/*ROM*/;
    self->base.task_vtable = (uint32_t)(uintptr_t)&DAT_105b3958/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)self->base.wake_flg), 2);
    rtos_task_delete((RtosTask *)self->base.task_base, 0);
    svc_screen_base_delete((SvcScreenBase *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d release_aging_screen_get_instance @ 0x10489b4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
ReleaseAgingScreen *release_aging_screen_get_instance(void)
{
  if (_DAT_80048cb8 == 0) {
    _DAT_80048cb8 = 1;
    release_aging_screen_new((ReleaseAgingScreen *)0x80048c48/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103ec/*SDRAM*/);
  }
  return (ReleaseAgingScreen *)0x80048c48/*SDRAM*/;
}

/* @k10d release_aging_screen_on_event @ 0x10489b80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
ReleaseAgingScreen *release_aging_screen_on_event(ReleaseAgingScreen *self, int event_type, int *key_rec)
{
  int pressed;

  if (event_type == 2) {
    if (self->base.done_flag != '\0') {
      return (ReleaseAgingScreen *)0x0;
    }
    pressed = (((vtbl_entry *)(*key_rec))[4].fn)((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x17, key_rec);
    if (pressed == 0) {
      return self;
    }
    self->base.exit_flag = 1;
  }
  else {
    if (event_type != 1) {
      return self;
    }
    self->base.exit_flag = 1;
  }
  svc_set_cancel_flag(self->base.svc_ctx);
  return self;
}

/* @k10d release_aging_screen_on_enter @ 0x10489bd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions and zeroing two fields at offsets
 *   0x60 and 0x68.
 * summary:
 *   The function takes an object pointer (param_1), calls svc_screen_reset_repeat and
 *   svc_screen_enable_display with that pointer, then writes 0 to the byte at offset 0x68 and
 *   calls set_flg_obj on the 4-byte field at offset 0x60. It returns the original pointer.
 *   The callees' roles are unknown, so the specific subsystem cannot be determined.
 * @end */
ReleaseAgingScreen *release_aging_screen_on_enter(ReleaseAgingScreen *self)
{
  svc_screen_reset_repeat((SvcScreenBase *)self);
  svc_screen_enable_display((SvcScreenBase *)self);
  self->base.done_flag = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->base.wake_flg), 0x1);
  return self;
}

/* @k10d release_aging_screen_on_exit @ 0x10489c0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
void release_aging_screen_on_exit(ReleaseAgingScreen *self)
{
  char done;

  done = self->base.done_flag;
  while (done == '\0') {
    check_kernel_call_success_10459fea(0x1);
    done = self->base.done_flag;
  }
  svc_screen_clear_osd((SvcScreenBase *)self);
  svc_screen_disable_display((SvcScreenBase *)self);
}

/* @k10d release_aging_screen_task_loop @ 0x10489c44
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen task loop, waits on wake_flg +0x60 bit 1)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Task loop for cls_105b3928 (ReleaseAgingScreen). Waits on wake_flg +0x60 bit 1,
 *   runs the release aging test, sets done_flag +0x68 = 1.
 * @end */
void release_aging_screen_task_loop(ReleaseAgingScreen *self)

{
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->base.wake_flg), 1, (uint32_t *)(void *)(&wake_mask), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(self->base.wake_flg), wake_mask);
    } while ((wake_mask & 1) == 0);
    release_aging_screen_run(self);
    self->base.done_flag = 1;
  } while (true);
}

/* @k10d release_aging_screen_run @ 0x10489c8e
 * name: verified (ROM-verified: cls_105b3928 ReleaseAgingScreen run, runs svc_menu_release_aging_loop + polls exit_flag +0x31)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Runs the release aging test for cls_105b3928. Clears exit_flag +0x31, runs
 *   svc_menu_release_aging_loop(svc, infinite ? 0 : 100, 1), polls volatile exit_flag until non-zero.
 * @end */
uint32_t * release_aging_screen_run(ReleaseAgingScreen *self)

{
  char exit_state;
  uint32_t timeout;

  self->base.exit_flag = 0;
  timeout = 100;
  if (self->fast_mode != 0) {
    timeout = 0;
  }
  svc_menu_release_aging_loop(self->base.svc_ctx, (uint8_t *)(timeout), (int)(1), (uint8_t *)__frv_reg_unset(7));
  exit_state = self->base.exit_flag;
  while (exit_state == '\0') {
    check_kernel_call_success_10459fea(0x1);
    exit_state = self->base.exit_flag;
  }
  return (uint32_t *)(void *)self;
}
