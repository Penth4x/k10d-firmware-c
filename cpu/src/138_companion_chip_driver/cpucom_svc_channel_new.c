/* @k10d cpucom_svc_channel_new @ 0x10461d96
 * name: verified (ROM-verified: CPUCOM SVC channel constructor, vtable 0x105a7320, 0x48 bytes)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Constructor of class cls_105a7320 (CPUCOM SVC channel).
 *   Heap-allocates the object when this is NULL, initializes with vtable pointers, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * cpucom_svc_channel_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x48), param_1 != (uint32_t *)0x0)) {
    /* Allocate CPUCOM transaction context (0x100 bytes each for tx/rx) */
    allocate_cpucom_transaction_context(param_1,0x100,0x100);
    /* Store vtable pointers: 0x105a7320 (vtable), 0x105a73b0 (secondary vtable) */
    *param_1 = 0x105a7320/*ROM*/;
    param_1[1] = 0x105a73b0/*ROM*/;
  }
  return param_1;
}
