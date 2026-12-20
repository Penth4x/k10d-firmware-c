/* ---------------------------------------------------------------------------
 * fat32_bpb.c — Fat32Bpb (vtable 0x105aaf90, 13 functions, Unit 171)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_bpb.h"
#include "fat_codec.h"
#include "fat32_bpb.h"

/* @k10d fat32_bpb_new @ 0x1047f7dc
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aaf90; returns param_1)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaf90 (vtable 0x105aaf90, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aaf90; returns param_1
 * @end */
Fat32Bpb *fat32_bpb_new(Fat32Bpb *self, uint8_t *sector_buf)
{
  if ((self != NULL) ||
      (self = (Fat32Bpb *)heap_alloc((void *)sizeof(Fat32Bpb)), self != NULL)) {
    fat_bpb_new((cls_105aaf60 *)self, (void *)sector_buf);
    self->vtable = 0x105aaf90/*ROM*/;
  }
  return self;
}

/* @k10d fat32_bpb_delete @ 0x1047f810
 * name: verified (structural evidence: stores vtable 0x105aaf90 to *this; heap_free(this) under (param_2 & 1))
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aaf90 (vtable 0x105aaf90): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aaf90 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fat32_bpb_delete(Fat32Bpb *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105aaf90/*ROM*/;
    fat_bpb_init_defaults((cls_105aaf60 *)self);
    fat_bpb_delete((int)(uintptr_t)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d fat32_bpb_init_defaults @ 0x1047f846
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_init_defaults(Fat32Bpb *self)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  fat_bpb_init_defaults((cls_105aaf60 *)self);
  fat32_bpb_set_ext_flags(self,0);
  fat32_bpb_set_fs_ver(self,0,0);
  fat32_bpb_set_root_clus(self,2);
  fat32_bpb_set_fsinfo_sec(self,1);
  fat32_bpb_set_bk_boot_sec(self,6);
  fat32_bpb_set_drv_num(self,0x80);
  fat32_bpb_set_boot_sig(self,0x29);
  fat32_bpb_set_vol_id(self,0);
  fat32_bpb_set_vol_label(self,0x105aaf54/*ROM*/);
  iVar3 = (int)(uintptr_t)self->buf;
  uVar1 = fat_codec_get_instance();
  iVar2 = fat_codec_fs_type_label(uVar1,0x20);
  iVar4 = 8;
  do {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar3 + 0x52) = *(uint8_t *)(iVar4 + iVar2);
  } while (iVar4 != 0);
  return;
}

/* @k10d fat32_bpb_set_fatsz32 @ 0x1047f8b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 171_settings_registry (address-natural: after fat32_bpb_init_defaults 0x1047f846)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat32_bpb_set_fatsz32(Fat32Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x24) = (char)param_2;
  *(char *)(self->buf + 0x25) = (char)((uint)param_2 >> 8);
  *(char *)(self->buf + 0x26) = (char)((uint)param_2 >> 0x10);
  *(char *)(self->buf + 0x27) = (char)((uint)param_2 >> 0x18);
  return;
}

/* @k10d fat32_bpb_set_ext_flags @ 0x1047f8d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_ext_flags(Fat32Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x28) = (char)param_2;
  *(char *)(self->buf + 0x29) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat32_bpb_set_fs_ver @ 0x1047f8e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_fs_ver(Fat32Bpb *self,uint8_t param_2,uint8_t param_3)

{
  self->buf[0x2a] = param_2;
  self->buf[0x2b] = param_3;
  return;
}

/* @k10d fat32_bpb_set_root_clus @ 0x1047f8f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_root_clus(Fat32Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x2c) = (char)param_2;
  *(char *)(self->buf + 0x2d) = (char)((uint)param_2 >> 8);
  *(char *)(self->buf + 0x2e) = (char)((uint)param_2 >> 0x10);
  *(char *)(self->buf + 0x2f) = (char)((uint)param_2 >> 0x18);
  return;
}

/* @k10d fat32_bpb_set_fsinfo_sec @ 0x1047f918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_fsinfo_sec(Fat32Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x30) = (char)param_2;
  *(char *)(self->buf + 0x31) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat32_bpb_set_bk_boot_sec @ 0x1047f928
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_bk_boot_sec(Fat32Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x32) = (char)param_2;
  *(char *)(self->buf + 0x33) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat32_bpb_set_drv_num @ 0x1047f938
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_drv_num(Fat32Bpb *self,uint8_t param_2)

{
  self->buf[0x40] = param_2;
  return;
}

/* @k10d fat32_bpb_set_boot_sig @ 0x1047f940
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_boot_sig(Fat32Bpb *self,uint8_t param_2)

{
  self->buf[0x42] = param_2;
  return;
}

/* @k10d fat32_bpb_set_vol_id @ 0x1047f948
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into a 4-byte field at offset 0x43 of the object pointed to by
 *   the first argument.
 * summary:
 *   The function dereferences param_1 to get an object pointer and stores the four bytes of
 *   param_2 (little-endian) at offsets 0x43 through 0x46 of that object. It has no callees
 *   and no MMIO writes, so it is a plain in-memory struct field update. The caller is a
 *   virtual method slot 2 of class cls_105aaf90, but the specific subsystem role of this
 *   field is not determinable from the pseudocode alone.
 * @end */
void fat32_bpb_set_vol_id(Fat32Bpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x43) = (char)param_2;
  *(char *)(self->buf + 0x44) = (char)((uint)param_2 >> 8);
  *(char *)(self->buf + 0x45) = (char)((uint)param_2 >> 0x10);
  *(char *)(self->buf + 0x46) = (char)((uint)param_2 >> 0x18);
  return;
}

/* @k10d fat32_bpb_set_vol_label @ 0x1047f96c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat32_bpb_set_vol_label(Fat32Bpb *self,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(uintptr_t)self->buf;
  iVar2 = 0xb;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 0x47) = *(uint8_t *)(iVar2 + param_2);
  } while (iVar2 != 0);
  return;
}
