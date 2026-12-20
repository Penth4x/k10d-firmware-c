/* @k10d check_status_and_set_result @ 0x1051df52
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status field in a struct and conditionally sets a result value based on a
 *   helper's return code.
 * summary:
 *   The function checks if the short value at offset 2 of the struct pointed to by param_3
 *   is equal to 3. If so, it calls read_u16_from_struct_array with param_3 and 0. Based on
 *   the return value of that call (2, -0x7fdd, or other), it sets the 4-byte value at
 *   offset 0x20 of the struct pointed to by param_2 to 0, 3, or -1 respectively. It returns
 *   1 if the initial condition was met, otherwise 0. The specific meaning of the status
 *   codes and the helper function is not clear from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

uint32_t check_status_and_set_result(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  short sVar2;
  
  uVar1 = 0;
  if (*(short *)(param_3 + 2) == 3) {
    sVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_3),0);
    uVar1 = 0xffffffff;
    if (sVar2 == 2) {
      uVar1 = 0;
    }
    else if (sVar2 == -0x7fdd) {
      uVar1 = 3;
    }
    *(uint32_t *)(param_2 + 0x20) = uVar1;
    uVar1 = 1;
  }
  return uVar1;
}
