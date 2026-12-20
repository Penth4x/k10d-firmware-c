/* ---------------------------------------------------------------------------
 * fat16_bpb.c — Fat16Bpb (vtable 0x105aaf78, 13 functions, Unit 171)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_bpb.h"
#include "fat_codec.h"
#include "fat16_bpb.h"

/* @k10d fat_bpb_set_media @ 0x1047f688
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat_bpb_set_media(Fat16Bpb *self,uint8_t param_2)

{
  self->buf[0x15] = param_2;
  return;
}

/* @k10d fat_bpb_set_fatsz16 @ 0x1047f690
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 171_settings_registry (address-natural: after fat_bpb_set_media 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_fatsz16(Fat16Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x16) = (char)param_2;
  *(char *)(self->buf + 0x17) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_sec_per_trk @ 0x1047f6a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 171_settings_registry (address-natural: after fat_bpb_set_media 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_sec_per_trk(Fat16Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x18) = (char)param_2;
  *(char *)(self->buf + 0x19) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_num_heads @ 0x1047f6b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 171_settings_registry (address-natural: after fat_bpb_set_media 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_num_heads(Fat16Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x1a) = (char)param_2;
  *(char *)(self->buf + 0x1b) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_hidden_sec @ 0x1047f6c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 171_settings_registry (address-natural: after fat_bpb_set_media 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_hidden_sec(Fat16Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x1c) = (char)param_2;
  *(char *)(self->buf + 0x1d) = (char)((uint)param_2 >> 8);
  *(char *)(self->buf + 0x1e) = (char)((uint)param_2 >> 0x10);
  *(char *)(self->buf + 0x1f) = (char)((uint)param_2 >> 0x18);
  return;
}

/* @k10d fat16_bpb_new @ 0x1047f6e4
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aaf78; returns param_1)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaf78 (vtable 0x105aaf78, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aaf78; returns param_1
 * @end */
Fat16Bpb *fat16_bpb_new(Fat16Bpb *self, uint8_t *sector_buf)
{
  if ((self != NULL) ||
      (self = (Fat16Bpb *)heap_alloc((void *)sizeof(Fat16Bpb)), self != NULL)) {
    fat_bpb_new((cls_105aaf60 *)self, (void *)sector_buf);
    self->vtable = 0x105aaf78/*ROM*/;
  }
  return self;
}

/* @k10d fat16_bpb_delete @ 0x1047f718
 * name: verified (structural evidence: stores vtable 0x105aaf78 to *this; heap_free(this) under (param_2 & 1))
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aaf78 (vtable 0x105aaf78): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aaf78 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fat16_bpb_delete(Fat16Bpb *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105aaf78/*ROM*/;
    fat_bpb_delete((int)(uintptr_t)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d fat16_bpb_init_defaults @ 0x1047f74a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Initializes the derived object by calling the base class initializer and setting four
 *   member fields.
 * summary:
 *   This function is virtual slot 2 of cls_105aaf78. It first calls the base class virtual
 *   slot 2 (fat_bpb_init_defaults) to perform base-class initialization. It then calls
 *   four helper functions (fat16_bpb_set_drv_num, fat16_bpb_set_boot_sig,
 *   fat16_bpb_set_vol_id, fat16_bpb_set_vol_label) passing the object
 *   pointer and specific constants (0x80, 0x29, 0, 0x105aaf54) to configure its state. The
 *   callees are not named, so the specific subsystem role is not determinable.
 * @end */
void fat16_bpb_init_defaults(Fat16Bpb *self)

{
  fat_bpb_init_defaults((cls_105aaf60 *)self);
  fat16_bpb_set_drv_num(self,0x80);
  fat16_bpb_set_boot_sig(self,0x29);
  fat16_bpb_set_vol_id(self,0);
  fat16_bpb_set_vol_label(self,0x105aaf54/*ROM*/);
  return;
}

/* @k10d fat16_bpb_set_drv_num @ 0x1047f774
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the byte at offset 0x24 of the object pointed to by the
 *   first argument.
 * summary:
 *   The function dereferences the first pointer parameter and stores the second parameter
 *   into the memory location at offset 0x24 relative to that base address. It is called as
 *   virtual method slot 2 of class cls_105aaf78. No other side effects or callees are
 *   present.
 * @end */
void fat16_bpb_set_drv_num(Fat16Bpb *self,uint8_t param_2)

{
  self->buf[0x24] = param_2;
  return;
}

/* @k10d fat16_bpb_set_boot_sig @ 0x1047f77c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat16_bpb_set_boot_sig(Fat16Bpb *self,uint8_t param_2)

{
  self->buf[0x26] = param_2;
  return;
}

/* @k10d fat16_bpb_set_vol_id @ 0x1047f784
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat16_bpb_set_vol_id(Fat16Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x27) = (char)param_2;
  *(char *)(self->buf + 0x28) = (char)((uint)param_2 >> 8);
  *(char *)(self->buf + 0x29) = (char)((uint)param_2 >> 0x10);
  *(char *)(self->buf + 0x2a) = (char)((uint)param_2 >> 0x18);
  return;
}

/* @k10d fat16_bpb_set_vol_label @ 0x1047f7a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat16_bpb_set_vol_label(Fat16Bpb *self,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(uintptr_t)self->buf;
  iVar2 = 0xb;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 0x2b) = *(uint8_t *)(iVar2 + param_2);
  } while (iVar2 != 0);
  return;
}

/* @k10d fat16_bpb_set_fs_type @ 0x1047f7ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat16_bpb_set_fs_type(Fat16Bpb *self,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = (int)(uintptr_t)self->buf;
  uVar1 = fat_codec_get_instance();
  iVar2 = fat_codec_fs_type_label(uVar1,param_2);
  iVar4 = 8;
  do {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar3 + 0x36) = *(uint8_t *)(iVar4 + iVar2);
  } while (iVar4 != 0);
  return;
}
