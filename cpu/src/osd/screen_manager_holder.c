/* ---------------------------------------------------------------------------
 * screen_manager_holder.c — ScreenManagerHolder singleton class (vtable 0x105a8c94, 0x08 bytes, 7 methods)
 *
 * Methods (in ROM address order):
 *   screen_mgr_holder_get_instance @ 0x1046be62
 *   screen_mgr_holder_create       @ 0x1046be94
 *   screen_mgr_holder_start        @ 0x1046bef0
 *   screen_mgr_holder_destroy      @ 0x1046bf18
 *   screen_mgr_holder_diag_stack   @ 0x1046bf5e
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_task.h"
#include "cpucom_channel_mgr.h"
#include "screen_manager.h"
#include "screen_manager_holder.h"

/* @k10d screen_mgr_holder_get_instance @ 0x1046be62
 * name: verified (singleton getter at 0x8004874c, atexit node at 0x8000fea0)
 * unit: 149_screen_manager
 * @end */
ScreenManagerHolder *screen_mgr_holder_get_instance(void)
{
  if (_DAT_80048754/*SDRAM*/ == 0) {
    _DAT_80048754/*SDRAM*/ = 1;
    screen_mgr_holder_new((ScreenManagerHolder *)0x8004874c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fea0/*SDRAM*/);
  }
  return (ScreenManagerHolder *)0x8004874c/*SDRAM*/;
}

/* @k10d screen_mgr_holder_create @ 0x1046be94
 * name: model (allocates & initializes owned ScreenManager, binds cpucom_ctx, invokes vt[2])
 * unit: 149_screen_manager
 * @end */
void screen_mgr_holder_create(ScreenManagerHolder *self)
{
  ScreenManager *mgr;
  int ctx;

  mgr = (ScreenManager *)heap_alloc((void *)sizeof(ScreenManager));
  if (mgr != NULL) {
    screen_mgr_new(mgr);
  }
  self->mgr = mgr;

  ctx = cpucom_channel_mgr_get_instance();
  if (self->mgr != NULL) {
    self->mgr->cpucom_ctx = *(void **)(ctx + 0x1c);
    screen_mgr_invoke_slot2(self->mgr, 0);
  }
}

/* @k10d screen_mgr_holder_start @ 0x1046bef0
 * name: model (invokes vt[3] on held ScreenManager if non-null)
 * unit: 149_screen_manager
 * @end */
uint32_t screen_mgr_holder_start(ScreenManagerHolder *self)
{
  if (self->mgr == NULL) {
    return 0;
  }
  return screen_mgr_invoke_slot3(self->mgr, 0);
}

/* @k10d screen_mgr_holder_destroy @ 0x1046bf18
 * name: model (invokes vt[4] and deleting dtor vt[1](3) on held ScreenManager, nulls self->mgr)
 * unit: 149_screen_manager
 * @end */
void screen_mgr_holder_destroy(ScreenManagerHolder *self)
{
  if (self->mgr != NULL) {
    screen_mgr_invoke_slot4(self->mgr);
    if (self->mgr != NULL) {
      screen_mgr_invoke_slot1_special(self->mgr, 3);
    }
  }
  self->mgr = NULL;
}

/* @k10d screen_mgr_holder_diag_stack @ 0x1046bf5e
 * name: model (passes held ScreenManager task_obj to rtos_task_start)
 * unit: 149_screen_manager
 * @end */
void screen_mgr_holder_diag_stack(ScreenManagerHolder *self)
{
  if (self->mgr != NULL) {
    rtos_task_start((RtosTask *)self->mgr->task_obj);
  }
}

/* @k10d screen_mgr_holder_new @ 0x1046bf76
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a8c94; returns param_1)
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8c94 (vtable 0x105a8c94, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a8c94; returns param_1
 * @end */
ScreenManagerHolder *screen_mgr_holder_new(ScreenManagerHolder *self)
{
  if ((self != (ScreenManagerHolder *)0x0) ||
      (self = (ScreenManagerHolder *)heap_alloc((void *)sizeof(ScreenManagerHolder)),
       self != (ScreenManagerHolder *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105a8c94/*ROM*/;
    self->mgr = (ScreenManager *)0x0;
  }
  return self;
}

/* @k10d screen_mgr_holder_delete @ 0x1046bfb0
 * name: verified (structural evidence: stores vtable 0x105a8c94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8c94 (vtable 0x105a8c94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8c94 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void screen_mgr_holder_delete(ScreenManagerHolder *self, uint flags)
{
  if (self != (ScreenManagerHolder *)0x0) {
    self->vtable = (uint32_t)&DAT_105a8c94/*ROM*/;
    screen_mgr_holder_destroy(self);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
