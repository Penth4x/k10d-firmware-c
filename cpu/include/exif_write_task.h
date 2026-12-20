/* ---------------------------------------------------------------------------
 * exif_write_task.h — ExifWriteTask (cls_105b63b0, 0x58 bytes: async EXIF/TIFF packing worker task & DcfReplyBuf dispatcher), 14 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_WRITE_TASK_H
#define EXIF_WRITE_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "dcf_reply_buf.h"
#include "exif_packer_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifWriteTask {
  union { cls_1059e4e0 base_1059e4e0; uint32_t vtable; };           /* +0x00: 0x105b63b0 */
  union { cls_1059e478 base_1059e478; uint32_t vtable_reply; };     /* +0x04: 0x105b63e8 */
  union {
    cls_105a2b50 base_105a2b50;                                     /* +0x08..+0x23: task framework base (vtable @+0x18 = 0x105b6400) */
    struct {
      uint32_t task_hdr[4];                                         /* +0x08..+0x17 */
      uint32_t vtable_task;                                         /* +0x18: 0x105b6400 */
      uint32_t task_tail[2];                                        /* +0x1c..+0x23 */
    };
  };
  void *packers[6];                                                 /* +0x24..+0x3b: [0]=sRGB, [1]=AdobeRGB, [2]=PEF, [3]=DNG, [4]=raw, [5]=unused */
  ExifPackerBase *default_packer;                                   /* +0x3c: fallback ExifPackerBase * */
  DcfReplyBuf reply_buf;                                            /* +0x40..+0x53: 0x14-byte reply buffer */
  void *cur_msg;                                                    /* +0x54: in-flight request message */
} ExifWriteTask;

_Static_assert(sizeof(ExifWriteTask) == 0x58, "ExifWriteTask size");
_Static_assert(offsetof(ExifWriteTask, vtable_task) == 0x18, "vtable_task offset");
_Static_assert(offsetof(ExifWriteTask, packers) == 0x24, "packers offset");
_Static_assert(offsetof(ExifWriteTask, default_packer) == 0x3c, "default_packer offset");
_Static_assert(offsetof(ExifWriteTask, reply_buf) == 0x40, "reply_buf offset");
_Static_assert(offsetof(ExifWriteTask, cur_msg) == 0x54, "cur_msg offset");

ExifWriteTask *exif_write_task_new(ExifWriteTask *self);
void exif_write_task_delete(ExifWriteTask *self, uint flags);
uint32_t exif_write_task_init(ExifWriteTask *self);
void exif_write_task_start(ExifWriteTask *self);
void exif_write_task_stop(ExifWriteTask *self);
uint32_t exif_write_task_noop(void);
uint32_t exif_write_task_register_packer(ExifWriteTask *self, int slot, void *packer);
void exif_write_task_post_capture(ExifWriteTask *self, uint32_t reply_dst, uint32_t req_payload);
void exif_write_task_post_reencode(ExifWriteTask *self, uint32_t reply_dst, void *req_payload);
void exif_write_task_get_hdr_size(ExifWriteTask *self, int slot);
void exif_write_task_on_msg(ExifWriteTask *self, int msg);
void exif_write_task_handle_capture(ExifWriteTask *self);
void exif_write_task_handle_reencode(ExifWriteTask *self);
void *exif_write_task_get_packer(ExifWriteTask *self, int slot);

#endif /* EXIF_WRITE_TASK_H */
