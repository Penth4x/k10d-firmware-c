#ifndef K10D_CAPTURE_SEQUENCE_CTRL_H
#define K10D_CAPTURE_SEQUENCE_CTRL_H

#include <stddef.h>
#include <stdint.h>
#include "playback_disp_state_ctrl.h"
#include "rtos_alarm.h"
#include "rtos_event_flag.h"

/* CaptureSequenceCtrl (cls_1059d1d8, 0xf8 bytes): derived from PlaybackDispStateCtrl */
typedef struct CaptureSequenceCtrl {
    PlaybackDispStateCtrl base;           /* +0x00..+0x8f: vtables 0x1059d1d8/d2d0/d2f0/d318 */
    RtosAlarm             alarm;          /* +0x90..+0x97: vtable 0x1059d330 at +0x94 */
    uint8_t               state_flag_98;  /* +0x98 */
    uint8_t               _pad_99[3];
    uint32_t              field_0x9c;     /* +0x9c */
    uint8_t               field_0xa0;     /* +0xa0 */
    uint8_t               field_0xa1;     /* +0xa1 */
    uint8_t               field_0xa2;     /* +0xa2 */
    uint8_t               field_0xa3;     /* +0xa3 */
    uint8_t               field_0xa4;     /* +0xa4 */
    uint8_t               field_0xa5;     /* +0xa5 */
    uint8_t               field_0xa6;     /* +0xa6 */
    uint8_t               field_0xa7;     /* +0xa7 */
    uint8_t               field_0xa8;     /* +0xa8 */
    uint8_t               field_0xa9;     /* +0xa9 */
    uint8_t               field_0xaa;     /* +0xaa */
    uint8_t               field_0xab;     /* +0xab */
    uint16_t              field_0xac;     /* +0xac */
    uint16_t              field_0xae;     /* +0xae */
    uint16_t              field_0xb0;     /* +0xb0 */
    uint16_t              field_0xb2;     /* +0xb2 */
    uint16_t              field_0xb4;     /* +0xb4 */
    uint8_t               _pad_b6[2];
    uint32_t              capture_state;  /* +0xb8: init 2 */
    uint32_t              field_0xbc;     /* +0xbc: uninit in ctor */
    uint8_t               field_0xc0;     /* +0xc0 */
    uint8_t               _pad_c1[3];
    RtosEventFlag         capture_flag_a; /* +0xc4..+0xcb */
    RtosEventFlag         capture_flag_b; /* +0xcc..+0xd3 */
    uint32_t              ccd_chan_68;    /* +0xd4: ccd_dma_drv + 0x68 */
    uint32_t              ccd_chan_6c;    /* +0xd8: ccd_dma_drv + 0x6c */
    uint32_t              ccd_chan_70;    /* +0xdc: ccd_dma_drv + 0x70 */
    uint32_t              ccd_chan_74;    /* +0xe0: ccd_dma_drv + 0x74 */
    uint32_t              ccd_chan_7c;    /* +0xe4: ccd_dma_drv + 0x7c */
    uint32_t              ccd_chan_80;    /* +0xe8: ccd_dma_drv + 0x80 */
    uint32_t              ccd_chan_30;    /* +0xec: ccd_dma_drv + 0x30 */
    uint32_t              ccd_chan_4c;    /* +0xf0: ccd_dma_drv + 0x4c */
    uint32_t              field_0xf4;     /* +0xf4 */
} CaptureSequenceCtrl;

_Static_assert(sizeof(CaptureSequenceCtrl) == 0xf8, "CaptureSequenceCtrl size");
_Static_assert(offsetof(CaptureSequenceCtrl, base)           == 0x00, "base");
_Static_assert(offsetof(CaptureSequenceCtrl, alarm)          == 0x90, "alarm");
_Static_assert(offsetof(CaptureSequenceCtrl, state_flag_98)  == 0x98, "state_flag_98");
_Static_assert(offsetof(CaptureSequenceCtrl, field_0x9c)     == 0x9c, "field_0x9c");
_Static_assert(offsetof(CaptureSequenceCtrl, field_0xa0)     == 0xa0, "field_0xa0");
_Static_assert(offsetof(CaptureSequenceCtrl, field_0xac)     == 0xac, "field_0xac");
_Static_assert(offsetof(CaptureSequenceCtrl, field_0xb4)     == 0xb4, "field_0xb4");
_Static_assert(offsetof(CaptureSequenceCtrl, capture_state)  == 0xb8, "capture_state");
_Static_assert(offsetof(CaptureSequenceCtrl, field_0xc0)     == 0xc0, "field_0xc0");
_Static_assert(offsetof(CaptureSequenceCtrl, capture_flag_a) == 0xc4, "capture_flag_a");
_Static_assert(offsetof(CaptureSequenceCtrl, capture_flag_b) == 0xcc, "capture_flag_b");
_Static_assert(offsetof(CaptureSequenceCtrl, ccd_chan_68)    == 0xd4, "ccd_chan_68");
_Static_assert(offsetof(CaptureSequenceCtrl, ccd_chan_30)    == 0xec, "ccd_chan_30");
_Static_assert(offsetof(CaptureSequenceCtrl, field_0xf4)     == 0xf4, "field_0xf4");

