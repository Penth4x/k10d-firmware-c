/* Target #143 Phase A: SettingsPairMgr (129_settings_pair_manager) verbatim consolidation (74 -> 1).
 * 0x1045b432..0x1045c816 consolidated from cpu/src/129_settings_pair_manager/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lib911_fcmp.h"
#include "gui_point.h"
#include "gui_size.h"
#include "gui_bounds.h"

/* @k10d lookup_exposure_compensation_table @ 0x1045b432
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

int lookup_exposure_compensation_table(uint32_t param_1,uint param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0;
  if ((param_2 == 1) || (param_2 == 0)) {
    if (param_3 < 0x41) {
      iVar1 = ((int)*(short *)(DAT_105a4692/*ROM*/ + (0x40 - param_3) * 2 + (param_2 & 0xffff) * 0x102) <<
              8) / 10;
    }
    else if (0xbf < param_3) {
      iVar1 = ((int)*(short *)(DAT_105a4692/*ROM*/ +
                              ((0x100U - param_3 & 0xff) + 0x40) * 2 + (param_2 & 0xffff) * 0x102)
              << 8) / 10;
    }
  }
  return iVar1;
}

/* @k10d map_mode_index_to_code_1045b524 @ 0x1045b524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t map_mode_index_to_code_1045b524(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 0:
  case 1:
  case 2:
  case 6:
  case 7:
    uVar1 = 1;
    break;
  case 3:
    uVar1 = 0;
    break;
  case 4:
    uVar1 = 3;
    break;
  case 5:
  case 10:
    uVar1 = 4;
    break;
  case 8:
  case 0xb:
    uVar1 = 6;
    break;
  case 9:
  case 0xc:
    uVar1 = 7;
    break;
  case 0xd:
  case 0xe:
    uVar1 = 5;
    break;
  case 0xf:
    uVar1 = 2;
    break;
  case 0x10:
  case 0x11:
    uVar1 = 8;
    break;
  default:
    uVar1 = 0xff;
  }
  return uVar1;
}

/* @k10d map_index_to_code_1045b55e @ 0x1045b55e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t map_index_to_code_1045b55e(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 0:
    uVar1 = 3;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 0xf;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 0xd;
    break;
  case 6:
    uVar1 = 8;
    break;
  case 7:
    uVar1 = 9;
    break;
  case 8:
    uVar1 = 0x10;
    break;
  default:
    uVar1 = 0xff;
  }
  return uVar1;
}

/* @k10d clamp_byte_plus_one @ 0x1045b596
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint clamp_byte_plus_one(uint32_t param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = param_2 + 1U & 0xff;
  }
  return uVar1;
}

/* @k10d map_mode_code_to_index_1045b5a6 @ 0x1045b5a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t map_mode_code_to_index_1045b5a6(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  param_2 = param_2 & 0xf;
  if ((param_2 == 4) || (param_2 == 8)) {
    uVar1 = 1;
  }
  else if ((param_2 == 5) || (param_2 == 9)) {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d read_two_byte_table_entry @ 0x1045b5f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint16_t read_two_byte_table_entry(uint32_t param_1,int param_2)

{
  return *(uint16_t *)(DAT_105a48b8/*ROM*/ + param_2 * 2);
}

/* @k10d find_index_in_sorted_table @ 0x1045b5fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

char find_index_in_sorted_table(uint32_t param_1,int param_2)

{
  char cVar1;
  int iVar2;
  
  cVar1 = '\0';
  iVar2 = 0;
  do {
    if (param_2 <= (int)(uint)*(ushort *)(DAT_105a48b8/*ROM*/ + iVar2)) {
      return cVar1;
    }
    iVar2 = iVar2 + 2;
    cVar1 = cVar1 + '\x01';
  } while (iVar2 < 0xb2);
  return 'X';
}

/* @k10d loop_until_flag_then_lookup @ 0x1045b626
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Iterates a state machine until a flag condition is met, then performs a table lookup
 *   and final update.
 * summary:
 *   The function enters a loop calling pack_lens_fw_update_word with a constant 0x42c80000,
 *   checking CF/ZF flags. Inside the loop, it updates two local variables via
 *   multiply_fixed_point_values_10544412 and compute_float_division with specific
 *   constants. After the loop exits, it calls count_leading_zeros to get an index, masks it
 *   to 16 bits, uses it to index a table at 0x105a2ce0, and passes the result to
 *   multiply_fixed_point_values_10544412. The specific subsystem is not identifiable from
 *   the provided callees.
 * @end */

void loop_until_flag_then_lookup(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint param_5)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  while (lib911_fcmp(param_5,0x42c80000) > 0) {   /* stock: __cmpf vs 100.0f; bls exits */
    uVar2 = multiply_fixed_point_values_10544412(uVar2,0x40549fe5);
    param_5 = compute_float_division(param_5,0x3dcccccd);
  }
  uVar1 = count_leading_zeros(param_5);
  multiply_fixed_point_values_10544412(uVar2,*(uint32_t *)((uVar1 & 0xffff) * 4 + 0x105a2ce0/*ROM*/));
  return;
}

/* @k10d cls_105a5be8_new @ 0x1045b692
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a5be8; returns param_1)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5be8 (vtable 0x105a5be8, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a5be8; returns param_1
 * @end */

cls_105a5be8 * cls_105a5be8_new(cls_105a5be8 *param_1,int *param_2)

