/* ExifFileTask (cls_105b573c, 15 methods in Unit 204). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_handle_mgr.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "exif_image_reader_base.h"
#include "dcf_reply_buf.h"
#include "exif_photo_info.h"
#include "exif_file_task.h"

/* @k10d exif_file_task_new @ 0x1049a7fa
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105b573c; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b573c (vtable 0x105b573c, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105b573c; returns param_1
 * @end */
ExifFileTask *exif_file_task_new(ExifFileTask *self)
{
  if ((self != NULL) ||
      (self = (ExifFileTask *)heap_alloc((void *)sizeof(ExifFileTask)), self != NULL)) {
    int i;

    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)&self->vtable));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)&self->progress_vtable));
    rtos_msg_task_new((RtosMsgTask *)self->task_head);
    self->vtable = EXIF_FILE_TASK_VTABLE_MAIN;
    self->progress_vtable = EXIF_FILE_TASK_VTABLE_PROGRESS;
    self->task_vtable = EXIF_FILE_TASK_VTABLE_TASK;
    self->default_codec = NULL;
    dcf_reply_buf_new((DcfReplyBuf *)&self->status);
    self->active_req = NULL;
    for (i = 0; i < 6; i++) {
      self->codecs[i] = NULL;
    }
  }
  return self;
}

/* @k10d exif_file_task_delete @ 0x1049a892
 * name: verified (structural evidence: stores vtable 0x105b573c to *this; heap_free(this) under (param_2 & 1))
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b573c (vtable 0x105b573c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b573c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_file_task_delete(ExifFileTask *self, uint flags)
{
  if (self != NULL) {
    self->vtable = EXIF_FILE_TASK_VTABLE_MAIN;
    self->progress_vtable = EXIF_FILE_TASK_VTABLE_PROGRESS;
    self->task_vtable = EXIF_FILE_TASK_VTABLE_TASK;
    dcf_reply_buf_delete((DcfReplyBuf *)&self->status, 2);
    rtos_msg_task_delete((RtosMsgTask *)self->task_head, 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)&self->progress_vtable), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d exif_file_task_init @ 0x1049a906
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void exif_file_task_init(ExifFileTask *self)
{
  void *codec;
  const vtbl_entry *vt;
  int i;

  rtos_task_alloc_and_create((RtosTask *)self->task_head, 0x14, 0x2000, 4);
  codec = (void *)exif_image_reader_base_new((ExifImageReaderBase *)(uintptr_t)((cls_105b56ec *)0));
  self->default_codec = codec;
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  vt[2].fn((int)codec + (int)vt[2].adj, 0);
  for (i = 0; i < 6; i++) {
    self->codecs[i] = self->default_codec;
  }
}

/* @k10d exif_file_task_start @ 0x1049a974
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void exif_file_task_start(ExifFileTask *self)
{
  const vtbl_entry *vt = *(const vtbl_entry **)((char *)self->default_codec + 0x10);
  vt[3].fn((int)self->default_codec + (int)vt[3].adj, 0);
}

/* @k10d exif_file_task_stop @ 0x1049a994
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void exif_file_task_stop(ExifFileTask *self)
{
  void *codec = self->default_codec;
  const vtbl_entry *vt = *(const vtbl_entry **)((char *)codec + 0x10);

  vt[4].fn((int)codec + (int)vt[4].adj);
  codec = self->default_codec;
  if (codec != NULL) {
    vt = *(const vtbl_entry **)((char *)codec + 0x10);
    vt[1].fn((int)codec + (int)vt[1].adj, 3);
  }
}

/* @k10d exif_file_task_on_progress_event @ 0x1049a9d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_file_task_on_progress_event(ExifFileTask *self, int event_id, uint32_t bytes)
{
  if (event_id == (int)EXIF_EVT_PROGRESS) {
    return (uint32_t)exif_file_task_report_progress(self, (int)bytes);
  }
  return 0;
}

/* @k10d exif_file_task_set_codec @ 0x1049a9ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 204_settings_manager (address-natural: after exif_file_task_on_progress_event 0x1049a9d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_file_task_set_codec(ExifFileTask *self, int slot, void *codec)
{
  self->codecs[slot] = codec;
  return 1;
}

/* @k10d exif_file_task_post_read @ 0x1049a9fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a small struct, initializes its fields with the provided parameters, and
 *   registers it via a helper.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   pooled structure. Writes param_2 to offset 8, sets offset 4 to 0, and stores the
 *   address of param_3 at offset 0xc (via a double dereference). Finally, calls
 *   rtos_msg_task_send with param_1 + 8, likely to enqueue or link the new structure into a
 *   list or queue associated with param_1. The function acts as a constructor or factory
 *   for a data object.
 * @end */
