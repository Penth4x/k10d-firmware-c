/* ExifFileMgr (cls_105b57ac, 11 methods in Unit 204). */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_param_mgr.h"
#include "capture_param_mgr.h"
#include "exif_gui_font_ops.h"
#include "object_base.h"
#include "rtos_task.h"
#include "exif_mn_tag_factory.h"
#include "exif_tag_parser.h"
#include "jpeg_exif_reader.h"
#include "raw_tiff_reader.h"
#include "tiff_ifd_tag_parser.h"
#include "exif_file_mgr.h"

/* @k10d exif_file_mgr_get_instance @ 0x1049aca6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
ExifFileMgr *exif_file_mgr_get_instance(void)
{
  ExifFileMgr *inst = (ExifFileMgr *)0x80048fb4/*SDRAM*/;
  if (iRam80048fe4 == 0) {
    iRam80048fe4 = 1;
    exif_file_mgr_new(inst);
    prepend_to_singly_linked_list((void *)0x8001054c/*SDRAM*/);
  }
  return inst;
}

/* @k10d exif_file_mgr_init @ 0x1049acd8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes four sub-objects within the target structure and configures a
 *   linked list.
 * summary:
 *   The function allocates four new objects using specific class constructors and stores
 *   their pointers at offsets 0x20, 0x24, 0x28, and 0x2c of the input parameter. It then
 *   initializes internal fields of the first two sub-objects by calling helper functions.
 *   Finally, it allocates a fifth object, stores it at offset 4, and performs a series of
 *   virtual calls and direct function calls to configure the structure's state.
 * @end */
uint32_t exif_file_mgr_init(ExifFileMgr *self)
{
  ExifFileTask *task;
  const vtbl_entry *vt;
  uint32_t ok;

  self->mn_codec_a = makernote_codec_new(NULL);
  self->mn_codec_b = makernote_codec_new(NULL);
  self->mn_visitor = exif_makernote_visitor_new(NULL);
  self->tag_visitor_ext = (void *)exif_ext_tag_visitor_new((ExifExtTagVisitor *)0);
  self->mn_codec_a->tag_table = (void *)(uintptr_t)exif_mn_tag_factory_get_instance();
  self->mn_codec_b->tag_table = (void *)(uintptr_t)(uint32_t)(uintptr_t)exif_std_factory_get_instance();
  exif_file_mgr_init_jpeg_codec(self);
  exif_file_mgr_init_pef_codec(self);
  exif_file_mgr_init_dng_codec(self);
  task = exif_file_task_new(NULL);
  self->task = task;
  vt = task->vtable;
  ok = (uint32_t)vt[2].fn((int)task + (int)vt[2].adj, 0);
  exif_file_task_set_codec(self->task, 0, self->jpeg_codec);
  exif_file_task_set_codec(self->task, 1, self->jpeg_codec);
  exif_file_task_set_codec(self->task, 2, self->pef_codec);
  exif_file_task_set_codec(self->task, 3, self->dng_codec);
  return ok;
}

/* @k10d exif_file_mgr_start @ 0x1049adb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void exif_file_mgr_start(ExifFileMgr *self)
{
  const vtbl_entry *vt;

  vt = *(const vtbl_entry **)((char *)self->jpeg_codec + 0x10);
  vt[3].fn((int)self->jpeg_codec + (int)vt[3].adj, 0);
  vt = *(const vtbl_entry **)((char *)self->pef_codec + 0x10);
  vt[3].fn((int)self->pef_codec + (int)vt[3].adj, 0);
  vt = *(const vtbl_entry **)((char *)self->dng_codec + 0x10);
  vt[3].fn((int)self->dng_codec + (int)vt[3].adj, 0);
  vt = self->task->vtable;
  vt[3].fn((int)self->task + (int)vt[3].adj, 0);
}

/* @k10d exif_file_mgr_stop @ 0x1049ae1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 1 on each non-null member object pointer within the struct to
 *   release resources.
 * summary:
 *   The function iterates through multiple member pointers stored at offsets 0x04, 0x08,
 *   0x0c, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, and 0x2c of the object. For each non-
 *   null pointer, it performs a virtual call to slot 1 (offset 0x0c in the vtable) with an
 *   argument of 3. It also performs virtual calls to slot 4 (offset 0x24) on some members
 *   before the slot 1 calls. This pattern is consistent with a cleanup or destructor-like
 *   routine that releases child objects or resources.
 * @end */
