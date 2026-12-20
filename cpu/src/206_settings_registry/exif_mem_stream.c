#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_mem_stream.h"

/* @k10d cls_105b68e8_new @ 0x104a7420
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105b68e8; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b68e8 (vtable 0x105b68e8, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105b68e8; returns param_1
 * @end */
cls_105b99ec * exif_mem_stream_new(cls_105b68e8 *param_1)

{
  if ((param_1 != (cls_105b68e8 *)0x0) ||
     (param_1 = (cls_105b68e8 *)heap_alloc((void *)0x14), (cls_105b99ec *)param_1 != (cls_105b99ec *)0x0)) {
    cls_105b99ec_new((cls_105b99ec *)param_1);
    ((cls_105b99ec *)param_1)->field_0x0 = 0x105b68e8/*ROM*/;
    *(uint32_t *)((uint8_t *)param_1 + 0x4) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x8) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0xc) = 0x1;
    *(uint8_t *)((uint8_t *)param_1 + 0xd) = 0x0;
    *(uint32_t *)((uint8_t *)param_1 + 0x10) = 0x0;
  }
  return (cls_105b99ec *)param_1;
}

/* @k10d cls_105b68e8_delete @ 0x104a746e
 * name: verified (structural evidence: stores vtable 0x105b68e8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b68e8 (vtable 0x105b68e8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b68e8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_mem_stream_delete(cls_105b68e8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b68e8 *)0x0) {
    param_1->field_0x0 = 0x105b68e8/*ROM*/;
    cls_105b99ec_delete((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_104a74a4 @ 0x104a74a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 92 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mem_stream_write_bytes(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  param_4 = *(int *)(param_1 + 0x10) + param_4;
  if ((uint)(param_4 + param_3) < *(uint *)(param_1 + 8)) {
    iVar2 = 0;
    param_4 = *(int *)(param_1 + 4) + param_4;
    if (param_3 != 0) {
      param_3 = param_3 + -3;
      if (2 < param_3) {
        do {
          *(uint8_t *)(iVar2 + param_4) = *(uint8_t *)(iVar2 + param_2);
          iVar3 = iVar2 + 2;
          *(uint8_t *)(iVar2 + 1 + param_4) = *(uint8_t *)(iVar2 + 1 + param_2);
          iVar2 = iVar2 + 3;
          param_3 = param_3 + -3;
          *(uint8_t *)(iVar3 + param_4) = *(uint8_t *)(iVar3 + param_2);
        } while (-1 < param_3);
      }
      for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
        *(uint8_t *)(iVar2 + param_4) = *(uint8_t *)(iVar2 + param_2);
        iVar2 = iVar2 + 1;
      }
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_104a7500 @ 0x104a7500
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 244 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mem_stream_write_u16(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  
  param_4 = *(int *)(param_1 + 0x10) + param_4;
  uVar1 = 0;
  if ((uint)(param_3 * 2 + param_4) < *(uint *)(param_1 + 8)) {
    puVar2 = (uint8_t *)(*(int *)(param_1 + 4) + param_4);
    if (*(char *)(param_1 + 0xc) == '\0') {
      if (param_3 != 0) {
        param_3 = param_3 + -3;
        iVar3 = 0;
        if (2 < param_3) {
          do {
            *puVar2 = (char)*(uint16_t *)(iVar3 + param_2);
            puVar2[1] = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
            puVar2[2] = (char)*(uint16_t *)(iVar3 + 2 + param_2);
            puVar2[3] = (char)((ushort)*(uint16_t *)(iVar3 + 2 + param_2) >> 8);
            puVar2[4] = (char)*(uint16_t *)(iVar3 + 4 + param_2);
            puVar2[5] = (char)((ushort)*(uint16_t *)(iVar3 + 4 + param_2) >> 8);
            puVar2 = puVar2 + 6;
            param_3 = param_3 + -3;
            iVar3 = iVar3 + 6;
          } while (-1 < param_3);
        }
        for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
          *puVar2 = (char)*(uint16_t *)(iVar3 + param_2);
          puVar2[1] = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
          puVar2 = puVar2 + 2;
          iVar3 = iVar3 + 2;
        }
      }
    }
    else if (param_3 != 0) {
      param_3 = param_3 + -3;
      iVar3 = 0;
      if (2 < param_3) {
        do {
          *puVar2 = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
          puVar2[1] = (char)*(uint16_t *)(iVar3 + param_2);
          puVar2[2] = (char)((ushort)*(uint16_t *)(iVar3 + 2 + param_2) >> 8);
          puVar2[3] = (char)*(uint16_t *)(iVar3 + 2 + param_2);
          puVar2[4] = (char)((ushort)*(uint16_t *)(iVar3 + 4 + param_2) >> 8);
          puVar2[5] = (char)*(uint16_t *)(iVar3 + 4 + param_2);
          puVar2 = puVar2 + 6;
          param_3 = param_3 + -3;
          iVar3 = iVar3 + 6;
        } while (-1 < param_3);
      }
      param_3 = param_3 + 2;
      if (-1 < param_3) {
        do {
          *puVar2 = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
          puVar2[1] = (char)*(uint16_t *)(iVar3 + param_2);
          puVar2 = puVar2 + 2;
          param_3 = param_3 + -1;
          iVar3 = iVar3 + 2;
        } while (-1 < param_3);
        return 1;
      }
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_104a75f4 @ 0x104a75f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x104a7610) overlaps instruction at (ram,0x104a760e)
    */

uint32_t exif_mem_stream_write_u32(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  int iVar4;
  
  param_4 = *(int *)(param_1 + 0x10) + param_4;
  if ((uint)(param_3 * 4 + param_4) < *(uint *)(param_1 + 8)) {
    puVar2 = (uint8_t *)(*(int *)(param_1 + 4) + param_4);
    if (*(char *)(param_1 + 0xc) == '\0') {
      if (param_3 != 0) {
        param_3 = param_3 + -3;
        iVar3 = 0;
        if (2 < param_3) {
          do {
            *puVar2 = (char)*(uint32_t *)(iVar3 + param_2);
            puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 8);
            puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x10);
            puVar2[3] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x18);
            iVar4 = iVar3 + 4;
            puVar2[4] = (char)*(uint32_t *)(param_2 + iVar4);
            puVar2[5] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
            puVar2[6] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
            puVar2[7] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
            iVar4 = iVar3 + 8;
            puVar2[8] = (char)*(uint32_t *)(param_2 + iVar4);
            puVar2[9] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
            puVar2[10] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
            puVar2[0xb] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
            puVar2 = puVar2 + 0xc;
            param_3 = param_3 + -3;
            iVar3 = iVar3 + 0xc;
          } while (-1 < param_3);
        }
        for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
          *puVar2 = (char)*(uint32_t *)(iVar3 + param_2);
          puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 8);
          puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x10);
          puVar2[3] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x18);
          puVar2 = puVar2 + 4;
          iVar3 = iVar3 + 4;
        }
      }
    }
    else if (param_3 != 0) {
      param_3 = param_3 + -3;
      iVar3 = 0;
      if (2 < param_3) {
        do {
          *puVar2 = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x18);
          puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x10);
          puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 8);
          puVar2[3] = (char)*(uint32_t *)(param_2 + iVar3);
          iVar4 = iVar3 + 4;
          puVar2[4] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
          puVar2[5] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
          puVar2[6] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
          puVar2[7] = (char)*(uint32_t *)(param_2 + iVar4);
          iVar4 = iVar3 + 8;
          puVar2[8] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
          puVar2[9] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
          puVar2[10] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
          puVar2[0xb] = (char)*(uint32_t *)(param_2 + iVar4);
          puVar2 = puVar2 + 0xc;
          param_3 = param_3 + -3;
          iVar3 = iVar3 + 0xc;
        } while (-1 < param_3);
      }
      param_3 = param_3 + 2;
      if (-1 < param_3) {
        do {
          *puVar2 = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x18);
          puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x10);
          puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 8);
          puVar2[3] = (char)*(uint32_t *)(param_2 + iVar3);
          puVar2 = puVar2 + 4;
          param_3 = param_3 + -1;
          iVar3 = iVar3 + 4;
        } while (-1 < param_3);
        return 1;
      }
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d FUN_104a77a0 @ 0x104a77a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void exif_mem_stream_set_big_endian(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0xc) = param_2;
  return;
}

/* @k10d FUN_104a77a6 @ 0x104a77a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after FUN_104a77a0 0x104a77a0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t exif_mem_stream_is_big_endian(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc);
}

/* @k10d FUN_104a77ac @ 0x104a77ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after FUN_104a77a0 0x104a77a0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t exif_mem_stream_get_error_flag(int param_1)

{
  return *(uint8_t *)(param_1 + 0xd);
}

/* @k10d FUN_104a77b2 @ 0x104a77b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after FUN_104a77a0 0x104a77a0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void exif_mem_stream_set_base_offset(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d FUN_104a77b8 @ 0x104a77b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 206_settings_registry (address-natural: after FUN_104a77a0 0x104a77a0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mem_stream_get_base_offset(int param_1)

{
  return *(uint32_t *)(param_1 + 0x10);
}
