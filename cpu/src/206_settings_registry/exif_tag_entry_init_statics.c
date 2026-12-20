/* @k10d initialize_heap_pointers @ 0x104a90a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Stores the system heap descriptor and a value from tiff_byte_order_util_get_instance
 *   into two adjacent globals.
 * summary:
 *   The function calls get_system_heap to obtain the heap descriptor and writes it to
 *   _DAT_8004907c. It also calls tiff_byte_order_util_get_instance and stores the result in
 *   _DAT_80049078. The role of tiff_byte_order_util_get_instance is unknown, so the specific
 *   subsystem context is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "tiff_byte_order_util.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_tag_entry_init_statics(void)

{
  void *pv_alloc_;
  _DAT_80049078/*SDRAM*/ = (uint32_t)(uintptr_t)tiff_byte_order_util_get_instance();
  pv_alloc_ = get_system_heap();
  _DAT_8004907c/*SDRAM*/ = (uintptr_t)pv_alloc_;
  return;
}
