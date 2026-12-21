/* @k10d init_context_and_dispatch_callback @ 0x1053f47e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 130 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after read_byte_via_helper 0x1053f444)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "path_str_utils.h"
int init_context_and_dispatch_callback(void *param_1,uint8_t *param_2,int param_3)

{
  int iVar1;
  /* stock frame offsets 0x1c..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_1c;
    int iStack_18;
  } frame_;
  if ((param_2 == (uint8_t *)0x0) || (param_3 == 0)) {
    iVar1 = -0x16;
  }
  else {
    *param_2 = 0;
    iVar1 = allocate_lens_update_slot(&frame_.iStack_18);
    if (iVar1 == 0) {
      if (param_1 == 0) {
        frame_.iStack_1c = *(int *)(frame_.iStack_18 + 8);
      }
      else {
        iVar1 = lookup_table_entry_by_match(param_1,&frame_.iStack_1c);
        if (iVar1 != 0) {
          return iVar1;
        }
      }
      if (*(short *)(*(int *)(frame_.iStack_1c + 100) + 0xe) == 0) {
        iVar1 = build_backslash_separated_path((int)(frame_.iStack_1c), (int)(frame_.iStack_18), (char *)(param_2), (uint)(param_3));
        if (iVar1 < 0) {
          *param_2 = 0;
        }
      }
      else {
        iVar1 = -6;
      }
    }
  }
  return iVar1;
}
