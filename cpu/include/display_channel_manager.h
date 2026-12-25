/* ---------------------------------------------------------------------------
 * display_channel_manager.h — Milbeaut M-4 PRIME Display/Media/JPEG/RAW Pipeline
 * Clients & Schedulers (Target #185 Phase B, 114 functions in
 * cpu/src/imaging/display_channel_manager.c)
 *
 * Six SubsystemBase classes owned by ImgProcSubsysMgr (fixing 3 undersized
 * structs.h placeholders where trailing 8B RtosEventFlag was modeled as 4B):
 *   - PrimeResizeDmaSched   (cls_105d518c, 0x2c B — PrimeResizeDmaDriver + IRQ 0x8000000d)
 *   - PrimeMediaWriteClient (cls_105d51fc, 0x330 B [was 0x32c] — DCF/FAT/EXIF card writer)
 *   - PrimeJpegCodecClient  (cls_105d5300, 0x34 B [was 0x30] — Imgp + Rescon client)
 *   - PrimeDispTimingCfg    (cls_105d5370, 0x1c B — CCD channel timing config)
 *   - PrimeGridDmaHelper    (cls_105d5398, 0x04 B — grid/block DMA helper)
 *   - PrimeRawDevClient     (cls_105d5470, 0x30 B [was 0x2c] — RAW/Rescon client)
 * Plus 71 capture/media/display helper & CaptureController methods.
 * --------------------------------------------------------------------------- */
#ifndef K10D_DISPLAY_CHANNEL_MANAGER_H
#define K10D_DISPLAY_CHANNEL_MANAGER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "rtos_msg_task.h"
#include "rtos_mutex.h"
#include "rtos_event_flag.h"
#include "dcf_file_info.h"
#include "fat_dev_ctx.h"
#include "exif_image_slot_table.h"
#include "imgp_engine_scheduler.h"
#include "prime_resize_dma_driver.h"

/* PrimeResizeDmaSched (cls_105d518c, 0x2c bytes; ctor @ 0x10506cea) */
typedef struct PrimeResizeDmaSched {
    SubsystemBase         base;     /* +0x00..+0x03: vtable 0x105d518c */
    IrqSourceSlot         irq_slot; /* +0x04..+0x0b: secondary vtable 0x105d51bc */
    PrimeResizeDmaDriver *drv;      /* +0x0c: service 199 (0xc7) */
    void                 *irq_mux;  /* +0x10: ImgProcSubsysMgr+0x14 */
    AsyncListenerSlot     slot;     /* +0x14..+0x2b: 0x18-byte async completion slot */
} PrimeResizeDmaSched;
_Static_assert(sizeof(PrimeResizeDmaSched) == 0x2c, "PrimeResizeDmaSched size");
_Static_assert(offsetof(PrimeResizeDmaSched, base)     == 0x00, "PrimeResizeDmaSched.base");
_Static_assert(offsetof(PrimeResizeDmaSched, irq_slot) == 0x04, "PrimeResizeDmaSched.irq_slot");
_Static_assert(offsetof(PrimeResizeDmaSched, drv)      == 0x0c, "PrimeResizeDmaSched.drv");
_Static_assert(offsetof(PrimeResizeDmaSched, irq_mux)  == 0x10, "PrimeResizeDmaSched.irq_mux");
_Static_assert(offsetof(PrimeResizeDmaSched, slot)     == 0x14, "PrimeResizeDmaSched.slot");

