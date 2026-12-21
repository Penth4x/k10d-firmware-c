#ifndef __K10D_PLAYBACK_IMAGE_CATALOG_H__
#define __K10D_PLAYBACK_IMAGE_CATALOG_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

uint32_t playback_catalog_instance(void);
void playback_catalog_init(int param_1,uint8_t param_2);
void playback_catalog_reset(int param_1);
uint32_t playback_catalog_get_status_word(int param_1);
uint8_t playback_catalog_get_ready_flag(int param_1);
uint32_t playback_catalog_dispatch_event(int param_1,int param_2,int *param_3);
void playback_catalog_set_cur_slot(int param_1,int param_2);
uint32_t playback_catalog_check_media_status(int param_1);
int playback_catalog_scan_media_entries(int param_1,int param_2,uint param_3);
void playback_catalog_clear_cached_entries(int param_1);
uint32_t playback_catalog_has_active_entry(int param_1);
uint8_t playback_catalog_is_slot_valid(int param_1,int param_2);
int playback_catalog_select_entry(int param_1,int param_2);
int playback_catalog_bind_slot(int param_1,uint32_t param_2,uint32_t param_3);
int playback_catalog_open_and_alloc(int param_1,uint32_t param_2,uint32_t param_3);
void playback_catalog_refresh_active_entry(int param_1);
uint playback_catalog_get_entry_by_index(int param_1,int param_2,int param_3);
int playback_catalog_get_entry_ptr(int param_1,int param_2,int param_3);
uint32_t playback_catalog_sync_and_query_info(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t playback_catalog_sync_and_notify(int param_1,uint32_t param_2);
int playback_catalog_advance_cursor(int param_1,int param_2);
uint8_t playback_catalog_update_cursor_state(int param_1,int param_2);
int playback_catalog_get_cache_slot(int param_1,ushort param_2);
int playback_catalog_load_cache_slot(int param_1,uint param_2);
uint8_t playback_catalog_is_cache_slot_valid(int param_1,uint param_2,int param_3);
int playback_catalog_resolve_cache_slot(int param_1,uint param_2,int param_3);
void playback_catalog_clear_cache_table(int param_1);
void playback_catalog_copy_slot_to_active(int param_1,uint param_2);
void playback_catalog_copy_active_to_slot(int param_1,uint param_2);
int playback_catalog_step_index(int param_1,int param_2);
void playback_catalog_clear_index_table(int param_1);
uint32_t playback_catalog_queue_op_0(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5);
void playback_catalog_start_op_null(int param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
uint32_t playback_catalog_queue_op_param(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5,
                 uint32_t param_6);
void playback_catalog_start_op_param(int param_1,int param_2,uint32_t *param_3,uint32_t param_4,uint32_t param_5,uint32_t param_6);
void playback_catalog_finish_op(int param_1);
uint32_t playback_catalog_dispatch_mode_null(int param_1,int param_2);
uint32_t playback_catalog_dispatch_mode_param(int param_1,void *param_2);
uint32_t playback_catalog_process_entry_pair(int param_1);
uint32_t playback_catalog_dispatch_state_null(int param_1,int param_2);
uint32_t playback_catalog_dispatch_state_param(int r4_in,void *r5_in,int r6_in);
uint32_t playback_catalog_update_array_flags(uint32_t param_1);
void playback_catalog_init_evt_ctx_null(int param_1,uint param_2,int *param_3);
uint32_t playback_catalog_init_evt_ctx(int r4_in,int r5_in,uint r6_in,int *r7_in);
uint32_t playback_catalog_reset_and_check(int param_1);
void playback_catalog_init_params_null(uint32_t param_1,uint32_t param_2,uint32_t param_3);
void playback_catalog_init_params(uint32_t, uint32_t, uint32_t, uint32_t);
int playback_catalog_init_entry_array(int param_1);
uint32_t playback_catalog_dispatch_params_null(int param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
uint32_t playback_catalog_dispatch_params(int r4_in,int r5_in,uint16_t r6_in,uint8_t r7_in,uint8_t param_5);
uint32_t playback_catalog_copy_three_byte_state(uint32_t param_1);
void playback_catalog_clear_busy_flag(int param_1);
void playback_catalog_set_busy_flag(int param_1);
int playback_catalog_read_buffered_entries(int param_1,uint32_t param_2);
bool playback_catalog_query_state_and_flag(int param_1, uint32_t *param_2, uint8_t *param_3, uint32_t param_x3, uint32_t param_5);
uint32_t playback_catalog_load_image_metadata(int param_1,uint32_t param_2,int param_3,uint32_t param_4,int param_5,
            uint32_t param_6,uint32_t param_7,uint32_t param_8);
uint32_t playback_catalog_query_media_slot5(int param_1,uint32_t param_2);
bool playback_catalog_read_entry_exif(int param_1,int param_2,uint32_t param_3);
uint32_t * playback_catalog_new(uint32_t *param_1);
void playback_catalog_delete(cls_105b93b8 *param_1, uint param_2);

#endif /* __K10D_PLAYBACK_IMAGE_CATALOG_H__ */
