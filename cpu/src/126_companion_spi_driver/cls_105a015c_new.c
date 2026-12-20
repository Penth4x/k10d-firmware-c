/* @k10d cls_105a015c_new @ 0x1043894c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a015c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a015c (vtable 0x105a015c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a015c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_105a015c_new(cls_105a015c *this)

{
  if ((this != (cls_105a015c *)0x0) ||
     (this = (cls_105a015c *)heap_alloc((void *)4), this != (cls_105a015c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_105a015c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}