/* PrimeMediaWriteClient (cls_105d51fc, 0x330 bytes; ctor @ 0x10507150) */
typedef struct PrimeMediaWriteClient {
    SubsystemBase      base;          /* +0x000..+0x003: vtable 0x105d51fc */
    StateListenerBase  listener;      /* +0x004..+0x007: secondary vtable 0x105d5234 */
    RtosMsgTask        task;          /* +0x008..+0x023: 0x1c-byte RTOS message task (vt 0x105d524c @+0x18) */
    uint8_t            slot_bufs[2][0x34]; /* +0x024..+0x08b: 2x 0x34-byte card slot records */
    uint32_t           active_slot;   /* +0x08c */
    uint32_t           field_0x90;    /* +0x090 */
    DcfFileInfo        dcf_info;      /* +0x094..+0x1c3: 0x130-byte DCF file info */
    FatDevCtx          fat_ctx;       /* +0x1c4..+0x2e3: 0x120-byte FAT device context */
    ExifImageSlotTable exif_table;    /* +0x2e4..+0x2fb: 0x18-byte EXIF slot table */
    void              *media_svc_a;   /* +0x2fc: MediaRootMgr+0x04 */
    void              *media_svc_b;   /* +0x300: MediaRootMgr+0x0c */
    void              *media_svc_c;   /* +0x304: MediaRootMgr+0x08 */
    RtosMutex          mutex;         /* +0x308..+0x30f: 8-byte RTOS mutex */
    void              *pool_buf_a;    /* +0x310: 0x33-byte pool block */
    void              *pool_buf_b;    /* +0x314: 0x5468-byte pool block */
    void              *pool_buf_c;    /* +0x318: 0x2026-byte pool block */
    uint8_t            flag_31c;      /* +0x31c */
    uint8_t            flag_31d;      /* +0x31d */
    uint8_t            _pad_31e[2];   /* +0x31e..+0x31f */
    uint32_t           field_0x320;   /* +0x320 */
    uint32_t           field_0x324;   /* +0x324 */
    RtosEventFlag      event_flag;    /* +0x328..+0x32f: 8-byte RTOS event flag */
} PrimeMediaWriteClient;
_Static_assert(sizeof(PrimeMediaWriteClient) == 0x330, "PrimeMediaWriteClient size");
_Static_assert(offsetof(PrimeMediaWriteClient, slot_bufs)  == 0x024, "PrimeMediaWriteClient.slot_bufs");
_Static_assert(offsetof(PrimeMediaWriteClient, active_slot)== 0x08c, "PrimeMediaWriteClient.active_slot");
_Static_assert(offsetof(PrimeMediaWriteClient, dcf_info)   == 0x094, "PrimeMediaWriteClient.dcf_info");
_Static_assert(offsetof(PrimeMediaWriteClient, fat_ctx)    == 0x1c4, "PrimeMediaWriteClient.fat_ctx");
_Static_assert(offsetof(PrimeMediaWriteClient, exif_table) == 0x2e4, "PrimeMediaWriteClient.exif_table");
_Static_assert(offsetof(PrimeMediaWriteClient, mutex)      == 0x308, "PrimeMediaWriteClient.mutex");
_Static_assert(offsetof(PrimeMediaWriteClient, pool_buf_a) == 0x310, "PrimeMediaWriteClient.pool_buf_a");
_Static_assert(offsetof(PrimeMediaWriteClient, flag_31c)   == 0x31c, "PrimeMediaWriteClient.flag_31c");
_Static_assert(offsetof(PrimeMediaWriteClient, event_flag) == 0x328, "PrimeMediaWriteClient.event_flag");

/* PrimeJpegCodecClient (cls_105d5300, 0x34 bytes; ctor @ 0x10508c4a) */
typedef struct PrimeJpegCodecClient {
    SubsystemBase        base;         /* +0x00..+0x03: vtable 0x105d5300 */
    StateListenerBase    listener;     /* +0x04..+0x07: secondary vtable 0x105d5338 */
    RtosMsgTask          task;         /* +0x08..+0x23: 0x1c-byte RTOS message task (vt 0x105d5350 @+0x18) */
    ImgpEngineScheduler *imgp_sched;   /* +0x24: ImgProcSubsysMgr+0x1c */
    void                *rescon_sched; /* +0x28: ImgProcSubsysMgr+0x40 */
    RtosEventFlag        event_flag;   /* +0x2c..+0x33: 8-byte RTOS event flag */
} PrimeJpegCodecClient;
_Static_assert(sizeof(PrimeJpegCodecClient) == 0x34, "PrimeJpegCodecClient size");
_Static_assert(offsetof(PrimeJpegCodecClient, imgp_sched)   == 0x24, "PrimeJpegCodecClient.imgp_sched");
_Static_assert(offsetof(PrimeJpegCodecClient, rescon_sched) == 0x28, "PrimeJpegCodecClient.rescon_sched");
_Static_assert(offsetof(PrimeJpegCodecClient, event_flag)   == 0x2c, "PrimeJpegCodecClient.event_flag");

