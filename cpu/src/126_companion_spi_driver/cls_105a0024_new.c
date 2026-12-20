/* @k10d cls_105a0024_new @ 0x104381d8
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a0024; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0024 (vtable 0x105a0024, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a0024; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_105a0024_new(cls_105a0024 *obj)

{
  if ((obj != (cls_105a0024 *)0x0) ||
     (obj = (cls_105a0024 *)heap_alloc((void *)4), obj != (cls_105a0024 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    ((cls_105ab830 *)obj)->field_0x0 = (uint32_t)&DAT_105a0024/*ROM*/;
  }
  return (cls_105ab830 *)obj;
}
