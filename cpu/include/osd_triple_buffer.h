#ifndef OSD_TRIPLE_BUFFER_H
#define OSD_TRIPLE_BUFFER_H
#include <stdint.h>
#include "frv_intrinsics.h"

/* ── OsdTripleBuffer (cls_105b4104, 0x1c bytes) ────────────────────── */
/* Base triple-buffer: 3 mempool block handles + width/height pair.     */
/* Vtable pointer at +0x18 (points to ROM vtable).                      */

typedef struct OsdTripleBuffer {
  uint32_t buffer_a;        /* +0x00: mempool block handle for plane A   */
  uint32_t buffer_b;        /* +0x04: mempool block handle for plane B   */
  uint32_t buffer_c;        /* +0x08: mempool block handle for plane C   */
  uint32_t active_index;    /* +0x0c: 0/1/2 = which buffer is active     */
  uint32_t size_pair[2];    /* +0x10: [width, height] pair               */
  uint32_t vtable;          /* +0x18: pointer to ROM vtable              */
} OsdTripleBuffer;

_Static_assert(sizeof(OsdTripleBuffer) == 0x1c, "OsdTripleBuffer must be 0x1c bytes");
_Static_assert(offsetof(OsdTripleBuffer, buffer_a) == 0x00, "buffer_a at +0x00");
_Static_assert(offsetof(OsdTripleBuffer, buffer_b) == 0x04, "buffer_b at +0x04");
_Static_assert(offsetof(OsdTripleBuffer, buffer_c) == 0x08, "buffer_c at +0x08");
_Static_assert(offsetof(OsdTripleBuffer, active_index) == 0x0c, "active_index at +0x0c");
_Static_assert(offsetof(OsdTripleBuffer, size_pair) == 0x10, "size_pair at +0x10");
_Static_assert(offsetof(OsdTripleBuffer, vtable) == 0x18, "vtable at +0x18");

/* ── OsdTripleBufferYuvAlpha (cls_105b4130, 0x1c bytes) ────────────── */
/* YUV+Alpha variant: same layout as base, different vtable.            */
/* Allocates w*h*2 bytes per buffer (YUV interleaved + alpha).          */

typedef struct OsdTripleBufferYuvAlpha {
  OsdTripleBuffer base;     /* +0x00..+0x1b: embedded base               */
} OsdTripleBufferYuvAlpha;

_Static_assert(sizeof(OsdTripleBufferYuvAlpha) == 0x1c, "OsdTripleBufferYuvAlpha must be 0x1c bytes");

/* ── OsdTripleBufferYuv420 (cls_105b4160, 0x1c bytes) ──────────────── */
/* YUV420 variant: same layout as base, different vtable.               */
/* Allocates w*h*3/2 bytes per buffer (Y + U/2*V/2).                    */

typedef struct OsdTripleBufferYuv420 {
  OsdTripleBuffer base;     /* +0x00..+0x1b: embedded base               */
} OsdTripleBufferYuv420;

_Static_assert(sizeof(OsdTripleBufferYuv420) == 0x1c, "OsdTripleBufferYuv420 must be 0x1c bytes");

/* ── Vtable linker-symbol macros ───────────────────────────────────── */
#define OSD_VTABLE_TRIPLE_BUFFER      ((uintptr_t)&DAT_105b4104)
#define OSD_VTABLE_YUV_ALPHA          ((uintptr_t)&DAT_105b4130)
#define OSD_VTABLE_YUV420             ((uintptr_t)&DAT_105b4160)

/* ── Vtable dispatch helpers (vtable at +0x18 in OsdTripleBuffer) ──── */
static inline void osd_tb_vcall0(OsdTripleBuffer *self, int slot)
{
  vtbl_entry *vt = (vtbl_entry *)(uintptr_t)(self->vtable);
  vt[slot].fn((int)self + (int)vt[slot].adj);
}

static inline void osd_tb_vcall1(OsdTripleBuffer *self, int slot, int arg0)
{
  vtbl_entry *vt = (vtbl_entry *)(uintptr_t)(self->vtable);
  vt[slot].fn((int)self + (int)vt[slot].adj, arg0);
}

/* ── OsdTripleBuffer methods ───────────────────────────────────────── */
OsdTripleBuffer *osd_triple_buffer_new(OsdTripleBuffer *self);
void osd_triple_buffer_delete(OsdTripleBuffer *self, uint flags);

/* ── OsdTripleBufferYuvAlpha methods ───────────────────────────────── */
OsdTripleBuffer *osd_triple_buffer_yuv_alpha_new(OsdTripleBufferYuvAlpha *self);
void osd_triple_buffer_yuv_alpha_delete(OsdTripleBufferYuvAlpha *self, uint flags);

/* ── OsdTripleBufferYuv420 methods ─────────────────────────────────── */
OsdTripleBuffer *osd_triple_buffer_yuv420_new(OsdTripleBufferYuv420 *self);
void osd_triple_buffer_yuv420_delete(OsdTripleBufferYuv420 *self, uint flags);

/* ── OsdTripleBuffer helpers (free functions operating on the struct) ─ */
uint32_t osd_tb_select_buffer(OsdTripleBuffer *self);
uint32_t osd_tb_select_channel(OsdTripleBuffer *self);
void osd_tb_toggle_state(OsdTripleBuffer *self);

/* ── OsdTripleBuffer vtable slots ───────────────────────────────────── */
uint32_t osd_tb_stub_false(void);
uint32_t osd_tb_stub_true(void);
void osd_tb_yuv_alpha_flush_read(OsdTripleBufferYuvAlpha *self);
void osd_tb_yuv_alpha_flush_active(OsdTripleBufferYuvAlpha *self);
void osd_tb_yuv420_flush_read(OsdTripleBufferYuv420 *self);
void osd_tb_yuv420_flush_active(OsdTripleBufferYuv420 *self);

#endif /* OSD_TRIPLE_BUFFER_H */
