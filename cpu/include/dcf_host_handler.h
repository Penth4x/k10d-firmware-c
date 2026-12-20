/* ---------------------------------------------------------------------------
 * dcf_host_handler.h — DcfHostHandler (vtable 0x105aaa50, 0x64 bytes, derives DcfReqHandler + Task: tether/host DCF request handler), 23 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_HOST_HANDLER_H
#define DCF_HOST_HANDLER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "dcf_req_handler.h"
#include "fat_drive_desc.h"

typedef struct DcfHostHandler {
  uint32_t      vtable;          /* +0x00: primary vtable (0x105aaa50, cls_1059e4b0) */
  DcfReqHandler req_iface;       /* +0x04: secondary vtable (0x105aaac0, DcfReqHandler) */
  uint8_t       task_base[0x10]; /* +0x08..+0x17: cls_105a2b50 task header */
  uint32_t      task_vtable;     /* +0x18: task vtable (0x105aab98) */
  uint8_t       task_pad[0x08];  /* +0x1c..+0x23 */
  uint32_t      task_state;      /* +0x24: default 0xffffffff */
  uint32_t      host_iface;      /* +0x28: host/USB storage channel pointer */
  uint32_t      reply_buf[5];    /* +0x2c..+0x3f: 20-byte reply payload */
  uint32_t      cur_msg;         /* +0x40: active dispatched message pointer */
  FatDriveDesc  drive_desc;      /* +0x44..+0x49: 6-byte drive descriptor */
  uint8_t       _pad_0x4a[2];    /* +0x4a..+0x4b */
  uint32_t      vol_w4c;         /* +0x4c: volume info word 0 (default 0xffffffff) */
  uint32_t      vol_w50;         /* +0x50: volume info word 1 (default 0xffffffff) */
  uint32_t      vol_w54;         /* +0x54: volume info word 2 (default 0x8000) */
  uint8_t       vol_flag_58;     /* +0x58: volume info flag byte (default 1) */
  uint8_t       _pad_0x59[3];    /* +0x59..+0x5b */
  uint32_t      vol_w5c;         /* +0x5c: volume info word 4 */
  uint32_t      media_type;      /* +0x60: active DCF media type (0..5, default 0xffffffff) */
} DcfHostHandler;

_Static_assert(offsetof(DcfHostHandler, req_iface) == 0x04, "DcfHostHandler.req_iface");
_Static_assert(offsetof(DcfHostHandler, task_vtable) == 0x18, "DcfHostHandler.task_vtable");
_Static_assert(offsetof(DcfHostHandler, host_iface) == 0x28, "DcfHostHandler.host_iface");
_Static_assert(offsetof(DcfHostHandler, drive_desc) == 0x44, "DcfHostHandler.drive_desc");
_Static_assert(offsetof(DcfHostHandler, vol_flag_58) == 0x58, "DcfHostHandler.vol_flag_58");
_Static_assert(offsetof(DcfHostHandler, media_type) == 0x60, "DcfHostHandler.media_type");
_Static_assert(sizeof(DcfHostHandler) == 0x64, "DcfHostHandler size");

DcfHostHandler *dcf_host_handler_new(DcfHostHandler *self);
void dcf_host_handler_delete(DcfHostHandler *self, uint flags);
bool dcf_host_handler_init(DcfHostHandler *self, uint32_t *iface_ptr);
uint32_t dcf_host_handler_start(DcfHostHandler *self);
DcfHostHandler *dcf_host_handler_stop(DcfHostHandler *self);
void dcf_host_handler_flush(DcfHostHandler *self);
uint32_t dcf_host_handler_dispatch_write(DcfHostHandler *self, uint32_t param_2, int param_3);
void dcf_host_handler_cmd_open(DcfHostHandler *self, uint32_t param_2, uint32_t param_3);
void dcf_host_handler_cmd_close(DcfHostHandler *self, uint32_t param_2, uint32_t param_3);
void dcf_host_handler_cmd_get_drive(DcfHostHandler *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_host_handler_cmd_get_vol(DcfHostHandler *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_host_handler_lock(DcfHostHandler *self);
void dcf_host_handler_unlock(DcfHostHandler *self);
void dcf_host_handler_on_msg(DcfHostHandler *self, uint32_t msg);
uint32_t dcf_host_handler_write_header(DcfHostHandler *self, uint32_t param_2, int param_3);
uint32_t dcf_host_handler_write_chunk(DcfHostHandler *self, uint32_t param_2, int param_3);
uint32_t dcf_host_handler_write_tail(DcfHostHandler *self, uint32_t param_2, int param_3);
void dcf_host_handler_do_open(DcfHostHandler *self);
void dcf_host_handler_do_close(DcfHostHandler *self);
void dcf_host_handler_do_get_drive(DcfHostHandler *self);
void dcf_host_handler_do_get_vol(DcfHostHandler *self);
uint32_t dcf_host_handler_map_media_type(DcfHostHandler *self);
DcfHostHandler *dcf_host_handler_post_write(DcfHostHandler *self, uint32_t param_x1);

#endif /* DCF_HOST_HANDLER_H */