void exif_file_mgr_stop(ExifFileMgr *self)
{
  const vtbl_entry *vt;

  vt = *(const vtbl_entry **)((char *)self->jpeg_codec + 0x10);
  vt[4].fn((int)self->jpeg_codec + (int)vt[4].adj);
  vt = *(const vtbl_entry **)((char *)self->pef_codec + 0x10);
  vt[4].fn((int)self->pef_codec + (int)vt[4].adj);
  vt = *(const vtbl_entry **)((char *)self->dng_codec + 0x10);
  vt[4].fn((int)self->dng_codec + (int)vt[4].adj);
  vt = self->task->vtable;
  vt[4].fn((int)self->task + (int)vt[4].adj);

  if (self->tag_visitor_ext != NULL) {
    vt = *(const vtbl_entry **)self->tag_visitor_ext;
    vt[1].fn((int)self->tag_visitor_ext + (int)vt[1].adj, 3);
  }
  if (self->mn_codec_a != NULL) {
    vt = self->mn_codec_a->vtable;
    vt[1].fn((int)self->mn_codec_a + (int)vt[1].adj, 3);
  }
  if (self->mn_codec_b != NULL) {
    vt = self->mn_codec_b->vtable;
    vt[1].fn((int)self->mn_codec_b + (int)vt[1].adj, 3);
  }
  if (self->mn_visitor != NULL) {
    vt = self->mn_visitor->vtable;
    vt[1].fn((int)self->mn_visitor + (int)vt[1].adj, 3);
  }
  if (self->jpeg_cfg != NULL) {
    vt = *(const vtbl_entry **)((char *)self->jpeg_cfg + 4);
    vt[1].fn((int)self->jpeg_cfg + (int)vt[1].adj, 3);
  }
  if (self->pef_cfg != NULL) {
    vt = *(const vtbl_entry **)((char *)self->pef_cfg + 4);
    vt[1].fn((int)self->pef_cfg + (int)vt[1].adj, 3);
  }
  if (self->dng_cfg != NULL) {
    vt = *(const vtbl_entry **)((char *)self->dng_cfg + 4);
    vt[1].fn((int)self->dng_cfg + (int)vt[1].adj, 3);
  }
  if (self->jpeg_codec != NULL) {
    vt = *(const vtbl_entry **)((char *)self->jpeg_codec + 0x10);
    vt[1].fn((int)self->jpeg_codec + (int)vt[1].adj, 3);
  }
  if (self->pef_codec != NULL) {
    vt = *(const vtbl_entry **)((char *)self->pef_codec + 0x10);
    vt[1].fn((int)self->pef_codec + (int)vt[1].adj, 3);
  }
  if (self->dng_codec != NULL) {
    vt = *(const vtbl_entry **)((char *)self->dng_codec + 0x10);
    vt[1].fn((int)self->dng_codec + (int)vt[1].adj, 3);
  }
  if (self->task != NULL) {
    vt = self->task->vtable;
    vt[1].fn((int)self->task + (int)vt[1].adj, 3);
  }
}

/* @k10d exif_file_mgr_dump_task_stack @ 0x1049afa0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 4 of the object plus 8 to a single callee.
 * summary:
 *   This is virtual slot 5 of cls_105b57ac. It dereferences the pointer at offset 4 of the
 *   object (param_1), adds 8 to it, and passes that result as the sole argument to
 *   rtos_task_start. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */
void exif_file_mgr_dump_task_stack(ExifFileMgr *self)
{
  rtos_task_start((RtosTask *)self->task->task_head);
}

/* @k10d exif_file_mgr_get_task @ 0x1049afb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
ExifFileTask *exif_file_mgr_get_task(ExifFileMgr *self)
{
  if (self->task == NULL) {
    const vtbl_entry *vt = self->vtable;
    if ((vt[2].fn((int)self + (int)vt[2].adj, 0) == 0) ||
        (vt = self->vtable, vt[3].fn((int)self + (int)vt[3].adj, 0) == 0)) {
      return NULL;
    }
    vt = self->vtable;
    vt[5].fn((int)self + (int)vt[5].adj);
  }
  return self->task;
}

/* @k10d exif_file_mgr_init_jpeg_codec @ 0x1049b012
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates two new objects, links them via a shared pointer, copies three fields from
 *   param_1, and invokes a virtual method on the new object.
 * summary:
 *   The function calls jpeg_exif_reader_new and exif_tag_parser_new to create two instances. It
 *   stores the second instance in both param_1+0x14 and the first instance+0x14,
 *   effectively sharing a child object. It copies three 32-bit values from param_1 (offsets
 *   0x20, 0x24, 0x28) into the first instance (offsets 0x1c, 0x18, 0x20). Finally, it calls
 *   virtual slot 2 of the object at first_instance+0x10 with argument 0, and stores the
 *   first instance pointer in param_1+8. The specific camera subsystem role is not
 *   determinable from the generic object manipulation.
 * @end */
void exif_file_mgr_init_jpeg_codec(ExifFileMgr *self)
{
  uint32_t *codec = (uint32_t *)jpeg_exif_reader_new((JpegExifReader *)0);
  void *cfg = (void *)exif_tag_parser_new((ExifTagParser *)0);
  const vtbl_entry *vt;

  self->jpeg_cfg = cfg;
  codec[5] = (uint32_t)(uintptr_t)cfg;
  codec[7] = (uint32_t)(uintptr_t)self->mn_codec_a;
  codec[6] = (uint32_t)(uintptr_t)self->mn_codec_b;
  codec[8] = (uint32_t)(uintptr_t)self->mn_visitor;
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  vt[2].fn((int)codec + (int)vt[2].adj, 0);
  self->jpeg_codec = codec;
}

