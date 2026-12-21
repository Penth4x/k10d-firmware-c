/* @k10d update_camera_state_flags @ 0x1051d440
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a new value to a state array index and triggers subsystem updates for specific
 *   indices.
 * summary:
 *   The function checks if the value at param_1 + param_2*4 differs from param_3 and
 *   updates it if so. For index 0x19, it extracts a byte and short from param_3, updates
 *   fields at offsets 0x68 and 0x6a, and calls a series of functions (0x104bb1da,
 *   0x104bb1e4, etc.) to configure a subsystem. For index 0, it calls
 *   cpucom_status_ctx_set_field with flags 0x15 and 8 based on bits in param_3. For index 0x18,
 *   it calls cpucom_status_ctx_set_field with flags 0x17, 0xd, 0xc, and 0xb based on bits in
 *   param_3. The specific subsystems are not identified by the callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cmd03_param.h"
#include "cpucom_cam_ctrl.h"
#include "cpucom_status_ctx.h"
#include "cpucom_channel_mgr.h"

/* WARNING: Instruction at (ram,0x1051d458) overlaps instruction at (ram,0x1051d456)
    */

void update_camera_state_flags(void *state_obj, int entry_idx, uint new_val)

{
  uint packed_field;
  int singleton;
  uint32_t sub_flag;
  bool bit_is_clear;
  uint8_t cfg_buf[10];

  if ((entry_idx < 0x1a) && (*(uint *)((int)state_obj + entry_idx * 4) != new_val)) {
    *(uint *)((int)state_obj + entry_idx * 4) = new_val;
    if (entry_idx == 0x19) {
      /* bits 16-30 of new_val: 15-bit packed field, clamped to 200 */
      packed_field = (new_val & 0x7fff0000) >> 0x10;
      if (packed_field < 0xc9) {
        packed_field = packed_field & 0xff;
      }
      else {
        packed_field = 200;
      }
      if ((*(byte *)((int)state_obj + 0x6a) != packed_field) ||
         ((uint)*(ushort *)((int)state_obj + 0x68) != (new_val & 0xffff))) {
        *(char *)((int)state_obj + 0x6a) = (char)packed_field;
        *(short *)((int)state_obj + 0x68) = (short)new_val;
        cpucom_cmd03_param_new((CpucomCmd03Param *)(uintptr_t)((uint16_t *)cfg_buf));
        cpucom_cmd03_param_set_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(cfg_buf)), (uint16_t)(*(uint16_t *)((int)state_obj + 0x68)));
        sub_flag = 2;
        if ((new_val & 0x80000000) == 0) {
          sub_flag = 1;
        }
        cpucom_cmd03_param_set_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(sub_flag));
        cpucom_cmd03_param_set_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(0));
        cpucom_cmd03_param_set_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(1));
        cpucom_cmd03_param_set_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(1));
        cpucom_cmd03_param_set_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(2));
        singleton = cpucom_cam_ctrl_mgr_instance();
        cpucom_cam_ctrl_config_cmd03((CpucomCamCtrl *)(uintptr_t)(*(int *)(singleton + 4)),
                                                 (uint)*(byte *)((int)state_obj + 0x6a),
                                                 cfg_buf, 0);
        cpucom_cmd03_param_delete((CpucomCmd03Param *)(uintptr_t)(cfg_buf), 2);
      }
    }
    if (entry_idx == 0) {
      bit_is_clear = (new_val & 2) == 0;
      singleton = cpucom_channel_mgr_get_instance();
    
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0x15, (uint)(!bit_is_clear));
      if ((new_val & 4) == 0) {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 8, 0);
      }
      else {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 8, 1);
      }
    }
    if (entry_idx == 0x18) {
      if ((new_val & 3) == 3) {
        singleton = cpucom_channel_mgr_get_instance();
        sub_flag = 2;
      }
      else if ((new_val & 1) == 0) {
        singleton = cpucom_channel_mgr_get_instance();
        sub_flag = 0;
      }
      else {
        singleton = cpucom_channel_mgr_get_instance();
        sub_flag = 1;
      }
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0x17, (uint)sub_flag);
      bit_is_clear = (new_val & 4) == 0;
      singleton = cpucom_channel_mgr_get_instance();
    
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xd, (uint)(!bit_is_clear));
      bit_is_clear = (new_val & 8) == 0;
      singleton = cpucom_channel_mgr_get_instance();
    
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xc, (uint)(!bit_is_clear));
      if ((new_val & 0x10) == 0) {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xb, 0);
      }
      else {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xb, 1);
      }
    }
  }
  return;
}
