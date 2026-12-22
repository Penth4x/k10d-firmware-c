/* ---------------------------------------------------------------------------
 * prime_pipeline_clients.h — Milbeaut M-4 PRIME Imaging Engine Clients & Schedulers
 * (Target #183 Phase B, 77 functions in cpu/src/imaging/ae_ev_offset_ctrl.c)
 *
 * Five SubsystemBase classes owned by ImgProcSubsysMgr (fixing 3 undersized
 * structs.h placeholders where RtosEventFlag was modeled as 4B instead of 8B):
 *   - PrimeHuffCodecSched  (cls_105d4e80, 0x2c B — PrimeIspSub27a8Driver + IRQ 0x80000013)
 *   - PrimeHuffCodecClient (cls_105d4e10, 0x30 B [was 0x2c] — RtosMsgTask client for 27a8)
 *   - PrimeResconSched     (cls_105d4f74, 0x50 B — dual 2820/28b4 Rescon + IRQs 0x80000011/12)
 *   - PrimeResconClient    (cls_105d4ed8, 0x34 B [was 0x30] — RtosMsgTask client for Rescon+Imgp)
 *   - PrimeImgpBClient     (cls_105d5094, 0x30 B [was 0x2c] — RtosMsgTask client for ImgpB)
 * Plus 22 CCD DMA / ISP capture pipeline configuration helpers (0x10501e12..0x10503330).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_PIPELINE_CLIENTS_H
#define K10D_PRIME_PIPELINE_CLIENTS_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "rtos_msg_task.h"
#include "rtos_event_flag.h"
#include "imgp_engine_scheduler.h"
#include "prime_isp_sub_27a8_driver.h"
#include "prime_isp_sub_2820_driver.h"
#include "prime_isp_sub_28b4_driver.h"

/* PrimeHuffCodecSched (cls_105d4e80, 0x2c bytes; ctor @ 0x10503a3a) */
typedef struct PrimeHuffCodecSched {
    SubsystemBase          base;     /* +0x00..+0x03: vtable 0x105d4e80 */
    IrqSourceSlot          irq_slot; /* +0x04..+0x0b: secondary vtable 0x105d4eb0 */
    PrimeIspSub27a8Driver *drv;      /* +0x0c: service 0xca (PrimeIspSub27a8Driver) */
    void                  *irq_mux;  /* +0x10: ImgProcSubsysMgr+0x14 */
    AsyncListenerSlot      slot;     /* +0x14..+0x2b: 0x18-byte async completion slot */
} PrimeHuffCodecSched;
_Static_assert(sizeof(PrimeHuffCodecSched) == 0x2c, "PrimeHuffCodecSched size");
_Static_assert(offsetof(PrimeHuffCodecSched, base)     == 0x00, "PrimeHuffCodecSched.base");
_Static_assert(offsetof(PrimeHuffCodecSched, irq_slot) == 0x04, "PrimeHuffCodecSched.irq_slot");
_Static_assert(offsetof(PrimeHuffCodecSched, drv)      == 0x0c, "PrimeHuffCodecSched.drv");
_Static_assert(offsetof(PrimeHuffCodecSched, irq_mux)  == 0x10, "PrimeHuffCodecSched.irq_mux");
_Static_assert(offsetof(PrimeHuffCodecSched, slot)     == 0x14, "PrimeHuffCodecSched.slot");

/* PrimeHuffCodecClient (cls_105d4e10, 0x30 bytes; ctor @ 0x10503458) */
typedef struct PrimeHuffCodecClient {
    SubsystemBase        base;       /* +0x00..+0x03: vtable 0x105d4e10 */
    StateListenerBase    listener;   /* +0x04..+0x07: secondary vtable 0x105d4e48 */
    RtosMsgTask          task;       /* +0x08..+0x23: 0x1c-byte RTOS message task (vt 0x105d4e60 @+0x18) */
    PrimeHuffCodecSched *sched;      /* +0x24: ImgProcSubsysMgr+0x38 */
    RtosEventFlag        event_flag; /* +0x28..+0x2f: 8-byte RTOS event flag */
} PrimeHuffCodecClient;
_Static_assert(sizeof(PrimeHuffCodecClient) == 0x30, "PrimeHuffCodecClient size");
_Static_assert(offsetof(PrimeHuffCodecClient, base)       == 0x00, "PrimeHuffCodecClient.base");
_Static_assert(offsetof(PrimeHuffCodecClient, listener)   == 0x04, "PrimeHuffCodecClient.listener");
_Static_assert(offsetof(PrimeHuffCodecClient, task)       == 0x08, "PrimeHuffCodecClient.task");
_Static_assert(offsetof(PrimeHuffCodecClient, sched)      == 0x24, "PrimeHuffCodecClient.sched");
_Static_assert(offsetof(PrimeHuffCodecClient, event_flag) == 0x28, "PrimeHuffCodecClient.event_flag");

