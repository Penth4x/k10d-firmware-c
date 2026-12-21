#ifndef __K10D_PLAYBACK_IMAGE_CATALOG_H__
#define __K10D_PLAYBACK_IMAGE_CATALOG_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "sd_file_info.h"
#include "fat_drive_desc.h"
#include "exif_photo_info.h"
#include "fat_dev_ctx.h"
#include "dcf_file_info.h"
#include "fat_geom_req.h"
#include "fat_dirent_pos.h"
#include "cluster_map2.h"
#include "aligned_pool_buf.h"

typedef struct PlaybackImageCatalog {
    uint32_t        vtable;                 /* +0x0000: 0x105b93b8 (cls_1059e478 base) */
    cls_1059e288    event_task;             /* +0x0004..+0x001b (0x18 B) */
    uint8_t         flag_1c;                /* +0x001c */
    uint8_t         busy_flag;              /* +0x001d */
    uint8_t         ready_1e;               /* +0x001e */
    uint8_t         pad_1f;                 /* +0x001f */
    cls_105a2af8    evt_flag;               /* +0x0020..+0x0027 (0x08 B) */
    int            *cur_event;              /* +0x0028 */
    uint32_t        status_word;            /* +0x002c */
    uint8_t         ready_flag;             /* +0x0030 */
    uint8_t         pad_31[3];              /* +0x0031..+0x0033 */
    uint32_t        field_34;               /* +0x0034 */
    uint32_t        field_38;               /* +0x0038 */
    uint32_t        field_3c;               /* +0x003c */
    uint32_t        field_40;               /* +0x0040 */
    uint16_t        field_44;               /* +0x0044 */
    uint16_t        field_46;               /* +0x0046 */
    int            *entry_arr;              /* +0x0048 */
    SdFileInfo      sd_file_info;           /* +0x004c..+0x006b (0x20 B) */
    FatDriveDesc    drive_desc;             /* +0x006c..+0x0071 (0x06 B) */
    uint8_t         pad_72[2];              /* +0x0072..+0x0073 */
    ExifImageRecord exif_rec;               /* +0x0074..+0x022b (0x1b8 B) */
    uint32_t        field_22c;              /* +0x022c */
    FatDevCtx       fat_dev_ctx;            /* +0x0230..+0x034f (0x120 B) */
    DcfFileInfo     dcf_file_info;          /* +0x0350..+0x047f (0x130 B) */
    uint32_t        media_slot_0;           /* +0x0480 */
    uint32_t        media_slot_1;           /* +0x0484 */
    int            *media_slot_2;           /* +0x0488 */
    FatGeomReq      fat_geom_req;           /* +0x048c..+0x04a3 (0x18 B) */
    int            *field_4a4;              /* +0x04a4 */
    FatDirentPos    fat_dirent_pos;         /* +0x04a8..+0x04ab (0x04 B) */
    uint8_t         obj_4ac[0x30];          /* +0x04ac..+0x04db (cls_105d67cc) */
    uint8_t         obj_4dc[0x14];          /* +0x04dc..+0x04ef */
    uint8_t         obj_4f0[0x38];          /* +0x04f0..+0x0527 (cls_105b9a6c) */
    uint8_t         obj_528[0x344];         /* +0x0528..+0x086b */
    uint8_t         obj_86c[0x08];          /* +0x086c..+0x0873 */
    ClusterMap2     cluster_map_a;          /* +0x0874..+0x088b (0x18 B) */
    uint8_t         map_a_valid;            /* +0x088c */
    uint8_t         pad_88d[3];             /* +0x088d..+0x088f */
    ClusterMap2     cluster_map_b;          /* +0x0890..+0x08a7 (0x18 B) */
    uint8_t         map_b_valid;            /* +0x08a8 */
    uint8_t         pad_8a9[3];             /* +0x08a9..+0x08ab */
    AlignedPoolBuf  pool_buf;               /* +0x08ac..+0x08c3 (0x18 B) */
    uint32_t        field_8c4;              /* +0x08c4 */
    uint32_t        field_8c8;              /* +0x08c8 */
    uint32_t        field_8cc;              /* +0x08cc */
    int32_t         cur_slot;               /* +0x08d0 */
    uint8_t         entry_8d4[0xb34];       /* +0x08d4..+0x1407 */
    uint8_t         obj_1408[0x1dc];        /* +0x1408..+0x15e3 (cls_105b9400) */
    uint8_t         entry_15e4[0xb34];      /* +0x15e4..+0x2117 */
    uint8_t         active_entry[0xb34];    /* +0x2118..+0x2c4b */
    uint8_t         cache_entries[16][0xb34]; /* +0x2c4c..+0xdf8b */
    uint8_t         index_entries[16][0x0c];  /* +0xdf8c..+0xe04b */
    uint8_t         spare_entry[0xb34];     /* +0xe04c..+0xeb7f */
    uint16_t        cursor_eb80;            /* +0xeb80 */
    uint16_t        cursor_eb82;            /* +0xeb82 */
    uint16_t        cursor_eb84;            /* +0xeb84 */
    uint16_t        cursor_eb86;            /* +0xeb86 */
    uint8_t         cursor_eb88;            /* +0xeb88 */
    uint8_t         pad_eb89;               /* +0xeb89 */
    uint16_t        cursor_eb8a;            /* +0xeb8a */
    uint16_t        cursor_eb8c;            /* +0xeb8c */
    uint8_t         cursor_eb8e;            /* +0xeb8e */
    uint8_t         cursor_eb8f;            /* +0xeb8f */
    uint8_t         cursor_eb90;            /* +0xeb90 */
    uint8_t         cursor_eb91;            /* +0xeb91 */
    uint16_t        cursor_eb92;            /* +0xeb92 */
    uint16_t        cursor_eb94;            /* +0xeb94 */
    uint16_t        cursor_eb96;            /* +0xeb96 */
    uint8_t         cursor_eb98;            /* +0xeb98 */
    uint8_t         pad_eb99;               /* +0xeb99 */
    uint16_t        cursor_eb9a;            /* +0xeb9a */
    uint16_t        cursor_eb9c;            /* +0xeb9c */
    uint8_t         cursor_eb9e;            /* +0xeb9e */
    uint8_t         cursor_eb9f;            /* +0xeb9f */
    uint8_t         cursor_eba0;            /* +0xeba0 */
    uint8_t         cursor_eba1;            /* +0xeba1 */
    uint8_t         cursor_eba2;            /* +0xeba2 */
    uint8_t         pad_eba3;               /* +0xeba3 */
    uint16_t        cursor_eba4;            /* +0xeba4 */
    uint16_t        cursor_eba6;            /* +0xeba6 */
    uint32_t        cursor_eba8;            /* +0xeba8 */
    uint8_t         op_slots[6][0x2fc];     /* +0xebac..+0xfd93 */
    uint32_t        active_op_ptr;          /* +0xfd94 */
    uint8_t         op_flag_fd98;           /* +0xfd98 */
    uint8_t         init_flag_fd99;         /* +0xfd99 */
    uint8_t         pad_fd9a[2];            /* +0xfd9a..+0xfd9b */
} PlaybackImageCatalog;