/* PrimeDispTimingCfg (cls_105d5370, 0x1c bytes; ctor @ 0x1050936e) */
typedef struct PrimeDispTimingCfg {
    SubsystemBase base;        /* +0x00..+0x03: vtable 0x105d5370 */
    uint8_t       cfg_b0;      /* +0x04 */
    uint8_t       cfg_b1;      /* +0x05 */
    uint8_t       cfg_b2;      /* +0x06 */
    uint8_t       _pad_07;     /* +0x07 */
    uint16_t      cfg_h0;      /* +0x08 */
    uint16_t      cfg_h1;      /* +0x0a */
    uint16_t      cfg_h2;      /* +0x0c */
    uint16_t      cfg_h3;      /* +0x0e */
    uint16_t      cfg_h4;      /* +0x10 */
    uint8_t       active_flag; /* +0x12 (init = 1) */
    uint8_t       _pad_13;     /* +0x13 */
    uint16_t      cfg_h5;      /* +0x14 */
    uint16_t      cfg_h6;      /* +0x16 */
    void         *ccd_ch_regs; /* +0x18: service 0xc1 + 0x14 */
} PrimeDispTimingCfg;
_Static_assert(sizeof(PrimeDispTimingCfg) == 0x1c, "PrimeDispTimingCfg size");
_Static_assert(offsetof(PrimeDispTimingCfg, cfg_h0)      == 0x08, "PrimeDispTimingCfg.cfg_h0");
_Static_assert(offsetof(PrimeDispTimingCfg, active_flag) == 0x12, "PrimeDispTimingCfg.active_flag");
_Static_assert(offsetof(PrimeDispTimingCfg, ccd_ch_regs) == 0x18, "PrimeDispTimingCfg.ccd_ch_regs");

/* PrimeGridDmaHelper (cls_105d5398, 0x04 bytes; ctor @ 0x1050957e) */
typedef struct PrimeGridDmaHelper {
    SubsystemBase base; /* +0x00..+0x03: vtable 0x105d5398 */
} PrimeGridDmaHelper;
_Static_assert(sizeof(PrimeGridDmaHelper) == 0x04, "PrimeGridDmaHelper size");

/* PrimeRawDevClient (cls_105d5470, 0x30 bytes; ctor @ 0x1050a8fc) */
typedef struct PrimeRawDevClient {
    SubsystemBase     base;         /* +0x00..+0x03: vtable 0x105d5470 */
    StateListenerBase listener;     /* +0x04..+0x07: secondary vtable 0x105d54a8 */
    RtosMsgTask       task;         /* +0x08..+0x23: 0x1c-byte RTOS message task (vt 0x105d54c0 @+0x18) */
    void             *rescon_sched; /* +0x24: ImgProcSubsysMgr+0x40 */
    RtosEventFlag     event_flag;   /* +0x28..+0x2f: 8-byte RTOS event flag */
} PrimeRawDevClient;
_Static_assert(sizeof(PrimeRawDevClient) == 0x30, "PrimeRawDevClient size");
_Static_assert(offsetof(PrimeRawDevClient, rescon_sched) == 0x24, "PrimeRawDevClient.rescon_sched");
_Static_assert(offsetof(PrimeRawDevClient, event_flag)   == 0x28, "PrimeRawDevClient.event_flag");

/* Planar YUV image buffer descriptor (0x1c bytes; 0=4:4:4, 1=4:2:2, 2=4:2:0) */
typedef struct PrimeDispPlaneDesc {
    uint32_t format;   /* +0x00: chroma subsampling mode (0=4:4:4, 1=4:2:2, 2=4:2:0) */
    uint32_t plane_y;  /* +0x04: luma plane base address */
    uint32_t plane_cb; /* +0x08: Cb plane base address */
    uint32_t plane_cr; /* +0x0c: Cr plane base address */
    uint16_t width;    /* +0x10 */
    uint16_t height;   /* +0x12 */
    uint16_t stride;   /* +0x14 */
    uint16_t crop_x;   /* +0x16 */
    uint16_t crop_y;   /* +0x18 */
    uint8_t  _pad_1a[2];
} PrimeDispPlaneDesc;
_Static_assert(sizeof(PrimeDispPlaneDesc) == 0x1c, "PrimeDispPlaneDesc size");
_Static_assert(offsetof(PrimeDispPlaneDesc, plane_y)  == 0x04, "PrimeDispPlaneDesc.plane_y");
_Static_assert(offsetof(PrimeDispPlaneDesc, plane_cb) == 0x08, "PrimeDispPlaneDesc.plane_cb");
_Static_assert(offsetof(PrimeDispPlaneDesc, plane_cr) == 0x0c, "PrimeDispPlaneDesc.plane_cr");
_Static_assert(offsetof(PrimeDispPlaneDesc, width)    == 0x10, "PrimeDispPlaneDesc.width");
_Static_assert(offsetof(PrimeDispPlaneDesc, height)   == 0x12, "PrimeDispPlaneDesc.height");
_Static_assert(offsetof(PrimeDispPlaneDesc, stride)   == 0x14, "PrimeDispPlaneDesc.stride");
_Static_assert(offsetof(PrimeDispPlaneDesc, crop_x)   == 0x16, "PrimeDispPlaneDesc.crop_x");
_Static_assert(offsetof(PrimeDispPlaneDesc, crop_y)   == 0x18, "PrimeDispPlaneDesc.crop_y");

