/* ---------------------------------------------------------------------------
 * imgp_client.h — ImgpClient class (cls_105d47d4, 0x34 bytes, 17 methods)
 *
 * Milbeaut M-4 2D IMGP client task & multi-pass job submitter.
 * Inherits SubsystemBase (+0x00, vtable 0x105d47d4), StateListenerBase
 * (+0x04, vtable 0x105d480c), and RtosMsgTask (+0x08..+0x23, task vtable @
 * +0x18 = 0x105d4824), and embeds an RtosEventFlag (+0x2c..+0x33) signalled
 * on completion events 0x400001 / 0x400003 / 0x300002.
 * --------------------------------------------------------------------------- */
#ifndef K10D_IMGP_CLIENT_H
#define K10D_IMGP_CLIENT_H

#include <stddef.h>
#include <stdint.h>
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

typedef struct ImgpClient {
    SubsystemBase     base;              /* +0x00: vtable 0x105d47d4 */
    StateListenerBase listener;          /* +0x04: vtable 0x105d480c */
    RtosMsgTask       msg_task;          /* +0x08..+0x23: task vtable @ +0x18 = 0x105d4824 */
    uintptr_t         imgp_scheduler;    /* +0x24: ImgpEngineScheduler* (owner +0x1c) */
    uintptr_t         isp_packet_engine; /* +0x28: ISP packet engine* (owner +0x40) */
    RtosEventFlag     done_flag;         /* +0x2c..+0x33: completion event flag (bit 1) */
} ImgpClient;

_Static_assert(sizeof(ImgpClient) == 0x34, "ImgpClient size");
_Static_assert(offsetof(ImgpClient, base)              == 0x00, "ImgpClient.base");
_Static_assert(offsetof(ImgpClient, listener)          == 0x04, "ImgpClient.listener");
_Static_assert(offsetof(ImgpClient, msg_task)          == 0x08, "ImgpClient.msg_task");
_Static_assert(offsetof(ImgpClient, imgp_scheduler)    == 0x24, "ImgpClient.imgp_scheduler");
_Static_assert(offsetof(ImgpClient, isp_packet_engine) == 0x28, "ImgpClient.isp_packet_engine");
_Static_assert(offsetof(ImgpClient, done_flag)         == 0x2c, "ImgpClient.done_flag");

ImgpClient *imgp_client_new(ImgpClient *self);
void        imgp_client_delete(ImgpClient *self, uint32_t flags);
uint32_t    imgp_client_init(ImgpClient *self);
uint32_t    imgp_client_start(void);
uint32_t    imgp_client_vslot4_noop(uint32_t self_raw);
uint32_t    imgp_client_on_done(ImgpClient *self, int32_t event_id);
void        imgp_client_dispatch_event(ImgpClient *self, int32_t *msg);
void        imgp_client_submit_three_b_jobs(ImgpClient *self, int32_t *req);
void        imgp_client_submit_a_job(ImgpClient *self, int32_t *req);
void        imgp_client_submit_c_job(ImgpClient *self, uint32_t *req);
void        imgp_client_submit_b_job(ImgpClient *self, uint32_t *req);
void        imgp_client_submit_c_split_job(ImgpClient *self, uint32_t *req);
void        imgp_client_submit_isp_packet_job(ImgpClient *self, uint32_t *req);
void        imgp_client_submit_a_status_job(ImgpClient *self, uint32_t *req);
void        imgp_client_submit_optional_pair(ImgpClient *self, uint32_t *req);
void        imgp_client_run_two_pass_c_job(ImgpClient *self, uintptr_t req_raw);
void        imgp_client_run_four_pass_c_job(ImgpClient *self, uintptr_t req_raw);

#endif /* K10D_IMGP_CLIENT_H */