void exif_file_task_post_read(ExifFileTask *self, void *listener, void *record)
{
  ExifFileReq *req = (ExifFileReq *)alloc_dynamic_array_header(0, 1);
  req->listener = listener;
  req->op = 0;
  req->args[0] = (uint32_t)(uintptr_t)record;
  rtos_msg_task_send((RtosMsgTask *)((int)self->task_head), req, 2);
}

/* @k10d exif_file_task_post_open @ 0x1049aa36
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure, initializes its fields with the provided parameters, and
 *   triggers a callback on the caller's object.
 * summary:
 *   Calls alloc_dynamic_array_header(0, 2) to obtain a pointer to a newly allocated or
 *   pooled structure. It writes param_2 to offset 8, sets offset 4 to 1, stores param_3 at
 *   offset 0xc (as a pointer), and writes param_4 to offset 4 of the structure pointed to
 *   by param_3. Finally, it calls rtos_msg_task_send with param_1 + 8, likely to signal
 *   that the new event or object is ready.
 * @end */
void exif_file_task_post_open(ExifFileTask *self, void *listener, void *open_req, void *out_handle)
{
  ExifFileReq *req = (ExifFileReq *)alloc_dynamic_array_header(0, 2);
  req->listener = listener;
  req->op = 1;
  req->args[0] = (uint32_t)(uintptr_t)open_req;
  req->args[1] = (uint32_t)(uintptr_t)out_handle;
  rtos_msg_task_send((RtosMsgTask *)((int)self->task_head), req, 2);
}

/* @k10d exif_file_task_post_close @ 0x1049aa7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a node via alloc_dynamic_array_header, initializes its fields with
 *   parameters, and links it into a structure at param_1+8.
 * summary:
 *   The function calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly
 *   allocated or retrieved structure. It writes param_2 to offset 8, the constant 2 to
 *   offset 4, and the address of param_3 to offset 0xc of this structure. Finally, it calls
 *   rtos_msg_task_send with param_1+8 as an argument, likely to insert or update the node
 *   in a list or queue associated with param_1. The specific subsystem (e.g., event queue,
 *   task control) is not determinable from the provided callees.
 * @end */
void exif_file_task_post_close(ExifFileTask *self, void *listener, void *handle)
{
  ExifFileReq *req = (ExifFileReq *)alloc_dynamic_array_header(0, 1);
  req->listener = listener;
  req->op = 2;
  req->args[0] = (uint32_t)(uintptr_t)handle;
  rtos_msg_task_send((RtosMsgTask *)((int)self->task_head), req, 2);
}

/* @k10d exif_file_task_handle_request @ 0x1049aab6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a mode object, selects a flag based on its type, and dispatches a virtual event
 *   to a handler.
 * summary:
 *   The function writes param_2 to offset 0x54 of the object. It reads a type field from
 *   param_2 (offset 4) and sets a local flag (0x41000-0x41002) while calling one of three
 *   helper functions (exif_file_task_exec_read, exif_file_task_exec_open,
 *   exif_file_task_exec_close). It then retrieves a handler object from param_2+8
 *   and invokes virtual slot 2 with the flag and a pointer to offset 0x40. Finally, it
 *   calls free_object_if_flag_set_1052107a with argument 3 and clears the object field at
 *   0x54.
 * @end */
void exif_file_task_handle_request(ExifFileTask *self, ExifFileReq *req)
{
  uint32_t evt = 0;
  void *listener;
  const vtbl_entry *vt;

  self->active_req = req;
  if (req->op == 0) {
    evt = EXIF_EVT_READ_DONE;
    exif_file_task_exec_read(self);
  } else if (req->op == 1) {
    evt = EXIF_EVT_OPEN_DONE;
    exif_file_task_exec_open(self);
  } else if (req->op == 2) {
    evt = EXIF_EVT_CLOSE_DONE;
    exif_file_task_exec_close(self);
  }
  listener = self->active_req->listener;
  vt = *(const vtbl_entry **)listener;
  vt[2].fn((int)listener + (int)vt[2].adj, evt, &self->status);
  free_object_if_flag_set_1052107a((char *)self->active_req, 3);
  self->active_req = NULL;
}

