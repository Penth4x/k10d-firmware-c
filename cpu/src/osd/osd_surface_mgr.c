/* @k10d osd_surface_mgr_get_instance @ 0x10491684
 * name: verified (structural evidence: lazy one-time init at 0x80048fb0; allocates YuvAlpha + Yuv420 pair; returns 0x80048eec)
 * unit: 194_event_queue_manager
 * purpose:
 *   Returns the singleton OsdSurfaceMgr pointer (0x80048eec), lazily initializing it on
 *   first call: allocates a YuvAlpha triple-buffer pair and a Yuv420 triple-buffer pair.
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "osd_triple_buffer.h"
#include "osd_surface_mgr.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t osd_surface_mgr_get_instance(void)
{
  if (_DAT_80048ef4 == 0) {
    _DAT_80048ef4 = 1;
    osd_surface_mgr_alloc_pair((OsdSurfaceMgr *)(uintptr_t)0x80048eec);
    prepend_to_singly_linked_list((void *)(uintptr_t)0x80010478);
  }
  return 0x80048eec;
}

/* @k10d osd_surface_mgr_alloc_pair @ 0x104917a0
 * name: verified (structural evidence: allocates YuvAlpha pair at pair_buf+0, Yuv420 pair at pair_buf+2)
 * unit: 194_event_queue_manager
 * purpose:
 *   Allocates a Yuv420 triple-buffer and a YuvAlpha triple-buffer, storing their handles
 *   in the 8-byte pair buffer (Yuv420 at +0x0, YuvAlpha at +0x4).
 * @end */
OsdSurfaceMgr * osd_surface_mgr_alloc_pair(OsdSurfaceMgr *self)
{
  OsdTripleBufferYuv420 *obj_yuv420;
  OsdTripleBufferYuvAlpha *obj_yuv_alpha;

  if ((self != (OsdSurfaceMgr *)0x0) ||
     (self = (OsdSurfaceMgr *)heap_alloc((void *)8), self != (OsdSurfaceMgr *)0x0)) {
    self->yuv420_buf = 0;
    self->yuv_alpha_buf = 0;
    obj_yuv420 = (OsdTripleBufferYuv420 *)heap_alloc((void *)0x1c);
    if (obj_yuv420 == (OsdTripleBufferYuv420 *)0x0) {
      self->yuv420_buf = 0;
    }
    else {
      osd_triple_buffer_yuv420_new(obj_yuv420);
      self->yuv420_buf = (uint32_t)(uintptr_t)obj_yuv420;
    }
    obj_yuv_alpha = (OsdTripleBufferYuvAlpha *)heap_alloc((void *)0x1c);
    if (obj_yuv_alpha == (OsdTripleBufferYuvAlpha *)0x0) {
      obj_yuv_alpha = (OsdTripleBufferYuvAlpha *)0x0;
    }
    else {
      osd_triple_buffer_yuv_alpha_new(obj_yuv_alpha);
    }
    self->yuv_alpha_buf = (uint32_t)(uintptr_t)obj_yuv_alpha;
  }
  return self;
}

/* @k10d osd_surface_mgr_dispatch @ 0x104916ee
 * name: verified (structural evidence: conditional state-machine dispatch; per-element cleanup; toggle + invalidate)
 * unit: 194_event_queue_manager
 * purpose:
 *   Dispatches an OSD frame update: if arg2 is set, runs the SR state machine or calls
 *   per-plane helpers; toggles both triple-buffers and invalidates both.
 * @end */
void osd_surface_mgr_dispatch(OsdSurfaceMgr *self, int arg2)
{
  uint32_t sram_block;
  int state_result;
  uint32_t channel_a;
  uint32_t channel_b;

  if (arg2 != 0) {
    sram_block = get_or_init_sram_block_1052b6fc();
    state_result = (int)call_single_helper_on_param((void *)sram_block);
    if (state_result == 0) {
      sram_block = get_or_init_sram_block_1052b6fc();
      channel_a = osd_tb_select_channel((OsdTripleBuffer *)(void *)(uintptr_t)self->yuv_alpha_buf);
      channel_b = osd_tb_select_channel((OsdTripleBuffer *)(void *)(uintptr_t)self->yuv420_buf);
      run_sr_state_machine((int *)(sram_block), (uint32_t)(channel_a), (uint32_t)(channel_b));
      goto LAB_10491780;
    }
  }
  sram_block = get_or_init_sram_block_1052b6fc();
  channel_a = osd_tb_select_channel((OsdTripleBuffer *)(void *)(uintptr_t)self->yuv420_buf);
  call_three_helpers_on_struct_1052b9b2((uint32_t *)(sram_block), (uint32_t)(channel_a));
  sram_block = get_or_init_sram_block_1052b6fc();
  channel_b = osd_tb_select_channel((OsdTripleBuffer *)(void *)(uintptr_t)self->yuv_alpha_buf);
  call_three_helpers_on_struct_1052b9e4((int *)(sram_block), (uint32_t)(channel_b));
LAB_10491780:
  osd_tb_toggle_state((OsdTripleBuffer *)(void *)(uintptr_t)self->yuv420_buf);
  osd_tb_toggle_state((OsdTripleBuffer *)(void *)(uintptr_t)self->yuv_alpha_buf);
  osd_surface_mgr_invalidate_both(self);
}

/* @k10d osd_surface_mgr_invalidate_both @ 0x104916b6
 * name: verified (structural evidence: calls vtable slot 2 on both pair elements)
 * unit: 194_event_queue_manager
 * purpose:
 *   Invalidates both triple-buffers in the pair by calling vtable slot 2 on each.
 * @end */
void osd_surface_mgr_invalidate_both(OsdSurfaceMgr *self)
{
  OsdTripleBuffer *obj_a = (OsdTripleBuffer *)(void *)(uintptr_t)self->yuv420_buf;
  OsdTripleBuffer *obj_b = (OsdTripleBuffer *)(void *)(uintptr_t)self->yuv_alpha_buf;

  osd_tb_vcall0(obj_a, 2);
  osd_tb_vcall0(obj_b, 2);
}

/* @k10d osd_tb_free_if_flagged @ 0x10491810
 * name: verified (structural evidence: heap_free under (flags & 1))
 * unit: 194_event_queue_manager
 * purpose:
 *   Frees a heap block if the flag bit is set.
 * @end */
void osd_tb_free_if_flagged(int self, uint flags)
{
  if ((self != 0) && ((flags & 1) != 0)) {
    heap_free((void *)(self));
  }
}
