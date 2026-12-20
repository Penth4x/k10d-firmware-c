/* @k10d init_vlens_ctrl_params @ 0x10536492
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes a control structure with fixed parameters and invokes setup routines on the
 *   object.
 * summary:
 *   This function is virtual method slot 3 of class cls_10621c8c. It calls three
 *   initialization helpers (svc_screen_reset_repeat, svc_screen_enable_display,
 *   lens_fw_update_slot3) on the object. It sets local stack variables to 7, 0xff, and 0,
 *   then passes these values along with a reference to s_VLENS_CTRL_10621cb4 to
 *   svc_screen_draw_text. Finally, it invokes three additional setup functions
 *   (forward_event_to_subobject, reset_subobject_at_offset_0x2c_104706a0,
 *   set_flag_based_on_param_10470714) on the first member of the object before returning
 *   the object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"
#include "service_ctrl.h"

cls_10621c8c * init_vlens_ctrl_params(cls_10621c8c *param_1)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStack_14[3];
  
  puVar1 = (uint8_t *)auStack_14;
  
  puVar1_h = (uint16_t *)auStack_14;
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  lens_fw_update_slot3((uint32_t)(param_1));
  puVar1_h[1] = 7;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),3,7,s_VLENS_CTRL_10621cb4,puVar1_h[1],
               puVar1_h[3],puVar1[0xb]);
  svc_display_mgr_post_event((ServiceCtrl *)(uintptr_t)(param_1->field_0x0),1);
  svc_diag_ctrl_enter_service_mode((ServiceCtrl *)(uintptr_t)(param_1->field_0x0));
  svc_vlens_set_ctrl_mode((ServiceCtrl *)(uintptr_t)(param_1->field_0x0),1);
  return param_1;
}
