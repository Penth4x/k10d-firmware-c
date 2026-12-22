/* ---------------------------------------------------------------------------
 * service_ctrl_mgr.c — ServiceCtrlMgr (vtable 0x105a97bc, 7 methods, Unit 163)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "service_ctrl_mgr.h"

/* @k10d service_ctrl_mgr_get_instance @ 0x10470d84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * @end */
ServiceCtrlMgr *service_ctrl_mgr_get_instance(void)
{
  if (_DAT_80048780/*SDRAM*/ == 0) {
    _DAT_80048780/*SDRAM*/ = 1;
    service_ctrl_mgr_new((ServiceCtrlMgr *)0x80048778/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x8000fedc/*SDRAM*/);
  }
  return (ServiceCtrlMgr *)0x80048778/*SDRAM*/;
}

/* @k10d service_ctrl_mgr_create_ctrl @ 0x10470db6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x58-byte object, initializes it, stores it in param_1+4, and calls its
 *   virtual slot 2 with argument 0.
 * summary:
 *   The function allocates 0x58 bytes via heap_alloc. If successful, it calls
 *   service_ctrl_new to initialize the new object. It stores the pointer at offset 4 of
 *   param_1. Finally, it performs a virtual call to slot 2 (offset 0x14) of the new object
 *   with an argument of 0. The caller's object (cls_105a97bc) is 8 bytes, so this likely
 *   initializes a member pointer.
 * @end */
void service_ctrl_mgr_create_ctrl(ServiceCtrlMgr *self)
{
  ServiceCtrl *ctrl;

  ctrl = (ServiceCtrl *)heap_alloc((void *)0x58);
  self->ctrl = ctrl;
  if (ctrl != NULL) {
    service_ctrl_new(ctrl);
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)ctrl->vtable;
    (vt[2].fn)((int)vt[2].adj + (int)(uintptr_t)ctrl, 0);
  }
  return;
}

/* @k10d service_ctrl_mgr_start @ 0x10470df8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Dereferences a child pointer at offset 4 of the object and invokes its virtual slot 3
 *   with argument 0.
 * summary:
 *   The function reads a pointer from offset 4 of the input object. If the pointer is non-
 *   null, it performs a virtual call to slot 3 (offset 0x1c) of the pointed-to object,
 *   applying the this-adjustment from offset 0x18. It returns the result of that call, or 0
 *   if the child pointer is null. No specific camera subsystem behavior is evident from the
 *   code alone.
 * @end */
uint32_t service_ctrl_mgr_start(ServiceCtrlMgr *self)
{
  ServiceCtrl *ctrl;
  uint32_t res;

  ctrl = self->ctrl;
  if (ctrl == NULL) {
    res = 0;
  }
  else {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)ctrl->vtable;
    res = (vt[3].fn)((void *)((int)vt[3].adj + (int)(uintptr_t)ctrl), 0);
  }
  return res;
}

/* @k10d service_ctrl_mgr_destroy_ctrl @ 0x10470e20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Destroys the object pointer stored at offset 4 of the class instance and nulls the
 *   slot.
 * summary:
 *   Reads the pointer at param_1+4. If non-null, invokes virtual slot 4 (offset 0x24) on
 *   that object, then re-reads the slot and, if still non-null, invokes virtual slot 1
 *   (offset 0xc) with argument 3. Finally writes 0 to param_1+4. No other side effects are
 *   visible.
 * @end */
void service_ctrl_mgr_destroy_ctrl(ServiceCtrlMgr *self)
{
  ServiceCtrl *ctrl;

  ctrl = self->ctrl;
  if (ctrl != NULL) {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)ctrl->vtable;
    (vt[4].fn)((void *)((int)vt[4].adj + (int)(uintptr_t)ctrl));
    ctrl = self->ctrl;
    if (ctrl != NULL) {
      vt = (vtbl_entry *)(uintptr_t)ctrl->vtable;
      (vt[1].fn)((void *)((int)vt[1].adj + (int)(uintptr_t)ctrl), 3);
    }
  }
  self->ctrl = NULL;
  return;
}

/* @k10d service_ctrl_mgr_stub_noop @ 0x10470e66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   No-op virtual method (slot 5) of cls_105a97bc that returns immediately.
 * summary:
 *   The function body contains only a return statement with no instructions, memory
 *   accesses, or callees. It is virtual slot 5 of class cls_105a97bc (vtable 0x105a97bc),
 *   which derives from cls_1059e380. Without additional context on the class hierarchy or
 *   callers, the specific camera subsystem role cannot be determined from this empty stub
 *   alone.
 * @end */
uint32_t service_ctrl_mgr_stub_noop(uint32_t self_raw)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self_raw;
}

/* @k10d service_ctrl_mgr_new @ 0x10470e68
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a97bc; returns param_1)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a97bc (vtable 0x105a97bc, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a97bc; returns param_1
 * @end */
ServiceCtrlMgr *service_ctrl_mgr_new(ServiceCtrlMgr *self)
{
  if ((self != NULL) ||
      (self = (ServiceCtrlMgr *)heap_alloc((void *)8), self != NULL)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105a97bc/*ROM*/;
    self->ctrl = NULL;
  }
  return self;
}

/* @k10d service_ctrl_mgr_delete @ 0x10470ea2
 * name: verified (structural evidence: stores vtable 0x105a97bc to *this; heap_free(this) under (param_2 & 1))
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a97bc (vtable 0x105a97bc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a97bc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void service_ctrl_mgr_delete(ServiceCtrlMgr *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (uint32_t)&DAT_105a97bc/*ROM*/;
    service_ctrl_mgr_destroy_ctrl(self);
    object_base_delete((ObjectBase *)(void *)(&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
