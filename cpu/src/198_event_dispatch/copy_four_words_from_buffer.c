/* @k10d copy_four_words_from_buffer @ 0x10493cb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 96 bytes)
 * unit: 198_event_dispatch (address-natural: after copy_four_words_to_buffer 0x10493c52)
 * purpose:
 *   Reached from the candidate only through 19 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_four_words_from_buffer(int param_1,int *param_2)

{
  /* stock 0x10493cb0: the object's vtable slot 3 fills a 16-byte value at r14-48 (a), copy_four_words copies
     it to r14-32 (b), destroy_text_widget releases a, and the first two words of b are the result in
     *param_1. Ghidra saw a as auStack_3c[12] + uStack_30 and read b as "&uStack_30 + 4/8" -- an offset
     from one local into the next, which only holds in stock's frame layout, not fcc's. */
  int iVar1;
  uint32_t a[4];
  uint32_t b[8];

  iVar1 = *(int *)(*param_2 + 0x20);
  (((vtbl_entry*)(iVar1))[3].fn)((uint8_t *)a,*param_2 + (int)((vtbl_entry*)(iVar1))[3].adj);
  copy_four_words_from_source_1045bfe8(b,a);
  destroy_text_widget(a,2);
  ((uint32_t *)param_1)[1] = b[1];
  ((uint32_t *)param_1)[0] = b[0];
  return;
}
