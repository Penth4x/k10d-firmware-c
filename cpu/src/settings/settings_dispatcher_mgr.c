/* ---------------------------------------------------------------------------
 * settings_dispatcher_mgr.c — SettingsDispatcherMgr singleton (vtable 0x105a8e3c, 0x08 B, 7 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_task.h"
#include "settings_dispatcher_mgr.h"

/* @k10d settings_disp_mgr_get_instance @ 0x1046c502
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
SettingsDispatcherMgr *settings_disp_mgr_get_instance(void)
{
  if (_DAT_80048760/*SDRAM*/ == 0) {
    _DAT_80048760/*SDRAM*/ = 1;
    settings_disp_mgr_new((SettingsDispatcherMgr *)0x80048758/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000feb4/*SDRAM*/);
  }
  return (SettingsDispatcherMgr *)0x80048758/*SDRAM*/;
}

/* @k10d settings_disp_mgr_init @ 0x1046c534
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 200-byte object, constructs it, stores it in param_1, and calls its virtual
 *   slot 2 with argument 0.
 * summary:
 *   The function allocates 200 bytes from the heap. If successful, it calls
 *   settings_dispatcher_new to construct the object. It stores the pointer at offset 4 of param_1
 *   and then invokes virtual method slot 2 of the new object with an argument of 0. This
 *   appears to be an initialization routine for a class member.
 * @end */
void settings_disp_mgr_init(SettingsDispatcherMgr *self)
{
  int *disp;

  disp = (int *)heap_alloc((void *)sizeof(SettingsDispatcher));
  self->dispatcher = (SettingsDispatcher *)disp;
  if (disp != (int *)0x0) {
    settings_dispatcher_new((SettingsDispatcher *)disp);
    (((vtbl_entry *)(*disp))[2].fn)((int)((vtbl_entry *)(*disp))[2].adj + (int)disp, 0);
  }
}

/* @k10d settings_disp_mgr_start @ 0x1046c576
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a child object pointer at offset 4 and invokes its virtual slot 3 with
 *   argument 0.
 * summary:
 *   The function reads a pointer from offset 4 of the input object. If the pointer is non-
 *   null, it performs a virtual call to slot 3 (offset 0x1c) of the child object, passing
 *   the this-adjusted pointer and 0. It returns the result of the call or 0 if the child
 *   pointer is null. No specific camera subsystem behavior is evident from the code alone.
 * @end */
uint32_t settings_disp_mgr_start(SettingsDispatcherMgr *self)
{
  int *disp = (int *)self->dispatcher;
  if (disp == (int *)0x0) {
    return 0;
  }
  return (((vtbl_entry *)(*disp))[3].fn)
                  ((void *)((int)((vtbl_entry *)(*disp))[3].adj + (int)disp), 0);
}

/* @k10d settings_disp_mgr_shutdown @ 0x1046c59e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 4 and 1 on the object pointer stored at offset 4, then nulls the
 *   pointer.
 * summary:
 *   The function reads a pointer from param_1 + 4. If non-null, it calls virtual slot 4
 *   (offset 0x24) on that object, then re-reads the pointer and calls virtual slot 1
 *   (offset 0xc) with argument 3. Finally, it sets param_1 + 4 to 0. This pattern is
 *   consistent with a cleanup or release operation for a child object.
 * @end */
void settings_disp_mgr_shutdown(SettingsDispatcherMgr *self)
{
  int *disp = (int *)self->dispatcher;

  if (disp != (int *)0x0) {
    (((vtbl_entry *)(*disp))[4].fn)((void *)((int)((vtbl_entry *)(*disp))[4].adj + (int)disp));
    disp = (int *)self->dispatcher;
    if (disp != (int *)0x0) {
      (((vtbl_entry *)(*disp))[1].fn)((void *)((int)*(short *)(*disp + 8) + (int)disp), 3);
    }
  }
  self->dispatcher = (SettingsDispatcher *)0x0;
}

/* @k10d settings_disp_mgr_diag_stack @ 0x1046c5e4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases the pointer stored at offset 4 of the object if it is non-null.
 * summary:
 *   Checks the integer at offset 4 of the object passed in param_1. If it is not zero, it
 *   calls rtos_task_start with the value at offset 8 (the pointer at offset 4 plus
 *   4). This is virtual slot 5 of cls_105a8e3c, likely a cleanup or release method for a
 *   resource held by the object.
 * @end */
void settings_disp_mgr_diag_stack(SettingsDispatcherMgr *self)
{
  if (self->dispatcher != (SettingsDispatcher *)0x0) {
    rtos_task_start((RtosTask *)self->dispatcher->task_ctx);
  }
}

/* @k10d settings_disp_mgr_new @ 0x1046c5fc
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a8e3c; returns param_1)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8e3c (vtable 0x105a8e3c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a8e3c; returns param_1
 * @end */
SettingsDispatcherMgr *settings_disp_mgr_new(SettingsDispatcherMgr *self)
{
  if ((self != (SettingsDispatcherMgr *)0x0) ||
      (self = (SettingsDispatcherMgr *)heap_alloc((void *)sizeof(SettingsDispatcherMgr)),
       self != (SettingsDispatcherMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105a8e3c/*ROM*/;
    self->dispatcher = (SettingsDispatcher *)0x0;
  }
  return self;
}

/* @k10d settings_disp_mgr_delete @ 0x1046c636
 * name: verified (structural evidence: stores vtable 0x105a8e3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8e3c (vtable 0x105a8e3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8e3c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void settings_disp_mgr_delete(SettingsDispatcherMgr *self, uint flags)
{
  int *disp;

  if (self != (SettingsDispatcherMgr *)0x0) {
    self->vtable = (uint32_t)&DAT_105a8e3c/*ROM*/;
    disp = (int *)self->dispatcher;
    if (disp != (int *)0x0) {
      (((vtbl_entry *)(*disp))[1].fn)((void *)((int)*(short *)(*disp + 8) + (int)disp), 3);
    }
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
