/* @k10d cls_105a00f4_new @ 0x10438784
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a00f4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a00f4 (vtable 0x105a00f4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a00f4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_105a00f4_new(cls_105a00f4 *obj)

{
  if ((obj != (cls_105a00f4 *)0x0) ||
     (obj = (cls_105a00f4 *)heap_alloc((void *)4), obj != (cls_105a00f4 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    ((cls_105ab830 *)obj)->field_0x0 = (uint32_t)&DAT_105a00f4/*ROM*/;
  }
  return (cls_105ab830 *)obj;
}
