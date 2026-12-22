#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "display_state_alloc.h"

/* @k10d cls_105f91c0_delete_5 @ 0x105263be
 * name: verified (structural evidence: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f91c0 (vtable 0x105f91c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f91c0_delete_5(cls_105f91c0 *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != (cls_105f91c0 *)0x0) {
    param_1->field_0x208 = (uint32_t)&DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_10527ad6,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x8 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_10527a96,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_10526428 @ 0x10526428
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 102 bytes)
 * unit: 283_display_state_alloc (address-natural: after cls_105f91c0_delete_5 0x105263be)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10526428(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t *puVar3;
  
  iVar2 = 3;
  iVar1 = 0;
  param_1 = param_1 + 8;
  do {
    puVar3 = (uint32_t *)(param_1 + iVar1);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3 = (uint32_t *)(param_1 + iVar1 + 0x10);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3 = (uint32_t *)(param_1 + iVar1 + 0x20);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3 = (uint32_t *)(param_1 + iVar1 + 0x30);
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    iVar1 = iVar1 + 0x40;
    iVar2 = iVar2 + -1;
    puVar3[3] = 0;
  } while (-1 < iVar2);
  return;
}

/* @k10d FUN_1052648e @ 0x1052648e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1052648e(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = 0;
  iVar6 = 3;
  iVar4 = 0;
  iVar3 = 0;
  iVar2 = 0;
  iVar5 = 0;
  do {
    iVar7 = param_1 + 8;
    iVar1 = *(int *)(iVar7 + iVar4 + 0xc) + iVar1;
    iVar3 = *(int *)(iVar7 + iVar4 + 0x1c) + iVar3;
    iVar2 = *(int *)(iVar7 + iVar4 + 0x2c) + iVar2;
    iVar5 = *(int *)(iVar7 + iVar4 + 0x3c) + iVar5;
    iVar4 = iVar4 + 0x40;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar2 + iVar5 + iVar1 + iVar3;
}

/* @k10d FUN_105264e8 @ 0x105264e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_105264e8(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  
  iVar1 = 0;
  iVar6 = 3;
  iVar2 = 0;
  param_1 = param_1 + 8;
  do {
    piVar7 = (int *)(param_1 + iVar2);
    iVar3 = iVar2 + 0x10;
    iVar4 = iVar2 + 0x20;
    iVar5 = iVar2 + 0x30;
    iVar2 = iVar2 + 0x40;
    iVar1 = *piVar7 + iVar1 + *(int *)(param_1 + iVar3) + *(int *)(param_1 + iVar4) +
            *(int *)(param_1 + iVar5);
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar1;
}

/* @k10d FUN_10526528 @ 0x10526528
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526528(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = 0;
  iVar6 = 3;
  iVar4 = 0;
  iVar3 = 0;
  iVar2 = 0;
  iVar5 = 0;
  do {
    iVar7 = param_1 + 8;
    iVar1 = *(int *)(iVar7 + iVar4 + 4) + iVar1;
    iVar3 = *(int *)(iVar7 + iVar4 + 0x14) + iVar3;
    iVar2 = *(int *)(iVar7 + iVar4 + 0x24) + iVar2;
    iVar5 = *(int *)(iVar7 + iVar4 + 0x34) + iVar5;
    iVar4 = iVar4 + 0x40;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar2 + iVar5 + iVar1 + iVar3;
}

/* @k10d FUN_10526582 @ 0x10526582
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526582(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = 0;
  iVar6 = 3;
  iVar4 = 0;
  iVar3 = 0;
  iVar2 = 0;
  iVar5 = 0;
  do {
    iVar7 = param_1 + 8;
    iVar1 = *(int *)(iVar7 + iVar4 + 8) + iVar1;
    iVar3 = *(int *)(iVar7 + iVar4 + 0x18) + iVar3;
    iVar2 = *(int *)(iVar7 + iVar4 + 0x28) + iVar2;
    iVar5 = *(int *)(iVar7 + iVar4 + 0x38) + iVar5;
    iVar4 = iVar4 + 0x40;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar2 + iVar5 + iVar1 + iVar3;
}

/* @k10d FUN_105265dc @ 0x105265dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 478 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_105265dc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iStack_8;
  
  iVar2 = 0;
  iStack_8 = 3;
  iVar1 = 0;
  iVar3 = 0;
  iVar4 = 0;
  iVar7 = 0;
  do {
    iVar6 = param_1 + 0x108;
    iVar5 = param_1 + 8;
    iVar2 = (*(int *)(iVar6 + iVar1 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar5 + iVar1 + 0xc) + iVar2;
    iVar3 = (*(int *)(iVar6 + iVar1 + 0x10 + 8) / (*(volatile uint32_t *)0x105f931c)) *
            *(int *)(iVar5 + iVar1 + 0x10 + 0xc) + iVar3;
    iVar4 = (*(int *)(iVar6 + iVar1 + 0x20 + 8) / (*(volatile uint32_t *)0x105f931c)) *
            *(int *)(iVar5 + iVar1 + 0x20 + 0xc) + iVar4;
    iVar7 = (*(int *)(iVar6 + iVar1 + 0x30 + 8) / (*(volatile uint32_t *)0x105f931c)) *
            *(int *)(iVar5 + iVar1 + 0x30 + 0xc) + iVar7;
    iVar1 = iVar1 + 0x40;
    iStack_8 = iStack_8 + -1;
  } while (-1 < iStack_8);
  return iVar4 + iVar7 + iVar2 + iVar3;
}

/* @k10d FUN_105267ba @ 0x105267ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 440 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x10526970) overlaps instruction at (ram,0x1052696e)
    */

