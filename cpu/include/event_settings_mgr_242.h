/* Target #204 Phase B: EventSettingsMgr242 (cpu/src/common/event_settings_mgr_242.c) declarations.
 * 36 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_EVENT_SETTINGS_MGR_242_H
#define K10D_EVENT_SETTINGS_MGR_242_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t get_or_create_singleton_object_104cfcea(void);
void init_four_member_objects(cls_105b9afc *param_1);
void invoke_virtual_slot_two_on_four_members_104cfdba(cls_105b9afc *param_1);
void invoke_virtual_slot_two_on_four_members_104cfe20(cls_105b9afc *param_1);
cls_1059e380 * cls_105b9afc_new(cls_105b9afc *param_1);
void cls_105b9afc_delete(cls_105b9afc *param_1,uint param_2);
cls_105b9a3c * cls_105b9b2c_new(cls_105b9b2c *param_1);
void cls_105b9b2c_delete(cls_105b9b2c *param_1,uint param_2);
uint32_t init_object_with_two_params(cls_105b9b2c *param_1,uint32_t param_2,uint32_t param_3);
uint32_t read_two_fields_and_store_sum(int param_1,void *param_2);
uint32_t accumulate_two_buffer_sizes(int param_1,int param_2);
uint32_t process_buffer_entry(int param_1,int param_2);
uint32_t process_sequential_event_ids(int param_1,void *param_2);
uint32_t format_version_string_104d0298(uint32_t param_1, int param_2, uint32_t param_x2);
bool send_message_if_valid_id(uint32_t param_1, int param_2, uint32_t param_x2);
bool call_helper_if_param_nonzero_104d04a6(uint32_t param_1, int param_2, uint32_t param_x2);
uint32_t dispatch_param_by_type_code(int param_1, int param_2, uint32_t param_x2);
uint32_t dispatch_event_by_type_104d0518(int param_1, int param_2, uint32_t param_x2);
uint32_t dispatch_virtual_method_sequence_104d056e(int param_1, int param_2, uint32_t param_x2);
bool call_helper_if_param2_nonzero_104d0666(int param_1, int param_2, uint32_t param_x2);
bool call_helper_if_param2_nonzero_104d0690(int param_1, int param_2, uint32_t param_x2);
bool call_helper_if_param2_nonzero_104d06ba(int param_1, int param_2, uint32_t param_x2);
bool invoke_callback_if_param2_set(int param_1, int param_2, uint32_t param_x2);
uint32_t set_flag_bit_2_on_param(uint32_t param_1, int param_2, uint32_t param_x2);
uint32_t increment_counter_if_nonzero(uint32_t param_1, int param_2, uint32_t param_x2);
uint32_t * cls_105b9bd0_new(uint32_t *param_1);
void cls_105b9bd0_delete(cls_105b9bd0 *param_1, uint param_2);
uint32_t initialize_status_struct(int param_1, uint32_t param_x1);
uint32_t dispatch_settings_ui_command(cls_105b9bd0 *param_1,uint32_t param_2,uint32_t *param_3);
uint32_t thunk_FUN_104d105a_104d0b1c(void);
uint32_t thunk_FUN_104d105a_104d0b6c(void);
uint32_t FUN_104cfe98(int param_1,int param_2);
uint32_t empty_stub_104cfe96(uint32_t param_1);
uint32_t return_1_stub_104cff9c(void);
uint32_t return_1_stub_104cffa0(void);
uint32_t empty_stub_104cffa4(uint32_t param_1);

#endif /* K10D_EVENT_SETTINGS_MGR_242_H */
