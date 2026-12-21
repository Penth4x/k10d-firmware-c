/* @k10d execute_power_off_sequence_1043274e @ 0x1043274e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "top_lcd_ctrl.h"

void execute_power_off_sequence_1043274e(void *param_1)

{
  write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
  update_settings_status_flags(*(uint32_t *)((int)param_1 + 0x30),0);
  power_off_save_settings(*(uint32_t *)((int)param_1 + 0x30));
  compute_exposure_value_from_settings(*(uint32_t *)((int)param_1 + 0x30),8);
  top_lcd_ctrl_flush((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  do {
    check_kernel_call_success_10459fea(0x1f4);
    top_lcd_ctrl_flush((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  } while( true );
}
