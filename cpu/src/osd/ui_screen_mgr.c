/* ──────────────────────────────────────────────────────────────────────
 * ui_screen_mgr.c — UiScreenMgr (cls_105b42fc, 0x4 bytes)
 * Unit 195: 7 functions consolidated from individual .c files.
 * Sorted by @k10d VA. Verbatim headers preserved.
 * ────────────────────────────────────────────────────────────────────── */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "structs.h"
#include "funcs.h"
#include "ae_param_mgr.h"
#include "object_base.h"
#include "rtos_task.h"
#include "ui_screen_base.h"
#include "ui_screen_mgr.h"
#include "ui_event_task.h"

/* @k10d ui_screen_mgr_get_instance @ 0x104929a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void * ui_screen_mgr_get_instance(void)
{
  /* Lazy-init singleton: if the flag word is still zero, construct the
   * object at 0x80048f30 and link the list node at 0x800104c8. */
  if (_DAT_80048f34/*SDRAM*/ == 0) {
    _DAT_80048f34/*SDRAM*/ = 1;
    ui_screen_mgr_new((UiScreenMgr *)0x80048f30/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800104c8/*SDRAM*/);
  }
  return (void *)0x80048f30/*SDRAM*/;
}

/* @k10d ui_screen_mgr_check_ready @ 0x104929d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Returns true if a virtual method result and two other function results share a common
 *   set bit.
 * summary:
 *   Retrieves an object pointer via ui_event_task_get_instance, invokes
 *   virtual slot 2 with argument 0, and combines the result with values from
 *   ui_screen_init_sram_regions and reset_sram_flag_at_0x8005a15c using bitwise AND. The
 *   final boolean indicates whether all three values have at least one bit in common. The
 *   specific subsystem role is unclear due to unnamed callees.
 * @end */

bool ui_screen_mgr_check_ready(UiScreenMgr *self)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  
  piVar1 = (int *)ui_event_task_get_instance();
  uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  uVar3 = ui_screen_init_sram_regions();
  bVar4 = reset_sram_flag_at_0x8005a15c();
  return (bVar4 & (uVar2 & uVar3) != 0) != 0;
}

/* @k10d ui_screen_mgr_invalidate @ 0x10492a1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 3 of an object returned by ui_event_task_get_instance,
 *   passing 0 as the argument.
 * summary:
 *   The function obtains a pointer to an object via
 *   ui_event_task_get_instance. It then performs a virtual call to slot 3
 *   (offset 0x1c) of that object's vtable, applying the this-adjustment from offset 0x18
 *   and passing 0 as the first argument. The specific role of the object or the virtual
 *   method is not determinable from the provided pseudocode and unknown callee.
 * @end */

void ui_screen_mgr_invalidate(UiScreenMgr *self)

{
  int *piVar1;
  
  piVar1 = (int *)ui_event_task_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  return;
}

/* @k10d ui_screen_mgr_dispatch @ 0x10492a3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

void ui_screen_mgr_dispatch(UiScreenMgr *self)

{
  int *piVar1;
  
  piVar1 = (int *)ui_event_task_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  return;
}

/* @k10d ui_screen_mgr_diag_taskstack @ 0x10492a5c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Calls ui_event_task_get_instance and passes its result plus 4 to
 *   rtos_task_start.
 * summary:
 *   The function invokes ui_event_task_get_instance to obtain an integer
 *   value, adds 4 to it, and passes the sum as the sole argument to rtos_task_start.
 *   It is virtual method slot 5 of class cls_105b42fc. No other side effects or global
 *   accesses are visible in the pseudocode.
 * @end */

void ui_screen_mgr_diag_taskstack(UiScreenMgr *self)

{
  int iVar1;
  
  iVar1 = ui_event_task_get_instance();
  rtos_task_start((RtosTask *)((iVar1 + 4)));
  return;
}

/* @k10d ui_screen_mgr_new @ 0x10492a74
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b42fc; returns param_1)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b42fc (vtable 0x105b42fc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b42fc; returns param_1
 * @end */

UiScreenMgr * ui_screen_mgr_new(UiScreenMgr *obj)

{
  if ((obj != (UiScreenMgr *)0x0) ||
     (obj = (UiScreenMgr *)heap_alloc((void *)4), obj != (UiScreenMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)obj));
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105b42fc/*ROM*/;
  }
  return obj;
}

/* @k10d ui_screen_mgr_delete @ 0x10492aa8
 * name: verified (structural evidence: stores vtable 0x105b42fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b42fc (vtable 0x105b42fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b42fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void ui_screen_mgr_delete(UiScreenMgr *self, uint flags)

{
  if (self != (UiScreenMgr *)0x0) {
    *(uint32_t *)&self->vtable = (uint32_t)&DAT_105b42fc/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
