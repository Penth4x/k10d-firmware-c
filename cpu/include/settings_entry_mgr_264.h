/* Target #211 Phase B: settings_entry_mgr_264 (cpu/src/common/settings_entry_mgr_264.c) declarations.
 * 11 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_ENTRY_MGR_264_H
#define K10D_SETTINGS_ENTRY_MGR_264_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t * cls_105d4c70_new(uint32_t *param_1);
void cls_105d4c70_delete(cls_105d4c70 *param_1,uint param_2);
uint32_t init_object_with_virtual_calls_105000fa(cls_105d4c70 *param_1);
uint32_t clear_two_object_flags(cls_105d4c70 *param_1);
void init_object_with_three_calls_105001d0(cls_105d4c70 *param_1);
uint32_t dispatch_apex_mode_events(cls_105d4c70 *param_1,int param_2,uint param_3);
void toggle_pointer_field_flags(int param_1);
uint32_t configure_object_with_mode_flags(int param_1,int param_2,void *param_3);
void configure_sensor_readout_params_10500602(int param_1,uint32_t *param_2);
void initialize_white_balance_tables(int param_1,uint param_2);
uint32_t empty_stub_105001ce(uint32_t param_1);

#endif /* K10D_SETTINGS_ENTRY_MGR_264_H */