int FUN_105267ba(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar2 = 0;
  iVar6 = 3;
  iVar1 = 0;
  iVar4 = 0;
  iVar3 = 0;
  iVar5 = 0;
  do {
    iVar8 = param_1 + 0x108;
    iVar7 = param_1 + 8;
    iVar2 = (*(int *)(iVar8 + iVar1 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1) + iVar2;
    iVar4 = (*(int *)(iVar8 + iVar1 + 0x10 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1 + 0x10) +
            iVar4;
    iVar3 = (*(int *)(iVar8 + iVar1 + 0x20 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1 + 0x20) +
            iVar3;
    iVar5 = (*(int *)(iVar8 + iVar1 + 0x30 + 8) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar7 + iVar1 + 0x30) +
            iVar5;
    iVar1 = iVar1 + 0x40;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  return iVar3 + iVar5 + iVar2 + iVar4;
}

/* @k10d FUN_1052697e @ 0x1052697e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 576 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1052697e(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iStack_8;
  
  iVar2 = 0;
  iStack_8 = 3;
  iVar1 = 0;
  iVar3 = 0;
  iVar4 = 0;
  iVar7 = 0;
  do {
    iVar6 = param_1 + 0x108;
    iVar5 = param_1 + 8;
    iVar2 = (*(int *)(iVar6 + iVar1 + 8) * *(int *)(iVar6 + iVar1 + 4) * *(int *)(iVar5 + iVar1 + 4)
            ) / (*(volatile uint32_t *)0x105f931c) + iVar2;
    iVar8 = iVar6 + iVar1 + 0x10;
    iVar3 = (*(int *)(iVar8 + 8) * *(int *)(iVar8 + 4) * *(int *)(iVar5 + iVar1 + 0x10 + 4)) /
            (*(volatile uint32_t *)0x105f931c) + iVar3;
    iVar8 = iVar6 + iVar1 + 0x20;
    iVar6 = iVar6 + iVar1 + 0x30;
    iVar4 = (*(int *)(iVar8 + 8) * *(int *)(iVar8 + 4) * *(int *)(iVar5 + iVar1 + 0x20 + 4)) /
            (*(volatile uint32_t *)0x105f931c) + iVar4;
    iVar7 = (*(int *)(iVar6 + 8) * *(int *)(iVar6 + 4) * *(int *)(iVar5 + iVar1 + 0x30 + 4)) /
            (*(volatile uint32_t *)0x105f931c) + iVar7;
    iVar1 = iVar1 + 0x40;
    iStack_8 = iStack_8 + -1;
  } while (-1 < iStack_8);
  return (iVar4 + iVar7 + iVar2 + iVar3) / (*(volatile uint32_t *)0x105f931c);
}

/* @k10d FUN_10526bbe @ 0x10526bbe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 562 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526bbe(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iStack_8;
  
  iVar2 = 0;
  iStack_8 = 3;
  iVar1 = 0;
  iVar3 = 0;
  iVar4 = 0;
  iVar7 = 0;
  do {
    iVar6 = param_1 + 0x108;
    iVar5 = param_1 + 8;
    iVar2 = (((int *)(iVar6 + iVar1))[2] * *(int *)(iVar6 + iVar1) * *(int *)(iVar5 + iVar1 + 8)) /
            (*(volatile uint32_t *)0x105f931c) + iVar2;
    piVar8 = (int *)(iVar6 + iVar1 + 0x10);
    iVar3 = (piVar8[2] * *piVar8 * *(int *)(iVar5 + iVar1 + 0x10 + 8)) / (*(volatile uint32_t *)0x105f931c) + iVar3;
    piVar8 = (int *)(iVar6 + iVar1 + 0x20);
    iVar4 = (piVar8[2] * *piVar8 * *(int *)(iVar5 + iVar1 + 0x20 + 8)) / (*(volatile uint32_t *)0x105f931c) + iVar4;
    piVar8 = (int *)(iVar6 + iVar1 + 0x30);
    iVar7 = (piVar8[2] * *piVar8 * *(int *)(iVar5 + iVar1 + 0x30 + 8)) / (*(volatile uint32_t *)0x105f931c) + iVar7;
    iVar1 = iVar1 + 0x40;
    iStack_8 = iStack_8 + -1;
  } while (-1 < iStack_8);
  return (iVar4 + iVar7 + iVar2 + iVar3) / (*(volatile uint32_t *)0x105f931c);
}

/* @k10d FUN_10526df0 @ 0x10526df0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 130 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526df0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  iVar5 = 3;
  iVar3 = 0;
  iVar2 = param_1 + 8;
  do {
    iVar4 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar4 + iVar3 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0xc) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x10 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x10 + 0xc) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x20 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x20 + 0xc) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x30 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x30 + 0xc) + iVar1;
    }
    iVar5 = iVar5 + -1;
    iVar3 = iVar3 + 0x40;
  } while (-1 < iVar5);
  return iVar1;
}

/* @k10d FUN_10526e72 @ 0x10526e72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 122 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526e72(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  iVar5 = 3;
  iVar4 = 0;
  iVar2 = param_1 + 8;
  do {
    iVar3 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar3 + iVar4 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar4) + iVar1;
    }
    if (param_2 == *(int *)(iVar3 + iVar4 + 0x10 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar4 + 0x10) + iVar1;
    }
    if (param_2 == *(int *)(iVar3 + iVar4 + 0x20 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar4 + 0x20) + iVar1;
    }
    if (param_2 == *(int *)(iVar3 + iVar4 + 0x30 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar4 + 0x30) + iVar1;
    }
    iVar5 = iVar5 + -1;
    iVar4 = iVar4 + 0x40;
  } while (-1 < iVar5);
  return iVar1;
}

/* @k10d FUN_10526eec @ 0x10526eec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 130 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526eec(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  iVar5 = 3;
  iVar3 = 0;
  iVar2 = param_1 + 8;
  do {
    iVar4 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar4 + iVar3 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 4) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x10 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x10 + 4) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x20 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x20 + 4) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x30 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x30 + 4) + iVar1;
    }
    iVar5 = iVar5 + -1;
    iVar3 = iVar3 + 0x40;
  } while (-1 < iVar5);
  return iVar1;
}

/* @k10d FUN_10526f6e @ 0x10526f6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 130 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526428 0x10526428)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10526f6e(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  iVar5 = 3;
  iVar3 = 0;
  iVar2 = param_1 + 8;
  do {
    iVar4 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar4 + iVar3 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 8) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x10 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x10 + 8) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x20 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x20 + 8) + iVar1;
    }
    if (param_2 == *(int *)(iVar4 + iVar3 + 0x30 + 0xc)) {
      iVar1 = *(int *)(iVar2 + iVar3 + 0x30 + 8) + iVar1;
    }
    iVar5 = iVar5 + -1;
    iVar3 = iVar3 + 0x40;
  } while (-1 < iVar5);
  return iVar1;
}

/* @k10d FUN_10526ff0 @ 0x10526ff0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 242 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_10526f6e 0x10526f6e)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_10526ff0(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  uVar2 = 0;
  iVar4 = 3;
  iVar1 = 0;
  iVar3 = param_1 + 8;
  do {
    iVar5 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar5 + iVar1 + 0xc)) {
      uVar2 = *(int *)(iVar5 + iVar1 + 8) * *(int *)(iVar3 + iVar1 + 0xc) + uVar2;
    }
    iVar6 = iVar5 + iVar1 + 0x10;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      uVar2 = *(int *)(iVar6 + 8) * *(int *)(iVar3 + iVar1 + 0x10 + 0xc) + uVar2;
    }
    iVar6 = iVar5 + iVar1 + 0x20;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      uVar2 = *(int *)(iVar6 + 8) * *(int *)(iVar3 + iVar1 + 0x20 + 0xc) + uVar2;
    }
    iVar5 = iVar5 + iVar1 + 0x30;
    if (param_2 == *(int *)(iVar5 + 0xc)) {
      uVar2 = *(int *)(iVar5 + 8) * *(int *)(iVar3 + iVar1 + 0x30 + 0xc) + uVar2;
    }
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 0x40;
  } while (-1 < iVar4);
  return uVar2 / (*(volatile uint32_t *)0x105f931c);
}

/* @k10d FUN_105270e2 @ 0x105270e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 283_display_state_alloc (address-natural: after cls_105f91c0_delete_5 0x105263be)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_105270e2(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  uVar2 = 0;
  iVar4 = 3;
  iVar1 = 0;
  iVar3 = param_1 + 8;
  do {
    iVar5 = param_1 + 0x108;
    if (param_2 == *(int *)(iVar5 + iVar1 + 0xc)) {
      uVar2 = *(int *)(iVar5 + iVar1 + 8) * *(int *)(iVar3 + iVar1) + uVar2;
    }
    iVar6 = iVar5 + iVar1 + 0x10;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      uVar2 = *(int *)(iVar6 + 8) * *(int *)(iVar3 + iVar1 + 0x10) + uVar2;
    }
    iVar6 = iVar5 + iVar1 + 0x20;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      uVar2 = *(int *)(iVar6 + 8) * *(int *)(iVar3 + iVar1 + 0x20) + uVar2;
    }
    iVar5 = iVar5 + iVar1 + 0x30;
    if (param_2 == *(int *)(iVar5 + 0xc)) {
      uVar2 = *(int *)(iVar5 + 8) * *(int *)(iVar3 + iVar1 + 0x30) + uVar2;
    }
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 0x40;
  } while (-1 < iVar4);
  return uVar2 / (*(volatile uint32_t *)0x105f931c);
}

/* @k10d FUN_105271cc @ 0x105271cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 414 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_105270e2 0x105270e2)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x105274f2) overlaps instruction at (ram,0x105274f0)
    */

int FUN_105271cc(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = 0;
  iVar5 = 3;
  iVar1 = 0;
  iVar4 = param_1 + 8;
  while( true ) {
    iVar6 = param_1 + 0x108;
    iVar3 = iVar6 + iVar1;
    if (param_2 == *(int *)(iVar3 + 0xc)) {
      iVar2 = (((*(int *)(iVar3 + 8) * *(int *)(iVar3 + 4)) / (*(volatile uint32_t *)0x105f931c)) *
              *(int *)(iVar4 + iVar1 + 4)) / (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    iVar3 = iVar6 + iVar1 + 0x10;
    if (param_2 == *(int *)(iVar3 + 0xc)) {
      iVar2 = (((*(int *)(iVar3 + 8) * *(int *)(iVar3 + 4)) / (*(volatile uint32_t *)0x105f931c)) *
              *(int *)(iVar4 + iVar1 + 0x10 + 4)) / (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    iVar3 = iVar6 + iVar1 + 0x20;
    if (param_2 == *(int *)(iVar3 + 0xc)) {
      iVar2 = (((*(int *)(iVar3 + 8) * *(int *)(iVar3 + 4)) / (*(volatile uint32_t *)0x105f931c)) *
              *(int *)(iVar4 + iVar1 + 0x20 + 4)) / (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    iVar6 = iVar6 + iVar1 + 0x30;
    if (param_2 == *(int *)(iVar6 + 0xc)) {
      iVar2 = (((*(int *)(iVar6 + 8) * *(int *)(iVar6 + 4)) / (*(volatile uint32_t *)0x105f931c)) *
              *(int *)(iVar4 + iVar1 + 0x30 + 4)) / (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    iVar5 = iVar5 + -1;
    if (iVar5 < 0) break;
    iVar1 = iVar1 + 0x40;
  }
  return iVar2;
}

/* @k10d FUN_105274fa @ 0x105274fa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 264 bytes)
 * unit: 283_display_state_alloc (address-natural: after FUN_105270e2 0x105270e2)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x10527818) overlaps instruction at (ram,0x10527816)
    */

int FUN_105274fa(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = 0;
  iVar5 = 3;
  iVar1 = 0;
  iVar4 = param_1 + 8;
  while( true ) {
    iVar6 = param_1 + 0x108;
    piVar3 = (int *)(iVar6 + iVar1);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 8)) / (*(volatile uint32_t *)0x105f931c)
              + iVar2;
    }
    piVar3 = (int *)(iVar6 + iVar1 + 0x10);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 0x10 + 8)) /
              (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    piVar3 = (int *)(iVar6 + iVar1 + 0x20);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 0x20 + 8)) /
              (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    piVar3 = (int *)(iVar6 + iVar1 + 0x30);
    if (param_2 == piVar3[3]) {
      iVar2 = (((piVar3[2] * *piVar3) / (*(volatile uint32_t *)0x105f931c)) * *(int *)(iVar4 + iVar1 + 0x30 + 8)) /
              (*(volatile uint32_t *)0x105f931c) + iVar2;
    }
    iVar5 = iVar5 + -1;
    if (iVar5 < 0) break;
    iVar1 = iVar1 + 0x40;
  }
  return iVar2;
}

/* @k10d store_value_to_pointer_10527820 @ 0x10527820
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void store_value_to_pointer_10527820(cls_105f91c0 *param_1,uint32_t param_2)

{
  param_1->field_0x0 = param_2;
  return;
}

/* @k10d FUN_10527824 @ 0x10527824
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 283_display_state_alloc (address-natural: after store_value_to_pointer_10527820 0x10527820)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10527824(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d fill_struct_from_lookup_table @ 0x10527828
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10527990) overlaps instruction at (ram,0x1052798e)
    */

void fill_struct_from_lookup_table(cls_105f9250 *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  int iStack_8;
  
  iVar3 = 0;
  iStack_8 = 3;
  iVar4 = 0;
  iVar2 = 0;
  while( true ) {
    /* B-9 (scaling): field_0x108/118/128/138 are uint32_t, so `&field + iVar4` would scale the
     * byte step iVar4 (0,0x40,0x80,0xc0) by 4 -> writes at 0x108+4*iVar4 (0x208/0x308/0x408),
     * overrunning the object and smashing adjacent objects' vtable pointers (null-dispatch crash).
     * iVar4 is a BYTE offset (0x40-byte sub-structs); cast to (char*) for byte arithmetic. */
    puVar5 = (uint *)((char *)&param_1->field_0x108 + iVar4);
    puVar5[1] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9720/*ROM*/) * 4 + -0x7ffecaa0) +
                               param_1->field_0x0);
    *puVar5 = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9720/*ROM*/) * 4 + -0x7ffeca60) +
                             param_1->field_0x0);
    puVar5[2] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9720/*ROM*/) * 4 + -0x7ffecae0) +
                               param_1->field_0x0);
    puVar5[3] = (uint)*(byte *)(*(int *)(param_1->field_0x0 * 4 + -0x7ffecb20) + iVar3);
    puVar5 = (uint *)((char *)&param_1->field_0x118 + iVar4);
    puVar5[1] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9724/*ROM*/) * 4 + -0x7ffecaa0) +
                               param_1->field_0x0);
    *puVar5 = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9724/*ROM*/) * 4 + -0x7ffeca60) +
                             param_1->field_0x0);
    puVar5[2] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9724/*ROM*/) * 4 + -0x7ffecae0) +
                               param_1->field_0x0);
    puVar5[3] = (uint)*(byte *)(*(int *)(param_1->field_0x0 * 4 + -0x7ffecb20) + iVar3 + 1);
    puVar5 = (uint *)((char *)&param_1->field_0x128 + iVar4);
    puVar5[1] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9728/*ROM*/) * 4 + -0x7ffecaa0) +
                               param_1->field_0x0);
    *puVar5 = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9728/*ROM*/) * 4 + -0x7ffeca60) +
                             param_1->field_0x0);
    puVar5[2] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f9728/*ROM*/) * 4 + -0x7ffecae0) +
                               param_1->field_0x0);
    puVar6 = (uint *)((char *)&param_1->field_0x138 + iVar4);
    puVar5[3] = (uint)*(byte *)(*(int *)(param_1->field_0x0 * 4 + -0x7ffecb20) + iVar3 + 2);
    puVar6[1] = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f972c/*ROM*/) * 4 + -0x7ffecaa0) +
                               param_1->field_0x0);
    *puVar6 = (uint)*(byte *)(*(int *)(*(int *)(iVar2 + 0x105f972c/*ROM*/) * 4 + -0x7ffeca60) +
                             param_1->field_0x0);
    piVar1 = (int *)(iVar2 + 0x105f972c/*ROM*/);
    iVar2 = iVar2 + 0x10;
    puVar6[2] = (uint)*(byte *)(*(int *)(*piVar1 * 4 + -0x7ffecae0) + param_1->field_0x0);
    iVar4 = iVar4 + 0x40;
    puVar6[3] = (uint)*(byte *)(*(int *)(param_1->field_0x0 * 4 + -0x7ffecb20) + iVar3 + 3);
    iStack_8 = iStack_8 + -1;
    if (iStack_8 < 0) break;
    iVar3 = iVar3 + 4;
  }
  return;
}