/* PrimeResconSched (cls_105d4f74, 0x50 bytes; ctor @ 0x10504df6) */
typedef struct PrimeResconSched {
    SubsystemBase          base;       /* +0x00..+0x03: vtable 0x105d4f74 */
    IrqSourceSlot          irq_slot;   /* +0x04..+0x0b: secondary vtable 0x105d4fa4 */
    PrimeIspSub2820Driver *drv_2820_a; /* +0x0c: service 0xc3 */
    PrimeIspSub28b4Driver *drv_28b4_a; /* +0x10: service 0xc4 */
    PrimeIspSub2820Driver *drv_2820_b; /* +0x14: service 0xc5 */
    PrimeIspSub28b4Driver *drv_28b4_b; /* +0x18: service 0xc6 */
    void                  *irq_mux;    /* +0x1c: ImgProcSubsysMgr+0x14 */
    AsyncListenerSlot      slot_a;     /* +0x20..+0x37: 0x18-byte completion slot A (IRQ 0x80000011) */
    AsyncListenerSlot      slot_b;     /* +0x38..+0x4f: 0x18-byte completion slot B (IRQ 0x80000012) */
} PrimeResconSched;
_Static_assert(sizeof(PrimeResconSched) == 0x50, "PrimeResconSched size");
_Static_assert(offsetof(PrimeResconSched, base)       == 0x00, "PrimeResconSched.base");
_Static_assert(offsetof(PrimeResconSched, irq_slot)   == 0x04, "PrimeResconSched.irq_slot");
_Static_assert(offsetof(PrimeResconSched, drv_2820_a) == 0x0c, "PrimeResconSched.drv_2820_a");
_Static_assert(offsetof(PrimeResconSched, drv_28b4_a) == 0x10, "PrimeResconSched.drv_28b4_a");
_Static_assert(offsetof(PrimeResconSched, drv_2820_b) == 0x14, "PrimeResconSched.drv_2820_b");
_Static_assert(offsetof(PrimeResconSched, drv_28b4_b) == 0x18, "PrimeResconSched.drv_28b4_b");
_Static_assert(offsetof(PrimeResconSched, irq_mux)    == 0x1c, "PrimeResconSched.irq_mux");
_Static_assert(offsetof(PrimeResconSched, slot_a)     == 0x20, "PrimeResconSched.slot_a");
_Static_assert(offsetof(PrimeResconSched, slot_b)     == 0x38, "PrimeResconSched.slot_b");

/* PrimeResconClient (cls_105d4ed8, 0x34 bytes; ctor @ 0x10503f98) */
typedef struct PrimeResconClient {
    SubsystemBase        base;         /* +0x00..+0x03: vtable 0x105d4ed8 */
    StateListenerBase    listener;     /* +0x04..+0x07: secondary vtable 0x105d4f10 */
    RtosMsgTask          task;         /* +0x08..+0x23: 0x1c-byte RTOS message task (vt 0x105d4f28 @+0x18) */
    PrimeResconSched    *rescon_sched; /* +0x24: ImgProcSubsysMgr+0x40 */
    ImgpEngineScheduler *imgp_sched;   /* +0x28: ImgProcSubsysMgr+0x1c */
    RtosEventFlag        event_flag;   /* +0x2c..+0x33: 8-byte RTOS event flag */
} PrimeResconClient;
_Static_assert(sizeof(PrimeResconClient) == 0x34, "PrimeResconClient size");
_Static_assert(offsetof(PrimeResconClient, base)         == 0x00, "PrimeResconClient.base");
_Static_assert(offsetof(PrimeResconClient, listener)     == 0x04, "PrimeResconClient.listener");
_Static_assert(offsetof(PrimeResconClient, task)         == 0x08, "PrimeResconClient.task");
_Static_assert(offsetof(PrimeResconClient, rescon_sched) == 0x24, "PrimeResconClient.rescon_sched");
_Static_assert(offsetof(PrimeResconClient, imgp_sched)   == 0x28, "PrimeResconClient.imgp_sched");
_Static_assert(offsetof(PrimeResconClient, event_flag)   == 0x2c, "PrimeResconClient.event_flag");

