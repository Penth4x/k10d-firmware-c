/* cpu/include/osd_blitter.h — OsdBlitter (cls_105b4094) + OsdBase (cls_105b40c4)
 * Unit 194 Batch 2: real named C structs with compile-time offset/size checks.
 */
#ifndef OSD_BLITTER_H
#define OSD_BLITTER_H

#include "frv_intrinsics.h"
#include "globals.h"

/* OsdBase (cls_105b40c4) — 0x04 bytes, base class for OsdBlitter */
typedef struct OsdBase {
  const vtbl_entry *vtable;   /* +0x00: vtable ptr (0x105b40c4) */
} OsdBase;

_Static_assert(sizeof(OsdBase) == 0x04, "OsdBase must be 4 bytes");

/* OsdBlitter (cls_105b4094) — 0x08 bytes, 2D framebuffer blitter */
typedef struct OsdBlitter {
  const vtbl_entry *vtable;   /* +0x00: vtable ptr (0x105b4094) */
  void *child;                /* +0x04: child object (cls_105b3fbc), heap-allocated 0x38 bytes */
} OsdBlitter;

_Static_assert(sizeof(OsdBlitter) == 0x08, "OsdBlitter must be 8 bytes");
_Static_assert(offsetof(OsdBlitter, vtable) == 0x00, "vtable at +0x00");
_Static_assert(offsetof(OsdBlitter, child) == 0x04, "child at +0x04");

/* --- OsdBlitter methods (cls_105b4094) --- */

void osd_blitter_set_stride(void *disp_ctx);
uint32_t osd_blitter_configure_readout(void *disp_ctx, int mode, int submode);
void osd_blitter_parse_stream(uint32_t param_1, byte *param_2, short param_3, short param_4,
                               uint32_t param_5, uint16_t param_6, uint16_t param_7,
                               uint16_t param_8, uint16_t param_9, byte param_10,
                               uint8_t param_11, uint8_t param_12, uint8_t param_13);
void osd_blitter_fill_2d(uint32_t fb_base, int stride, int rows, int col_offset,
                          uint8_t value, ushort cols);
uint32_t osd_blitter_get_sensor(void);
void osd_blitter_alloc_subobject(OsdBlitter *self, uint32_t arg);
uint32_t osd_blitter_invalidate(OsdBlitter *self);
void osd_blitter_release_child(OsdBlitter *self);
OsdBlitter *osd_blitter_new(OsdBlitter *obj);
void osd_blitter_delete(OsdBlitter *self, uint flags);

/* --- OsdBase methods (cls_105b40c4) --- */

void osd_base_new(OsdBase *obj);
void osd_base_delete(OsdBase *self, uint flags);
void osd_idle_task(void);
uint32_t osd_idle_task_noop(uint32_t param_1);
void expand_2bit_pixel_data(void *dest,void *src,int block_size,int total_size,ushort param_5,ushort param_6,int param_7,ushort param_8,ushort param_9,ushort param_10,ushort param_11,char param_12,char param_13,char param_14);

#endif /* OSD_BLITTER_H */
