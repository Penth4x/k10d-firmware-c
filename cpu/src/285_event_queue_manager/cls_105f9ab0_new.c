/* @k10d cls_105f9ab0_new @ 0x1052b334
 * name: verified (structural evidence: heap_alloc(0x418) when NULL; stores vtable 0x105f9ab0; returns param_1)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9ab0 (vtable 0x105f9ab0, 0x418 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x418) when NULL; stores vtable 0x105f9ab0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105f9ab0_new(cls_105f9ab0 *self)

{
  int idx;
  uint32_t *entry;
  int byte_stride;
  int word_stride;

  if ((self != (cls_105f9ab0 *)0x0) ||
     (self = (cls_105f9ab0 *)heap_alloc((void *)0x418), self != (cls_105f9ab0 *)0x0)) {
    self->field_0x414 = (uintptr_t)(&DAT_105f9ab0/*ROM*/);
    self->field_0x0 = 0;
    self->field_0x16c = 0;
    self->field_0x224 = 0;
    self->field_0x410 = 0;

    /* 15-iteration init of 0x18-byte entries starting at offset 0x4 */
    idx = 0;
    byte_stride = 0;
    word_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x4 + byte_stride);
      *(uint8_t *)(entry + 1) = 0;
      *entry = 0xffff;
      *(uint8_t *)((int)entry + idx + 0x14) = 0;
      *(uint32_t *)((int)entry + word_stride + 8) = 0xffff;
      *(uint8_t *)((int)entry + idx + 0x14) = 0;
      *(uint32_t *)((int)entry + word_stride + 8) = 0xffff;
      *(uint8_t *)((int)entry + idx + 0x14) = 0;
      *(uint32_t *)((int)entry + word_stride + 8) = 0xffff;
      idx = idx + 1;
      byte_stride = byte_stride + 0x18;
      word_stride = word_stride + 4;
    } while (idx < 0xf);

    /* 3-iteration init of 5x 12-byte records at offsets 0x170..0x1a0 */
    idx = 2;
    byte_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x170 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x17c + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x188 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x194 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x1a0 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry[2] = 0;
      idx = idx + -1;
      byte_stride = byte_stride + 0x3c;
    } while (-1 < idx);

    /* 3-iteration init of 5x 8-byte records at offsets 0x228..0x248 */
    idx = 2;
    byte_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x228 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x230 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x238 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x240 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x248 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      idx = idx + -1;
      byte_stride = byte_stride + 0x28;
    } while (-1 < idx);

    /* 23-iteration init of 2x 8-byte records at offsets 0x2a0, 0x2a8 */
    idx = 0x16;
    byte_stride = 0;
    do {
      entry = (uint32_t *)((uint8_t *)&self->field_0x2a0 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      entry = (uint32_t *)((uint8_t *)&self->field_0x2a8 + byte_stride);
      *entry = 0xffff;
      entry[1] = 0;
      idx = idx + -1;
      byte_stride = byte_stride + 0x10;
    } while (-1 < idx);
  }
  return;
}
