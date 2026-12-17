/* @k10d set_lens_update_state @ 0x105410aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_buffer_to_device 0x10541016)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Removing unreachable block (ram,0x105410f0) */

int set_lens_update_state(void *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uintptr_t sp;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int* piStack_14;
    int iStack_10;
    uint8_t tail_[4];
  } frame_;
  if ((param_2 == 1) || (param_2 == 0)) {
    iVar2 = lookup_table_entry_by_match(param_1,&frame_.iStack_10);
    if (iVar2 == 0) {
      if (*(short *)(*(int *)(frame_.iStack_10 + 100) + 0xe) == 0) {
        iVar2 = allocate_and_link_event_node_105382e4(frame_.iStack_10,0x17,(int *)&frame_.piStack_14,(void *)0x0);
        if (iVar2 == 0) {
          if (param_2 == 1) {
            if (*(int *)(frame_.iStack_10 + 0x78) == 0) {
              decrement_lens_update_step(0x17,frame_.piStack_14);
              return -0x334;
            }
            for (iVar2 = *(int *)(*(int *)(frame_.iStack_10 + 100) + 0x14); iVar2 != 0;
                iVar2 = *(int *)(iVar2 + 4)) {
              if (*(short *)(iVar2 + 0xe) != 0) {
                decrement_lens_update_step(0x17,frame_.piStack_14);
                return -0x334;
              }
            }
            uVar1 = 1;
          }
          else {
            uVar1 = 0;
          }
          *(uint32_t *)(frame_.iStack_10 + 0x7c) = uVar1;
          iVar2 = decrement_lens_update_step(0x17,frame_.piStack_14);
        }
      }
      else {
        iVar2 = -6;
      }
    }
  }
  else {
    iVar2 = -0x16;
  }
  return iVar2;
}
