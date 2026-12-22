/* ---------------------------------------------------------------------------
 * service_menu_mgr.c — ServiceMenuMgr singleton (vtable 0x105b2d48, 7 methods, Unit 180)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_task.h"
#include "osd_blitter.h"
#include "modset_parser.h"
#include "lens_com_check_screen.h"
#include "si_all_on_screen.h"
#include "af_pint_disp_screen.h"
#include "release_aging_screen.h"
#include "service_menu_mgr.h"

/* @k10d svc_menu_mgr_get_instance @ 0x104864c8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_menu_manager_singleton)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Lazily initializes and returns a pointer to a singleton object at 0x80048934.
 * summary:
 *   Checks the flag at _DAT_8004893c; if zero, sets it to 1, calls svc_menu_mgr_new to
 *   construct an object at 0x80048934, and calls prepend_to_singly_linked_list with
 *   0x800102e8. Returns the pointer 0x80048934. The prior note suggests this is a
 *   MenuManager, but the callee names are generic.
 * @end */
ServiceMenuMgr *svc_menu_mgr_get_instance(void)
{
  if (_DAT_8004893c == 0) {
    _DAT_8004893c = 1;
    svc_menu_mgr_new((ServiceMenuMgr *)0x80048934/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800102e8/*SDRAM*/);
  }
  return (ServiceMenuMgr *)0x80048934/*SDRAM*/;
}

/* @k10d svc_menu_mgr_init @ 0x104864fa
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_object_with_heap_subobject)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xac byte sub-object, initializes it, stores its pointer in param_1+4, and
 *   invokes a virtual method on it.
 * summary:
 *   The function allocates 0xac bytes from the heap and initializes the memory with
 *   svc_menu_host_new. It stores the resulting pointer at offset 4 of the input parameter.
 *   It then copies a value from osd_blitter_get_sensor into the sub-object at offset 0xa0 and
 *   calls virtual slot 2 of the sub-object with argument 0. Finally, it calls
 *   modset_parser_singleton and four other functions (release_aging_screen_get_instance,
 *   lens_com_check_screen_get_instance, af_pint_disp_screen_get_instance, get_or_create_singleton_object_1048a800)
 *   before returning the result of the virtual call.
 * @end */
uint32_t svc_menu_mgr_init(ServiceMenuMgr *self)
{
  ServiceMenuHost *host;
  int sensor_mgr;
  int vt;
  uint32_t result = 0;

  host = (ServiceMenuHost *)heap_alloc((void *)sizeof(ServiceMenuHost));
  self->host = host;
  if (host != (ServiceMenuHost *)0x0) {
    svc_menu_host_new(host);
    sensor_mgr = osd_blitter_get_sensor();
    host->osd_ctx = *(void **)(sensor_mgr + 4);
    vt = (int)self->host->vtable;
    result = (((vtbl_entry *)(vt))[2].fn)
                  ((void *)((int)(uintptr_t)self->host + (int)((vtbl_entry *)(vt))[2].adj), 0);
  }
  modset_parser_singleton();
  release_aging_screen_get_instance();
  lens_com_check_screen_get_instance();
  af_pint_disp_screen_get_instance();
  si_all_on_screen_get_instance();
  return result;
}

/* @k10d svc_menu_mgr_start @ 0x1048657c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed invoke_virtual_slot_3_on_child)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a child object pointer at offset 4 and calls its virtual slot 3 with
 *   argument 0.
 * summary:
 *   The function loads a pointer from param_1 + 4. If the pointer is non-null, it performs
 *   a virtual call to slot 3 (offset 0x1c) of the object pointed to by that pointer,
 *   passing 0 as the second argument. It always returns 1. No other side effects or globals
 *   are touched.
 * @end */
