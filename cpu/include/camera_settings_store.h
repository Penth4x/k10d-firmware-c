/* ---------------------------------------------------------------------------
 * camera_settings_store.h — CameraSettingsStore (vtable 0x105ab904, 0x358 bytes: 0x344-byte master/working-copy settings store), 71 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef CAMERA_SETTINGS_STORE_H
#define CAMERA_SETTINGS_STORE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct CameraSettingsStore {
  uint32_t vtable;             /* +0x00: 0x105ab904 (derives cls_1059e4e0) */
  uint32_t is_non_pentax;      /* +0x04: 1 if brand != "PENTAX" */
  uint32_t nv_block0;          /* +0x08: master NV settings block object */
  void    *master_buf;         /* +0x0c: 0x8001dedc (0x344-byte master SDRAM block) */
  void    *defaults_buf;       /* +0x10: static default settings block */
  uint8_t  working_copy[0x344]; /* +0x14..+0x357: 836-byte working copy */
} CameraSettingsStore;

_Static_assert(offsetof(CameraSettingsStore, is_non_pentax) == 0x04, "CameraSettingsStore.is_non_pentax");
_Static_assert(offsetof(CameraSettingsStore, nv_block0) == 0x08, "CameraSettingsStore.nv_block0");
_Static_assert(offsetof(CameraSettingsStore, master_buf) == 0x0c, "CameraSettingsStore.master_buf");
_Static_assert(offsetof(CameraSettingsStore, defaults_buf) == 0x10, "CameraSettingsStore.defaults_buf");
_Static_assert(offsetof(CameraSettingsStore, working_copy) == 0x14, "CameraSettingsStore.working_copy");
_Static_assert(sizeof(CameraSettingsStore) == 0x358, "CameraSettingsStore size");