/* @k10d accumulate_four_counters @ 0x10527998
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void accumulate_four_counters(int param_1,int param_2,int param_3,int param_4,int param_5,ushort param_6)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 8 + param_2 * 0x10);
  piVar1[3] = piVar1[3] + (uint)param_6;
  *piVar1 = *piVar1 + param_3;
  piVar1[1] = piVar1[1] + param_4;
  piVar1[2] = piVar1[2] + param_5;
  return;
}

/* @k10d compare_field_with_virtual_result @ 0x10527a3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

bool compare_field_with_virtual_result(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  iVar1 = (((vtbl_entry*)(*(int *)(param_1 + 0x208)))[3].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 0x208)))[3].adj + param_1);
  return iVar2 == iVar1;
}

/* @k10d alloc_and_zero_16_bytes_10527a6c @ 0x10527a6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void alloc_and_zero_16_bytes_10527a6c(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10527a96 @ 0x10527a96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10527a96(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_sixteen_bytes_10527aae @ 0x10527aae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void alloc_and_zero_sixteen_bytes_10527aae(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10527ad6 @ 0x10527ad6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10527ad6(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_value_to_pointer_10527aee @ 0x10527aee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void store_value_to_pointer_10527aee(cls_105f9250 *param_1,uint32_t param_2)

{
  param_1->field_0x0 = param_2;
  return;
}

/* @k10d FUN_10527af2 @ 0x10527af2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 283_display_state_alloc (address-natural: after store_value_to_pointer_10527aee 0x10527aee)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10527af2(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d alloc_and_zero_16_bytes_10527af6 @ 0x10527af6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void alloc_and_zero_16_bytes_10527af6(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10527b20 @ 0x10527b20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10527b20(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_zeroed_16_byte_block @ 0x10527b38
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte heap block (or uses a provided pointer) and zeroes its four words.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(0x10) to obtain a 16-byte block; otherwise uses
 *   the caller-supplied pointer. In either case, writes 0 to the first four 32-bit words of
 *   the block. No other side effects or camera-specific registers are touched.
 * @end */

