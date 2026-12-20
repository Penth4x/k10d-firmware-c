/* ---------------------------------------------------------------------------
 * fat_bpb.c — FatBpb (vtable 0x105aaf60, 0x08 bytes: FAT boot-sector base), 11 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_bpb.h"

/* @k10d fat_bpb_new @ 0x1047f532
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aaf60; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaf60 (vtable 0x105aaf60, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aaf60; returns param_1
 * @end */
void fat_bpb_new(FatBpb *self, uint8_t *sector_buf)

{
  if ((self != NULL) ||
     (self = (FatBpb *)heap_alloc((void *)sizeof(FatBpb)), self != NULL)) {
    self->vtable = 0x105aaf60/*ROM*/;
    self->buf = sector_buf;
  }
  return;
}

/* @k10d fat_bpb_delete @ 0x1047f55c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for cls_105aaf60: resets the vtable pointer and frees the object if
 *   the heap flag is set.
 * summary:
 *   Sets the object's vtable pointer (offset 4) to 0x105aaf60 to mark it as destroyed. If
 *   param_2 has bit 0 set, calls heap_free to release the object. This is virtual slot 1 of
 *   cls_105aaf60, matching the standard C++ deleting destructor pattern seen in sibling
 *   classes.
 * @end */
void fat_bpb_delete(FatBpb *self, uint flags)

{
  if ((self != NULL) && (self->vtable = 0x105aaf60/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d fat_bpb_init_defaults @ 0x1047f57e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_bpb_init_defaults(FatBpb *self)

{
  fill_byte_array(self->buf,0,0x200);
  fat_bpb_set_jmp_boot(self,0x105aaf40/*ROM*/);
  fat_bpb_set_oem_name(self,0x105aaf43/*ROM*/);
  fat_bpb_set_media(self, 0xf8);
  self->buf[0x1fe] = 0x55;
  self->buf[0x1ff] = 0xaa;
  return;
}

/* @k10d fat_bpb_set_jmp_boot @ 0x1047f5c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_bpb_set_jmp_boot(FatBpb *self,int src)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(uintptr_t)self->buf;
  iVar2 = 3;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + src);
  } while (iVar2 != 0);
  return;
}

/* @k10d fat_bpb_set_oem_name @ 0x1047f5d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_bpb_set_oem_name(FatBpb *self,int src)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(uintptr_t)self->buf;
  iVar2 = 8;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 3) = *(uint8_t *)(iVar2 + src);
  } while (iVar2 != 0);
  return;
}

/* @k10d fat_bpb_set_bytes_per_sec @ 0x1047f5e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_bytes_per_sec(FatBpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0xb) = (char)param_2;
  *(char *)(self->buf + 0xc) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_sec_per_clus @ 0x1047f5f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_sec_per_clus(FatBpb *self,uint8_t param_2)

{
  *(uint8_t *)(self->buf + 0xd) = param_2;
  return;
}

/* @k10d fat_bpb_set_rsvd_sec_cnt @ 0x1047f5fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_rsvd_sec_cnt(FatBpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0xe) = (char)param_2;
  *(char *)(self->buf + 0xf) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_num_fats @ 0x1047f60c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_num_fats(FatBpb *self,uint8_t param_2)

{
  *(uint8_t *)(self->buf + 0x10) = param_2;
  return;
}

/* @k10d fat_bpb_set_root_ent_cnt @ 0x1047f614
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_root_ent_cnt(FatBpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x11) = (char)param_2;
  *(char *)(self->buf + 0x12) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_tot_sec @ 0x1047f624
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_tot_sec(FatBpb *self,uint param_2)

{
  if (param_2 < 0x10000) {
    *(char *)(self->buf + 0x13) = (char)(param_2 & 0xffff);
    *(char *)(self->buf + 0x14) = (char)((param_2 & 0xffff) >> 8);
    *(uint8_t *)(self->buf + 0x20) = 0;
    *(uint8_t *)(self->buf + 0x21) = 0;
    *(uint8_t *)(self->buf + 0x22) = 0;
    *(uint8_t *)(self->buf + 0x23) = 0;
  }
  else {
    *(uint8_t *)(self->buf + 0x13) = 0;
    *(uint8_t *)(self->buf + 0x14) = 0;
    *(char *)(self->buf + 0x20) = (char)param_2;
    *(char *)(self->buf + 0x21) = (char)(param_2 >> 8);
    *(char *)(self->buf + 0x22) = (char)(param_2 >> 0x10);
    *(char *)(self->buf + 0x23) = (char)(param_2 >> 0x18);
  }
  return;
}

/* @k10d fat_bpb_set_media @ 0x1047f688
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
void fat_bpb_set_media(FatBpb *self,uint8_t param_2)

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
void fat_bpb_set_fatsz16(FatBpb *self,uint32_t param_2)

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
void fat_bpb_set_sec_per_trk(FatBpb *self,uint32_t param_2)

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
void fat_bpb_set_num_heads(FatBpb *self,uint32_t param_2)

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
void fat_bpb_set_hidden_sec(FatBpb *self,uint32_t param_2)

{
  *(char *)(self->buf + 0x1c) = (char)param_2;
  *(char *)(self->buf + 0x1d) = (char)((uint)param_2 >> 8);
  *(char *)(self->buf + 0x1e) = (char)((uint)param_2 >> 0x10);
  *(char *)(self->buf + 0x1f) = (char)((uint)param_2 >> 0x18);
  return;
}