uint32_t camera_settings_store_init(CameraSettingsStore *self);
uint32_t camera_settings_store_start(CameraSettingsStore *self, uint32_t is_non_pentax);
uint32_t camera_settings_store_stop(uint32_t param_1);
CameraSettingsStore *camera_settings_store_new(CameraSettingsStore *self);
void camera_settings_store_delete(CameraSettingsStore *self, uint flags);
bool camera_settings_store_is_dirty(CameraSettingsStore *self);
void settings_refresh_working_copy(CameraSettingsStore *self);
void camera_settings_store_apply_brand_overrides(CameraSettingsStore *self);
uint32_t camera_settings_store_is_block_valid(CameraSettingsStore *self);
void camera_settings_store_is_header_valid(CameraSettingsStore *self);
void camera_settings_store_is_footer_valid(CameraSettingsStore *self);
void camera_settings_store_set_header_magic(CameraSettingsStore *self, int param_2);
void camera_settings_store_set_footer_magic(CameraSettingsStore *self, int param_2);
void camera_settings_store_set_flash_test_word(CameraSettingsStore *self, uint32_t param_2);
void camera_settings_store_set_init_magic_08(CameraSettingsStore *self, int param_2);
void first_run_set_flag_a(CameraSettingsStore *self, int param_2);
void first_run_set_flag_b(CameraSettingsStore *self, int param_2);
void camera_settings_store_set_init_magic_14(CameraSettingsStore *self, int param_2);
void camera_settings_store_set_file_num(CameraSettingsStore *self, uint16_t param_2);
void camera_settings_store_set_slot_field_a(CameraSettingsStore *self, uint32_t param_2, int param_3);
void camera_settings_store_set_slot_field_b(CameraSettingsStore *self, uint32_t param_2, int param_3);
void camera_settings_store_set_slot_field_c(CameraSettingsStore *self, uint32_t param_2, int param_3);
void camera_settings_store_set_slot_state(CameraSettingsStore *self, uint32_t param_2, uint32_t param_3);
void camera_settings_store_set_field_1a(CameraSettingsStore *self, uint32_t param_2);
void camera_settings_store_set_table38_u16(CameraSettingsStore *self, int param_2, int param_3, uint16_t param_4);
void camera_settings_store_copy_table38_rows(CameraSettingsStore *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void camera_settings_store_set_bank_table_u16(CameraSettingsStore *self, int param_2, int param_3, uint32_t param_4, int param_5);
void camera_settings_store_copy_bank_table_rows(CameraSettingsStore *self, int param_2, int param_3, int param_4, int param_5);
void setting_set(CameraSettingsStore *self, int param_2, uint32_t param_3);
void camera_settings_store_copy_raw_bytes(CameraSettingsStore *self, uint32_t param_2, uint32_t param_3);
void camera_settings_store_set_bank_setting_checked(CameraSettingsStore *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void camera_settings_store_copy_bank_bytes_a(CameraSettingsStore *self, int param_2, void *param_3, int param_4);
void camera_settings_store_set_bank_setting(CameraSettingsStore *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void camera_settings_store_copy_bank_bytes_b(CameraSettingsStore *self, void *param_2, int param_3, int param_4);
void camera_settings_store_get_flash_test_word(CameraSettingsStore *self);
uint32_t camera_settings_store_is_init_magic_08(CameraSettingsStore *self);
uint32_t first_run_flag_a_done(CameraSettingsStore *self);
uint32_t first_run_flag_b_done(CameraSettingsStore *self);
uint32_t camera_settings_store_is_init_magic_14(CameraSettingsStore *self);
uint32_t camera_settings_store_get_file_num(CameraSettingsStore *self);
uint32_t camera_settings_store_get_slot_field_a(CameraSettingsStore *self, int param_2);
uint32_t camera_settings_store_get_slot_field_b(CameraSettingsStore *self, int param_2);
uint32_t camera_settings_store_get_slot_field_c(CameraSettingsStore *self, int param_2);
uint32_t camera_settings_store_get_slot_state(CameraSettingsStore *self, int param_2);
uint32_t camera_settings_store_get_field_1a(CameraSettingsStore *self);
uint16_t camera_settings_store_get_table38_u16(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_read_table38_rows(CameraSettingsStore *self, int param_2, int param_3, int param_4);
int camera_settings_store_get_table38_row_ptr(CameraSettingsStore *self, int param_2);
void camera_settings_store_get_table38_row_ptr_alt(CameraSettingsStore *self, int param_2);
uint16_t camera_settings_store_get_bank_table_u16(CameraSettingsStore *self, int param_2, int param_3, int param_4);
void camera_settings_store_read_bank_table_rows(CameraSettingsStore *self, int param_2, void *param_3, int param_4, int param_5);
void camera_settings_store_get_bank_table_ptr(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_get_bank_table_ptr_alt(CameraSettingsStore *self, int param_2, int param_3);
uint32_t setting_get(CameraSettingsStore *self, int param_2);
void camera_settings_store_read_raw_bytes(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_get_raw_bytes_ptr(CameraSettingsStore *self);
void camera_settings_store_get_raw_bytes_ptr_alt(CameraSettingsStore *self);
uint32_t camera_settings_store_get_setting_by_bank(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_read_bank_bytes_a(CameraSettingsStore *self, void *param_2, int param_3, int param_4);
void camera_settings_store_get_bank_byte(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_read_bank_bytes_b(CameraSettingsStore *self, void *param_2, int param_3, int param_4);
void camera_settings_store_reset_defaults_all(CameraSettingsStore *self);
void camera_settings_store_reset_defaults_bank(CameraSettingsStore *self, uint32_t param_2);
void camera_settings_store_reset_defaults_user_mode(CameraSettingsStore *self, uint32_t param_2);
void camera_settings_store_copy_working_copy(CameraSettingsStore *self, int param_2);
void camera_settings_store_export_master_blocks(CameraSettingsStore *self, int *param_2);
uint32_t camera_settings_store_import_master_blocks(CameraSettingsStore *self, int *param_2);
void camera_settings_store_copy_bank_to_buf(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_copy_buf_to_bank(CameraSettingsStore *self, int param_2, int param_3);
void camera_settings_store_reset_setting_default(CameraSettingsStore *self, uint32_t param_2);
void camera_settings_store_sync_fields_to_master(CameraSettingsStore *self, uint32_t param_2);

#endif /* CAMERA_SETTINGS_STORE_H */
