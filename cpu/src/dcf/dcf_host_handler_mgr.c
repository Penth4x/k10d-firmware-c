/* ---------------------------------------------------------------------------
 * dcf_host_handler_mgr.c — DcfHostHandlerMgr (vtable 0x105aabd0, 0x08 bytes, singleton 0x800487f8: owns DcfHostHandler), 7 functions (Unit 168)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_task.h"
#include "storage_subsystem.h"
#include "dcf_host_handler.h"
#include "dcf_host_handler_mgr.h"

/* @k10d dcf_host_handler_mgr_get_instance @ 0x1047d00a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_host_handler_mgr_get_instance(void)

{
  if (iRam80048800 == 0) {
    iRam80048800 = 1;
    dcf_host_handler_mgr_new((DcfHostHandlerMgr *)0x800487f8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffd8/*SDRAM*/);
  }
  return 0x800487f8/*SDRAM*/;
}

/* @k10d dcf_host_handler_mgr_init @ 0x1047d03c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_mgr_init(DcfHostHandlerMgr *self)

{
  DcfHostHandler *handler;
  int iVar2;
  uint32_t uStack_c;
  
  handler = dcf_host_handler_new((DcfHostHandler *)0x0);
  self->host_handler = handler;
  uStack_c = 0;
  iVar2 = storage_subsystem_get_instance();
  uStack_c = *(uint32_t *)(iVar2 + 0x14);
  iVar2 = *(int *)self->host_handler;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->host_handler + (int)((vtbl_entry*)(iVar2))[4].adj),&uStack_c);
  return;
}

/* @k10d dcf_host_handler_mgr_start @ 0x1047d084
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_mgr_start(DcfHostHandlerMgr *self)

{
  int iVar1;
  
  iVar1 = *(int *)self->host_handler;
  (((vtbl_entry*)(iVar1))[5].fn)
            ((void *)((int)self->host_handler + (int)((vtbl_entry*)(iVar1))[5].adj),0);
  return;
}

/* @k10d dcf_host_handler_mgr_stop @ 0x1047d0a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_mgr_stop(DcfHostHandlerMgr *self)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)self->host_handler;
  (((vtbl_entry*)(iVar2))[6].fn)
            ((void *)((int)self->host_handler + (int)((vtbl_entry*)(iVar2))[6].adj));
  piVar1 = (int *)self->host_handler;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d dcf_host_handler_mgr_diag_stack @ 0x1047d0da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads an integer at offset 4 of the object pointer and calls a helper with that value
 *   plus 8.
 * summary:
 *   The function takes an object pointer (param_1), dereferences the int at offset +4, adds
 *   8 to it, and passes the result as the sole argument to rtos_task_start. It is
 *   virtual slot 5 of cls_105aabd0. No other side effects or globals are touched.
 * @end */
void dcf_host_handler_mgr_diag_stack(DcfHostHandlerMgr *self)

{
  rtos_task_start((RtosTask *)self->host_handler->task_base);
  return;
}

/* @k10d dcf_host_handler_mgr_new @ 0x1047d0ee
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aabd0; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aabd0 (vtable 0x105aabd0, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aabd0; returns param_1
 * @end */
DcfHostHandlerMgr *dcf_host_handler_mgr_new(DcfHostHandlerMgr *self)

{
  if ((self != (DcfHostHandlerMgr *)0x0) ||
     (self = (DcfHostHandlerMgr *)heap_alloc((void *)sizeof(DcfHostHandlerMgr)), self != (DcfHostHandlerMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = 0x105aabd0/*ROM*/;
    self->host_handler = (DcfHostHandler *)0x0;
  }
  return self;
}

/* @k10d dcf_host_handler_mgr_delete @ 0x1047d128
 * name: verified (structural evidence: stores vtable 0x105aabd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aabd0 (vtable 0x105aabd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aabd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_host_handler_mgr_delete(DcfHostHandlerMgr *self, uint flags)

{
  if (self != (DcfHostHandlerMgr *)0x0) {
    self->vtable = 0x105aabd0/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
