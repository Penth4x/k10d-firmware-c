/* ---------------------------------------------------------------------------
 * fw_update_mgr.c — FwUpdateMgr singleton (vtable 0x105a8994, 0x08 bytes, 6 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "fw_update_mgr.h"

/* @k10d fw_update_mgr_get_instance @ 0x1046af3a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_lazy_singleton_object)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Lazily constructs and returns a singleton object at 0x80048740.
 * summary:
 *   Checks if the global flag at 0x80048748 is zero. If so, sets it to 1, calls
 *   fw_update_mgr_new to construct an object at 0x80048740, and calls
 *   prepend_to_singly_linked_list with 0x8000fe8c. Returns the pointer to the singleton
 *   object. The code shows a generic lazy initialization pattern without specific subsystem
 *   indicators.
 * @end */
FwUpdateMgr *fw_update_mgr_get_instance(void)
{
  if (_DAT_80048748 == 0) {
    _DAT_80048748 = 1;
    fw_update_mgr_new((FwUpdateMgr *)0x80048740);
    prepend_to_singly_linked_list((uint32_t *)0x8000fe8c);
  }
  return (FwUpdateMgr *)0x80048740;
}

/* @k10d fw_update_mgr_init @ 0x1046af6c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x294-byte object, constructs it, stores it in param_1+4, and calls its
 *   virtual slot 2 with argument 0.
 * summary:
 *   The function allocates 0x294 bytes from the heap. If successful, it calls
 *   fw_updater_new to construct the object and stores the pointer at offset 4 of param_1.
 *   It then invokes virtual slot 2 of the newly constructed object (via vtable offset 0x14)
 *   with an argument of 0. The caller's object (param_1) is not directly modified at offset
 *   0, only at offset 4.
 * @end */
void fw_update_mgr_init(FwUpdateMgr *self)
{
  int *updater;

  updater = (int *)heap_alloc((void *)0x294);
  self->fw_updater = (FwUpdater *)updater;
  if (updater != (int *)0x0) {
    fw_updater_new((FwUpdater *)updater);
    (((vtbl_entry *)(*updater))[2].fn)((int)((vtbl_entry *)(*updater))[2].adj + (int)updater, 0);
  }
}

/* @k10d fw_update_mgr_start @ 0x1046afb0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the first member pointer of the object and invokes its virtual slot 3 with
 *   argument 0.
 * summary:
 *   The function reads the pointer at offset 4 of the input object. If that pointer is non-
 *   null, it performs a virtual call to slot 3 (offset 0x1c) of the pointed-to object,
 *   applying the this-adjustment from offset 0x18. It returns the result of that call, or 0
 *   if the member pointer is null. No specific camera subsystem behavior is evident from
 *   the code alone.
 * @end */
uint32_t fw_update_mgr_start(FwUpdateMgr *self)
{
  int *updater = (int *)self->fw_updater;
  if (updater == (int *)0x0) {
    return 0;
  }
  return (((vtbl_entry *)(*updater))[3].fn)
                  ((void *)((int)((vtbl_entry *)(*updater))[3].adj + (int)updater), 0);
}

/* @k10d fw_update_mgr_shutdown @ 0x1046afd8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Destroys the object stored in the second member slot and nulls the pointer.
 * summary:
 *   Reads the pointer at offset 4 of the object. If non-null, it invokes virtual slot 4
 *   (offset 0x24) on that object, then re-reads the pointer and, if still non-null, invokes
 *   virtual slot 1 (offset 0xc) with argument 3. Finally it writes 0 to the pointer slot at
 *   offset 4. No other side effects are visible.
 * @end */
void fw_update_mgr_shutdown(FwUpdateMgr *self)
{
  int *updater = (int *)self->fw_updater;

  if (updater != (int *)0x0) {
    (((vtbl_entry *)(*updater))[4].fn)((void *)((int)((vtbl_entry *)(*updater))[4].adj + (int)updater));
    updater = (int *)self->fw_updater;
    if (updater != (int *)0x0) {
      (((vtbl_entry *)(*updater))[1].fn)((void *)((int)*(short *)(*updater + 8) + (int)updater), 3);
    }
  }
  self->fw_updater = (FwUpdater *)0x0;
}

/* @k10d fw_update_mgr_new @ 0x1046b01e
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a8994; returns param_1)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8994 (vtable 0x105a8994, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a8994; returns param_1
 * @end */
FwUpdateMgr *fw_update_mgr_new(FwUpdateMgr *self)
{
  if ((self != (FwUpdateMgr *)0x0) ||
      (self = (FwUpdateMgr *)heap_alloc((void *)sizeof(FwUpdateMgr)),
       self != (FwUpdateMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105a8994/*ROM*/;
    self->fw_updater = (FwUpdater *)0x0;
  }
  return self;
}

/* @k10d fw_update_mgr_delete @ 0x1046b058
 * name: verified (structural evidence: stores vtable 0x105a8994 to *this; heap_free(this) under (param_2 & 1))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8994 (vtable 0x105a8994): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8994 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fw_update_mgr_delete(FwUpdateMgr *self, uint flags)
{
  if (self != (FwUpdateMgr *)0x0) {
    self->vtable = (uint32_t)&DAT_105a8994/*ROM*/;
    fw_update_mgr_shutdown(self);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
