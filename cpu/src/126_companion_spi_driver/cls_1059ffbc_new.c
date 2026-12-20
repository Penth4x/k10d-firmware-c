/* @k10d cls_1059ffbc_new @ 0x10438070
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059ffbc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ffbc (vtable 0x1059ffbc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059ffbc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

cls_105ab830 * cls_1059ffbc_new(cls_1059ffbc *obj)

{
  if ((obj != (cls_1059ffbc *)0x0) ||
     (obj = (cls_1059ffbc *)heap_alloc((void *)4), obj != (cls_1059ffbc *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    ((cls_105ab830 *)obj)->field_0x0 = (uint32_t)&DAT_1059ffbc/*ROM*/;
  }
  return (cls_105ab830 *)obj;
}