uint32_t svc_menu_mgr_start(ServiceMenuMgr *self)
{
  int *host_words = (int *)self->host;

  if (host_words != (int *)0x0) {
    (((vtbl_entry *)(*host_words))[3].fn)
              ((void *)((int)((vtbl_entry *)(*host_words))[3].adj + (int)host_words), 0);
  }
  return 1;
}

/* @k10d svc_menu_mgr_shutdown @ 0x104865a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Destroys the object pointer stored at offset 4 of the class instance by invoking its
 *   virtual methods.
 * summary:
 *   Retrieves the pointer at offset 4 of the input object. If non-null, it calls virtual
 *   slot 3 (offset 0x24) and then virtual slot 1 (offset 0xc) on that member object,
 *   passing the constant 3 to the second call. Finally, it nulls out the pointer at offset
 *   4. This is virtual slot 4 of class cls_105b2d48, likely part of its cleanup or
 *   destructor logic.
 * @end */
void svc_menu_mgr_shutdown(ServiceMenuMgr *self)
{
  int *host_words = (int *)self->host;

  if (host_words != (int *)0x0) {
    (((vtbl_entry *)(*host_words))[4].fn)
              ((void *)((int)((vtbl_entry *)(*host_words))[4].adj + (int)host_words));
    host_words = (int *)self->host;
    if (host_words != (int *)0x0) {
      (((vtbl_entry *)(*host_words))[1].fn)
                ((void *)((int)*(short *)(*host_words + 8) + (int)host_words), 3);
    }
  }
  self->host = (ServiceMenuHost *)0x0;
}

/* @k10d svc_menu_mgr_diag_stack @ 0x104865e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a reset or initialization routine on five singleton module objects and one
 *   parameter-derived object.
 * summary:
 *   The function retrieves pointers to five specific module singletons (including the
 *   MODSET parser) and calls rtos_task_start on each at offset 0x4c. It also calls
 *   the same routine on an object pointer stored at param_1 + 4, but at offset 0x1c. This
 *   pattern suggests a bulk reset or state-clearing operation across several subsystem
 *   managers.
 * @end */
void svc_menu_mgr_diag_stack(ServiceMenuMgr *self)
{
  int scr;

  scr = (int)(uintptr_t)modset_parser_singleton();
  rtos_task_start((RtosTask *)(scr + 0x4c));
  scr = (int)(uintptr_t)release_aging_screen_get_instance();
  rtos_task_start((RtosTask *)(scr + 0x4c));
  scr = (int)lens_com_check_screen_get_instance();
  rtos_task_start((RtosTask *)(scr + 0x4c));
  scr = (int)(uintptr_t)af_pint_disp_screen_get_instance();
  rtos_task_start((RtosTask *)(scr + 0x4c));
  scr = (int)si_all_on_screen_get_instance();
  rtos_task_start((RtosTask *)(scr + 0x4c));
  rtos_task_start((RtosTask *)(&self->host->task));
}

/* @k10d svc_menu_mgr_new @ 0x1048665e
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b2d48; returns param_1)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b2d48 (vtable 0x105b2d48, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b2d48; returns param_1
 * @end */
ServiceMenuMgr *svc_menu_mgr_new(ServiceMenuMgr *self)
{
  if ((self != (ServiceMenuMgr *)0x0) ||
      (self = (ServiceMenuMgr *)heap_alloc((void *)sizeof(ServiceMenuMgr)),
       self != (ServiceMenuMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b2d48/*ROM*/;
    self->host = (ServiceMenuHost *)0x0;
  }
  return self;
}

/* @k10d svc_menu_mgr_delete @ 0x10486698
 * name: verified (structural evidence: stores vtable 0x105b2d48 to *this; heap_free(this) under (param_2 & 1))
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b2d48 (vtable 0x105b2d48): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b2d48 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void svc_menu_mgr_delete(ServiceMenuMgr *self, uint flags)
{
  if (self != (ServiceMenuMgr *)0x0) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b2d48/*ROM*/;
    svc_menu_mgr_shutdown(self);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
