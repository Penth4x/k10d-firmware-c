/* @k10d cls_1059fa0c_new @ 0x104370d8
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fa0c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fa0c (vtable 0x1059fa0c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fa0c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_1059fa0c_new(cls_1059fa0c *this)

{
  if ((this != NULL) ||
     (this = (cls_1059fa0c *)heap_alloc((void *)4), this != NULL)) {
    cls_105ab830 *base = (cls_105ab830 *)this;
    nv_settings_block_base_new((NvSettingsBlockBase *)base);
    base->field_0x0 = (uint32_t)&DAT_1059fa0c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}
