/* @k10d get_field_from_context @ 0x104f2d38
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Fetches a context object and reads a field at offset 0x28, passing it to a helper with
 *   param_2.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer (likely a context or
 *   singleton). It then dereferences the pointer at offset 0x28 and passes that value along
 *   with param_2 to cpucom_cam_cmd_0xc3. The return value of cpucom_cam_cmd_0xc3 is
 *   returned directly. The specific roles of the callees and the data at offset 0x28 are
 *   unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_camera_channel.h"
#include "cpucom_channel_mgr.h"

uint32_t get_field_from_context(uint32_t param_1,void *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  uVar2 = cpucom_cam_cmd_0xc3((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))), (ushort *)(param_2));
  return uVar2;
}
