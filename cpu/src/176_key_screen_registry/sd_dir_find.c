/* ---------------------------------------------------------------------------
 * sd_dir_find.c — SdDirFind (0x0c-byte SD directory search cursor & 8.3 wildcard pattern helper), 3 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_file_info.h"
#include "sd_dir_find.h"

/* @k10d sd_dir_find_new @ 0x104815e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void sd_dir_find_new(SdDirFind *self)

{
  if ((self != (SdDirFind *)0x0) ||
     (self = (SdDirFind *)heap_alloc((void *)0xc), self != (SdDirFind *)0x0)) {
    self->flags = 0;
    self->dir_handle = 0;
    *(uint32_t *)self->pattern = 0;
  }
  return;
}

/* @k10d sd_dir_find_delete @ 0x10481604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void sd_dir_find_delete(SdDirFind *self, uint flags)

{
  if ((self != (SdDirFind *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d sd_dir_find_set_pattern @ 0x1048163c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t sd_dir_find_set_pattern(SdDirFind *self, char *pattern)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t uVar3;
  int iVar4;
  
  iVar1 = count_string_bytes(pattern);
  if (iVar1 < 0xd) {
    iVar1 = count_string_bytes(pattern);
    iVar1 = sd_int_min((int)(iVar1), (int)(0xc));
    iVar4 = 0;
    if (0 < iVar1) {
      iVar1 = iVar1 + -3;
      if (2 < iVar1) {
        do {
          uVar3 = sd_ascii_toupper((uint)(pattern[iVar4]));
          self->pattern[iVar4] = uVar3;
          uVar3 = sd_ascii_toupper((uint)(pattern[iVar4 + 1]));
          self->pattern[iVar4 + 1] = uVar3;
          uVar3 = sd_ascii_toupper((uint)(pattern[iVar4 + 2]));
          self->pattern[iVar4 + 2] = uVar3;
          iVar1 = iVar1 + -3;
          iVar4 = iVar4 + 3;
        } while (-1 < iVar1);
      }
      for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
        uVar3 = sd_ascii_toupper((uint)(pattern[iVar4]));
        self->pattern[iVar4] = uVar3;
        iVar4 = iVar4 + 1;
      }
    }
    self->pattern[iVar4] = 0;
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