_Static_assert(sizeof(PlaybackImageCatalog) == 0xfd9c, "PlaybackImageCatalog size");
_Static_assert(offsetof(PlaybackImageCatalog, event_task) == 0x0004, "event_task");
_Static_assert(offsetof(PlaybackImageCatalog, evt_flag) == 0x0020, "evt_flag");
_Static_assert(offsetof(PlaybackImageCatalog, sd_file_info) == 0x004c, "sd_file_info");
_Static_assert(offsetof(PlaybackImageCatalog, drive_desc) == 0x006c, "drive_desc");
_Static_assert(offsetof(PlaybackImageCatalog, exif_rec) == 0x0074, "exif_rec");
_Static_assert(offsetof(PlaybackImageCatalog, fat_dev_ctx) == 0x0230, "fat_dev_ctx");
_Static_assert(offsetof(PlaybackImageCatalog, dcf_file_info) == 0x0350, "dcf_file_info");
_Static_assert(offsetof(PlaybackImageCatalog, fat_geom_req) == 0x048c, "fat_geom_req");
_Static_assert(offsetof(PlaybackImageCatalog, fat_dirent_pos) == 0x04a8, "fat_dirent_pos");
_Static_assert(offsetof(PlaybackImageCatalog, cluster_map_a) == 0x0874, "cluster_map_a");
_Static_assert(offsetof(PlaybackImageCatalog, cluster_map_b) == 0x0890, "cluster_map_b");
_Static_assert(offsetof(PlaybackImageCatalog, pool_buf) == 0x08ac, "pool_buf");
_Static_assert(offsetof(PlaybackImageCatalog, cur_slot) == 0x08d0, "cur_slot");
_Static_assert(offsetof(PlaybackImageCatalog, obj_1408) == 0x1408, "obj_1408");
_Static_assert(offsetof(PlaybackImageCatalog, active_entry) == 0x2118, "active_entry");
_Static_assert(offsetof(PlaybackImageCatalog, cache_entries) == 0x2c4c, "cache_entries");
_Static_assert(offsetof(PlaybackImageCatalog, index_entries) == 0xdf8c, "index_entries");
_Static_assert(offsetof(PlaybackImageCatalog, spare_entry) == 0xe04c, "spare_entry");
_Static_assert(offsetof(PlaybackImageCatalog, cursor_eb80) == 0xeb80, "cursor_eb80");
_Static_assert(offsetof(PlaybackImageCatalog, op_slots) == 0xebac, "op_slots");
_Static_assert(offsetof(PlaybackImageCatalog, active_op_ptr) == 0xfd94, "active_op_ptr");
_Static_assert(offsetof(PlaybackImageCatalog, op_flag_fd98) == 0xfd98, "op_flag_fd98");
_Static_assert(offsetof(PlaybackImageCatalog, init_flag_fd99) == 0xfd99, "init_flag_fd99");

