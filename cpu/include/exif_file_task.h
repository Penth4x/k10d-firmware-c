/* ---------------------------------------------------------------------------
 * exif_file_task.h — ExifFileTask (cls_105b573c, 0x58 B, 15 methods in Unit 204)
 *
 * Asynchronous worker task that dispatches image-file open/read/close requests
 * (events 0x41000 / 0x41001 / 0x41002 + progress 0x41100) across registered
 * format codecs (JPEG, PEF, DNG).
 * --------------------------------------------------------------------------- */
#ifndef EXIF_FILE_TASK_H
#define EXIF_FILE_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>

#define EXIF_FILE_TASK_VTABLE_MAIN     ((const vtbl_entry *)0x105b573c/*ROM*/)
#define EXIF_FILE_TASK_VTABLE_PROGRESS ((const vtbl_entry *)0x105b5774/*ROM*/)
#define EXIF_FILE_TASK_VTABLE_TASK     ((const vtbl_entry *)0x105b578c/*ROM*/)

#define EXIF_EVT_READ_DONE  0x41000u
#define EXIF_EVT_OPEN_DONE  0x41001u
#define EXIF_EVT_CLOSE_DONE 0x41002u
#define EXIF_EVT_PROGRESS   0x41100u

typedef struct ExifFileReq {
  uint32_t  header;     /* +0x00                                             */
  int       op;         /* +0x04: 0=read, 1=open, 2=close                    */
  void     *listener;   /* +0x08: callback object (vtable at +0x00, slot 2)  */
  uint32_t *args;       /* +0x0c: heap array of 1..2 request payload words   */
} ExifFileReq;

typedef struct ExifFileTask {
  const vtbl_entry *vtable;                /* +0x00: base_1059e4e0           */
  const vtbl_entry *progress_vtable;       /* +0x04: base_1059e478           */
  uint32_t          task_head[4];          /* +0x08..+0x17: cls_105a2b50     */
  const vtbl_entry *task_vtable;           /* +0x18: VT_105b578c             */
  uint32_t          task_tail[2];          /* +0x1c..+0x23: cls_105a2b50     */
  void             *codecs[6];             /* +0x24..+0x3b: format codecs    */
  void             *default_codec;         /* +0x3c: cls_105b56ec fallback   */
  uint32_t          status;                /* +0x40: 0=ok,1=err,2=cancel,3=p */
  uint32_t          progress_reserved_44;  /* +0x44                          */
  int               progress_bytes_done;   /* +0x48                          */
  uint32_t          progress_bytes_total;  /* +0x4c                          */
  uint8_t           cancel_flag;           /* +0x50                          */
  uint8_t           _pad_51[3];            /* +0x51..+0x53                   */
  ExifFileReq      *active_req;            /* +0x54                          */
} ExifFileTask;

typedef char _exif_task_size_check[(sizeof(ExifFileTask) == 0x58) ? 1 : -1];
typedef char _exif_task_off_head_check[(offsetof(ExifFileTask, task_head) == 0x08) ? 1 : -1];
typedef char _exif_task_off_tvt_check[(offsetof(ExifFileTask, task_vtable) == 0x18) ? 1 : -1];
typedef char _exif_task_off_codecs_check[(offsetof(ExifFileTask, codecs) == 0x24) ? 1 : -1];
typedef char _exif_task_off_def_check[(offsetof(ExifFileTask, default_codec) == 0x3c) ? 1 : -1];
typedef char _exif_task_off_status_check[(offsetof(ExifFileTask, status) == 0x40) ? 1 : -1];
typedef char _exif_task_off_cancel_check[(offsetof(ExifFileTask, cancel_flag) == 0x50) ? 1 : -1];
typedef char _exif_task_off_req_check[(offsetof(ExifFileTask, active_req) == 0x54) ? 1 : -1];

ExifFileTask *exif_file_task_new(ExifFileTask *self);
void          exif_file_task_delete(ExifFileTask *self, uint flags);
void          exif_file_task_init(ExifFileTask *self);
void          exif_file_task_start(ExifFileTask *self);
void          exif_file_task_stop(ExifFileTask *self);
uint32_t      exif_file_task_on_progress_event(ExifFileTask *self, int event_id, uint32_t bytes);
uint32_t      exif_file_task_set_codec(ExifFileTask *self, int slot, void *codec);
void          exif_file_task_post_read(ExifFileTask *self, void *listener, void *record);
void          exif_file_task_post_open(ExifFileTask *self, void *listener, void *open_req, void *out_handle);
void          exif_file_task_post_close(ExifFileTask *self, void *listener, void *handle);
void          exif_file_task_handle_request(ExifFileTask *self, ExifFileReq *req);
void          exif_file_task_exec_read(ExifFileTask *self);
void          exif_file_task_exec_open(ExifFileTask *self);
void          exif_file_task_exec_close(ExifFileTask *self);
bool          exif_file_task_report_progress(ExifFileTask *self, int bytes_delta);

#endif /* EXIF_FILE_TASK_H */
