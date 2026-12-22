/* @k10d populate_lens_info_struct @ 0x10541316
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 294 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_buffer_with_status_check 0x105411e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_table_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
#include "sdfs_node_pool.h"
int populate_lens_info_struct(void *param_1,uint32_t *param_2)

{
  int iVar1;
  /* stock frame offsets 0x18..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int* piStack_18;
    int iStack_14;
  } frame_;
  if (param_2 == (uint32_t *)0x0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = lookup_table_entry_by_match(param_1,&frame_.iStack_14);
    if (iVar1 == 0) {
      if (*(short *)(*(int *)(frame_.iStack_14 + 100) + 0xe) == 0) {
        iVar1 = allocate_and_link_event_node_105382e4(frame_.iStack_14,2,(int *)&frame_.piStack_18,(void *)0x0);
        if (iVar1 == 0) {
          *param_2 = *(uint32_t *)(frame_.iStack_14 + 0x10);
          param_2[1] = *(int *)(frame_.iStack_14 + 0x4c) + -2;
          iVar1 = FUN_1053db52((int)(frame_.iStack_14), (uint32_t *)(param_2 + 2));
          if (iVar1 == 0) {
            param_2[3] = *(uint32_t *)(frame_.iStack_14 + 0x74);
            param_2[4] = *(uint32_t *)(frame_.iStack_14 + 0x7c);
            *(short *)(param_2 + 5) = (short)*(uint32_t *)(frame_.iStack_14 + 0x44);
            *(short *)((int)param_2 + 0x16) = (short)*(uint32_t *)(frame_.iStack_14 + 0x40);
            param_2[7] = *puRam80014a40;
            iVar1 = FUN_1053e5c4((int)(frame_.iStack_14), (short *)(param_2 + 6));
            if (iVar1 == 0) {
              iVar1 = sdfs_node_pool_find_slot((int)(frame_.iStack_14), (short *)((int)param_2 + 0x1a));
              if (iVar1 == 0) {
                iVar1 = decrement_lens_update_step(2,frame_.piStack_18);
              }
              else {
                decrement_lens_update_step(2,frame_.piStack_18);
              }
            }
            else {
              decrement_lens_update_step(2,frame_.piStack_18);
            }
          }
          else {
            decrement_lens_update_step(2,frame_.piStack_18);
          }
        }
      }
      else {
        iVar1 = -6;
      }
    }
  }
  return iVar1;
}
