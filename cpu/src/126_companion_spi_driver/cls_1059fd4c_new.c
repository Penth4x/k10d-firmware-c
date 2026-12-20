/* @k10d cls_1059fd4c_new @ 0x10437974
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fd4c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fd4c (vtable 0x1059fd4c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fd4c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_1059fd4c_new(cls_1059fd4c *this)

{
  if ((this != (cls_1059fd4c *)0x0) ||
     (this = (cls_1059fd4c *)heap_alloc((void *)4), this != (cls_1059fd4c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    /* install vtable pointer at offset 0 of the object */
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fd4c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}