/* @k10d exif_file_mgr_init_pef_codec @ 0x1049b06c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates two new objects, links them into the parent structure, and copies four
 *   parameters.
 * summary:
 *   Creates an instance of cls_105b5694 and cls_105b5668. Stores the second object at
 *   offset 0x18 of the parent and the first at offset 0xc. Copies four 32-bit values from
 *   offsets 0x20-0x2c of the parent into the first new object at offsets 0x44-0x50.
 *   Finally, invokes virtual slot 2 of the object at offset 0x10 of the first new object.
 * @end */
void exif_file_mgr_init_pef_codec(ExifFileMgr *self)
{
  uint32_t *codec = (uint32_t *)raw_tiff_reader_new((RawTiffReader *)(uintptr_t)((cls_105b5694 *)0));
  void *cfg = (void *)(uintptr_t)tiff_ifd_tag_parser_new((TiffIfdTagParser *)(uintptr_t)((cls_105b5668 *)0));
  const vtbl_entry *vt;

  self->pef_cfg = cfg;
  codec[16] = (uint32_t)(uintptr_t)cfg;
  codec[17] = (uint32_t)(uintptr_t)self->mn_codec_a;
  codec[18] = (uint32_t)(uintptr_t)self->mn_codec_b;
  codec[19] = (uint32_t)(uintptr_t)self->mn_visitor;
  codec[20] = (uint32_t)(uintptr_t)self->tag_visitor_ext;
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  vt[2].fn((int)codec + (int)vt[2].adj, 0);
  self->pef_codec = codec;
}

/* @k10d exif_file_mgr_init_dng_codec @ 0x1049b0d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates two new objects, links them into the target structure, and copies four
 *   fields.
 * summary:
 *   The function calls cls_105d6684_new and cls_105d66dc_new to create two objects. It
 *   stores the second object at offset 0x1c of param_1 and the first at offset 0x10. It
 *   copies four 32-bit values from offsets 0x20-0x2c of param_1 into the first new object
 *   at offsets 0x44-0x50. Finally, it invokes a virtual method (slot 2) on the first new
 *   object with an argument of 0.
 * @end */
void exif_file_mgr_init_dng_codec(ExifFileMgr *self)
{
  uint32_t *codec = (uint32_t *)cls_105d6684_new((cls_105d6684 *)0);
  void *cfg = (void *)(uintptr_t)cls_105d66dc_new((cls_105d66dc *)0);
  const vtbl_entry *vt;

  self->dng_cfg = cfg;
  codec[16] = (uint32_t)(uintptr_t)cfg;
  codec[17] = (uint32_t)(uintptr_t)self->mn_codec_a;
  codec[18] = (uint32_t)(uintptr_t)self->mn_codec_b;
  codec[19] = (uint32_t)(uintptr_t)self->mn_visitor;
  codec[20] = (uint32_t)(uintptr_t)self->tag_visitor_ext;
  vt = *(const vtbl_entry **)((char *)codec + 0x10);
  vt[2].fn((int)codec + (int)vt[2].adj, 0);
  self->dng_codec = codec;
}

/* @k10d exif_file_mgr_new @ 0x1049b134
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105b57ac; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b57ac (vtable 0x105b57ac, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105b57ac; returns param_1
 * @end */
ExifFileMgr *exif_file_mgr_new(ExifFileMgr *self)
{
  if ((self != NULL) ||
      (self = (ExifFileMgr *)heap_alloc((void *)sizeof(ExifFileMgr)), self != NULL)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = EXIF_FILE_MGR_VTABLE;
    self->task = NULL;
    self->jpeg_codec = NULL;
    self->pef_codec = NULL;
    self->dng_codec = NULL;
    self->jpeg_cfg = NULL;
    self->pef_cfg = NULL;
    self->dng_cfg = NULL;
    self->mn_codec_a = NULL;
    self->mn_codec_b = NULL;
    self->mn_visitor = NULL;
    self->tag_visitor_ext = NULL;
  }
  return self;
}

/* @k10d exif_file_mgr_delete @ 0x1049b196
 * name: verified (structural evidence: stores vtable 0x105b57ac to *this; heap_free(this) under (param_2 & 1))
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b57ac (vtable 0x105b57ac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b57ac to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_file_mgr_delete(ExifFileMgr *self, uint flags)
{
  if (self != NULL) {
    self->vtable = EXIF_FILE_MGR_VTABLE;
    object_base_delete((ObjectBase *)(void *)((uint32_t *)&self->vtable), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}
