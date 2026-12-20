/* @k10d cls_1059fbac_new @ 0x10437508
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fbac; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fbac (vtable 0x1059fbac, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fbac; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_1059fbac_new(cls_1059fbac *this)

{
  if ((this != 0) ||
     (this = (cls_1059fbac *)heap_alloc((void *)4), this != 0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fbac/*ROM*/;
  }
  return (cls_105ab830 *)this;
}