/* Four-slot 0x38-byte record table initialized by disp_chan_zero_words_from_0x4 (0xe4 bytes) */
typedef struct DispChanSlotRecord {
    uint32_t field_0x00;
    uint32_t field_0x04;
    uint32_t field_0x08;
    uint32_t field_0x0c;
    uint32_t field_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
    uint32_t field_0x1c;
    uint32_t field_0x20;
    uint16_t field_0x24;
    uint8_t  _pad_26[2];
    uint32_t field_0x28;
    uint32_t field_0x2c;
    uint32_t field_0x30;
    uint8_t  field_0x34;
    uint8_t  _pad_35[3];
} DispChanSlotRecord;
_Static_assert(sizeof(DispChanSlotRecord) == 0x38, "DispChanSlotRecord size");
_Static_assert(offsetof(DispChanSlotRecord, field_0x1c) == 0x1c, "DispChanSlotRecord.field_0x1c");
_Static_assert(offsetof(DispChanSlotRecord, field_0x24) == 0x24, "DispChanSlotRecord.field_0x24");
_Static_assert(offsetof(DispChanSlotRecord, field_0x28) == 0x28, "DispChanSlotRecord.field_0x28");
_Static_assert(offsetof(DispChanSlotRecord, field_0x34) == 0x34, "DispChanSlotRecord.field_0x34");

typedef struct DispChanFourSlotTable {
    uint32_t           header;   /* +0x00 */
    DispChanSlotRecord slots[4]; /* +0x04, +0x3c, +0x74, +0xac */
} DispChanFourSlotTable;
_Static_assert(sizeof(DispChanFourSlotTable) == 0xe4, "DispChanFourSlotTable size");
_Static_assert(offsetof(DispChanFourSlotTable, slots[0]) == 0x04, "DispChanFourSlotTable.slots[0]");
_Static_assert(offsetof(DispChanFourSlotTable, slots[1]) == 0x3c, "DispChanFourSlotTable.slots[1]");
_Static_assert(offsetof(DispChanFourSlotTable, slots[2]) == 0x74, "DispChanFourSlotTable.slots[2]");
_Static_assert(offsetof(DispChanFourSlotTable, slots[3]) == 0xac, "DispChanFourSlotTable.slots[3]");

/* PrimeResizeDmaSched (8 methods) */
PrimeResizeDmaSched *prime_resize_dma_sched_new(PrimeResizeDmaSched *self);
void     prime_resize_dma_sched_delete(PrimeResizeDmaSched *self, uint32_t flags);
uint32_t prime_resize_dma_sched_init(PrimeResizeDmaSched *self);
uint32_t prime_resize_dma_sched_start(void);
void     prime_resize_dma_sched_stop(PrimeResizeDmaSched *self);
uint32_t prime_resize_dma_sched_on_irq(PrimeResizeDmaSched *self, int irq_id, uint32_t status_bits);
void     prime_resize_dma_sched_start_job(PrimeResizeDmaSched *self, void *listener, int *req);
void     prime_resize_dma_sched_stop_job(PrimeResizeDmaSched *self);

/* PrimeMediaWriteClient (7 virtual methods) */
PrimeMediaWriteClient *prime_media_write_client_new(PrimeMediaWriteClient *self);
void     prime_media_write_client_delete(PrimeMediaWriteClient *self, uint32_t flags);
uint32_t prime_media_write_client_init(PrimeMediaWriteClient *self);
uint32_t prime_media_write_client_start(void);
void     prime_media_write_client_stop(PrimeMediaWriteClient *self);
uint32_t prime_media_write_client_on_event(PrimeMediaWriteClient *self, int event_id, int *payload);
void     prime_media_write_client_dispatch(PrimeMediaWriteClient *self, int *msg);

