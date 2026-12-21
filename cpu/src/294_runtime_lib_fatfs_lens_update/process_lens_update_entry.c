/* @k10d process_lens_update_entry @ 0x1053f278
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 252 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after append_dot_to_buffer 0x1053f24a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "path_str_utils.h"
int process_lens_update_entry(char *param_1)

{
  int iVar1;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_28[12];
    char* pcStack_1c;
    int iStack_18;
    int iStack_14;
    int* piStack_10;
    uint8_t tail_[4];
  } frame_;
  iVar1 = parse_and_validate_short_token(param_1,frame_.acStack_28,(int *)&frame_.pcStack_1c);
  if ((iVar1 == 0) && (iVar1 = allocate_lens_update_slot(&frame_.iStack_14), iVar1 == 0)) {
    if (frame_.acStack_28[0] == '\0') {
      frame_.iStack_18 = *(int *)(frame_.iStack_14 + 8);
    }
    else {
      iVar1 = lookup_table_entry_by_match(frame_.acStack_28,&frame_.iStack_18);
      if (iVar1 != 0) {
        return iVar1;
      }
    }
    if (*(short *)(*(int *)(frame_.iStack_18 + 100) + 0xe) == 0) {
      iVar1 = 0;
      if (*frame_.pcStack_1c == '\0') {
        if (frame_.acStack_28[0] != '\0') {
          *(int *)(frame_.iStack_14 + 8) = frame_.iStack_18;
        }
      }
      else {
        iVar1 = *(int *)((uint)*(ushort *)(frame_.iStack_18 + 10) * 8 + frame_.iStack_14 + 0xc);
        if (iVar1 == 0) {
          frame_.piStack_10 = (int *)0x0;
        }
        else {
          iVar1 = FUN_105385ea((int)(frame_.iStack_18), (int)(0x16), (int *)(iVar1), (int *)(&frame_.piStack_10));
          if (iVar1 != 0) {
            return iVar1;
          }
        }
        iVar1 = insert_list_node_by_name((int)(frame_.iStack_18), (int)(frame_.iStack_14), (char *)(frame_.pcStack_1c));
        if ((iVar1 == 0) && (frame_.piStack_10 != (int *)0x0)) {
          iVar1 = decrement_lens_update_step(0x16,frame_.piStack_10);
        }
      }
    }
    else {
      iVar1 = -6;
    }
  }
  return iVar1;
}