/* PrimeImgpBClient (cls_105d5094, 0x30 bytes; ctor @ 0x1050601e) */
typedef struct PrimeImgpBClient {
    SubsystemBase        base;       /* +0x00..+0x03: vtable 0x105d5094 */
    StateListenerBase    listener;   /* +0x04..+0x07: secondary vtable 0x105d50cc */
    RtosMsgTask          task;       /* +0x08..+0x23: 0x1c-byte RTOS message task (vt 0x105d50e4 @+0x18) */
    ImgpEngineScheduler *imgp_sched; /* +0x24: ImgProcSubsysMgr+0x1c */
    RtosEventFlag        event_flag; /* +0x28..+0x2f: 8-byte RTOS event flag */
} PrimeImgpBClient;
_Static_assert(sizeof(PrimeImgpBClient) == 0x30, "PrimeImgpBClient size");
_Static_assert(offsetof(PrimeImgpBClient, base)       == 0x00, "PrimeImgpBClient.base");
_Static_assert(offsetof(PrimeImgpBClient, listener)   == 0x04, "PrimeImgpBClient.listener");
_Static_assert(offsetof(PrimeImgpBClient, task)       == 0x08, "PrimeImgpBClient.task");
_Static_assert(offsetof(PrimeImgpBClient, imgp_sched) == 0x24, "PrimeImgpBClient.imgp_sched");
_Static_assert(offsetof(PrimeImgpBClient, event_flag) == 0x28, "PrimeImgpBClient.event_flag");

/* CCD DMA / ISP capture pipeline configuration helpers (0x10501e12..0x10503330) */
void configure_peripheral_via_function_pointers(int param_1);
void dispatch_seven_byte_command(int param_1, uint8_t *param_2);
void apply_struct_fields_via_setters(uint32_t param_1, uint32_t param_2, uint8_t *param_3);
void apply_pipeline_config_to_channels(int param_1, int *param_2, int *param_3);
void dispatch_seven_param_updates(int param_1, uint8_t *param_2);
void write_fourteen_mmio_values(uint32_t param_1, uint32_t param_2, uint16_t *param_3);
void write_parameter_block_to_mmio(uint32_t param_1, int param_2, uint16_t *param_3);
void populate_struct_from_array(uint32_t param_1, int *param_2, uint16_t *param_3);
void read_structured_fields_via_getters(uint32_t param_1, int param_2, uint32_t *param_3);
void write_validated_params_to_rom_block(uint32_t param_1, int param_2, uint16_t *param_3);
void call_subroutine_with_offset_arg_105029ea(uint32_t param_1, int param_2);
void write_ten_mmio_registers(uint32_t param_1, uint32_t param_2, uint8_t *param_3);
void call_single_argument_helper_10502a94(uint32_t param_1, uint32_t param_2);
void call_single_argument_helper_10502aa4(uint32_t param_1, uint32_t param_2);
void write_struct_fields_to_target_10502ab4(uint32_t param_1, int param_2, uint16_t *param_3);
void read_ten_words_via_indirect_calls_10502e3c(uint32_t param_1, int param_2, uint32_t *param_3);
void copy_ten_values_via_function_pointers_10502ed6(uint32_t param_1, int param_2, uint32_t *param_3);
void copy_ten_values_via_function_pointers_10502f70(uint32_t param_1, int param_2, uint32_t *param_3);
void read_ten_words_via_indirect_calls_1050300a(uint32_t param_1, int param_2, uint32_t *param_3);
void read_word_at_offset(uint32_t param_1, int param_2, uint32_t *param_3);
void reset_object_subsystem_handles(int param_1, uint32_t param_2);
void release_three_resource_groups(int param_1);

/* PrimeHuffCodecClient (0x10503458..0x10503a22) */
PrimeHuffCodecClient *prime_huff_client_new(PrimeHuffCodecClient *self);
void     prime_huff_client_delete(PrimeHuffCodecClient *self, uint32_t flags);
uint32_t prime_huff_client_init(PrimeHuffCodecClient *self);
uint32_t prime_huff_client_start(void);
uint32_t prime_huff_client_stop_noop(uint32_t self_raw);
uint32_t prime_huff_client_on_event(PrimeHuffCodecClient *self, int event_id);
void     prime_huff_client_dispatch(PrimeHuffCodecClient *self, int *msg);
void     prime_huff_job_cfg_new(uint16_t *cfg);
void     prime_huff_job_cfg_delete(void *cfg, uint32_t flags);

