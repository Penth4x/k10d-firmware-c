/* @k10d forward_two_args_to_helper_1049c38e @ 0x1049c38e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "tiff_ifd_walker.h"

void forward_two_args_to_helper_1049c38e(void *param_1,uint32_t param_2)

{
  tiff_ifd_walker_free_tree((TiffIfdWalker *)(uintptr_t)(param_1),param_2);
  return;
}
