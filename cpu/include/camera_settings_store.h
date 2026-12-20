/* ---------------------------------------------------------------------------
 * camera_settings_store.h — CameraSettingsStore (vtable 0x105ab904, 0x358 bytes: 0x344-byte master/working-copy settings store), 71 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef CAMERA_SETTINGS_STORE_H
#define CAMERA_SETTINGS_STORE_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t camera_settings_store_init(void *param_1);
uint32_t camera_settings_store_start(void *param_1,uint32_t param_2);
uint32_t camera_settings_store_stop(uint32_t param_1);
uint32_t * camera_settings_store_new(uint32_t *param_1);
void camera_settings_store_delete(cls_105ab904 *param_1, uint param_2);
bool camera_settings_store_is_dirty(void *param_1);
void settings_refresh_working_copy(void *settings_ctx);
void camera_settings_store_apply_brand_overrides(cls_105ab904 *obj);
uint32_t camera_settings_store_is_block_valid(int param_1);
void camera_settings_store_is_header_valid(int param_1);
void camera_settings_store_is_footer_valid(int param_1);
void camera_settings_store_set_header_magic(int param_1,int param_2);
void camera_settings_store_set_footer_magic(int param_1,int param_2);
void camera_settings_store_set_flash_test_word(int param_1,uint32_t param_2);
void camera_settings_store_set_init_magic_08(int param_1,int param_2);
void first_run_set_flag_a(int param_1,int param_2);
void first_run_set_flag_b(int param_1,int param_2);
void camera_settings_store_set_init_magic_14(int param_1,int param_2);
void camera_settings_store_set_file_num(int param_1,uint16_t param_2);
void camera_settings_store_set_slot_field_a(int param_1,uint32_t param_2,int param_3);
void camera_settings_store_set_slot_field_b(int param_1,uint32_t param_2,int param_3);
void camera_settings_store_set_slot_field_c(int param_1,uint32_t param_2,int param_3);
void camera_settings_store_set_slot_state(int param_1,uint32_t param_2,uint32_t param_3);
void camera_settings_store_set_field_1a(int param_1,uint32_t param_2);
void camera_settings_store_set_table38_u16(void *param_1,int param_2,int param_3,uint16_t param_4);
void camera_settings_store_copy_table38_rows(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void camera_settings_store_set_bank_table_u16(int param_1,int param_2,int param_3,uint32_t param_4,int param_5);
void camera_settings_store_copy_bank_table_rows(int param_1,int param_2,int param_3,int param_4,int param_5);
void setting_set(int param_1,int param_2,uint32_t param_3);
void camera_settings_store_copy_raw_bytes(int param_1,uint32_t param_2,uint32_t param_3);
void camera_settings_store_set_bank_setting_checked(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void camera_settings_store_copy_bank_bytes_a(int param_1,int param_2,void *param_3,int param_4);
void camera_settings_store_set_bank_setting(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void camera_settings_store_copy_bank_bytes_b(int param_1,void *param_2,int param_3,int param_4);
void camera_settings_store_get_flash_test_word(int param_1);
uint32_t camera_settings_store_is_init_magic_08(int param_1);
uint32_t first_run_flag_a_done(int param_1);
uint32_t first_run_flag_b_done(int param_1);
uint32_t camera_settings_store_is_init_magic_14(int param_1);
uint32_t camera_settings_store_get_file_num(int param_1);
uint32_t camera_settings_store_get_slot_field_a(int param_1,int param_2);
uint32_t camera_settings_store_get_slot_field_b(int param_1,int param_2);
uint32_t camera_settings_store_get_slot_field_c(int param_1,int param_2);
uint32_t camera_settings_store_get_slot_state(int param_1,int param_2);
uint32_t camera_settings_store_get_field_1a(int param_1);
uint16_t camera_settings_store_get_table38_u16(void *param_1,int param_2,int param_3);
void camera_settings_store_read_table38_rows(int param_1,int param_2,int param_3,int param_4);
int camera_settings_store_get_table38_row_ptr(int param_1,int param_2);
void camera_settings_store_get_table38_row_ptr_alt(int param_1,int param_2);
uint16_t camera_settings_store_get_bank_table_u16(void *param_1,int param_2,int param_3,int param_4);
void camera_settings_store_read_bank_table_rows(int param_1,int param_2,void *param_3,int param_4,int param_5);
void camera_settings_store_get_bank_table_ptr(int param_1,int param_2,int param_3);
void camera_settings_store_get_bank_table_ptr_alt(int param_1,int param_2,int param_3);
uint32_t setting_get(int param_1,int param_2);
void camera_settings_store_read_raw_bytes(int param_1,int param_2,int param_3);
void camera_settings_store_get_raw_bytes_ptr(int param_1);
void camera_settings_store_get_raw_bytes_ptr_alt(int param_1);
uint32_t camera_settings_store_get_setting_by_bank(int param_1,int param_2,int param_3);
void camera_settings_store_read_bank_bytes_a(int param_1,void *param_2,int param_3,int param_4);
void camera_settings_store_get_bank_byte(int param_1,int param_2,int param_3);
void camera_settings_store_read_bank_bytes_b(int param_1,void *param_2,int param_3,int param_4);
void camera_settings_store_reset_defaults_all(void *param_1);
void camera_settings_store_reset_defaults_bank(void *param_1,uint32_t param_2);
void camera_settings_store_reset_defaults_user_mode(void *param_1,uint32_t param_2);
void camera_settings_store_copy_working_copy(int param_1,int param_2);
void camera_settings_store_export_master_blocks(int param_1,int *param_2);
uint32_t camera_settings_store_import_master_blocks(int param_1,int *param_2);
void camera_settings_store_copy_bank_to_buf(int param_1,int param_2,int param_3);
void camera_settings_store_copy_buf_to_bank(int param_1,int param_2,int param_3);
void camera_settings_store_reset_setting_default(void *param_1, uint32_t param_2);
void camera_settings_store_sync_fields_to_master(int param_1,uint32_t param_2);

#endif /* CAMERA_SETTINGS_STORE_H */