void alloc_zeroed_16_byte_block(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10527b60 @ 0x10527b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10527b60(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105f9250_new @ 0x10527b78
 * name: verified (structural evidence: heap_alloc(0x254) when NULL; stores vtable 0x105f9250; returns param_1)
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9250 (vtable 0x105f9250, 0x254 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x254) when NULL; stores vtable 0x105f9250; returns param_1
 * @end */

cls_105f9250 * cls_105f9250_new(cls_105f9250 *obj)

{
  int byte_offset;
  int remaining_iters;
  cls_105f9250 *sub_obj_ptr;

  if ((obj != (cls_105f9250 *)0x0) ||
     (obj = (cls_105f9250 *)heap_alloc((void *)0x254), obj != (cls_105f9250 *)0x0)) {
    sub_obj_ptr = obj;
    if ((obj != (cls_105f9250 *)0x0) ||
       (sub_obj_ptr = (cls_105f9250 *)heap_alloc((void *)0x20c), sub_obj_ptr != (cls_105f9250 *)0x0)) {
      sub_obj_ptr->field_0x208 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
      sub_obj_ptr->field_0x0 = 0;
      sub_obj_ptr->field_0x4 = 0;
      get_lens_fw_update_status((char *)sub_obj_ptr + 8, 0x10, 0x10,
                                (vec_ctor_fn)alloc_and_zero_16_bytes_10527af6);
      get_lens_fw_update_status((char *)sub_obj_ptr + 0x108, 0x10, 0x10,
                                (vec_ctor_fn)alloc_zeroed_16_byte_block);
    }
    obj->field_0x208 = (uintptr_t)(&DAT_105f9250/*ROM*/);
    obj->field_0x20c = 0;
    obj->field_0x210 = 0x100;
    remaining_iters = 3;
    byte_offset = 0;
    do {
      *(uint32_t *)((int)obj + 0x214 + byte_offset) = 0;
      *(uint32_t *)((int)obj + 0x218 + byte_offset) = 0;
      *(uint32_t *)((int)obj + 0x21c + byte_offset) = 0;
      *(uint32_t *)((int)obj + 0x220 + byte_offset) = 0;
      remaining_iters = remaining_iters + -1;
      byte_offset = byte_offset + 0x10;
    } while (-1 < remaining_iters);
  }
  return obj;
}
