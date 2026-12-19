/* @k10d cls_105a7a9c_new @ 0x10464732
 * name: verified (ROM-verified: 0x58B ctor, zeroes 4 listener slots at +0x48..+0x57)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Constructor of class cls_105a7a9c (Display/Control CPUCOM channel, vtable 0x105a7a9c,
 *   0x58 bytes). Heap-allocates the object when this is NULL, initializes it, zeroes
 *   the 4 listener slots at +0x48..+0x57, and returns the object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t * cls_105a7a9c_new(uint32_t *param_1)

{
  int slot;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x58), param_1 != (uint32_t *)0x0)) {
    allocate_cpucom_transaction_context(param_1, 1, 0x3d);
    *param_1 = 0x105a7a9c/*ROM*/;
    param_1[1] = 0x105a7b2c/*ROM*/;
    /* Zero the 4 listener slots at +0x48..+0x57 */
    for (slot = 0; slot < 4; slot++) {
      cpucom_disp_set_listener((int)param_1, slot, (int *)0x0);
    }
  }
  return param_1;
}

