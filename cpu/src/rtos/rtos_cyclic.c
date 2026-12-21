#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_cyclic.h"

/* @k10d rtos_cyclic_new @ 0x10459462
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a2ab0; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2ab0 (vtable 0x105a2ab0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a2ab0; returns param_1
 * @end */

void rtos_cyclic_new(RtosCyclic *self)
{
  /* Allocate on first call (self == NULL), then stamp vtable and zero data fields. */
  if ((self != (RtosCyclic *)0x0) ||
     (self = (RtosCyclic *)heap_alloc((void *)sizeof(RtosCyclic)), self != (RtosCyclic *)0x0)) {
    self->vtable = (uint32_t)&DAT_105a2ab0/*ROM*/;
    self->cyc_id = 0;
    self->period_ms = 0;
  }
  return;
}

/* @k10d rtos_cyclic_new_with_period @ 0x1045948c
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a2ab0; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2ab0 (vtable 0x105a2ab0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a2ab0; returns param_1
 * @end */

RtosCyclic *rtos_cyclic_new_with_period(RtosCyclic *self, int period_ms)
{
  if ((self != (RtosCyclic *)0x0) ||
     (self = (RtosCyclic *)heap_alloc((void *)sizeof(RtosCyclic)), self != (RtosCyclic *)0x0)) {
    self->vtable = (uint32_t)&DAT_105a2ab0/*ROM*/;
    self->cyc_id = 0;
    self->period_ms = 0;
    rtos_cyclic_create(self, period_ms);
  }
  return self;
}

/* @k10d rtos_cyclic_delete @ 0x104594c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2ab0: resets the vtable and frees the object when
 *   flags&1.
 * summary:
 *   Takes a pointer to a cls_105a2ab0 object (0xc bytes) and a flags word. If the pointer
 *   is non-NULL, it overwrites the vtable pointer at offset 8 with &DAT_105a2ab0 (the class
 *   vtable) and, if bit 0 of param_2 is set, calls heap_free on the object. This is the
 *   standard Cfront deleting-destructor pattern: mark the object as deleted by restoring
 *   its vtable, then release the heap block. It is virtual slot 1 of cls_105a2ab0 and is
 *   called by the deleting destructors of cls_105b8354, cls_105d54e0, and cls_105d624c,
 *   indicating cls_105a2ab0 is a base class of those types.
 * @end */

void rtos_cyclic_delete(RtosCyclic *self, uint flags)
{
  if ((self != (RtosCyclic *)0x0) &&
     (self->vtable = (uint32_t)&DAT_105a2ab0/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d rtos_cyclic_create @ 0x104594ea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Creates a µITRON cyclic handler with the given period and stores the resulting kernel
 *   object ID in the caller's pointer.
 * summary:
 *   Validates that param_2 (period) is at least 1, then builds a stack-allocated
 *   descriptor struct (pointing to rtos_cyclic_trampoline as a callback/attribute,
 *   with param_1 and param_2 as fields) and passes it to find_free_tcb_slot_1000d6e4. On
 *   success (return >= 1), it writes the new object ID into *param_1 and the period into
 *   param_1[1]. On failure it maps kernel error codes (0, -0x21) to 0 and -1 respectively,
 *   defaulting to -3.
 * @end */

int rtos_cyclic_create(RtosCyclic *self, int period_ms)
{
  struct {
    uint32_t   attr;
    RtosCyclic *exinf;
    code       *handler;
    int        cyctim;
    uint32_t   cycphs;
  } _cfg_18;
  int iVar1;
  if (period_ms < 1) {
    iVar1 = -3;
  }
  else {
    _cfg_18.attr = 0;
    _cfg_18.cycphs = 0;
    _cfg_18.handler = (code *)(void *)rtos_cyclic_trampoline;
    _cfg_18.exinf = self;
    _cfg_18.cyctim = period_ms;
    iVar1 = __trap_find_free_tcb_slot_1000d6e4(&_cfg_18.attr);
    self->cyc_id = 0;
    if (iVar1 < 1) {
      if (iVar1 == 0) {
        iVar1 = 0;
      }
      else if (iVar1 == -0x21) {
        iVar1 = -1;
      }
      else {
        iVar1 = -3;
      }
    }
    else {
      self->cyc_id = iVar1;
      self->period_ms = period_ms;
    }
  }
  return iVar1;
}

/* @k10d rtos_cyclic_start @ 0x10459554
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Validates, creates, or destroys a kernel object handle stored in a two-word structure
 *   based on a state parameter.
 * summary:
 *   The function treats param_1 as a pointer to a structure containing an object ID
 *   (param_1[0]) and a state/type (param_1[1]). It calls activate_timeout_queue_entry to
 *   check validity, cancel_timeout_queue_entry to release resources, and
 *   remove_node_from_timeout_queue_1000e46c to query status. If the object is invalid and
 *   param_2 is non-zero, it allocates a new object via find_free_tcb_slot_1000d6e4, updates
 *   the structure with the new ID and state, and returns the result of a final validity
 *   check. The module context suggests these are wrappers for REALOS kernel primitives.
 * @end */

bool rtos_cyclic_start(RtosCyclic *self, int period_ms)
{
  struct {
    uint32_t   attr;
    RtosCyclic *exinf;
    code       *handler;
    int        cyctim;
    uint32_t   cycphs;
  } _cfg_18;
  short sVar1;
  int iVar2;
  iVar2 = -3;
  if (0 < self->cyc_id) {
    sVar1 = (short)self->cyc_id;
    if (period_ms < 1) {
      if (period_ms == 0) {
        iVar2 = __trap_activate_timeout_queue_entry((int)sVar1);
      }
    }
    else {
      if (period_ms == self->period_ms) {
        iVar2 = __trap_activate_timeout_queue_entry((int)sVar1);
        return iVar2 == 0;
      }
      __trap_cancel_timeout_queue_entry((int)sVar1);
      iVar2 = __trap_remove_node_from_timeout_queue_1000e46c((int)(short)self->cyc_id);
      if (iVar2 == 0) {
        self->cyc_id = 0;
        _cfg_18.attr = 0;
        _cfg_18.cycphs = 0;
        _cfg_18.handler = (code *)(void *)rtos_cyclic_trampoline;
        _cfg_18.exinf = self;
        _cfg_18.cyctim = period_ms;
        iVar2 = __trap_find_free_tcb_slot_1000d6e4(&_cfg_18.attr);
        if (0 < iVar2) {
          self->cyc_id = iVar2;
          self->period_ms = period_ms;
          iVar2 = __trap_activate_timeout_queue_entry((int)(short)iVar2);
          return iVar2 == 0;
        }
      }
    }
  }
  return iVar2 == 0;
}

/* @k10d rtos_cyclic_stop @ 0x10459608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after rtos_cyclic_start 0x10459554)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool rtos_cyclic_stop(RtosCyclic *self)
{
  int iVar1;

  iVar1 = -3;
  if (0 < self->cyc_id) {
    iVar1 = __trap_cancel_timeout_queue_entry((int)(short)self->cyc_id);   /* stock: int #0x40, r12 = 0x10010f50 */
  }
  return iVar1 == 0;
}

/* @k10d rtos_cyclic_trampoline @ 0x1045962a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void rtos_cyclic_trampoline(RtosCyclic *self)
{
  vtbl_entry *vt = (vtbl_entry *)self->vtable;

  (vt[2].fn)(vt[2].adj + (int)self);
  return;
}
