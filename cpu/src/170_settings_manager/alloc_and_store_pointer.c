/* @k10d alloc_and_store_pointer @ 0x1047f396
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void alloc_and_store_pointer(uint32_t *dest, void *value)

{
  if ((dest != (uint32_t *)0x0) ||
     (dest = (uint32_t *)heap_alloc((void *)4), dest != (uint32_t *)0x0)) {
    *dest = (uintptr_t)(value);
  }
  return;
}