{
  if ((param_1 != (cls_105a5be8 *)0x0) ||
     (param_1 = (cls_105a5be8 *)heap_alloc((void *)0x14), param_1 != (cls_105a5be8 *)0x0)) {
    param_1->field_0x10 = 0x105a5be8/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = (int)param_2;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    initialize_object_with_vtable_1045b8d6((void *)param_1);
  }
  return param_1;
}

/* @k10d cls_105a5be8_delete @ 0x1045b6d6
 * name: verified (structural evidence: stores vtable 0x105a5be8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a5be8 (vtable 0x105a5be8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a5be8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a5be8_delete(cls_105a5be8 *param_1,uint param_2)

{
  int *piVar1;
  int iVar2;
  
  if (param_1 != (cls_105a5be8 *)0x0) {
    param_1->field_0x10 = 0x105a5be8/*ROM*/;
    destroy_range_of_objects(param_1);
    iVar2 = *(uint32_t *)(param_1->field_0x4);
    (((vtbl_entry*)(iVar2))[3].fn)
              ((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[3].adj,param_1->field_0x0);
    if ((param_1->field_0xc != '\0') && (piVar1 = (int *)(param_1->field_0x4), piVar1 != (int *)0x0)) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_field_and_call_helper @ 0x1045b73e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies the 4-byte value at offset 4 of the first object into a stack buffer and passes
 *   it to a helper.
 * summary:
 *   Reads the word at (*param_1 + 4) and stores it in a local stack variable. It then calls
 *   insert_node_at_head with param_1, the address of that local variable, and param_2. The
 *   function acts as a thin wrapper that extracts a specific field from the first argument
 *   before delegating to the callee.
 * @end */

void copy_field_and_call_helper(int *param_1,int *param_2)

{
  uint32_t auStack_10[2];
  
  auStack_10[0] = *(uint32_t *)(*param_1 + 4);
  auStack_10[1] = auStack_10[0];
  insert_node_at_head(param_1,&auStack_10[0],param_2);
  return;
}

/* @k10d call_helper_with_object_and_field_1045b75a @ 0x1045b75a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 4-byte field from an object and passes it to a helper function.
 * summary:
 *   The function dereferences param_1 to get a base pointer, reads the 4-byte value at
 *   offset 4, and stores it in a local variable. It then calls unlink_and_copy_pointer with
 *   a stack address, the original object pointer, and the read value. The specific role of
 *   the field or the helper is not determinable from the provided pseudocode and unknown
 *   callee.
 * @end */

void call_helper_with_object_and_field_1045b75a(int *param_1)

{
  uint32_t auStack_14[3];
  
  auStack_14[0] = *(uint32_t *)(*param_1 + 4);
  auStack_14[2] = auStack_14[0];
  unlink_and_copy_pointer(&auStack_14[1],param_1,&auStack_14[0]);
  return;
}

/* @k10d copy_first_word_and_call_helper @ 0x1045b77a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies the first word of param_1 into a local variable and passes it to a helper
 *   function.
 * summary:
 *   The function reads the first 32-bit value from the pointer in param_1 and stores it in
 *   a local stack variable. It then calls insert_node_at_head with param_1, the address of
 *   the local variable, and param_2. The role of the helper function is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void copy_first_word_and_call_helper(uint32_t *param_1,int *param_2)

{
  uint32_t auStack_10[2];
  
  auStack_10[0] = *param_1;
  auStack_10[1] = auStack_10[0];
  insert_node_at_head(param_1,&auStack_10[0],param_2);
  return;
}

/* @k10d call_helper_with_first_word_1045b792 @ 0x1045b792
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies the first word of param_1, passes it to dereference_first_pointer_1045ba02, and
 *   forwards the result to unlink_and_copy_pointer.
 * summary:
 *   The function reads the first 32-bit word from the pointer in param_1 and stores it on
 *   the stack. It calls dereference_first_pointer_1045ba02 with that word, dereferences the
 *   returned pointer to get a second word, and then calls unlink_and_copy_pointer with a
 *   stack address, the original param_1, and the second word. No camera-specific behavior
 *   is evident from the pseudocode or unnamed callees.
 * @end */

void call_helper_with_first_word_1045b792(uint32_t *param_1)

{
  uint32_t *puVar1;
  /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_1c[2];
    uint32_t auStack_14[3];
  } frame_;
  frame_.auStack_1c[0] = *param_1;
  frame_.auStack_14[2] = frame_.auStack_1c[0];
  puVar1 = (uint32_t *)dereference_first_pointer_1045ba02(frame_.auStack_1c);
  frame_.auStack_14[0] = *puVar1;
  unlink_and_copy_pointer(&frame_.auStack_14[1],param_1,&frame_.auStack_14[0]);
  return;
}

/* @k10d insert_node_at_head @ 0x1045b7c0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a new node via a virtual factory call and inserts it at the head of a doubly-
 *   linked list.
 * summary:
 *   The function calls virtual slot 2 of the object pointed to by param_1[1] to allocate a
 *   new node. If the allocation succeeds, it copies data from the node pointed to by
 *   *param_2 into the new node, updates the new node's fields with the value from param_3,
 *   and links it as the new head of the list by updating the previous head's 'next' pointer
 *   and the list's head pointer. It also increments a counter stored at param_1[2].
 * @end */

