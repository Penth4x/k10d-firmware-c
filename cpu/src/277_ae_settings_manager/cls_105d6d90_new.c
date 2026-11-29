/* @k10d cls_105d6d90_new @ 0x1051d6aa
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x105d6d90; returns param_1)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6d90 (vtable 0x105d6d90, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x105d6d90; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105d6d90_new(cls_105d6d90 *self)

{
  int remaining_pairs;
  int byte_off;

  if ((self != (cls_105d6d90 *)0x0) ||
     (self = (cls_105d6d90 *)heap_alloc((void *)0x70), self != (cls_105d6d90 *)0x0)) {
    self->field_0x6c = (uintptr_t)(&DAT_105d6d90/*ROM*/);
    self->field_0x68 = 0xffff;
    self->field_0x6a = 0xff;
    remaining_pairs = 0xc;
    byte_off = 0;
    do {
      *(uint32_t *)((int)self + byte_off) = 0;
      *(uint32_t *)((int)self + byte_off + 4) = 0;
      remaining_pairs = remaining_pairs + -1;
      byte_off = byte_off + 8;
    } while (-1 < remaining_pairs);
    self->field_0x64 = 0xfffffffe;
  }
  return;
}