/* PrimeJpegCodecClient (7 virtual methods) */
PrimeJpegCodecClient *prime_jpeg_client_new(PrimeJpegCodecClient *self);
void     prime_jpeg_client_delete(PrimeJpegCodecClient *self, uint32_t flags);
uint32_t prime_jpeg_client_init(PrimeJpegCodecClient *self);
uint32_t prime_jpeg_client_start(void);
uint32_t prime_jpeg_client_stop_noop(uint32_t self_raw);
uint32_t prime_jpeg_client_on_event(PrimeJpegCodecClient *self, int event_id);
void     prime_jpeg_client_dispatch(PrimeJpegCodecClient *self, int *msg);

/* PrimeDispTimingCfg (9 methods) */
PrimeDispTimingCfg *prime_disp_timing_cfg_new(PrimeDispTimingCfg *self);
void     prime_disp_timing_cfg_delete(PrimeDispTimingCfg *self, uint32_t flags);
uint32_t prime_disp_timing_cfg_init(PrimeDispTimingCfg *self);
uint32_t prime_disp_timing_cfg_start(PrimeDispTimingCfg *self);
uint32_t prime_disp_timing_cfg_stop_noop(uint32_t self_raw);
void     prime_disp_timing_cfg_apply_if_zero(PrimeDispTimingCfg *self, int flag);
void     prime_disp_timing_cfg_enable(PrimeDispTimingCfg *self);
void     prime_disp_timing_cfg_disable(PrimeDispTimingCfg *self, uint32_t arg);
void     prime_disp_timing_cfg_write_regs(PrimeDispTimingCfg *self, uint8_t *cfg_bytes);

/* PrimeGridDmaHelper (5 virtual methods) */
PrimeGridDmaHelper *prime_grid_dma_helper_new(PrimeGridDmaHelper *self);
void     prime_grid_dma_helper_delete(PrimeGridDmaHelper *self, uint32_t flags);
uint32_t prime_grid_dma_helper_init(void);
uint32_t prime_grid_dma_helper_start(void);
uint32_t prime_grid_dma_helper_stop_noop(uint32_t self_raw);

/* PrimeRawDevClient (7 virtual methods) */
PrimeRawDevClient *prime_raw_dev_client_new(PrimeRawDevClient *self);
void     prime_raw_dev_client_delete(PrimeRawDevClient *self, uint32_t flags);
uint32_t prime_raw_dev_client_init(PrimeRawDevClient *self);
uint32_t prime_raw_dev_client_start(void);
uint32_t prime_raw_dev_client_stop_noop(uint32_t self_raw);
uint32_t prime_raw_dev_client_on_event(PrimeRawDevClient *self, int event_id);
void     prime_raw_dev_client_dispatch(PrimeRawDevClient *self, int *msg);

