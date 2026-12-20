/* ---------------------------------------------------------------------------
 * fat_bpb.c — FatBpb (vtable 0x105aaf60, 0x08 bytes: FAT boot-sector base), 11 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat16_bpb.h"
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
void fat_bpb_new(cls_105aaf60 *param_1,void *param_2)

{
  if ((param_1 != (cls_105aaf60 *)0x0) ||
     (param_1 = (cls_105aaf60 *)heap_alloc((void *)8), param_1 != (cls_105aaf60 *)0x0)) {
    param_1->field_0x4 = 0x105aaf60/*ROM*/;
    param_1->field_0x0 = (uintptr_t)(param_2);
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
void fat_bpb_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 4) = 0x105aaf60/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d fat_bpb_init_defaults @ 0x1047f57e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_bpb_init_defaults(cls_105aaf60 *param_1)

{
  fill_byte_array((void *)param_1->field_0x0,0,0x200);
  fat_bpb_set_jmp_boot((void *)param_1,0x105aaf40/*ROM*/);
  fat_bpb_set_oem_name((void *)param_1,0x105aaf43/*ROM*/);
  fat_bpb_set_media((Fat16Bpb *)(uintptr_t)((void *)param_1), 0xf8);
  *(uint8_t *)((int)param_1->field_0x0 + 0x1fe) = 0x55;
  *(uint8_t *)((int)param_1->field_0x0 + 0x1ff) = 0xaa;
  return;
}

/* @k10d fat_bpb_set_jmp_boot @ 0x1047f5c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_bpb_set_jmp_boot(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *param_1;
  iVar2 = 3;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_2);
  } while (iVar2 != 0);
  return;
}

/* @k10d fat_bpb_set_oem_name @ 0x1047f5d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_bpb_set_oem_name(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *param_1;
  iVar2 = 8;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 3) = *(uint8_t *)(iVar2 + param_2);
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
void fat_bpb_set_bytes_per_sec(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0xb) = (char)param_2;
  *(char *)(*param_1 + 0xc) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_sec_per_clus @ 0x1047f5f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_sec_per_clus(int *param_1,uint8_t param_2)

{
  *(uint8_t *)(*param_1 + 0xd) = param_2;
  return;
}

/* @k10d fat_bpb_set_rsvd_sec_cnt @ 0x1047f5fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_rsvd_sec_cnt(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0xe) = (char)param_2;
  *(char *)(*param_1 + 0xf) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_num_fats @ 0x1047f60c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_num_fats(int *param_1,uint8_t param_2)

{
  *(uint8_t *)(*param_1 + 0x10) = param_2;
  return;
}

/* @k10d fat_bpb_set_root_ent_cnt @ 0x1047f614
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_root_ent_cnt(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0x11) = (char)param_2;
  *(char *)(*param_1 + 0x12) = (char)((uint)param_2 >> 8);
  return;
}

/* @k10d fat_bpb_set_tot_sec @ 0x1047f624
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void fat_bpb_set_tot_sec(int *param_1,uint param_2)

{
  if (param_2 < 0x10000) {
    *(char *)(*param_1 + 0x13) = (char)(param_2 & 0xffff);
    *(char *)(*param_1 + 0x14) = (char)((param_2 & 0xffff) >> 8);
    *(uint8_t *)(*param_1 + 0x20) = 0;
    *(uint8_t *)(*param_1 + 0x21) = 0;
    *(uint8_t *)(*param_1 + 0x22) = 0;
    *(uint8_t *)(*param_1 + 0x23) = 0;
  }
  else {
    *(uint8_t *)(*param_1 + 0x13) = 0;
    *(uint8_t *)(*param_1 + 0x14) = 0;
    *(char *)(*param_1 + 0x20) = (char)param_2;
    *(char *)(*param_1 + 0x21) = (char)(param_2 >> 8);
    *(char *)(*param_1 + 0x22) = (char)(param_2 >> 0x10);
    *(char *)(*param_1 + 0x23) = (char)(param_2 >> 0x18);
  }
  return;
}
