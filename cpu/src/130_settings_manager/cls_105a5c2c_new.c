/* @k10d cls_105a5c2c_new @ 0x1045c936
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105a5c2c; returns param_1)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5c2c (vtable 0x105a5c2c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105a5c2c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105a5c2c * cls_105a5c2c_new(cls_105a5c2c *slot, int event_id)

{
  /* If slot is already non-NULL, skip allocation; otherwise heap-alloc 24 bytes.
   * If allocation succeeds (or slot was already valid), initialise the object. */
  if ((slot != NULL) ||
     (slot = (cls_105a5c2c *)heap_alloc((void *)0x18), slot != NULL)) {
    slot->field_0x14 = (uint32_t)&DAT_105a5c2c;  /* vtable pointer */
    slot->field_0x0  = 0;
    slot->field_0x4  = 0;
    slot->field_0x8  = 0;
    slot->field_0xc  = event_id;
    slot->field_0x10 = 0;  /* stb: 1-byte zero at offset 0x10 */
    init_object_with_optional_heap_field((void *)slot);
  }
  return slot;
}
