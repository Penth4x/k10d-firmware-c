#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

/* @k10d cls_105b6a50_new @ 0x104a90ce
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b6a50; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6a50 (vtable 0x105b6a50, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b6a50; returns param_1
 * @end */
void exif_tag_factory_base_new(ExifTagFactoryBase *self)

{
  if ((self != (ExifTagFactoryBase *)0x0) ||
     (self = (ExifTagFactoryBase *)heap_alloc((void *)4), self != (ExifTagFactoryBase *)0x0)) {
    self->vtable = (uint32_t)&DAT_105b6a50/*ROM*/;
  }
  return;
}

/* @k10d reset_vtable_and_free_if_owned_104a90ee @ 0x104a90ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to a tombstone and frees the heap block if the
 *   ownership flag is set.
 * summary:
 *   This function is called by multiple deleting destructors as a final cleanup step. It
 *   writes the address 0x105b6a50 into the first word of the object (param_1), which
 *   corresponds to the vtable slot for class cls_105b6a50, effectively marking the object
 *   as destroyed. If the second parameter (param_2) has bit 0 set, it calls heap_free to
 *   release the memory. This pattern is typical for C++ deleting destructors that manage
 *   their own heap allocation.
 * @end */
void exif_tag_factory_base_delete(ExifTagFactoryBase *self, uint param_2)

{
  if ((self != (ExifTagFactoryBase *)0x0) && (self->vtable = (uint32_t)&DAT_105b6a50/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