bool insert_node_at_head(void *param_1,uint32_t *param_2,int *param_3)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = **(int **)((int)param_1 + 4);
  piVar1 = (int *)(((vtbl_entry*)(iVar2))[2].fn)
                            ((int)*(int **)((int)param_1 + 4) + (int)((vtbl_entry*)(iVar2))[2].adj,param_2,param_3);
  if (piVar1 != (int *)0x0) {
    piVar1[2] = *param_3;
    piVar3 = (int *)*param_2;
    piVar1[1] = (int)piVar3;
    *piVar1 = *piVar3;
    *(int **)(*piVar3 + 4) = piVar1;
    *piVar3 = (int)piVar1;
    *(int *)((int)param_1 + 8) = *(int *)((int)param_1 + 8) + 1;
  }
  return piVar1 != (int *)0x0;
}

/* @k10d unlink_and_copy_pointer @ 0x1045b80c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void unlink_and_copy_pointer(uint32_t *param_1,void *param_2,uint32_t *param_3)

{
  int iVar1;
  int *piStack_10;
  
  if (*(int *)((int)param_2 + 8) != 0) {
    swap_first_word_and_call_helper_1045b9e2((uint32_t *)&piStack_10, param_3, 0);
    *(int *)(*piStack_10 + 4) = piStack_10[1];
    *(int *)piStack_10[1] = *piStack_10;
    piStack_10[2] = 0;
    iVar1 = **(int **)((int)param_2 + 4);
    (((vtbl_entry*)(iVar1))[3].fn)
              ((int)*(int **)((int)param_2 + 4) + (int)((vtbl_entry*)(iVar1))[3].adj,piStack_10);
    *(int *)((int)param_2 + 8) = *(int *)((int)param_2 + 8) + -1;
  }
  *param_1 = *param_3;
  return;
}

/* @k10d destroy_range_of_objects @ 0x1045b870
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a range of object pointers and destroys each one via helper calls.
 * summary:
 *   Reads two pointers from the object at param_1 (offsets 0 and 4). If they differ, it
 *   loops from the second pointer down to the first, calling
 *   swap_first_word_and_call_helper_1045b9e2 to prepare a temporary and
 *   unlink_and_copy_pointer to process/destroy the current element. This pattern is typical
 *   for a container's destructor that cleans up its elements before freeing the container
 *   itself.
 * @end */

void destroy_range_of_objects(cls_105a5be8 *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  struct {
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    int iStack_10;
    int iStack_c;
  } _cfg_1c;
  int auStack_24[2];
  auStack_24[0] = *(int *)(*param_1 + 4);
  auStack_24[1] = *param_1;
  if (auStack_24[0] != auStack_24[1]) {
    _cfg_1c.iStack_10 = auStack_24[0];
    _cfg_1c.iStack_c = auStack_24[1];
    do {
      swap_first_word_and_call_helper_1045b9e2(&_cfg_1c.uStack_1c,&auStack_24[0],0);
      _cfg_1c.uStack_18 = _cfg_1c.uStack_1c;
      unlink_and_copy_pointer(&_cfg_1c.uStack_14,param_1,&_cfg_1c.uStack_18);
    } while (auStack_24[0] != auStack_24[1]);
  }
  return;
}

/* @k10d initialize_object_with_vtable_1045b8d6 @ 0x1045b8d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 16-byte object structure, allocating and constructing a sub-object if
 *   necessary.
 * summary:
 *   The function takes a pointer to a 4-word structure and initializes it. If the second
 *   word (a pointer) is null, it allocates 4 bytes from the heap and calls a constructor
 *   (cls_105a5bf8_new). It then performs a virtual call on the sub-object (slot 2) to
 *   retrieve a pointer, which is stored in the first word of the structure. The structure
 *   appears to be a wrapper or handle for the allocated object.
 * @end */

void initialize_object_with_vtable_1045b8d6(int *param_1)

{
  int *piVar1;
  cls_105a5bf8 *pcVar2;
  int iVar3;
  
  *param_1 = 0;
  *(uint8_t *)(param_1 + 3) = 0;
  param_1[2] = 0;
  piVar1 = (int *)param_1[1];
  if (piVar1 == (int *)0x0) {
    pcVar2 = (cls_105a5bf8 *)heap_alloc((void *)4);
    if (pcVar2 == (cls_105a5bf8 *)0x0) {
      pcVar2 = (cls_105a5bf8 *)0x0;
    }
    else {
      cls_105a5bf8_new(pcVar2);
    }
    param_1[1] = (int)pcVar2;
    if (pcVar2 != (cls_105a5bf8 *)0x0) {
      *(uint8_t *)(param_1 + 3) = 1;
      iVar3 = *(int *)param_1[1];
      iVar3 = (((vtbl_entry*)(iVar3))[2].fn)(param_1[1] + (int)((vtbl_entry*)(iVar3))[2].adj);
      *param_1 = iVar3;
      if (iVar3 != 0) {
        *(int *)(iVar3 + 4) = iVar3;
        *(int *)*param_1 = *param_1;
      }
    }
  }
  else {
    iVar3 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    *param_1 = iVar3;
    if (iVar3 != 0) {
      *(int *)(iVar3 + 4) = iVar3;
      *(int *)*param_1 = *param_1;
    }
  }
  return;
}

/* @k10d cls_105a5bf8_new @ 0x1045b964
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a5bf8; returns param_1)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a5bf8 (vtable 0x105a5bf8, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a5bf8; returns param_1
 * @end */

void cls_105a5bf8_new(cls_105a5bf8 *param_1)

{
  if ((param_1 != (cls_105a5bf8 *)0x0) ||
     (param_1 = (cls_105a5bf8 *)heap_alloc((void *)4), param_1 != (cls_105a5bf8 *)0x0)) {
    param_1->field_0x0 = 0x105a5bf8/*ROM*/;
  }
  return;
}

