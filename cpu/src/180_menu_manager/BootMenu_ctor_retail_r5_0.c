/* @k10d BootMenu_ctor_retail_r5_0 @ 0x104864fa
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_object_with_heap_subobject)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xac byte sub-object, initializes it, stores its pointer in param_1+4, and
 *   invokes a virtual method on it.
 * summary:
 *   The function allocates 0xac bytes from the heap and initializes the memory with
 *   cls_105b2b70_new. It stores the resulting pointer at offset 4 of the input parameter.
 *   It then copies a value from osd_blitter_get_sensor into the sub-object at offset 0xa0 and
 *   calls virtual slot 2 of the sub-object with argument 0. Finally, it calls
 *   modset_parser_singleton and four other functions (get_or_init_singleton_10489b4e,
 *   lens_com_check_screen_get_instance, menu_ctor_classic_wrapper, get_or_create_singleton_object_1048a800)
 *   before returning the result of the virtual call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "si_all_on_screen.h"
#include "lens_com_check_screen.h"
#include "osd_blitter.h"
#include "modset_parser.h"

/* WARNING: Struct "cls_105b2b70": ignoring overlapping field "field_0x8" */
/* PATH-1: ctor chain with gate flag r5=0 (retail). Calls
   0x10487298/0x10489b4e/0x10486ff6(TESTMODE)/0x10486b7c(classic)/0x1048a800 */

uint32_t BootMenu_ctor_retail_r5_0(cls_105b2d48 *param_1)

{
  cls_105b2b70 *pcVar1;
  int iVar2;
  uint32_t uVar3 = 0;
  
  pcVar1 = (cls_105b2b70 *)heap_alloc((void *)0xac);
  param_1->field_0x4 = (uint32_t)((void *)pcVar1);
  if (pcVar1 != (cls_105b2b70 *)0x0) {
    cls_105b2b70_new(pcVar1);
    iVar2 = osd_blitter_get_sensor();
    pcVar1->field_0xa0 = *(uint32_t *)(iVar2 + 4);
    iVar2 = *(int *)param_1->field_0x4;
    uVar3 = (((vtbl_entry*)(iVar2))[2].fn)
                      ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[2].adj),0);
  }
  modset_parser_singleton();
  get_or_init_singleton_10489b4e();
   lens_com_check_screen_get_instance();
  menu_ctor_classic_wrapper();
  si_all_on_screen_get_instance();
  return uVar3;
}
