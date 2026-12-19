/* @k10d cpucom_status_at_pkt_new @ 0x104602ea
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6eac; returns param_1)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6eac (vtable 0x105a6eac, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6eac; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105a6eac * cpucom_status_at_pkt_new(cls_105a6eac *this_ptr)

{
  /* If this_ptr is NULL, heap-allocate 8 bytes; then run the base-class
   * constructor and zero the four data bytes at offsets 4..7. */
  if ((this_ptr != NULL) ||
      (this_ptr = (cls_105a6eac *)heap_alloc((void *)8), this_ptr != NULL)) {
    cls_105b5264_new((cls_105b5264 *)this_ptr);
    this_ptr->field_0x0 = (uint32_t)&DAT_105a6eac;
    this_ptr->field_0x4 = 0;
    this_ptr->field_0x5 = 0;
    this_ptr->field_0x6 = 0;
    this_ptr->field_0x7 = 0;
  }
  return this_ptr;
}
