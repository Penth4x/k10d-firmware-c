/* @k10d FUN_104e9da0 @ 0x104e9da0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 526 bytes)
 * unit: 254_factory_screen (address-natural: after initialize_mode_context 0x104e8f7e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_104e9da0(void)

{
  uint caller_r8;
  void *pvVar1;
  uint32_t *puVar2;
  int caller_r11;
  int caller_r14;
  
  pvVar1 = (void *)(caller_r11 + 0x3c);
  write_two_words_to_struct_10513bca(pvVar1,0,2,2);
  write_two_words_to_struct_10513bca(pvVar1,1,8,7);
  write_two_words_to_struct_10513bca(pvVar1,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar1,3,0xb,1);
  write_two_words_to_struct_10513bca(pvVar1,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar1,5,0xc,0);
  write_two_words_to_struct_10513bca(pvVar1,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar1,7,1,2);
  write_two_words_to_struct_10513bca(pvVar1,8,0x19,0);
  write_two_words_to_struct_10513bca(pvVar1,9,0x13,0);
  if ((((*(int *)(caller_r14 + -4) != 0xb) && (*(int *)(caller_r14 + -4) != 0xc)) &&
      (*(int *)(caller_r14 + -4) != 0)) && (*(int *)(caller_r14 + -4) != 1)) {
    pvVar1 = (void *)(caller_r11 + 0x3c);
    write_two_words_to_struct_10513bca(pvVar1,0,2,2);
    write_two_words_to_struct_10513bca(pvVar1,1,8,7);
    write_two_words_to_struct_10513bca(pvVar1,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar1,3,0xb,1);
    write_two_words_to_struct_10513bca(pvVar1,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar1,5,0xc,0);
    write_two_words_to_struct_10513bca(pvVar1,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar1,7,1,2);
    write_two_words_to_struct_10513bca(pvVar1,8,0x19,0);
    write_two_words_to_struct_10513bca(pvVar1,9,0x13,0);
  }
  set_object_field_0x20(caller_r8,(void *)(caller_r11 + 0x3c));
  (((vtbl_entry*)(*(int *)(caller_r8 + 0x8d4)))[14].fn)
            ((int)((vtbl_entry*)(*(int *)(caller_r8 + 0x8d4)))[14].adj + caller_r8,4);
  (((vtbl_entry*)(*(int *)(caller_r8 + 0x8d4)))[10].fn)
            ((int)((vtbl_entry*)(*(int *)(caller_r8 + 0x8d4)))[10].adj + caller_r8,
             *(uint32_t *)(caller_r8 + 0x54));
  puVar2 = (uint32_t *)(caller_r11 + 0x188);
  *(uint *)(caller_r11 + 0x180) = caller_r8;
  eventflag_clr_flg(puVar2,0x10);
  call_two_helpers_on_object_10514cfa(*(uint *)(caller_r11 + 0x2c),caller_r8);
  eventflag_wai_flg(puVar2,0x10,(uint32_t *)0x0,_DAT_105a2af0/*ROM*/);
  eventflag_clr_flg(puVar2,0x10);
  reg_framework_send(caller_r11 + 0x10,(void *)__frv_reg_unset(5),__frv_reg_unset(6));
  check_kernel_call_success_10459fea(__frv_reg_unset(4));
  return 0;
}
