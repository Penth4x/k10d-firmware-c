/* @k10d cls_105d7168_new @ 0x10520a16
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d7168; returns param_1)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d7168 (vtable 0x105d7168, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d7168; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_105d7168_new(cls_105d7168 *this)

{
  if ((this != NULL) ||
     (this = (cls_105d7168 *)heap_alloc((void *)4), this != NULL)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_105d7168;
  }
  return (cls_105ab830 *)this;
}
