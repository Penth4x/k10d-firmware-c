/* @k10d send_lens_fw_update_command @ 0x1053704e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"

void send_lens_fw_update_command(uint32_t *param_1)

{
  svc_lens_cpu_fw_update((ServiceCtrl *)(uintptr_t)(*param_1),param_1[0x15] + 0x40,0x1bfe);
  return;
}