/* @k10d delete_object_if_flagged_1045b984 @ 0x1045b984
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Stores the class vtable pointer into the object and frees it if the low bit of param_2
 *   is set.
 * summary:
 *   This is virtual slot 1 of cls_105a5bf8, acting as a C++ deleting destructor. It first
 *   writes the vtable address 0x105a5bf8 into the object header (param_1), then calls
 *   heap_free on the object if param_2 & 1 is non-zero. The heap_free callee is verified to
 *   be the operator delete used by C++ deleting destructors. The function returns void and
 *   does not perform any camera-specific operations.
 * @end */

void delete_object_if_flagged_1045b984(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105a5bf8/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d alloc_zeroed_three_word_block @ 0x1045b9a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void alloc_zeroed_three_word_block(void)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)heap_alloc((void *)0xc);
  if (puVar1 != (uint32_t *)0x0) {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
  }
  return;
}

/* @k10d free_heap_block_if_nonzero @ 0x1045b9c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void free_heap_block_if_nonzero(uint32_t param_1,int param_2)

{
  if (param_2 != 0) {
    heap_free((void *)(param_2));
  }
  return;
}

/* @k10d advance_pointer_to_next_1045b9d8 @ 0x1045b9d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Advances a pointer to the next element by dereferencing the offset stored at +4.
 * summary:
 *   The function takes a pointer to a pointer (param_1) and updates it to point to the
 *   value stored at offset 4 of the current target. This is a standard linked-list or queue
 *   node advancement operation. No other side effects or MMIO writes are present.
 * @end */

void advance_pointer_to_next_1045b9d8(int *param_1)

{
  *param_1 = *(int *)(*param_1 + 4);
  return;
}

/* @k10d swap_first_word_and_call_helper_1045b9e2 @ 0x1045b9e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Saves the first word of param_2, calls a helper on param_2, then stores the saved word
 *   into param_1.
 * summary:
 *   Reads *param_2 into a local, invokes advance_pointer_to_next_1045b9d8 with param_2 as
 *   its sole argument, and writes the saved value to *param_1. The callee's role is
 *   unknown, so the overall operation is a save-call-store sequence on two pointer
 *   arguments. No camera-specific behavior is evident from the pseudocode or callees.
 * @end */

void swap_first_word_and_call_helper_1045b9e2(uint32_t *param_1, uint32_t *param_2, uint32_t param_x2)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  advance_pointer_to_next_1045b9d8(param_2);
  *param_1 = uVar1;
  return;
}

/* @k10d dereference_first_pointer_1045ba02 @ 0x1045ba02
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Replaces the first word of the pointed-to structure with the value at the address
 *   stored in that word.
 * summary:
 *   The function takes a pointer to a pointer (param_1), dereferences the first word to get
 *   an address, reads the value at that address, and writes it back into the first word of
 *   the structure. It then returns the original pointer. This is a classic indirect pointer
 *   dereference or 'chase' operation, often used to resolve a level of indirection in a
 *   data structure. No other side effects or callees are present.
 * @end */

uint32_t * dereference_first_pointer_1045ba02(uint32_t *param_1)

{
  *param_1 = *(uint32_t *)*param_1;
  return param_1;
}

/* @k10d swap_first_word_and_call_helper_1045ba0c @ 0x1045ba0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void swap_first_word_and_call_helper_1045ba0c(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  dereference_first_pointer_1045ba02(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d get_pointer_offset_eight_1045ba2a @ 0x1045ba2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Returns the value of the first element of the input pointer plus 8.
 * summary:
 *   The function dereferences the input pointer param_1 and adds the constant 8 to the
 *   result. It has no callees and performs no side effects. The specific role of this
 *   offset calculation is not determinable from the provided pseudocode.
 * @end */

int get_pointer_offset_eight_1045ba2a(int *param_1)

{
  return *param_1 + 8;
}

/* @k10d copy_single_word_to_heap_1045ba30 @ 0x1045ba30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void copy_single_word_to_heap_1045ba30(uint32_t *param_1,uint32_t *param_2)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = *param_2;
  }
  return;
}

/* @k10d advance_pointer_to_next_1045ba52 @ 0x1045ba52
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Advances a pointer to the next element by dereferencing the offset stored at +4.
 * summary:
 *   The function takes a pointer to a pointer (param_1) and updates it to point to the
 *   value stored at offset +4 of the current target. This is a generic pointer manipulation
 *   operation, likely used for traversing linked structures or advancing through a buffer.
 *   No camera-specific subsystems or MMIO registers are involved.
 * @end */

void advance_pointer_to_next_1045ba52(int *param_1)

{
  *param_1 = *(int *)(*param_1 + 4);
  return;
}

/* @k10d swap_and_call_helper_1045ba5e @ 0x1045ba5e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Reads the first word of param_2, calls advance_pointer_to_next_1045ba52 on param_2,
 *   then stores the saved word into param_5.
 * summary:
 *   The function captures *param_2 into a local, invokes the single callee
 *   advance_pointer_to_next_1045ba52 with param_2 as its argument, and writes the captured
 *   value to *param_5. param_1, param_3, and param_4 are unused. The callee's role is
 *   unknown, so the overall behavior is a save-call-store pattern on two pointer arguments.
 * @end */

