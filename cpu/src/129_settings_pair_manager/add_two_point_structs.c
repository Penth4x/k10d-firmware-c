/* @k10d add_two_point_structs @ 0x1045bc90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 129_settings_pair_manager (address-natural: after check_call_result_is_zero_1045bc7e 0x1045bc7e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Type propagation algorithm not settling */

void add_two_point_structs(int param_1,int *param_2,int *param_3)

{
  /* returns the pair param_2 + param_3 through param_1 (an 8-byte result by hidden pointer): stock builds
     it in a heap-tracked temporary (r14-8), copies it to a second stack slot (r14-16), releases the
     temporary, then copies the saved pair out */
  uint32_t tmp[2];
  uint32_t save[2];

  alloc_and_zero_two_words_1045bc0e(tmp);
  tmp[0] = *param_2 + *param_3;
  tmp[1] = param_2[1] + param_3[1];
  save[0] = tmp[0];
  save[1] = tmp[1];
  free_heap_block_if_flagged_1045bc54(tmp,2);
  ((uint32_t *)param_1)[0] = save[0];
  ((uint32_t *)param_1)[1] = save[1];
  return;
}
