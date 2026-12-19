/* @k10d osd_triple_buffer_new @ 0x10491554
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b4104; returns self)
 * unit: 194_event_queue_manager
 * purpose:
 *   Constructor of OsdTripleBuffer (vtable 0x105b4104, 0x1c bytes): heap-allocates the
 *   object when self is NULL, zeroes all fields, stores the vtable pointer, returns self.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_triple_buffer.h"

OsdTripleBuffer * osd_triple_buffer_new(OsdTripleBuffer *self)
{
  if ((self != (OsdTripleBuffer *)0x0) ||
     (self = (OsdTripleBuffer *)heap_alloc((void *)0x1c), self != (OsdTripleBuffer *)0x0)) {
    self->vtable = OSD_VTABLE_TRIPLE_BUFFER;
    self->buffer_a = 0;
    self->buffer_b = 0;
    self->buffer_c = 0;
    self->active_index = 0;
    alloc_and_zero_two_words_1045c3bc((uint32_t *)&self->size_pair);
  }
  return self;
}

/* @k10d osd_triple_buffer_delete @ 0x1049159e
 * name: verified (structural evidence: stores vtable 0x105b4104 to *this; heap_free(this) under (flags & 1))
 * unit: 194_event_queue_manager
 * purpose:
 *   Deleting destructor of OsdTripleBuffer: resets the vtable, releases all 3 mempool
 *   block handles, frees the height pair, and frees the object when flags&1.
 * @end */
