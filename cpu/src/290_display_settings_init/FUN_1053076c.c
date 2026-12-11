/* @k10d FUN_1053076c @ 0x1053076c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 298 bytes)
 * unit: 290_display_settings_init (address-natural: after free_object_if_flag_set_1053070a 0x1053070a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1053076c(int param_1,uint32_t param_2,int param_3)

{
  uint8_t *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uintptr_t sp;
  ushort auStack_c [4];
  
  iVar5 = *(int *)(param_1 + 0x10);
  auStack_c[0] = *(ushort *)(iVar5 + 8);
  auStack_c[1] = *(uint16_t *)(iVar5 + 10);
  auStack_c[2] = *(uint16_t *)(iVar5 + 0xc);
  uVar2 = 0xffff;
  auStack_c[3] = *(uint16_t *)(iVar5 + 0xe);
  uVar3 = 0;
  do {
    if (auStack_c[uVar3] < uVar2) {
      uVar2 = (uint)auStack_c[uVar3];
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  uVar2 = uVar2 * 0xfff >> 8 & 0xffff;
  if (uVar2 < 4000) {
    if (uVar2 < 0xf33) {
      if (uVar2 < 0xe67) {
        if (uVar2 < 0xd9a) {
          if (uVar2 < 0xccd) {
            if (uVar2 < 0xc00) {
              if (uVar2 < 0xb34) {
                if (uVar2 < 0xa66) {
                  if (uVar2 < 0x99a) {
                    puVar1 = (uint8_t *)0x1060303c;
                  }
                  else {
                    puVar1 = (uint8_t *)0x1060503c;
                  }
                }
                else {
                  puVar1 = (uint8_t *)0x1060603c;
                }
              }
              else {
                puVar1 = (uint8_t *)0x1060703c;
              }
            }
            else {
              puVar1 = (uint8_t *)0x1060803c;
            }
          }
          else {
            puVar1 = (uint8_t *)0x1060903c;
          }
        }
        else {
          puVar1 = (uint8_t *)0x1060a03c;
        }
      }
      else {
        puVar1 = (uint8_t *)0x1060b03c;
      }
    }
    else {
      puVar1 = (uint8_t *)0x1060c03c;
    }
  }
  else {
    puVar1 = (uint8_t *)0x1060d03c;
  }
  iVar5 = 0;
  iVar4 = 0x3ff;
  do {
    *(uint8_t *)(iVar5 + param_3) = *puVar1;
    *(uint8_t *)(iVar5 + 1 + param_3) = puVar1[1];
    *(uint8_t *)(iVar5 + 2 + param_3) = puVar1[2];
    *(uint8_t *)(param_3 + iVar5 + 3) = puVar1[3];
    puVar1 = puVar1 + 4;
    iVar4 = iVar4 + -1;
    iVar5 = iVar5 + 4;
  } while (-1 < iVar4);
  return;
}
