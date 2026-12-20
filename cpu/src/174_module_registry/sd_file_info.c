/* ---------------------------------------------------------------------------
 * sd_file_info.c — SdFileInfo (vtable 0x105ab468, 8 functions, Unit 174)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
#include "sd_file_info.h"

/* @k10d sd_file_info_new @ 0x104809a4
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105ab468; returns param_1)
 * unit: 174_module_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab468 (vtable 0x105ab468, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105ab468; returns param_1
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

SdFileInfo *sd_file_info_new(SdFileInfo *self)
{
  uint8_t *pu_tmp;
  uint8_t au_stack[16];

  pu_tmp = au_stack;
  if ((self != NULL) ||
      (self = (SdFileInfo *)heap_alloc((void *)sizeof(SdFileInfo)), self != NULL)) {
    self->vtable = (uint32_t)&DAT_105ab468/*ROM*/;
    self->attr = 0;
    self->file_size = 0;
    pu_tmp[3] = 0;
    pu_tmp[7] = 0;
    pu_tmp[0xb] = 0;
    pu_tmp[0xf] = 0;
    alloc_and_init_small_struct_1045c524(self->mtime, (uint)_DAT_105a5c18/*ROM*/, 1, 1,
                                         pu_tmp[3], pu_tmp[7], pu_tmp[0xb], pu_tmp[0xf]);
    self->name[0] = '\0';
  }
  return self;
}

/* @k10d sd_file_info_delete @ 0x10480a0a
 * name: verified (structural evidence: stores vtable 0x105ab468 to *this; heap_free(this) under (param_2 & 1))
 * unit: 174_module_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab468 (vtable 0x105ab468): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab468 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void sd_file_info_delete(SdFileInfo *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (uint32_t)&DAT_105ab468/*ROM*/;
    free_heap_if_flag_set_1045c56c(self->mtime, 2);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d sd_file_info_set_name @ 0x10480a44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 174_module_registry (unit names are model-proposed)
 * @end */
void sd_file_info_set_name(SdFileInfo *self, char *name)
{
  int idx;
  int rem;

  rem = count_string_bytes(name);
  rem = sdfs_clamp_max(rem, 0xc);
  idx = 0;
  if (0 < rem) {
    rem = rem - 3;
    if (2 < rem) {
      do {
        self->name[idx] = name[idx];
        self->name[idx + 1] = name[idx + 1];
        self->name[idx + 2] = name[idx + 2];
        idx = idx + 3;
        rem = rem - 3;
      } while (-1 < rem);
    }
    for (rem = rem + 2; -1 < rem; rem = rem - 1) {
      self->name[idx] = name[idx];
      idx = idx + 1;
    }
  }
  self->name[idx] = '\0';
  return;
}

/* @k10d sd_file_info_set_mtime @ 0x10480aa2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 174_module_registry (unit names are model-proposed)
 * purpose:
 *   Initializes a struct at param_1+10 by calling six setter functions with the provided
 *   parameters.
 * summary:
 *   The function takes a pointer to a structure and an offset of 10 (20 bytes). It calls a
 *   sequence of six functions (store_second_word through store_clamped_byte_at_offset_7)
 *   passing the offset pointer and various parameters (param_3, param_4, param_5, param_6,
 *   param_7). The callees appear to be field initializers or setters for the structure. No
 *   specific camera subsystem is identifiable from the mechanical pattern alone.
 * @end */
void sd_file_info_set_mtime(SdFileInfo *self, uint32_t year, int month, uint32_t day,
                            byte hour, byte min, byte sec)
{
  uint16_t *ts = self->mtime;

  store_second_word(ts, year);
  set_clamped_byte_field(ts, month);
  clamp_and_store_byte_at_offset3(ts, day, 0);
  store_capped_byte_at_offset(ts, (uint)hour);
  store_clamped_byte_at_offset_6(ts, (uint)min);
  store_clamped_byte_at_offset_7(ts, (uint)sec);
  return;
}

/* @k10d sd_file_info_copy_new @ 0x10480b00
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105ab468; returns param_1)
 * unit: 174_module_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab468 (vtable 0x105ab468, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105ab468; returns param_1
 * @end */
void sd_file_info_copy_new(SdFileInfo *self, SdFileInfo *src)
{
  int idx;
  int chunks;

  if ((self != NULL) ||
      (self = (SdFileInfo *)heap_alloc((void *)sizeof(SdFileInfo)), self != NULL)) {
    self->vtable = (uint32_t)&DAT_105ab468/*ROM*/;
    self->attr = src->attr;
    self->file_size = src->file_size;
    self->mtime[0] = src->mtime[0];
    ((uint8_t *)self->mtime)[2] = ((const uint8_t *)src->mtime)[2];
    ((uint8_t *)self->mtime)[3] = ((const uint8_t *)src->mtime)[3];
    ((uint8_t *)self->mtime)[4] = ((const uint8_t *)src->mtime)[4];
    ((uint8_t *)self->mtime)[5] = ((const uint8_t *)src->mtime)[5];
    ((uint8_t *)self->mtime)[6] = ((const uint8_t *)src->mtime)[6];
    ((uint8_t *)self->mtime)[7] = ((const uint8_t *)src->mtime)[7];
    idx = 0;
    chunks = 3;
    do {
      self->name[idx] = src->name[idx];
      self->name[idx + 1] = src->name[idx + 1];
      self->name[idx + 2] = src->name[idx + 2];
      idx = idx + 3;
      chunks = chunks - 1;
    } while (-1 < chunks);
    self->name[idx] = src->name[idx];
  }
  return;
}

/* @k10d sd_file_info_assign @ 0x10480b8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 174_module_registry (unit names are model-proposed)
 * @end */
SdFileInfo *sd_file_info_assign(SdFileInfo *self, SdFileInfo *src)
{
  int idx;
  int chunks;

  if (self != src) {
    self->attr = src->attr;
    self->file_size = src->file_size;
    copy_eight_bytes_1045c584(self->mtime, (uint16_t *)src->mtime);
    idx = 0;
    chunks = 3;
    do {
      self->name[idx] = src->name[idx];
      self->name[idx + 1] = src->name[idx + 1];
      self->name[idx + 2] = src->name[idx + 2];
      idx = idx + 3;
      chunks = chunks - 1;
    } while (-1 < chunks);
    self->name[idx] = src->name[idx];
  }
  return self;
}

/* @k10d sd_ascii_toupper @ 0x10480be4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 174_module_registry (address-natural: after sd_file_info_assign 0x10480b8c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint sd_ascii_toupper(uint ch)
{
  if ((0x60 < (int)ch) && ((int)ch < 0x7b)) {
    ch = (ch - 0x20) & 0xff;
  }
  return ch;
}

/* @k10d sd_int_min @ 0x10480bf8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 174_module_registry (address-natural: after sd_file_info_assign 0x10480b8c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sd_int_min(int a, int b)
{
  if (b <= a) {
    a = b;
  }
  return a;
}
