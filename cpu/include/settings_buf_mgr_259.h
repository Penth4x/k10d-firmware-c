/* ---------------------------------------------------------------------------
 * settings_buf_mgr_259.h — PrimeBufPoolClient & 4-block buffer pool helpers
 * (Target #195 Phase B, 18 functions in cpu/src/common/settings_buf_mgr_259.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_SETTINGS_BUF_MGR_259_H
#define K10D_SETTINGS_BUF_MGR_259_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_event_flag.h"

/* PrimeBufPoolClient (cls_105d3f20, 0x40 bytes [was 0x3c in structs.h];
 * ctor @ 0x104f4c3a; vtables 0x105d3f20 @ +0x00, 0x105d3f58 @ +0x04,
 * 0x105d3f70 @ +0x18; owned by ImgProcSubsysMgr) */
typedef struct PrimeBufPoolClient {
    SubsystemBase     subsys_base;   /* +0x00..+0x03: vtable 0x105d3f20 */
    StateListenerBase listener_base; /* +0x04..+0x07: vtable 0x105d3f58 */
    RtosMsgTask       msg_task;      /* +0x08..+0x23: vtable 0x105d3f70 @ +0x18 */
    uint32_t          field_24;      /* +0x24 */
    uint32_t          field_28;      /* +0x28 */
    uint32_t          field_2c;      /* +0x2c */
    uint32_t          field_30;      /* +0x30 */
    uint32_t          field_34;      /* +0x34 */
    RtosEventFlag     event_flag;    /* +0x38..+0x3f: 8-byte RTOS event flag */
} PrimeBufPoolClient;
_Static_assert(sizeof(PrimeBufPoolClient) == 0x40, "PrimeBufPoolClient size");
_Static_assert(offsetof(PrimeBufPoolClient, subsys_base)   == 0x00, "PrimeBufPoolClient.subsys_base");
_Static_assert(offsetof(PrimeBufPoolClient, listener_base) == 0x04, "PrimeBufPoolClient.listener_base");
_Static_assert(offsetof(PrimeBufPoolClient, msg_task)      == 0x08, "PrimeBufPoolClient.msg_task");
_Static_assert(offsetof(PrimeBufPoolClient, field_24)      == 0x24, "PrimeBufPoolClient.field_24");
_Static_assert(offsetof(PrimeBufPoolClient, event_flag)    == 0x38, "PrimeBufPoolClient.event_flag");

/* PrimeBufPoolClient (5 methods) */
PrimeBufPoolClient *prime_buf_pool_client_new(PrimeBufPoolClient *self);
void                prime_buf_pool_client_delete(PrimeBufPoolClient *self, uint32_t flags);
uint32_t            prime_buf_pool_client_init(PrimeBufPoolClient *self);
uint32_t            prime_buf_pool_client_on_event(PrimeBufPoolClient *self, int event_id);
void                prime_buf_pool_client_on_msg(PrimeBufPoolClient *self, int *msg, uint32_t param_3);

/* 4-block buffer pool & record parser helpers (13 functions) */
void release_heap_backed_struct(int param_1,uint param_2);
void allocate_four_buffer_blocks(int *param_1);
void copy_four_words_from_offset_0x10(void *param_1);
void copy_stream_bytes_into_struct(int param_1,void *param_2,int param_3,void *param_4);
void parse_and_store_buffered_records(int param_1,void *param_2,uint param_3,int param_4);
void append_newline_to_buffer(int param_1,int param_2);
void append_bytes_to_ring_buffer(int param_1,int param_2,int param_3);
uint32_t read_fourth_word_from_array(int param_1,int param_2);
int compute_indexed_difference(int param_1,int param_2);
int compute_indexed_offset_delta(int param_1,int param_2);
void parse_two_string_lists_into_array(int param_1,void *param_2,int param_3,void *param_4);
uint32_t call_helper_with_constant_22(void);
uint32_t empty_stub_104f4d7c(uint32_t param_1);

#endif /* K10D_SETTINGS_BUF_MGR_259_H */