/* Remaining capture/media/display helpers & CaptureController methods (71 functions) */
void disp_chan_release_and_rst_low(int param_1);
void disp_chan_rdy_disable_irq(int param_1);
void signal_twai_flag_object(int param_1);
void clear_twai_flag(int param_1);
uint32_t query_object_property_slot3(int param_1);
void disp_chan_copy_drive_desc_record(uint8_t *param_1,void *param_2);
void disp_chan_set_flag8_and_wordc(int param_1,uint32_t param_2);
void disp_chan_clear_flag8_and_wordc(int param_1);
void disp_chan_zero_five_words(uint8_t *param_1);
bool check_struct_has_nonzero_bytes(int param_1);
int disp_chan_get_slot_0x34_stride(int param_1,int param_2);
bool check_aperture_blade_state(int param_1);
bool initialize_exposure_state_block(int param_1,int param_2,int param_3);
uint32_t disp_chan_query_mode_state(int param_1,int param_2);
bool check_entry_flag_after_init(int param_1);
bool map_exposure_mode_to_index(int param_1,uint32_t *param_2);
uint32_t disp_chan_dispatch_mode_update(int param_1,int *param_2);
void format_and_dispatch_four_items(int param_1,void *param_2,void *param_3);
void process_four_entry_list(int param_1,void *param_2,void *param_3);
void init_entry_and_dispatch(int param_1,int param_2);
uint32_t process_four_parameter_blocks(int param_1,int *param_2);
bool invoke_object_method_chain(int param_1,uint32_t *param_2);
bool update_subobject_state(int param_1,int param_2);
uint32_t * disp_chan_alloc_zero_0x34(uint32_t *param_1);
void disp_chan_destroy_and_maybe_free(int param_1,uint param_2);
void disp_chan_zero_words_from_0x4(int param_1);
void zero_initialize_0x30_struct(uint32_t *param_1);
void disp_chan_configure_sensor_window(uint32_t param_1,int param_2,int param_3);
void send_grid_data_in_blocks(uint32_t param_1,int param_2,int param_3);
int disp_chan_compute_plane_offset(int param_1);
int compute_scaled_offset_sum(int *param_1);
int compute_scaled_sum_from_struct(int *param_1);
void clone_struct_with_heap_alloc(uint32_t *param_1,uint32_t *param_2);
void disp_chan_copy_struct_words(uint32_t *param_1,uint32_t *param_2);
uint32_t * cls_105d5428_new(uint32_t *param_1);
void cls_105d5428_delete(cls_105d5428 *param_1,uint param_2);
uint32_t disp_chan_lookup_service_to_0x8(cls_105d5428 *param_1);
uint32_t disp_chan_vslot_return_one_a(uint32_t param_x0, uint32_t param_x1);
uint32_t disp_chan_noop_return_arg0_a(uint32_t param_1);
void reset_six_config_slots(cls_105d5428 *param_1);
uint32_t compute_clipped_viewport(uint32_t param_1,int *param_2,int *param_3);
int process_exposure_parameter_update(int param_1,int *param_2);
int cls_105d54e0_new(cls_105d54e0 *param_1);
void cls_105d54e0_delete(cls_105d54e0 *param_1,uint param_2);
void disp_chan_create_cyclic_at_0x10(int *param_1,int param_2);
void set_object_flag_and_reset(int *param_1,int param_2);
uint32_t disp_chan_toggle_slot_0x14(int param_1);
uint32_t disp_chan_toggle_slot_0x18(int param_1);
void cls_105d54e0_advance_offsets(cls_105d54e0 *param_1);
uint32_t disp_chan_get_or_create_singleton(void);
uint32_t init_object_with_four_heap_blocks(cls_105d5584 *param_1);
uint32_t disp_chan_vslot_return_one_b(void);
void disp_chan_release_subobjects(cls_105d5584 *param_1);
uint32_t disp_chan_dispatch_event_by_id(cls_105d5584 *param_1,int param_2);
uint32_t disp_chan_vslot_return_one_c(void);
uint32_t disp_chan_vslot_return_one_d(void);
uint32_t disp_chan_noop_return_arg0_b(uint32_t param_1);
uint32_t get_field_at_offset_0x28(int param_1);
void disp_chan_set_mode_state_via_0x28(int param_1,uint32_t param_2);
uint forward_params_via_offset(int param_1,uint32_t param_2,uint32_t param_3);
uint forward_params_via_offset_0x28(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t disp_chan_locked_dispatch_0x60(int param_1,void *param_2,int param_3);
int compute_offset_from_field_0x28(int param_1);
char configure_pipeline_with_settings(int param_1,char *param_2);
bool disp_chan_init_buf_and_dispatch(int param_1,uint16_t *param_2);
bool disp_chan_dispatch_with_payload(int param_1,uint32_t param_2,uint *param_3);
bool initialize_sensor_object_from_config(int param_1,int param_2,int param_3,int param_4,int param_5);
void disp_chan_noop_void_a(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
void disp_chan_noop_void_b(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
void wait_for_flag_then_cleanup(int param_1);
uint32_t disp_chan_dispatch_via_vslot(int param_1,void *param_2,int param_3);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint compute_clamped_division_value(uint param_1,int param_2,int param_3,uint32_t param_4,uint param_5,char param_6,
                 char param_7,uint param_8);
uint configure_four_dma_channels(int param_1,uint32_t param_2,uint *param_3,uint32_t param_4,uint *param_5,
                 uint32_t param_6,uint *param_7);
void initialize_sensor_readout_buffer(int param_1,uint32_t param_2,uint16_t param_3,uint16_t param_4,
                 uint16_t param_5);

#endif /* K10D_DISPLAY_CHANNEL_MANAGER_H */
