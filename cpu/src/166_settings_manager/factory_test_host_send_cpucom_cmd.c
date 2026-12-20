/* @k10d factory_test_host_send_cpucom_cmd @ 0x1047304c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a global object, configures a timer-like sub-object at offset 0x4c, and
 *   invokes a stored function pointer with a flag.
 * summary:
 *   The function calls cpucom_channel_mgr_get_instance to get a base pointer, extracts
 *   a function pointer from offset 0x28 and a sub-object pointer from offset 0x14. It
 *   initializes a field at param_1+0x4c, calls helpers write_byte_to_virtual_object and
 *   cpucom_cmd02_channel_send with the sub-object, sets a flag via twai_flg_obj, calls
 *   check_kernel_call_success_10459fea with 200, and finally executes the stored function
 *   pointer with param_2. The caller is a virtual method, suggesting this is part of an
 *   object-oriented timer or event dispatch mechanism.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_camera_channel.h"
#include "cpucom_channel_mgr.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t factory_test_host_send_cpucom_cmd(int param_1,uint8_t param_2)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  uVar3 = *(uint32_t *)(iVar1 + 0x28);
  piVar2 = *(int **)(iVar1 + 0x14);
  eventflag_clr_flg((uint32_t *)(param_1 + 0x4c),4);
  write_byte_to_virtual_object(piVar2,0,1);
  cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(piVar2), (char *)(param_1 + 4));
  twai_flg_obj((uint32_t *)(param_1 + 0x4c),4,(void *)0x0,_DAT_105a2af0/*ROM*/);
  check_kernel_call_success_10459fea(0xc8);
  cpucom_cam_cmd_0xa4((CpucomCameraChannel *)(uintptr_t)((int *)(uVar3)), (uint32_t)(param_2));
  return 0;
}