void osd_triple_buffer_delete(OsdTripleBuffer *self, uint flags)
{
  void *heap_desc;

  if (self != (OsdTripleBuffer *)0x0) {
    self->vtable = OSD_VTABLE_TRIPLE_BUFFER;
    heap_desc = (void *)get_system_heap();
    mempool_release_block(heap_desc, (char *)self->buffer_a);
    heap_desc = (void *)get_system_heap();
    mempool_release_block(heap_desc, (char *)self->buffer_b);
    heap_desc = (void *)get_system_heap();
    mempool_release_block(heap_desc, (char *)self->buffer_c);
    free_heap_if_flagged_1045c402((uint32_t *)&self->size_pair, 2);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d osd_triple_buffer_yuv_alpha_new @ 0x10491828
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b4130; allocates w*h*2 per buffer)
 * unit: 194_event_queue_manager
 * purpose:
 *   Constructor of OsdTripleBufferYuvAlpha (vtable 0x105b4130, 0x1c bytes): calls the
 *   base constructor, overwrites the vtable, reads width/height from SRAM config, and
 *   allocates 3 mempool blocks of w*h*2 bytes each (YUV interleaved + alpha).
 * @end */
OsdTripleBuffer * osd_triple_buffer_yuv_alpha_new(OsdTripleBufferYuvAlpha *self)
{
  uint32_t *sram_cfg;
  void     *heap_desc;
  uint8_t   id_scratch[16];

  if ((self != (OsdTripleBufferYuvAlpha *)0x0) ||
     (self = (OsdTripleBufferYuvAlpha *)heap_alloc((void *)0x1c), self != (OsdTripleBufferYuvAlpha *)0x0)) {
    osd_triple_buffer_new(&self->base);
    self->base.vtable = OSD_VTABLE_YUV_ALPHA;
    sram_cfg = (uint32_t *)get_or_init_sram_block_1052b6fc();
    init_object_with_two_ids_1052b824(id_scratch, sram_cfg);
    self->base.size_pair[0] = *(uint32_t *)(id_scratch + 0);
    self->base.size_pair[1] = *(uint32_t *)(id_scratch + 4);
    free_heap_if_flagged_1045c402(id_scratch, 2);
    heap_desc = (void *)get_system_heap();
    self->base.buffer_a = mempool_get_block(heap_desc, (void *)(return_first_word_1045c514(&self->base.size_pair) * read_struct_field_at_offset_4(&self->base.size_pair) * 2), 0);
    heap_desc = (void *)get_system_heap();
    self->base.buffer_b = mempool_get_block(heap_desc, (void *)(return_first_word_1045c514(&self->base.size_pair) * read_struct_field_at_offset_4(&self->base.size_pair) * 2), 0);
    heap_desc = (void *)get_system_heap();
    self->base.buffer_c = mempool_get_block(heap_desc, (void *)(return_first_word_1045c514(&self->base.size_pair) * read_struct_field_at_offset_4(&self->base.size_pair) * 2), 0);
  }
  return &self->base;
}

/* @k10d osd_triple_buffer_yuv_alpha_delete @ 0x10491938
 * name: verified (structural evidence: stores vtable 0x105b4130 to *this; calls base delete; heap_free under (flags & 1))
 * unit: 194_event_queue_manager
 * purpose:
 *   Deleting destructor of OsdTripleBufferYuvAlpha: resets the vtable, calls the base
 *   destructor with flags=0, then frees the object when flags&1.
 * @end */
void osd_triple_buffer_yuv_alpha_delete(OsdTripleBufferYuvAlpha *self, uint flags)
{
  if (self != (OsdTripleBufferYuvAlpha *)0x0) {
    self->base.vtable = OSD_VTABLE_YUV_ALPHA;
    osd_triple_buffer_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d osd_triple_buffer_yuv420_new @ 0x104919d0
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b4160; allocates w*h*3/2 per buffer)
 * unit: 194_event_queue_manager
 * purpose:
 *   Constructor of OsdTripleBufferYuv420 (vtable 0x105b4160, 0x1c bytes): calls the base
 *   constructor, overwrites the vtable, reads width/height from SRAM config, and allocates
 *   3 mempool blocks of w*h*3/2 bytes each (Y + U/2*V/2).
 * @end */
OsdTripleBuffer * osd_triple_buffer_yuv420_new(OsdTripleBufferYuv420 *self)
{
  uint32_t *cfg_block;
  void *heap_desc;
  uint8_t cfg_buf[16];

  if ((self != (OsdTripleBufferYuv420 *)0x0) ||
     (self = (OsdTripleBufferYuv420 *)heap_alloc((void *)0x1c), self != (OsdTripleBufferYuv420 *)0x0)) {
    osd_triple_buffer_new(&self->base);
    self->base.vtable = OSD_VTABLE_YUV420;
    cfg_block = (uint32_t *)get_or_init_sram_block_1052b6fc();
    init_object_with_two_ids_1052b824(cfg_buf, cfg_block);
    self->base.size_pair[0] = *(uint32_t *)(cfg_buf + 0);
    self->base.size_pair[1] = *(uint32_t *)(cfg_buf + 4);
    free_heap_if_flagged_1045c402(cfg_buf, 2);
    heap_desc = (void *)get_system_heap();
    self->base.buffer_a = mempool_get_block(heap_desc, (void *)((uint)(return_first_word_1045c514(&self->base.size_pair) * read_struct_field_at_offset_4(&self->base.size_pair) * 3) >> 1), 0);
    heap_desc = (void *)get_system_heap();
    self->base.buffer_b = mempool_get_block(heap_desc, (void *)((uint)(return_first_word_1045c514(&self->base.size_pair) * read_struct_field_at_offset_4(&self->base.size_pair) * 3) >> 1), 0);
    heap_desc = (void *)get_system_heap();
    self->base.buffer_c = mempool_get_block(heap_desc, (void *)((uint)(return_first_word_1045c514(&self->base.size_pair) * read_struct_field_at_offset_4(&self->base.size_pair) * 3) >> 1), 0);
  }
  return &self->base;
}

/* @k10d osd_triple_buffer_yuv420_delete @ 0x10491aee
 * name: verified (structural evidence: stores vtable 0x105b4160 to *this; calls base delete; heap_free under (flags & 1))
 * unit: 194_event_queue_manager
 * purpose:
 *   Deleting destructor of OsdTripleBufferYuv420: resets the vtable, calls the base
 *   destructor with flags=0, then frees the object when flags&1.
 * @end */
void osd_triple_buffer_yuv420_delete(OsdTripleBufferYuv420 *self, uint flags)
{
  if (self != (OsdTripleBufferYuv420 *)0x0) {
    self->base.vtable = OSD_VTABLE_YUV420;
    osd_triple_buffer_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d osd_tb_select_buffer @ 0x10491612
 * name: verified (structural evidence: reads active_index at +0xc, returns buffer_a/b/c based on index)
 * unit: 194_event_queue_manager
 * purpose:
 *   Returns the mempool block handle for the currently active buffer (index 0/1/2).
 * @end */
uint32_t osd_tb_select_buffer(OsdTripleBuffer *self)
{
  uint32_t idx = self->active_index;
  if (idx == 0) return self->buffer_a;
  if (idx == 1) return self->buffer_b;
  if (idx == 2) return self->buffer_c;
  return 0;
}

/* @k10d osd_tb_select_channel @ 0x10491638
 * name: verified (structural evidence: reads active_index at +0xc, returns buffer_b/c/a based on index — rotated)
 * unit: 194_event_queue_manager
 * purpose:
 *   Returns the mempool block handle for the channel to read (rotated order: b, c, a).
 * @end */
uint32_t osd_tb_select_channel(OsdTripleBuffer *self)
{
  uint32_t idx = self->active_index;
  if (idx == 0) return self->buffer_b;
  if (idx == 1) return self->buffer_c;
  if (idx == 2) return self->buffer_a;
  return 0;
}

/* @k10d osd_tb_toggle_state @ 0x1049165e
 * name: verified (structural evidence: cycles active_index 0->1->2->0 at +0xc)
 * unit: 194_event_queue_manager
 * purpose:
 *   Advances the active buffer index (0→1→2→0) to switch to the next triple-buffer plane.
 * @end */
void osd_tb_toggle_state(OsdTripleBuffer *self)
{
  uint32_t cur = self->active_index;
  if (cur == 0) {
    self->active_index = 1;
  } else if (cur == 1) {
    self->active_index = 2;
  } else if (cur == 2) {
    self->active_index = 0;
  }
}
