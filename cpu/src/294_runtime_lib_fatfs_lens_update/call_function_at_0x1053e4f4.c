/* @k10d call_function_at_0x1053e4f4 @ 0x105441e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"

uint32_t call_function_at_0x1053e4f4(void)

{
  uint32_t uVar1;
  
  uVar1 = find_and_activate_lens_fw_entry();
  return uVar1;
}