uint32_t playback_catalog_instance(void);
void playback_catalog_init(PlaybackImageCatalog *self, uint8_t param_2);
void playback_catalog_reset(PlaybackImageCatalog *self);
uint32_t playback_catalog_get_status_word(PlaybackImageCatalog *self);
uint8_t playback_catalog_get_ready_flag(PlaybackImageCatalog *self);
uint32_t playback_catalog_dispatch_event(PlaybackImageCatalog *self, int param_2, int *param_3);
void playback_catalog_set_cur_slot(PlaybackImageCatalog *self, int param_2);
uint32_t playback_catalog_check_media_status(PlaybackImageCatalog *self);
int playback_catalog_scan_media_entries(PlaybackImageCatalog *self, int param_2, uint param_3);
void playback_catalog_clear_cached_entries(PlaybackImageCatalog *self);
uint32_t playback_catalog_has_active_entry(PlaybackImageCatalog *self);
uint8_t playback_catalog_is_slot_valid(PlaybackImageCatalog *self, int param_2);
int playback_catalog_select_entry(PlaybackImageCatalog *self, int param_2);
int playback_catalog_bind_slot(PlaybackImageCatalog *self, uint32_t param_2, uint32_t param_3);
int playback_catalog_open_and_alloc(PlaybackImageCatalog *self, uint32_t param_2, uint32_t param_3);
void playback_catalog_refresh_active_entry(PlaybackImageCatalog *self);
uint playback_catalog_get_entry_by_index(PlaybackImageCatalog *self, int param_2, int param_3);
int playback_catalog_get_entry_ptr(PlaybackImageCatalog *self, int param_2, int param_3);
uint32_t playback_catalog_sync_and_query_info(PlaybackImageCatalog *self, uint32_t param_2, uint32_t param_3);
uint32_t playback_catalog_sync_and_notify(PlaybackImageCatalog *self, uint32_t param_2);
int playback_catalog_advance_cursor(PlaybackImageCatalog *self, int param_2);
uint8_t playback_catalog_update_cursor_state(PlaybackImageCatalog *self, int param_2);
int playback_catalog_get_cache_slot(PlaybackImageCatalog *self, ushort param_2);
int playback_catalog_load_cache_slot(PlaybackImageCatalog *self, uint param_2);
uint8_t playback_catalog_is_cache_slot_valid(PlaybackImageCatalog *self, uint param_2, int param_3);
int playback_catalog_resolve_cache_slot(PlaybackImageCatalog *self, uint param_2, int param_3);
void playback_catalog_clear_cache_table(PlaybackImageCatalog *self);
void playback_catalog_copy_slot_to_active(PlaybackImageCatalog *self, uint param_2);
void playback_catalog_copy_active_to_slot(PlaybackImageCatalog *self, uint param_2);
int playback_catalog_step_index(PlaybackImageCatalog *self, int param_2);
void playback_catalog_clear_index_table(PlaybackImageCatalog *self);
uint32_t playback_catalog_queue_op_0(PlaybackImageCatalog *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void playback_catalog_start_op_null(PlaybackImageCatalog *self, uint32_t *param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
uint32_t playback_catalog_queue_op_param(PlaybackImageCatalog *self, int param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5, uint32_t param_6);
void playback_catalog_start_op_param(PlaybackImageCatalog *self, int param_2, uint32_t *param_3, uint32_t param_4, uint32_t param_5, uint32_t param_6);
void playback_catalog_finish_op(PlaybackImageCatalog *self);
uint32_t playback_catalog_dispatch_mode_null(PlaybackImageCatalog *self, int param_2);
uint32_t playback_catalog_dispatch_mode_param(PlaybackImageCatalog *self, void *param_2);
uint32_t playback_catalog_process_entry_pair(PlaybackImageCatalog *self);
uint32_t playback_catalog_dispatch_state_null(PlaybackImageCatalog *self, int param_2);
uint32_t playback_catalog_dispatch_state_param(PlaybackImageCatalog *self, void *r5_in, int r6_in);
uint32_t playback_catalog_update_array_flags(PlaybackImageCatalog *self);
void playback_catalog_init_evt_ctx_null(PlaybackImageCatalog *self, uint param_2, int *param_3);
uint32_t playback_catalog_init_evt_ctx(PlaybackImageCatalog *self, int r5_in, uint r6_in, int *r7_in);
uint32_t playback_catalog_reset_and_check(PlaybackImageCatalog *self);
void playback_catalog_init_params_null(PlaybackImageCatalog *self, uint32_t param_2, uint32_t param_3);
void playback_catalog_init_params(PlaybackImageCatalog *self, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
int playback_catalog_init_entry_array(PlaybackImageCatalog *self);
uint32_t playback_catalog_dispatch_params_null(PlaybackImageCatalog *self, uint32_t param_2, uint32_t param_3, uint8_t param_4);
uint32_t playback_catalog_dispatch_params(PlaybackImageCatalog *self, int r5_in, uint16_t r6_in, uint8_t r7_in, uint8_t param_5);
uint32_t playback_catalog_copy_three_byte_state(PlaybackImageCatalog *self);
void playback_catalog_clear_busy_flag(PlaybackImageCatalog *self);
void playback_catalog_set_busy_flag(PlaybackImageCatalog *self);
int playback_catalog_read_buffered_entries(PlaybackImageCatalog *self, uint32_t param_2);
bool playback_catalog_query_state_and_flag(PlaybackImageCatalog *self, uint32_t *param_2, uint8_t *param_3, uint32_t param_x3, uint32_t param_5);
uint32_t playback_catalog_load_image_metadata(PlaybackImageCatalog *self, uint32_t param_2, int param_3, uint32_t param_4, int param_5, uint32_t param_6, uint32_t param_7, uint32_t param_8);
uint32_t playback_catalog_query_media_slot5(PlaybackImageCatalog *self, uint32_t param_2);
bool playback_catalog_read_entry_exif(PlaybackImageCatalog *self, int param_2, uint32_t param_3);
PlaybackImageCatalog *playback_catalog_new(PlaybackImageCatalog *self);
void playback_catalog_delete(PlaybackImageCatalog *self, uint param_2);

#endif /* __K10D_PLAYBACK_IMAGE_CATALOG_H__ */
