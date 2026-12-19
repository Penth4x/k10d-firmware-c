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

uint32_t * cpucom_svc_channel_new(uint32_t *raw_self)

{
  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)0x48), raw_self != (uint32_t *)0x0)) {
    /* Allocate CPUCOM transaction context (0x100 bytes each for tx/rx) */
    allocate_cpucom_transaction_context(raw_self,0x100,0x100);
    /* Store vtable pointers: 0x105a7320 (vtable), 0x105a73b0 (secondary vtable) */
    *raw_self = 0x105a7320/*ROM*/;
    raw_self[1] = 0x105a73b0/*ROM*/;
  }
  return raw_self;
}
