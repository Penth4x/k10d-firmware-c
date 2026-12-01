/* @k10d invoke_virtual_slot_on_four_object_arrays @ 0x1036c7da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 020_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_on_four_object_arrays(int obj_array)

{
  int **obj_ptrs = (int **)obj_array;
  int block_word_off;
  int blocks_left;
  int obj;
  vtbl_entry *vtbl;
  int adj;

  blocks_left = 3;
  block_word_off = 0;
  do {
    obj = (int)obj_ptrs[block_word_off + 0];
    vtbl = (vtbl_entry *)(*(int *)obj);
    adj = (int)(short)vtbl[6].adj;
    vtbl[6].fn(obj + adj);

    obj = (int)obj_ptrs[block_word_off + 1];
    vtbl = (vtbl_entry *)(*(int *)obj);
    adj = (int)(short)vtbl[6].adj;
    vtbl[6].fn(obj + adj);

    obj = (int)obj_ptrs[block_word_off + 2];
    vtbl = (vtbl_entry *)(*(int *)obj);
    adj = (int)(short)vtbl[6].adj;
    vtbl[6].fn(obj + adj);

    obj = (int)obj_ptrs[block_word_off + 3];
    vtbl = (vtbl_entry *)(*(int *)obj);
    adj = (int)(short)vtbl[6].adj;
    block_word_off = block_word_off + 4;
    vtbl[6].fn(obj + adj);

    blocks_left = blocks_left + -1;
  } while (-1 < blocks_left);
  invoke_virtual_slot_9_1036c3f8();
  return;
}
