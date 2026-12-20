/* ---------------------------------------------------------------------------
 * cpucom_status_ctx.h — CpucomStatusCtx class (vtable 0x105a78c0, 0x64 bytes, 6 methods)
 *
 * CPUCOM Cmd 0x01 periodic 5-byte status polling context (Unit 141).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_STATUS_CTX_H
#define CPUCOM_STATUS_CTX_H

#include "cpucom_channel.h"

/* CpucomStatusCtx (cls_105a78c0, Unit 141) — inherits cls_105a7bf0 base (+0x04..+0x47) */
typedef struct CpucomStatusCtx {
  uint32_t vtable;                          /* +0x00 */
  uint8_t  reply_ctx[0x0c];                 /* +0x04..+0x0f (address +0x04 passed as reply_ctx) */
  uint8_t *buf_ptr;                         /* +0x10 */
  uint8_t  _pad_14[4];                      /* +0x14..+0x17 */
  void    *tx_msg;                          /* +0x18 */
  int      lock_obj[6];                     /* +0x1c..+0x33 */
  uint32_t event_flg[5];                    /* +0x34..+0x47 */
  uint8_t  shadow_buf[8];                   /* +0x48..+0x4f */
  int     *listeners[1][4];                 /* +0x50..+0x5f */
  uint8_t  dirty_flag;                      /* +0x60 */
  uint8_t  _pad_61[3];                      /* +0x61..+0x63 */
} CpucomStatusCtx;

typedef char _status_ctx_size_check[(sizeof(CpucomStatusCtx) == 0x64) ? 1 : -1];
typedef char _status_ctx_off_vtable_check[(offsetof(CpucomStatusCtx, vtable) == 0x00) ? 1 : -1];
typedef char _status_ctx_off_reply_ctx_check[(offsetof(CpucomStatusCtx, reply_ctx) == 0x04) ? 1 : -1];
typedef char _status_ctx_off_buf_ptr_check[(offsetof(CpucomStatusCtx, buf_ptr) == 0x10) ? 1 : -1];
typedef char _status_ctx_off_tx_msg_check[(offsetof(CpucomStatusCtx, tx_msg) == 0x18) ? 1 : -1];
typedef char _status_ctx_off_lock_obj_check[(offsetof(CpucomStatusCtx, lock_obj) == 0x1c) ? 1 : -1];
typedef char _status_ctx_off_event_flg_check[(offsetof(CpucomStatusCtx, event_flg) == 0x34) ? 1 : -1];
typedef char _status_ctx_off_shadow_buf_check[(offsetof(CpucomStatusCtx, shadow_buf) == 0x48) ? 1 : -1];
typedef char _status_ctx_off_listeners_check[(offsetof(CpucomStatusCtx, listeners) == 0x50) ? 1 : -1];
typedef char _status_ctx_off_dirty_flag_check[(offsetof(CpucomStatusCtx, dirty_flag) == 0x60) ? 1 : -1];

CpucomStatusCtx *cpucom_status_ctx_new(CpucomStatusCtx *self);
void             cpucom_status_ctx_delete(CpucomStatusCtx *self, uint flags);
void             cpucom_status_ctx_register_cmd(CpucomStatusCtx *self);
void             cpucom_status_ctx_set_field(CpucomStatusCtx *self, int field_idx, uint val);
uint             cpucom_status_ctx_get_field(CpucomStatusCtx *self, int field_idx);
void             cpucom_status_ctx_set_dirty(CpucomStatusCtx *self, uint8_t dirty);
void     cpucom_status_read_buf(CpucomStatusCtx *self, int dst_buf);
void     cpucom_ctx_notify_listeners(CpucomStatusCtx *self, int ch_idx, uint32_t arg);
uint32_t cpucom_ctx_mark_reply_done(CpucomStatusCtx *self);
void     cpucom_status_update_masked_byte(CpucomStatusCtx *self, int offset, byte val, byte mask);
void     cpucom_status_write_buf(CpucomStatusCtx *self, int src_buf, int len);
int      cpucom_ctx_resubmit(CpucomStatusCtx *self, void *reply_ctx);

#endif /* CPUCOM_STATUS_CTX_H */
