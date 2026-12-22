/* @k10d configure_menu_items_by_mode @ 0x10407786
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Invokes virtual methods on objects retrieved via menu_item_register, branching on a
 *   mode byte at offset 0x54.
 * summary:
 *   The function retrieves an object pointer using menu_item_register(param_1 + 8) and
 *   calls virtual slot 1 (offset 0xc) with argument 0 three times. It then switches on the
 *   byte at param_1 + 0x54; for values 9-11, it performs additional virtual calls (slots 1
 *   and 9) and updates a boolean flag at param_1 + 0xb9 based on get_field_at_offset_0x28.
 *   Finally, it calls virtual slot 1 with argument 1 twice.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "display_channel_manager.h"
#include "ui_screen_base.h"

void configure_menu_items_by_mode(void *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = (int)param_1 + 8;
  iVar1 = menu_item_register(iVar4,0x2070001);
  uVar2 = 0;
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(iVar4,0x207001f);
  uVar3 = 0;
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(iVar4,0x2070020);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  switch(*(uint8_t *)((int)param_1 + 0x54)) {
  case 0:
    uVar3 = 0x2070006;
    uVar2 = 0x2070011;
    break;
  case 1:
    uVar3 = 0x2070007;
    uVar2 = 0x2070012;
    break;
  case 2:
    uVar3 = 0x2070008;
    uVar2 = 0x2070013;
    break;
  case 3:
    uVar3 = 0x2070009;
    uVar2 = 0x2070014;
    break;
  case 4:
    uVar3 = 0x207000a;
    uVar2 = 0x2070015;
    break;
  case 5:
    uVar3 = 0x207000b;
    uVar2 = 0x2070016;
    break;
  case 6:
    uVar3 = 0x207000c;
    uVar2 = 0x2070017;
    break;
  case 7:
    uVar3 = 0x207000d;
    uVar2 = 0x2070018;
    break;
  case 8:
    uVar3 = 0x207000e;
    uVar2 = 0x2070019;
    break;
  case 9:
  case 10:
  case 0xb:
    iVar1 = menu_item_register(iVar4,0x207001f);
    uVar2 = 0x207001a;
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    iVar1 = menu_item_register(iVar4,0x207001f);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,0);
    iVar1 = menu_item_register(iVar4,0x2070020);
    uVar3 = 0x207000f;
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    iVar1 = menu_item_register(iVar4,0x2070020);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,0);
    iVar1 = get_or_create_singleton_object_1050b118();
    iVar1 = get_field_at_offset_0x28(iVar1);
    *(bool *)((int)param_1 + 0xb9) = iVar1 != 0;
    if ((iVar1 == 0) && (*(char *)((int)param_1 + 0xba) == '\0')) {
      iVar1 = menu_item_register(iVar4,0x207001f);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)
                (iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
      iVar1 = menu_item_register(iVar4,0x2070020);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)
                (iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
    }
    break;
  case 0xc:
  case 0xd:
  case 0xe:
    uVar3 = 0x2070010;
    uVar2 = 0x207001b;
    break;
  default:
  }
  iVar1 = menu_item_register(iVar4,uVar3);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  iVar1 = menu_item_register(iVar4,uVar2);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  return;
}
