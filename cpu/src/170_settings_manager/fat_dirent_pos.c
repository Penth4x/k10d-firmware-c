/* ---------------------------------------------------------------------------
 * fat_dirent_pos.c — FatDirentPos (4-byte directory position record), 2 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_dirent_pos.h"

/* @k10d fat_dirent_pos_new @ 0x1047e35c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes a 4-byte buffer, heap-allocating it first if the input pointer is NULL.
 * summary:
 *   Takes a pointer to a 4-byte region; if it is NULL it calls heap_alloc(4) and uses the
 *   result. It then writes 0 to the first two bytes and 0 to the last two bytes of the
 *   buffer. Called from two class constructors as an initialization step for a small 4-byte
 *   field.
 * @end */
void fat_dirent_pos_new(FatDirentPos *self)

{
  if ((self != NULL) ||
     (self = (FatDirentPos *)heap_alloc((void *)sizeof(FatDirentPos)), self != NULL)) {
    self->h0 = 0;
    self->b2 = 0;
    self->b3 = 0;
  }
  return;
}

/* @k10d fat_dirent_pos_delete @ 0x1047e380
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_dirent_pos_delete(FatDirentPos *self, uint flags)

{
  if ((self != NULL) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
