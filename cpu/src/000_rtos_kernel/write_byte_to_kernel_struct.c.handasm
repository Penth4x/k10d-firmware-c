/* @k10d write_byte_to_kernel_struct @ 0x1000d45e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_byte_to_kernel_struct(uint8_t byte_value)
{
  /* _DAT_6a003774 holds a pointer to the kernel struct; write the byte to
   * offset 0x4d of the pointed-to struct (original: ld the pointer, stb at +77). */
  uint8_t *kernel_struct = (uint8_t *)_DAT_6a003774;
  kernel_struct[0x4d] = byte_value;
  return;
}
