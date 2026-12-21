/* @k10d parse_escaped_string_width @ 0x103fe66a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 089_settings_menu_ui (address-natural: after text_set_language 0x103fe620)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
void parse_escaped_string_width(int param_1,void *param_2,byte *param_3)

{
  uint uVar1;
  short *psVar2;
  int iVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uStack_28;
  void *apuStack_20 [5];
  
  uStack_28 = 0x30;
  uVar5 = 0;
  uVar6 = 0;
  if (*param_3 != 0) {
    apuStack_20[0] = &DAT_1059814c/*ROM*/;
    do {
      if (*param_3 == 0xd) {
        uStack_28 = uStack_28 + 0x30 & 0xffff;
        if (uVar6 < uVar5) {
          uVar6 = uVar5;
        }
        uVar5 = 0;
LAB_103fe762:
        param_3 = param_3 + 1;
      }
      else {
        iVar3 = is_printable_ascii_byte(param_2,param_3);
        if (iVar3 != 0) {
          sVar4 = decode_character_code(param_2,param_3);
          uVar1 = (uint)(byte)DAT_105980b8/*ROM*/[sVar4];
          if (uVar1 != (uVar1 & 0xfffffffe)) {
            uVar1 = uVar1 + 1;
          }
          uVar5 = uVar5 + uVar1 & 0xffff;
          goto LAB_103fe762;
        }
        if (*(char *)((int)param_2 + 0x58) == '\r') {
          uVar1 = 0xffff;
          sVar4 = *(short *)psRam10363170;
          psVar2 = (short *)psRam10363170;
          while (sVar4 != 0) {
            if (*psVar2 == *(short *)param_3) {
              uVar1 = (uint)(ushort)psVar2[1];
              break;
            }
            psVar2 = psVar2 + 2;
            sVar4 = *psVar2;
          }
          uVar1 = (uint)(byte)((uint8_t *)apuStack_20[0])[uVar1];
          if (uVar1 != (uVar1 & 0xfffffffe)) {
            uVar1 = uVar1 + 1;
          }
          uVar5 = uVar5 + uVar1 & 0xffff;
          param_3 = param_3 + 2;
        }
        else {
          iVar3 = check_whitespace_and_high_byte((int)param_2,param_3);
          if (iVar3 == 0) {
            uVar5 = uVar5 + 0x18 & 0xffff;
            goto LAB_103fe762;
          }
          uVar5 = uVar5 + 0x30 & 0xffff;
          param_3 = param_3 + 2;
        }
      }
    } while (*param_3 != 0);
  }
  if (uVar6 < uVar5) {
    uVar6 = uVar5;
  }
  gui_size_new((GuiSize *)(void *)(apuStack_20 + 1), uVar6, uStack_28);
  iVar3 = 8;
  do {
    iVar7 = iVar3 + -4;
    *(uint32_t *)((int)apuStack_20 + iVar3 + 8) = *(uint32_t *)((int)apuStack_20 + iVar3);
    iVar3 = iVar7;
  } while (iVar7 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(apuStack_20 + 1), 2);
  iVar3 = 8;
  do {
    iVar7 = iVar3 + -4;
    *(uint32_t *)(iVar7 + param_1) = *(uint32_t *)((int)apuStack_20 + iVar3 + 8);
    iVar3 = iVar7;
  } while (iVar7 != 0);
  return;
}
