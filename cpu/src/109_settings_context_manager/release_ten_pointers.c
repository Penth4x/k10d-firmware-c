/* @k10d release_ten_pointers @ 0x1042dd92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_cmd_handler.h"

uint32_t release_ten_pointers(cls_1059ebd0 *param_1)

{
  if (param_1->field_0x4 != 0) {
    return_1_stub_1042e87e((uint32_t)(param_1->field_0x4), (uint32_t)(0));
  }
  if (param_1->field_0x8 != 0) {
    return_1_stub_1042a3c0((uint32_t)(param_1->field_0x8), (uint32_t)(0));
  }
  if (param_1->field_0xc != 0) {
    cpucom_cam_cmd_handler_start((CpucomCamCmdHandler *)(param_1->field_0xc), (uint32_t)(0));
  }
  if (param_1->field_0x10 != 0) {
    return_1_stub_1042bc22((uint32_t)(param_1->field_0x10), (uint32_t)(0));
  }
  if (param_1->field_0x14 != 0) {
    return_1_stub_1042a8e8((uint32_t)(param_1->field_0x14), (uint32_t)(0));
  }
  if (param_1->field_0x18 != 0) {
    return_1_stub_1042b4d8((uint32_t)(param_1->field_0x18), (uint32_t)(0));
  }
  if (param_1->field_0x1c != 0) {
    return_1_stub_10429c74((uint32_t)(param_1->field_0x1c), (uint32_t)(0));
  }
  if (param_1->field_0x20 != 0) {
    return_1_stub_1042e3fc((uint32_t)(param_1->field_0x20), (uint32_t)(0));
  }
  if (param_1->field_0x24 != 0) {
    return_1_stub_1042e6a8((uint32_t)(param_1->field_0x24), (uint32_t)(0));
  }
  if (param_1->field_0x28 != 0) {
    return_1_stub_1042e240((uint32_t)(param_1->field_0x28), (uint32_t)(0));
  }
  if (param_1->field_0x2c != 0) {
    return_1_stub_104df720((uint32_t)(param_1->field_0x2c), (uint32_t)(0));
  }
  return 1;
}