CaptureSequenceCtrl *capture_seq_ctrl_new(CaptureSequenceCtrl *self); /* 0x1041b970 */
void capture_seq_ctrl_delete(CaptureSequenceCtrl *self, uint32_t flags); /* 0x1041ba70 */
uint32_t capture_seq_ctrl_init(CaptureSequenceCtrl *param_1); /* 0x1041baf8 */
uint32_t capture_seq_ctrl_is_ready(void); /* 0x1041bb96 */
void capture_seq_ctrl_unregister_irqs(CaptureSequenceCtrl *param_1); /* 0x1041bba6 */
void capture_seq_ctrl_on_alarm(CaptureSequenceCtrl *param_1); /* 0x1041bbb4 */
void capture_seq_ctrl_query_timing(CaptureSequenceCtrl *param_1,uint32_t *param_2,uint32_t *param_3,uint32_t *param_4); /* 0x1041bbf8 */
void capture_seq_ctrl_vslot28_start(CaptureSequenceCtrl *param_1); /* 0x1041bcae */
void capture_seq_ctrl_vslot29_stop(CaptureSequenceCtrl *param_1); /* 0x1041bccc */
void capture_seq_ctrl_query_flags(CaptureSequenceCtrl *param_1,uint32_t *param_2,uint32_t *param_3); /* 0x1041bcea */
void capture_seq_ctrl_vslot_notify(CaptureSequenceCtrl *param_1); /* 0x1041bd2e */
void capture_seq_ctrl_set_flag_c0(int param_1); /* 0x1041bd4c */
void capture_seq_ctrl_vslot_release(uint32_t param_x0); /* 0x1041bd54 */
void capture_seq_ctrl_init_slot_flags(void *param_1,uint8_t *param_2); /* 0x1041bd62 */
uint32_t capture_seq_ctrl_exec_capture(CaptureSequenceCtrl *param_1); /* 0x1041bd7e */
void capture_seq_ctrl_exec_two_phase(CaptureSequenceCtrl *param_1); /* 0x1041c7b4 */
void capture_seq_ctrl_run_exposure(CaptureSequenceCtrl *param_1); /* 0x1041cd02 */
void capture_seq_ctrl_update_capture_flags(CaptureSequenceCtrl *param_1); /* 0x1041d30e */
void capture_seq_ctrl_flush_sensor_offsets(CaptureSequenceCtrl *param_1,int param_2,uint32_t param_3); /* 0x1041d370 */
void capture_seq_ctrl_dispatch_offsets(int param_1,uint32_t param_2,uint32_t param_3); /* 0x1041d578 */
void capture_seq_ctrl_compute_ratios(CaptureSequenceCtrl *param_1,int param_2,uint32_t param_3); /* 0x1041d59a */
void capture_seq_ctrl_noop_1041d9e2(void); /* 0x1041d9e2 */
void capture_seq_ctrl_on_frame_done(CaptureSequenceCtrl *param_1); /* 0x1041d9ea */
uint32_t capture_seq_ctrl_wait_flag_a_bit0(void *param_1); /* 0x1041da14 */
void capture_seq_ctrl_set_flag_a_bit0(CaptureSequenceCtrl *param_1); /* 0x1041da40 */
void capture_seq_ctrl_clear_flag_a_bit0(void *param_1); /* 0x1041da56 */
uint32_t capture_seq_ctrl_wait_flag_a_bit1(void *param_1); /* 0x1041da6c */
void capture_seq_ctrl_set_flag_a_bit1(int param_1); /* 0x1041da92 */
void capture_seq_ctrl_clear_flag_a_bit1(void *param_1); /* 0x1041daa8 */
void capture_seq_ctrl_set_flag_b_bit0(void *param_1); /* 0x1041dabe */
void capture_seq_ctrl_clear_flag_b_bit0(void *param_1); /* 0x1041dad4 */
void capture_seq_ctrl_wait_with_timeout(CaptureSequenceCtrl *param_1,int param_2); /* 0x1041daea */
void capture_seq_ctrl_dispatch_state_update(CaptureSequenceCtrl *param_1); /* 0x1041db34 */
void capture_seq_ctrl_reset_state_two(int param_1); /* 0x1041dc36 */
void capture_seq_ctrl_release_resource(void *param_1); /* 0x1041dc8e */
void capture_seq_ctrl_send_exposure_offsets(void *param_1,uint32_t param_2,uint32_t param_3); /* 0x1041dce4 */
void capture_seq_ctrl_classify_quality(void *param_1,int param_2); /* 0x1041de72 */
void capture_seq_ctrl_classify_and_dispatch(void *param_1,int param_2); /* 0x1041dee4 */
void capture_seq_ctrl_send_capture_params(void *param_1); /* 0x1041df56 */
void capture_seq_ctrl_send_property_structs(void *param_1); /* 0x1041eeb0 */
void capture_seq_ctrl_invoke_vmethod_batch(void *param_1); /* 0x1041fd74 */
void capture_seq_ctrl_build_status_pkt(void *param_1,int param_2); /* 0x1041fee6 */

#endif /* K10D_CAPTURE_SEQUENCE_CTRL_H */
