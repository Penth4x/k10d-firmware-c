/* @k10d factory_test_host_set_cam_test_mode @ 0x104730d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a context pointer if param_2 is zero, otherwise calls a different
 *   helper.
 * summary:
 *   Retrieves a pointer from cpucom_channel_mgr_get_instance. If param_2 is 0, it
 *   passes the value at offset 0x28 of that pointer to cpucom_cam_cmd_0x81.
 *   Otherwise, it calls cpucom_cam_cmd_0x80 with no arguments. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_camera_channel.h"
#include "cpucom_channel_mgr.h"

void factory_test_host_set_cam_test_mode(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  if (param_2 == 0) {
    cpucom_cam_cmd_0x81((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))));
  }
  else {
    cpucom_cam_cmd_0x80((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))));
  }
  return;
}
