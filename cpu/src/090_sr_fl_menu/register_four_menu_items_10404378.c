/* @k10d register_four_menu_items_10404378 @ 0x10404378
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object retrieved via menu_item_register, passing four
 *   distinct arguments in sequence.
 * summary:
 *   The function switches on param_2 (values 0-7) but executes identical logic for all
 *   cases. It repeatedly calls menu_item_register(param_1) to obtain an object pointer,
 *   then performs a virtual call to slot 2 (offset 0xc) of the object's vtable. The 'this'
 *   pointer is adjusted by a short offset stored in the object, and the arguments param_3
 *   through param_6 are passed sequentially in four separate calls. The switch statement
 *   appears to be redundant or a placeholder for future differentiation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x10404390) overlaps instruction at (ram,0x1040438e)
    */

void register_four_menu_items_10404378(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint8_t param_5,uint8_t param_6)

{
  int iVar1;
  
  switch(param_2) {
  case 0:
    iVar1 = menu_item_register(param_1,0x3160012);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x3160013);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x3160014);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x3160015);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 1:
    iVar1 = menu_item_register(param_1,0x3160019);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x316001a);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x316001b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x316001c);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 2:
    iVar1 = menu_item_register(param_1,0x3160020);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x3160021);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x3160022);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x3160023);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 3:
    iVar1 = menu_item_register(param_1,0x3160032);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x3160033);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x3160034);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x3160035);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 4:
    iVar1 = menu_item_register(param_1,0x3160038);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x3160039);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x316003a);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x316003b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 5:
    iVar1 = menu_item_register(param_1,0x316003e);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x316003f);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x3160040);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x3160041);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 6:
    iVar1 = menu_item_register(param_1,0x3160044);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x3160045);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x3160046);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x3160047);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  case 7:
    iVar1 = menu_item_register(param_1,0x316004a);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_3);
    iVar1 = menu_item_register(param_1,0x316004b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_4);
    iVar1 = menu_item_register(param_1,0x316004d);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_5);
    iVar1 = menu_item_register(param_1,0x316004c);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)
              (iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_6);
    break;
  default:
  }
  return;
}