void swap_and_call_helper_1045ba5e(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  advance_pointer_to_next_1045ba52(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d dereference_first_pointer_1045ba7c @ 0x1045ba7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void dereference_first_pointer_1045ba7c(uint32_t *param_1)

{
  *param_1 = *(uint32_t *)*param_1;
  return;
}

/* @k10d swap_first_word_and_call_helper_1045ba86 @ 0x1045ba86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void swap_first_word_and_call_helper_1045ba86(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  dereference_first_pointer_1045ba7c(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d get_pointer_offset_eight_1045baa4 @ 0x1045baa4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Returns the value of the first pointer's first element plus 8.
 * summary:
 *   The function dereferences the input pointer param_1 and adds the constant 8 to the
 *   result. It has no callees and performs no side effects. The specific role of the
 *   returned value is not determinable from the pseudocode alone.
 * @end */

int get_pointer_offset_eight_1045baa4(int *param_1)

{
  return *param_1 + 8;
}

/* @k10d copy_single_word_to_heap_1045baaa @ 0x1045baaa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void copy_single_word_to_heap_1045baaa(uint32_t *param_1,uint32_t *param_2)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = *param_2;
  }
  return;
}

/* @k10d call_helper_and_return_param_1045bacc @ 0x1045bacc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t * call_helper_and_return_param_1045bacc(uint32_t *param_1)

{
  dereference_first_pointer_1045ba02(param_1);
  return param_1;
}

/* @k10d swap_and_call_helper_1045bade @ 0x1045bade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void swap_and_call_helper_1045bade(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  call_helper_and_return_param_1045bacc(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d call_helper_and_return_param_1045bafc @ 0x1045bafc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper function and returns the input parameter unchanged.
 * summary:
 *   The function invokes advance_pointer_to_next_1045b9d8 with no arguments and then
 *   returns param_1. The specific role of the helper is unknown, so the behavior is
 *   described mechanically as a wrapper that performs a side effect via the callee and
 *   passes through the input pointer.
 * @end */

void * call_helper_and_return_param_1045bafc(void *param_1)
{
  advance_pointer_to_next_1045b9d8((int *)(uint32_t)param_1);
  return param_1;
}

/* @k10d swap_and_call_helper_1045bb0e @ 0x1045bb0e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Reads the first word of param_2, calls a helper on param_2, then stores the saved word
 *   into param_5.
 * summary:
 *   The function dereferences param_2 into a local, invokes
 *   call_helper_and_return_param_1045bafc with param_2 as its sole argument, and writes the
 *   previously saved value to the location pointed to by param_5. Parameters param_1,
 *   param_3, and param_4 are unused. The callee call_helper_and_return_param_1045bafc is
 *   not named, so the specific subsystem role is unknown.
 * @end */

void swap_and_call_helper_1045bb0e(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  call_helper_and_return_param_1045bafc(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d call_two_helpers_with_param_1045bb2c @ 0x1045bb2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies the first parameter to a local and passes it to two unnamed helper functions.
 * summary:
 *   The function stores *param_1 into a stack variable and calls
 *   dereference_first_pointer_1045ba02 with a pointer to that local. It then calls
 *   get_pointer_offset_eight_1045ba2a with no arguments. No camera-specific behavior is
 *   evident from the pseudocode or the unnamed callees.
 * @end */

void call_two_helpers_with_param_1045bb2c(uint32_t *param_1)

{
  uint32_t uStack_c;
  
  uStack_c = *param_1;
  get_pointer_offset_eight_1045ba2a((int *)(uint32_t)dereference_first_pointer_1045ba02(&uStack_c));
  return;
}

/* @k10d call_helper_and_return_param_1045bb42 @ 0x1045bb42
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void * call_helper_and_return_param_1045bb42(void *param_1)
{
  dereference_first_pointer_1045ba7c((uint32_t *)(uint32_t)param_1);
  return param_1;
}

/* @k10d swap_and_call_helper_1045bb54 @ 0x1045bb54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void swap_and_call_helper_1045bb54(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  call_helper_and_return_param_1045bb42(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d call_helper_and_return_param_1045bb72 @ 0x1045bb72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper function and returns the input parameter unchanged.
 * summary:
 *   The function invokes advance_pointer_to_next_1045ba52 with no arguments, then returns
 *   param_1 in the return register. The role of the callee is unknown, so the specific
 *   subsystem behavior cannot be determined.
 * @end */

void * call_helper_and_return_param_1045bb72(void *param_1)
{
  advance_pointer_to_next_1045ba52((int *)(uint32_t)param_1);
  return param_1;
}

/* @k10d swap_first_word_and_call_helper_1045bb84 @ 0x1045bb84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void swap_first_word_and_call_helper_1045bb84(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5)

{
  uint32_t uVar1;
  
  uVar1 = *param_2;
  call_helper_and_return_param_1045bb72(param_2);
  *param_5 = uVar1;
  return;
}

/* @k10d call_two_helpers_with_param_1045bba2 @ 0x1045bba2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies the first word of param_1 onto the stack and passes it to two unnamed helper
 *   functions.
 * summary:
 *   The function reads *param_1 into a local variable, calls
 *   dereference_first_pointer_1045ba7c with a pointer to that local, then calls
 *   get_pointer_offset_eight_1045baa4 with no arguments. No camera-specific behavior is
 *   evident from the pseudocode or the unnamed callees.
 * @end */

void call_two_helpers_with_param_1045bba2(uint32_t *param_1)

{
  uint32_t uStack_c;
  
  uStack_c = *param_1;
  dereference_first_pointer_1045ba7c(&uStack_c);
  get_pointer_offset_eight_1045baa4((int *)&uStack_c);
  return;
}

/* @k10d update_min_max_bounds @ 0x1045bbcc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int update_min_max_bounds(int param_1)

{
  int iVar1;
  
  param_1 = param_1 + _DAT_8000fe44/*SDRAM*/;
  if ((param_1 < 0x19001) && (-1 < param_1)) {
    iVar1 = _DAT_8000fe44/*SDRAM*/ + -0x7ffd0f6c;
    _DAT_8000fe44/*SDRAM*/ = param_1;
    if ((int)_DAT_8000fe48/*SDRAM*/ < param_1) {
      _DAT_8000fe48/*SDRAM*/ = param_1;
    }
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

/* @k10d return_zero_stub_1045bc04 @ 0x1045bc04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_1045bc04(uint32_t param_x0)

{
  return 0;
}

/* @k10d return_zero_stub_1045bc08 @ 0x1045bc08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_1045bc08(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)

{
  return 0;
}

/* @k10d empty_noop_function_1045bc0c @ 0x1045bc0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t empty_noop_function_1045bc0c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d copy_four_words_to_param1 @ 0x1045c0a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void copy_four_words_to_param1(int param_1,uint32_t param_2)

{
  int iVar1;
  uint8_t auStack_18 [16];
  int iVar2;
  
  gui_point_add((GuiPoint *)(void *)auStack_18, (const GuiPoint *)(const void *)param_1, (const GuiPoint *)(const void *)param_2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(((uint8_t *)auStack_18 + -0x4) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  gui_point_delete((GuiPoint *)(void *)auStack_18, 2);
  return;
}

/* @k10d forward_two_args_to_helper_1045c0e4 @ 0x1045c0e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments unchanged to store_word_to_pointer_1045bd48 and returns.
 * summary:
 *   A one-line wrapper that calls store_word_to_pointer_1045bd48 with param_1 and param_2
 *   and returns void. No local state, no side effects beyond the callee. The callee's role
 *   is unknown, so no subsystem can be inferred.
 * @end */

void forward_two_args_to_helper_1045c0e4(uint32_t *param_1,uint32_t param_2)

{
  gui_point_set_x((GuiPoint *)(void *)param_1, param_2);
  return;
}

/* @k10d call_single_helper_1045c0f2 @ 0x1045c0f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_first_word_1045bd4c with the given pointer and returns its result unchanged.
 * summary:
 *   A one-line wrapper that forwards its single pointer argument to
 *   read_first_word_1045bd4c and returns the callee's return value in r4. No local state is
 *   modified and no other side effects are visible. The role of the underlying helper is
 *   unknown, so this function's behavior is purely pass-through.
 * @end */

uint32_t call_single_helper_1045c0f2(uint32_t *param_1)

{
  uint32_t uVar1;
  
  uVar1 = gui_point_get_x((const GuiPoint *)(const void *)param_1);
  return uVar1;
}

/* @k10d call_single_helper_1045c100 @ 0x1045c100
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Forwards two arguments to a single callee and returns.
 * summary:
 *   The function takes a pointer and an undefined4 value and passes them directly to
 *   write_field_at_offset_four_1045bd50. It performs no other operations, local state
 *   changes, or side effects beyond the call. The role of the callee is unknown, so the
 *   wrapper's specific subsystem cannot be determined.
 * @end */

void call_single_helper_1045c100(void *param_1,uint32_t param_2)

{
  gui_point_set_y((GuiPoint *)(void *)param_1, param_2);
  return;
}

/* @k10d call_single_helper_with_param_1045c10e @ 0x1045c10e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Passes its single argument to get_second_word_of_struct and returns the result
 *   unchanged.
 * summary:
 *   A one-line wrapper that forwards param_1 to get_second_word_of_struct and returns the
 *   callee's return value in r4. No local state, no side effects beyond the callee. The
 *   role of get_second_word_of_struct is unknown, so no subsystem can be inferred.
 * @end */

uint32_t call_single_helper_with_param_1045c10e(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = gui_point_get_y((const GuiPoint *)(const void *)param_1);
  return uVar1;
}

/* @k10d subtract_and_write_offset @ 0x1045c11c
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Subtracts a value derived from param_1 from param_2 and passes the result to a helper.
 * summary:
 *   The function calls read_first_word_1045bd4c with param_1 to obtain an integer value. It
 *   then calls store_value_to_pointer_1045c510 with param_1 + 2 and the difference between
 *   param_2 and the result of the first call. The specific roles of the callees and the
 *   data structures are unknown.
 * @end */

void subtract_and_write_offset(uint32_t *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = gui_point_get_x((const GuiPoint *)(const void *)param_1);
  gui_size_set_width((GuiSize *)(void *)(uintptr_t)(param_1 + 2), param_2 - iVar1);
  return;
}

/* @k10d sum_two_struct_fields @ 0x1045c142
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

int sum_two_struct_fields(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = gui_point_get_x((const GuiPoint *)(const void *)param_1);
  iVar2 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(param_1 + 2));
  return iVar1 + iVar2;
}

/* @k10d adjust_field_by_delta @ 0x1045c168
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from an object, subtracts it from a parameter, and writes the result to
 *   an offset field.
 * summary:
 *   The function calls get_second_word_of_struct with param_1 to retrieve an integer value.
 *   It then calls write_field_at_offset_four_1045c518, passing a pointer to param_1 + 8 and
 *   the difference between param_2 and the retrieved value. This pattern suggests updating
 *   a field at offset 8 with a delta or corrected value.
 * @end */

void adjust_field_by_delta(void *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = gui_point_get_y((const GuiPoint *)(const void *)param_1);
  gui_size_set_height((GuiSize *)(void *)((int)param_1 + 8), param_2 - iVar1);
  return;
}

/* @k10d sum_two_object_fields @ 0x1045c18e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

int sum_two_object_fields(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = gui_point_get_y((const GuiPoint *)(const void *)param_1);
  iVar2 = gui_size_get_height((const GuiSize *)(const void *)((int)param_1 + 8));
  return iVar1 + iVar2;
}

/* @k10d read_field_at_offset_8_1045c1b4 @ 0x1045c1b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_8_1045c1b4(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)(param_1 + 8));
  return uVar1;
}

/* @k10d increment_callee_result_1045c1c4 @ 0x1045c1c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_field_at_offset_8_1045c1b4 and returns its result plus one.
 * summary:
 *   The function takes no explicit arguments, invokes the single callee
 *   read_field_at_offset_8_1045c1b4, and returns the callee's return value incremented by
 *   1. No other operations, memory accesses, or side effects are visible in the pseudocode.
 *   The role of read_field_at_offset_8_1045c1b4 is unknown, so the camera subsystem context
 *   cannot be determined.
 * @end */

int increment_callee_result_1045c1c4(int r4_in)

{
  int iVar1;
  
  iVar1 = read_field_at_offset_8_1045c1b4(r4_in);
  return iVar1 + 1;
}

/* @k10d call_helper_with_offset_pointer_1045c1ce @ 0x1045c1ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Passes a pointer to the 8th byte of param_1 to read_struct_field_at_offset_4 and
 *   returns its result.
 * summary:
 *   This is a one-line wrapper that computes param_1 + 8 and forwards it as a void pointer
 *   to read_struct_field_at_offset_4. The return value of the callee is returned directly
 *   to the caller. No other side effects or globals are touched.
 * @end */

uint32_t call_helper_with_offset_pointer_1045c1ce(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)(param_1 + 8));
  return uVar1;
}

/* @k10d increment_callee_result_1045c1de @ 0x1045c1de
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_struct_field_at_offset_4 with param_1+8 and returns the result plus one.
 * summary:
 *   The function passes a pointer offset by 8 bytes from param_1 to
 *   read_struct_field_at_offset_4, takes the returned integer, and returns that value
 *   incremented by 1. No other side effects or globals are touched. The role of
 *   read_struct_field_at_offset_4 is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

int increment_callee_result_1045c1de(void *param_1)

{
  int iVar1;
  
  iVar1 = gui_size_get_height((const GuiSize *)(const void *)((int)param_1 + 8));
  return iVar1 + 1;
}

/* @k10d compute_and_store_two_offsets @ 0x1045c1f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

void compute_and_store_two_offsets(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 int param_5)

{
  struct {   /* the stock frame: SP-0x1c .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_14[3];
    uint8_t _pad_14[8];
  } _frm;
  int iVar1;
  uint uVar2;
  uint32_t *puVar3;
  int iVar4;
  
  puVar3 = _frm.auStack_14 + 1;
  gui_point_new_default((GuiPoint *)(void *)puVar3);
  iVar1 = gui_point_get_x((const GuiPoint *)(const void *)param_2);
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(param_2 + 2));
  gui_point_set_x((GuiPoint *)(void *)puVar3, iVar1 + (uVar2 >> 1));
  iVar1 = gui_point_get_y((const GuiPoint *)(const void *)param_2);
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(param_2 + 2));
  gui_point_set_y((GuiPoint *)(void *)puVar3, iVar1 + (uVar2 >> 1));
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1) = *(uint32_t *)((int)_frm.auStack_14 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  gui_point_delete((GuiPoint *)(void *)puVar3, 2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + param_5) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}

/* @k10d FUN_1045c290 @ 0x1045c290
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 129_settings_pair_manager (address-natural: after compute_and_store_two_offsets 0x1045c1f2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1045c290(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}

/* @k10d compute_min_of_four_values @ 0x1045c2a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Computes the minimum of four values derived from two input pointers and calls a helper
 *   with the result.
 * summary:
 *   The function calls four helper functions (call_single_helper_1045c0f2,
 *   call_single_helper_with_param_1045c10e, sum_two_struct_fields, sum_two_object_fields)
 *   on param_2 and param_3 to extract four scalar values. It determines the minimum value
 *   among these four results. If the minimum is less than a threshold (implied by the
 *   logic), it calls set_two_point_deltas with zeros and returns 0; otherwise, it calls
 *   set_two_point_deltas with the computed values and returns 1. The specific camera
 *   subsystem is not identifiable from the provided callees or code structure.
 * @end */

uint32_t compute_min_of_four_values(uint32_t *param_1,uint32_t *param_2,uint32_t *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t *puVar5;
  int iVar6;
  uint32_t uVar7;
  int *piVar8;
  uint32_t auStack_2c[1];
  
  piVar8 = (int *)auStack_2c;
  iVar1 = call_single_helper_1045c0f2(param_2);
  iVar2 = call_single_helper_1045c0f2(param_3);
  puVar5 = param_2;
  if (iVar1 < iVar2) {
    puVar5 = param_3;
  }
  iVar1 = call_single_helper_1045c0f2(puVar5);
  iVar2 = call_single_helper_with_param_1045c10e((int)param_2);
  iVar3 = call_single_helper_with_param_1045c10e((int)param_3);
  puVar5 = param_2;
  if (iVar2 < iVar3) {
    puVar5 = param_3;
  }
  iVar2 = call_single_helper_with_param_1045c10e((int)puVar5);
  iVar3 = sum_two_struct_fields(param_2);
  iVar4 = sum_two_struct_fields(param_3);
  puVar5 = param_2;
  if (iVar4 < iVar3) {
    puVar5 = param_3;
  }
  iVar3 = sum_two_struct_fields(puVar5);
  iVar4 = sum_two_object_fields(param_2);
  iVar6 = sum_two_object_fields(param_3);
  if (iVar6 < iVar4) {
    param_2 = param_3;
  }
  iVar4 = sum_two_object_fields(param_2);
  if ((iVar3 < iVar1) || (iVar4 < iVar2)) {
    *piVar8 = 0;
    gui_bounds_set_ltrb((GuiBounds *)(void *)param_1, 0, 0, 0, *piVar8);
    uVar7 = 0;
  }
  else {
    *piVar8 = iVar4;
    gui_bounds_set_ltrb((GuiBounds *)(void *)param_1, iVar1, iVar2, iVar3, *piVar8);
    uVar7 = 1;
  }
  return uVar7;
}

/* @k10d pick_min_of_four_fields @ 0x1045c340
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Computes the minimum of four scalar fields from two objects and passes them to a
 *   helper.
 * summary:
 *   The function calls four accessor functions (call_single_helper_1045c0f2,
 *   call_single_helper_with_param_1045c10e, sum_two_struct_fields, sum_two_object_fields)
 *   on param_2 and param_3. For each accessor, it compares the two returned values and
 *   selects the smaller one. It then calls set_two_point_deltas with param_1 and the four
 *   selected minimum values as arguments, returning 1.
 * @end */

uint32_t pick_min_of_four_fields(uint32_t *param_1,uint32_t *param_2,uint32_t *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t *puVar5;
  int iVar6;
  int *piVar7;
  uint32_t auStack_28[1];
  
  piVar7 = (int *)auStack_28;
  iVar1 = call_single_helper_1045c0f2(param_2);
  iVar2 = call_single_helper_1045c0f2(param_3);
  puVar5 = param_2;
  if (iVar2 < iVar1) {
    puVar5 = param_3;
  }
  iVar1 = call_single_helper_1045c0f2(puVar5);
  iVar2 = call_single_helper_with_param_1045c10e((int)param_2);
  iVar3 = call_single_helper_with_param_1045c10e((int)param_3);
  puVar5 = param_2;
  if (iVar3 < iVar2) {
    puVar5 = param_3;
  }
  iVar2 = call_single_helper_with_param_1045c10e((int)puVar5);
  iVar3 = sum_two_struct_fields(param_2);
  iVar4 = sum_two_struct_fields(param_3);
  puVar5 = param_2;
  if (iVar3 < iVar4) {
    puVar5 = param_3;
  }
  iVar3 = sum_two_struct_fields(puVar5);
  iVar4 = sum_two_object_fields(param_2);
  iVar6 = sum_two_object_fields(param_3);
  if (iVar4 < iVar6) {
    param_2 = param_3;
  }
  iVar4 = sum_two_object_fields(param_2);
  *piVar7 = iVar4;
  gui_bounds_set_ltrb((GuiBounds *)(void *)param_1, iVar1, iVar2, iVar3, *piVar7);
  return 1;
}

/* @k10d read_first_word_1045c66c @ 0x1045c66c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint16_t read_first_word_1045c66c(uint16_t *param_1)

{
  return *param_1;
}

/* @k10d read_byte_at_offset_two @ 0x1045c670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_two(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 2);
}

/* @k10d read_byte_at_offset_three @ 0x1045c676
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_three(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 3);
}

/* @k10d compute_checksum_byte @ 0x1045c67c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Computes a single checksum byte from a 4-byte input structure and stores it at offset
 *   2.
 * summary:
 *   The function reads a 16-bit value and a byte from the input pointer. It applies a
 *   series of arithmetic operations, including division, bit shifts, and a modulo 7
 *   operation, to generate a result. This result is written back to the third byte of the
 *   input structure and returned. The specific arithmetic logic does not clearly map to a
 *   standard camera subsystem function without further context.
 * @end */

uint compute_checksum_byte(ushort *param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)*param_1;
  uVar1 = (uint)*(byte *)(param_1 + 1);
  if (uVar1 < 3) {
    uVar2 = uVar2 - 1;
    uVar1 = uVar1 + 0xc;
  }
  uVar1 = (int)((uVar1 * 0xd + 8) / 5 + (uint)*(byte *)((int)param_1 + 3) +
               ((int)uVar2 / 400 - (int)uVar2 / 100) +
               ((int)(((uint)((int)uVar2 >> 1) >> 0x1e) + uVar2) >> 2) + uVar2) % 7;
  *(char *)(param_1 + 2) = (char)uVar1;
  return uVar1 & 0xff;
}

/* @k10d read_byte_at_offset_5 @ 0x1045c7f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_5(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 5);
}

/* @k10d read_byte_at_offset_six @ 0x1045c7fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_six(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 6);
}

/* @k10d read_byte_at_offset_seven @ 0x1045c802
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_seven(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 7);
}

/* @k10d FUN_1045c808 @ 0x1045c808
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 129_settings_pair_manager (address-natural: after read_byte_at_offset_seven 0x1045c802)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
byte FUN_1045c808(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 5);
  if (0xb < bVar1) {
    bVar1 = bVar1 - 0xc;
  }
  return bVar1;
}

/* @k10d FUN_1045c816 @ 0x1045c816
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 129_settings_pair_manager (address-natural: after FUN_1045c808 0x1045c808)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_1045c816(int param_1)

{
  return 0xb < *(byte *)(param_1 + 5);
}