/* PrimeHuffCodecSched (0x10503a3a..0x10503f97) */
PrimeHuffCodecSched *prime_huff_sched_new(PrimeHuffCodecSched *self);
void     prime_huff_sched_delete(PrimeHuffCodecSched *self, uint32_t flags);
uint32_t prime_huff_sched_init(PrimeHuffCodecSched *self);
uint32_t prime_huff_sched_start(void);
uint32_t prime_huff_sched_stop_noop(uint32_t self_raw);
uint32_t prime_huff_sched_on_irq(PrimeHuffCodecSched *self, int irq_id);
void     prime_huff_sched_start_encode(PrimeHuffCodecSched *self, void *listener, void *cfg);
void     prime_huff_sched_start_decode(PrimeHuffCodecSched *self, void *listener, void *cfg);
uint32_t prime_huff_sched_get_out_bytes(PrimeHuffCodecSched *self);
uint32_t prime_huff_sched_get_status(PrimeHuffCodecSched *self);
void     prime_huff_sched_stop(PrimeHuffCodecSched *self);
void     prime_huff_sched_load_tables(PrimeHuffCodecSched *self, uint16_t *cfg, int use_custom);

/* PrimeResconClient (0x10503f98..0x10504df5) */
PrimeResconClient *prime_rescon_client_new(PrimeResconClient *self);
void     prime_rescon_client_delete(PrimeResconClient *self, uint32_t flags);
uint32_t prime_rescon_client_init(PrimeResconClient *self);
uint32_t prime_rescon_client_start(void);
uint32_t prime_rescon_client_stop_noop(uint32_t self_raw);
uint32_t prime_rescon_client_on_event(PrimeResconClient *self, int event_id);
void     prime_rescon_client_dispatch(PrimeResconClient *self, int *msg);
void     prime_rescon_client_run_dual_split(PrimeResconClient *self, int *src, int *dst,
                                            int mode_flag, uint8_t filter_flag);
void     prime_rescon_client_run_single(PrimeResconClient *self, void *src, uint32_t dst_addr);
void     prime_rescon_client_run_triple(PrimeResconClient *self, void *src, int dst);
void     prime_rescon_client_run_fill_3ch(PrimeResconClient *self, int buf,
                                          uint16_t fill_y, uint16_t fill_cb, uint16_t fill_cr);
void     prime_rescon_client_run_blit_3ch(PrimeResconClient *self, int src, int dst);

/* PrimeResconSched (0x10504df6..0x1050601d) */
PrimeResconSched *prime_rescon_sched_new(PrimeResconSched *self);
void     prime_rescon_sched_delete(PrimeResconSched *self, uint32_t flags);
uint32_t prime_rescon_sched_init(PrimeResconSched *self);
uint32_t prime_rescon_sched_start(void);
void     prime_rescon_sched_stop(PrimeResconSched *self);
uint32_t prime_rescon_sched_on_irq(PrimeResconSched *self, int irq_id, uint32_t status_bits);
void     prime_rescon_sched_program_ch(PrimeResconSched *self, int ch, void *listener, uint32_t *cfg);
void     prime_rescon_sched_start_resize(PrimeResconSched *self, int ch, void *listener, int *req);
void     prime_rescon_sched_start_filter_a(PrimeResconSched *self, int ch, void *listener, int *req);
void     prime_rescon_sched_start_filter_b(PrimeResconSched *self, int ch, void *listener, int *req);
void     prime_rescon_sched_start_packed(PrimeResconSched *self, int ch, void *listener, uint32_t *req);
void     prime_rescon_sched_stop_ch(PrimeResconSched *self, int ch);
void     prime_rescon_sched_arm_ch(PrimeResconSched *self, int ch, void *listener);
PrimeIspSub2820Driver *prime_rescon_sched_get_drv_2820(PrimeResconSched *self, int ch);
PrimeIspSub28b4Driver *prime_rescon_sched_get_drv_28b4(PrimeResconSched *self, int ch);

/* PrimeImgpBClient (0x1050601e..0x105063a0) */
PrimeImgpBClient *prime_imgpb_client_new(PrimeImgpBClient *self);
void     prime_imgpb_client_delete(PrimeImgpBClient *self, uint32_t flags);
uint32_t prime_imgpb_client_init(PrimeImgpBClient *self);
uint32_t prime_imgpb_client_start(void);
uint32_t prime_imgpb_client_stop_noop(uint32_t self_raw);
uint32_t prime_imgpb_client_on_event(PrimeImgpBClient *self, int event_id);
void     prime_imgpb_client_dispatch(PrimeImgpBClient *self, uint32_t *msg);

#endif /* K10D_PRIME_PIPELINE_CLIENTS_H */
