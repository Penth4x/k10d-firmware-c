/* ---------------------------------------------------------------------------
 * factory_test_host_mgr.c — FactoryTestHostMgr (vtable 0x105aa2f4, 7 methods, Unit 166)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_task.h"
#include "factory_test_host_mgr.h"

/* @k10d factory_test_host_mgr_get_instance @ 0x1047316c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
FactoryTestHostMgr *factory_test_host_mgr_get_instance(void)
{
  if (_DAT_8004878c/*SDRAM*/ == 0) {
    _DAT_8004878c/*SDRAM*/ = 1;
    factory_test_host_mgr_new((FactoryTestHostMgr *)0x80048784/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x8000fef0/*SDRAM*/);
  }
  return (FactoryTestHostMgr *)0x80048784/*SDRAM*/;
}

/* @k10d factory_test_host_mgr_create_host @ 0x1047319e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
void factory_test_host_mgr_create_host(FactoryTestHostMgr *self)
{
  FactoryTestHost *host;

  host = (FactoryTestHost *)heap_alloc((void *)sizeof(FactoryTestHost));
  self->host = host;
  if (host != NULL) {
    factory_test_host_new(host);
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)host->vtable;
    (vt[2].fn)((int)vt[2].adj + (int)(uintptr_t)host, 0);
  }
  return;
}

/* @k10d factory_test_host_mgr_start @ 0x104731e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 4 of the input object and calls virtual slot 3 of the
 *   nested object with argument 0.
 * summary:
 *   The function retrieves a pointer from the second field (offset 4) of the input object.
 *   If the pointer is non-null, it performs a virtual call to slot 3 (vtable offset 0x1c)
 *   of the nested object, passing 0 as the first argument. The return value of the virtual
 *   call is returned; otherwise, 0 is returned. No specific camera subsystem behavior is
 *   evident from the pseudocode alone.
 * @end */
uint32_t factory_test_host_mgr_start(FactoryTestHostMgr *self)
{
  FactoryTestHost *host;
  uint32_t res;

  host = self->host;
  if (host == NULL) {
    res = 0;
  }
  else {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)host->vtable;
    res = (vt[3].fn)((void *)((int)vt[3].adj + (int)(uintptr_t)host), 0);
  }
  return res;
}

/* @k10d factory_test_host_mgr_destroy_host @ 0x10473208
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 4 and 1 on the object stored at offset 4, then nulls that
 *   pointer.
 * summary:
 *   Reads the pointer at param_1+4. If non-null, calls virtual slot 4 (vtable offset 0x24)
 *   with a this-adjustment, then calls virtual slot 1 (vtable offset 0xc) with argument 3.
 *   Finally sets param_1+4 to 0. This is virtual method slot 4 of cls_105aa2f4, called by
 *   its deleting destructor.
 * @end */
void factory_test_host_mgr_destroy_host(FactoryTestHostMgr *self)
{
  FactoryTestHost *host;

  host = self->host;
  if (host != NULL) {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)host->vtable;
    (vt[4].fn)((void *)((int)vt[4].adj + (int)(uintptr_t)host));
    host = self->host;
    if (host != NULL) {
      vt = (vtbl_entry *)(uintptr_t)host->vtable;
      (vt[1].fn)((void *)((int)vt[1].adj + (int)(uintptr_t)host), 3);
    }
  }
  self->host = NULL;
  return;
}

/* @k10d factory_test_host_mgr_diag_taskstack @ 0x1047324e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases the object pointer stored at offset 4 of the given structure if it is non-
 *   null.
 * summary:
 *   Checks the 4-byte field at offset 4 of param_1. If non-zero, it calls
 *   rtos_task_start with the pointer at offset 8 of that referenced object. This is
 *   virtual slot 5 of cls_105aa2f4, likely a cleanup or destructor helper that releases a
 *   sub-object.
 * @end */
void factory_test_host_mgr_diag_taskstack(FactoryTestHostMgr *self)
{
  if (self->host != NULL) {
    rtos_task_start((RtosTask *)&self->host->task_ctx[0]);
  }
  return;
}

/* @k10d factory_test_host_mgr_new @ 0x10473266
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa2f4; returns param_1)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa2f4 (vtable 0x105aa2f4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa2f4; returns param_1
 * @end */
FactoryTestHostMgr *factory_test_host_mgr_new(FactoryTestHostMgr *self)
{
  if ((self != NULL) ||
      (self = (FactoryTestHostMgr *)heap_alloc((void *)sizeof(FactoryTestHostMgr)), self != NULL)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105aa2f4/*ROM*/;
    self->host = NULL;
  }
  return self;
}

/* @k10d factory_test_host_mgr_delete @ 0x104732a0
 * name: verified (structural evidence: stores vtable 0x105aa2f4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa2f4 (vtable 0x105aa2f4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa2f4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void factory_test_host_mgr_delete(FactoryTestHostMgr *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (uint32_t)&DAT_105aa2f4/*ROM*/;
    factory_test_host_mgr_destroy_host(self);
    object_base_delete((ObjectBase *)(void *)(&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