/* @k10d exif_file_task_exec_read @ 0x1049ab30
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method on a list node and stores the result in a status field.
 * summary:
 *   The function navigates a linked structure via param_1+0x54 to find a node. It calls an
 *   unknown helper dcf_reply_buf_reset, then conditionally calls
 *   exif_image_rec_get_subimage_size. It performs a virtual call (slot 5) on an object
 *   found at param_1+0x24+offset, passing the node as an argument. The return value of this
 *   virtual call determines the value written to param_1+0x40 (0, 1, or 2).
 * @end */
void exif_file_task_exec_read(ExifFileTask *self)
{
  int *read_req = (int *)(uintptr_t)self->active_req->args[0];
  int codec_idx = *(int *)(uintptr_t)(read_req[0] + 4);
  void *codec;
  const vtbl_entry *vt;
  int sub_idx;
  int ok;

  *(void **)self->codecs[codec_idx] = &self->progress_vtable;
  dcf_reply_buf_reset((DcfReplyBuf *)&self->status);
  sub_idx = read_req[1];
  if ((sub_idx != -1) && (sub_idx != -2)) {
    self->progress_bytes_total =
        exif_image_rec_get_subimage_size((ExifImageRecord *)read_req, sub_idx);
  }
  codec = self->codecs[codec_idx];
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  ok = vt[5].fn((int)codec + (int)vt[5].adj, read_req);
  if (ok == 0) {
    self->status = (self->cancel_flag == 0) ? 1u : 2u;
  } else {
    self->status = 0u;
  }
}

/* @k10d exif_file_task_exec_open @ 0x1049abb8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 6 of an object and stores the result in a linked list node.
 * summary:
 *   The function retrieves an object pointer from a structure at param_1+0x24, then invokes
 *   virtual slot 6 (offset 0x34) on that object. The return value is stored in a pointer
 *   field (piVar1) and a status flag at param_1+0x40 is set to 1 if the result is 0, or 0
 *   otherwise. The caller is identified as virtual method slot 6 of class cls_105b573c.
 * @end */
void exif_file_task_exec_open(ExifFileTask *self)
{
  uint32_t *args = self->active_req->args;
  int *out_handle = (int *)(uintptr_t)args[1];
  int codec_idx = *(int *)(uintptr_t)(*(int *)(uintptr_t)args[0] + 4);
  void *codec;
  const vtbl_entry *vt;
  int handle;

  *(void **)self->codecs[codec_idx] = &self->progress_vtable;
  codec = self->codecs[codec_idx];
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  handle = vt[6].fn((int)codec + (int)vt[6].adj, args[0]);
  *out_handle = handle;
  if (handle == 0) {
    self->status = 1u;
  } else {
    *(int *)(uintptr_t)handle = codec_idx;
    self->status = 0u;
  }
}

/* @k10d exif_file_task_exec_close @ 0x1049ac18
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method pointer from an object field and invokes slot 6 with a this-
 *   adjusted pointer.
 * summary:
 *   The function reads a pointer chain from param_1 + 0x54 to locate a vtable-like
 *   structure. It extracts a virtual function pointer at offset 0x3c and a this-adjustment
 *   short at offset 0x38. It calls the virtual method with the adjusted object pointer and
 *   then clears the field at param_1 + 0x40. This is a standard Cfront virtual call idiom
 *   for slot 6 (offset 0x3c / 8 = 6).
 * @end */
void exif_file_task_exec_close(ExifFileTask *self)
{
  uint32_t handle = self->active_req->args[0];
  int codec_idx = *(int *)(uintptr_t)handle;
  void *codec;
  const vtbl_entry *vt;

  *(void **)self->codecs[codec_idx] = &self->progress_vtable;
  codec = self->codecs[codec_idx];
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  vt[7].fn((int)codec + (int)vt[7].adj, handle);
  self->status = 0u;
}

/* @k10d exif_file_task_report_progress @ 0x1049ac60
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a state field to 3, increments a counter, and invokes a virtual method on a linked
 *   object.
 * summary:
 *   The function writes the constant 3 to offset 0x40 of the object in param_1 and adds
 *   param_2 to the value at offset 0x48. It then dereferences a pointer at offset 0x54 to
 *   find a linked object and calls virtual slot 2 (offset 0x14) on it, passing 0x41000 and
 *   a pointer to the state field. Finally, it returns the boolean value stored at offset
 *   0x50.
 * @end */
bool exif_file_task_report_progress(ExifFileTask *self, int bytes_delta)
{
  void *listener = self->active_req->listener;
  const vtbl_entry *vt = *(const vtbl_entry **)listener;

  self->status = 3u;
  self->progress_bytes_done += bytes_delta;
  vt[2].fn((int)listener + (int)vt[2].adj, EXIF_EVT_READ_DONE, &self->status);
  return self->cancel_flag != 0;
}
