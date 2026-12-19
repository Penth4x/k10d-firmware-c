/* @k10d cpucom_disp_channel_new @ 0x10464732
 * name: verified (ROM-verified: CPUCOM DISP channel constructor, vtable 0x105a7a9c, 0x58 bytes)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Constructor of class cls_105a7a9c (Display/Control CPUCOM channel).
 *   Heap-allocates the object when this is NULL, initializes it, zeroes 4 listener slots at +0x48..+0x57.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t * cpucom_disp_channel_new(uint32_t *raw_self)

{
  int slot;
  
  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)0x58), raw_self != (uint32_t *)0x0)) {
    allocate_cpucom_transaction_context(raw_self, 1, 0x3d);
    *raw_self = 0x105a7a9c/*ROM*/;
    raw_self[1] = 0x105a7b2c/*ROM*/;
    /* Zero the 4 listener slots at +0x48..+0x57 */
    for (slot = 0; slot < 4; slot++) {
      ((CpucomDispChannel *)raw_self)->listeners[slot] = (int *)0x0;
    }
  }
  return raw_self;
}

