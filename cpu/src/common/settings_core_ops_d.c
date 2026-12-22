/*
 * SettingsCoreOpsD (72 core settings helpers from 167_, VA 0x10476f02..0x104780b0)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x10476f02..0x104780b0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_d.h"
#include "fat_dev_iface.h"
#include "rtos_heap_pool.h"
#include "ptr_vec.h"
#include "object_base.h"
#include "dcf_reply_buf.h"
#include "settings_core_ops_a.h"
#include "settings_core_ops_b.h"
#include "settings_core_ops_c.h"
#include "settings_core_ops_e.h"
#include "settings_core_ops_f.h"

/* @k10d free_if_flag_set_10476f02 @ 0x10476f02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_if_flag_set_10476f02(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d construct_cls_105aa4c0 @ 0x10476f1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes an instance of class cls_105aa4c0, setting its vtable pointer
 *   and member fields.
 * summary:
 *   This function acts as a constructor for class cls_105aa4c0. It first attempts to use
 *   the provided pointer (param_1) or allocates a new 0x10-byte block via
 *   allocate_heap_pool_block_10477182 if param_1 is null. It then calls the base class
 *   constructor fat_dev_iface_new, sets the vtable pointer to 0x105aa4c0, and initializes
 *   specific member fields to 0, 0xffff, and 0. The caller allocate_and_link_event_object
 *   invokes this to create an object of this type.
 * @end */

cls_105aae4c * construct_cls_105aa4c0(cls_105aae4c *param_1)

{
  if ((param_1 != (cls_105aae4c *)0x0) ||
     (param_1 = (cls_105aae4c *)allocate_heap_pool_block_10477182((void *)0x10), param_1 != (cls_105aae4c *)0x0)) {
    fat_dev_iface_new((FatDevIface *)(uintptr_t)(param_1));
    param_1->field_0x0 = 0x105aa4c0/*ROM*/;
    *(uint16_t *)&param_1[1].field_0x0 = 0;
    *(uint16_t *)((int)&param_1[1].field_0x0 + 2) = 0xffff;
    param_1[2].field_0x0 = 0;
    *(uint8_t *)&param_1[3].field_0x0 = 0;
  }
  return param_1;
}

/* @k10d construct_cls_105aa4c0_object @ 0x10476f60
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object of class cls_105aa4c0 by setting its vtable pointer and calling
 *   the base class constructor.
 * summary:
 *   Checks if the object pointer is non-null. If valid, writes the vtable address
 *   0x105aa4c0 to the object's first word. Calls fat_dev_iface_delete, which
 *   is the verified virtual method slot 1 (constructor) of the base class cls_105aae4c,
 *   passing 0 as an argument. If the second parameter's least significant bit is set, calls
 *   release_heap_block_104771a2 on the object, likely for additional initialization or
 *   activation.
 * @end */

__attribute__((noinline, noipa)) void construct_cls_105aa4c0_object(uint32_t *param_1,uint param_2)

{
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105aa4c0/*ROM*/;
    fat_dev_iface_delete((FatDevIface *)(uintptr_t)(param_1), 0);
    if ((param_2 & 1) != 0) {
      release_heap_block_104771a2(param_1);
    }
  }
  return;
}

/* @k10d FUN_10476f90 @ 0x10476f90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 167_settings_manager (address-natural: after construct_cls_105aa4c0_object 0x10476f60)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10476f90(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc);
}

/* @k10d test_two_bit_flags @ 0x10476f96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t test_two_bit_flags(void *param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  
  if (param_2 != -1) {
    uVar1 = *(ushort *)((int)param_1 + 4);
    uVar2 = make_bit_mask_from_index(param_1,(byte)param_2);
    if (((uVar1 & uVar2) != 0) &&
       (uVar1 = *(ushort *)((int)param_1 + 6), uVar2 = make_bit_mask_from_index(param_1,(byte)param_2),
       (uVar1 & uVar2) != 0)) {
      return 1;
    }
  }
  return 0;
}

/* @k10d iterate_virtual_method_until_nonzero @ 0x10476fce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

int iterate_virtual_method_until_nonzero(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  param_1[2] = 0;
  uVar2 = 0;
  do {
    iVar1 = (((vtbl_entry*)(*param_1))[3].fn)((int)((vtbl_entry*)(*param_1))[3].adj + (int)param_1,uVar2);
    if (iVar1 != 0) {
      iVar1 = param_1[2];
      param_1[2] = iVar1 + 1;
      return iVar1;
    }
    uVar2 = param_1[2] + 1;
    param_1[2] = uVar2;
  } while (uVar2 < 0x10);
  return -1;
}

/* @k10d poll_virtual_method_until_nonzero @ 0x10477018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

int poll_virtual_method_until_nonzero(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1[2];
  while( true ) {
    if (0xf < uVar2) {
      return -1;
    }
    iVar1 = (((vtbl_entry*)(*param_1))[3].fn)((int)((vtbl_entry*)(*param_1))[3].adj + (int)param_1,uVar2);
    if (iVar1 != 0) break;
    uVar2 = param_1[2] + 1;
    param_1[2] = uVar2;
  }
  iVar1 = param_1[2];
  param_1[2] = iVar1 + 1;
  return iVar1;
}

/* @k10d invoke_virtual_slot_4_10477064 @ 0x10477064
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 4 of an object and returns true if the result is not -1.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointed to by param_1,
 *   specifically invoking slot 4 (offset 0x24 in the vtable). It preserves the value of
 *   param_1[2] across the call by saving and restoring it, which suggests the callee may
 *   modify that field. The return value is a boolean indicating whether the virtual method
 *   returned a value other than -1. No specific camera subsystem or hardware interaction is
 *   evident from the pseudocode alone.
 * @end */

bool invoke_virtual_slot_4_10477064(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1[2];
  iVar1 = (((vtbl_entry*)(*param_1))[4].fn)((int)((vtbl_entry*)(*param_1))[4].adj + (int)param_1);
  param_1[2] = iVar2;
  return iVar1 != -1;
}

/* @k10d count_set_bits_in_mask @ 0x10477094
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

short count_set_bits_in_mask(void *param_1)

{
  ushort uVar1;
  short sVar2;
  
  sVar2 = 0;
  uVar1 = 0;
  do {
    sVar2 = sVar2 + (ushort)((1 << ((byte)uVar1 & 0x1f) &
                             (uint)(*(ushort *)((int)param_1 + 4) & *(ushort *)((int)param_1 + 6)))
                            != 0);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x10);
  return sVar2;
}

/* @k10d toggle_bit_in_two_word_flags @ 0x104770c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t toggle_bit_in_two_word_flags(void *param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  byte bVar3;
  uint32_t uVar4;
  
  uVar4 = 0;
  if (param_2 != -1) {
    uVar1 = *(ushort *)((int)param_1 + 4);
    bVar3 = (byte)param_2;
    uVar2 = make_bit_mask_from_index(param_1,bVar3);
    if ((uVar1 & uVar2) == 0) {
      uVar2 = make_bit_mask_from_index(param_1,bVar3);
      *(ushort *)((int)param_1 + 4) = *(ushort *)((int)param_1 + 4) | (ushort)uVar2;
      uVar2 = make_bit_mask_from_index(param_1,bVar3);
      *(ushort *)((int)param_1 + 6) = *(ushort *)((int)param_1 + 6) | (ushort)uVar2;
      uVar4 = 1;
    }
    else {
      uVar2 = make_bit_mask_from_index(param_1,bVar3);
      *(ushort *)((int)param_1 + 6) = *(ushort *)((int)param_1 + 6) & ((ushort)uVar2 ^ 0xffff);
    }
  }
  return uVar4;
}

/* @k10d clear_and_set_flag_bit_1047712a @ 0x1047712a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a bit in a 16-bit field at offset 4 and sets the corresponding bit in a field at
 *   offset 6 if the bit is currently set.
 * summary:
 *   The function takes a pointer to a structure and a bit index (param_2). It calls
 *   make_bit_mask_from_index to get a bitmask for the specified bit index. If the bit is
 *   set in the 16-bit value at offset 4 of the structure, it clears that bit in the
 *   offset-4 field and sets the same bit in the 16-bit value at offset 6. It returns 1 if
 *   the operation was performed, 0 otherwise. The specific role of the structure and the
 *   meaning of the two fields are not determinable from the pseudocode alone.
 * @end */

uint32_t clear_and_set_flag_bit_1047712a(void *param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  byte bVar3;
  uint32_t uVar4;
  
  uVar4 = 0;
  if (param_2 != -1) {
    uVar1 = *(ushort *)((int)param_1 + 4);
    bVar3 = (byte)param_2;
    uVar2 = make_bit_mask_from_index(param_1,bVar3);
    if ((uVar1 & uVar2) != 0) {
      uVar2 = make_bit_mask_from_index(param_1,bVar3);
      *(ushort *)((int)param_1 + 4) = *(ushort *)((int)param_1 + 4) & ((ushort)uVar2 ^ 0xffff);
      uVar2 = make_bit_mask_from_index(param_1,bVar3);
      *(ushort *)((int)param_1 + 6) = *(ushort *)((int)param_1 + 6) | (ushort)uVar2;
      uVar4 = 1;
    }
  }
  return uVar4;
}

/* @k10d allocate_heap_pool_block_10477182 @ 0x10477182
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_heap_pool_block_10477182(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_1,2);
  return uVar2;
}

/* @k10d release_heap_block_104771a2 @ 0x104771a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_104771a2(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_1);
  return;
}

/* @k10d allocate_from_heap_pool_two_104771c0 @ 0x104771c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a block from pool 2 of the system heap and returns the pointer.
 * summary:
 *   Fetches the system heap descriptor via get_system_heap and calls mempool_get_block with
 *   pool index 2 and the caller-provided parameter. The returned block pointer is discarded
 *   by this wrapper, so the caller likely relies on a side effect or the parameter is used
 *   elsewhere. No camera-specific behavior is evident.
 * @end */

void allocate_from_heap_pool_two_104771c0(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,param_1,2);
  return;
}

/* @k10d release_heap_block_104771e0 @ 0x104771e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_104771e0(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_1);
  return;
}

/* @k10d make_bit_mask_from_index @ 0x104771fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint make_bit_mask_from_index(void *param_1,byte param_2)

{
  return 1 << (param_2 & 0x1f) & 0xffff;
}

/* @k10d alloc_and_init_timer_object @ 0x10477206
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t * alloc_and_init_timer_object(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    *(uint16_t *)(param_1 + 1) = 0;
    *(uint16_t *)((int)param_1 + 6) = 0;
    ptr_vec_new_with_capacity((PtrVec *)(param_1 + 2),10000,NULL);
  }
  return param_1;
}

/* @k10d delete_object_with_flag_10477248 @ 0x10477248
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys an object's member at offset 8 and frees the heap block if the flag bit is
 *   set.
 * summary:
 *   Checks that param_1 is non-NULL, then calls ptr_vec_delete on the pointer offset
 *   by 8 with argument 2. If bit 0 of param_2 is set, it calls heap_free on param_1. This
 *   follows the standard C++ deleting destructor pattern where the flag indicates whether
 *   to free the memory after destruction.
 * @end */

void delete_object_with_flag_10477248(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (ptr_vec_delete((PtrVec *)((int)param_1 + 8),2), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d record_sample_index_and_bounds @ 0x10477278
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104772a4) overlaps instruction at (ram,0x104772a2)
    */

void record_sample_index_and_bounds(int *param_1,int param_2,uint32_t param_3)

{
  if ((param_2 != 0) && (param_2 < 10000)) {
    *(uint32_t *)(param_1[2] + param_2 * 4) = param_3;
    *param_1 = *param_1 + 1;
    if ((*(ushort *)(param_1 + 1) == 0) || (param_2 < (int)(uint)*(ushort *)(param_1 + 1))) {
      *(short *)(param_1 + 1) = (short)param_2;
    }
    if ((*(ushort *)((int)param_1 + 6) == 0) || ((int)(uint)*(ushort *)((int)param_1 + 6) < param_2)
       ) {
      *(short *)((int)param_1 + 6) = (short)param_2;
    }
  }
  return;
}

/* @k10d decrement_index_and_update_bounds @ 0x104772ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void decrement_index_and_update_bounds(int *param_1,uint param_2)

{
  uint uVar1;
  
  if ((param_2 != 0) && ((int)param_2 < 10000)) {
    *(uint32_t *)(param_1[2] + param_2 * 4) = 0;
    *param_1 = *param_1 + -1;
    if (param_2 == *(ushort *)((int)param_1 + 6)) {
      uVar1 = find_last_nonzero_array_element(param_1,param_2);
      *(short *)((int)param_1 + 6) = (short)uVar1;
    }
    if (param_2 == *(ushort *)(param_1 + 1)) {
      uVar1 = find_first_nonzero_entry(param_1,param_2);
      *(short *)(param_1 + 1) = (short)uVar1;
    }
  }
  return;
}

/* @k10d zero_clear_struct_array @ 0x1047730e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes an array of 20-byte structures pointed to by param_1[2] and resets the header
 *   fields of param_1.
 * summary:
 *   The function iterates 1999 times, writing 20 bytes (five 32-bit zeros) to each element
 *   of an array whose base address is stored at param_1[2]. After the loop, it clears the
 *   first 8 bytes of the param_1 structure itself (param_1[0], param_1[1], and the word at
 *   offset 6). No callees are invoked, and the specific data structure or subsystem is not
 *   identifiable from the code alone.
 * @end */

void zero_clear_struct_array(uint32_t *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 1999;
  iVar2 = 0;
  piVar1 = param_1 + 2;
  do {
    *(uint32_t *)(*piVar1 + iVar2) = 0;
    *(uint32_t *)(*piVar1 + iVar2 + 4) = 0;
    *(uint32_t *)(*piVar1 + iVar2 + 8) = 0;
    *(uint32_t *)(*piVar1 + iVar2 + 0xc) = 0;
    *(uint32_t *)(*piVar1 + iVar2 + 0x10) = 0;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 0x14;
  } while (-1 < iVar3);
  *param_1 = 0;
  *(uint16_t *)(param_1 + 1) = 0;
  *(uint16_t *)((int)param_1 + 6) = 0;
  return;
}

/* @k10d read_bounded_array_element_10477358 @ 0x10477358
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t read_bounded_array_element_10477358(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((param_2 == 0) || (9999 < param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 8) + param_2 * 4);
  }
  return uVar1;
}

/* @k10d find_first_nonzero_entry @ 0x10477374
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint find_first_nonzero_entry(void *param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = param_2 + 1U & 0xffff;
  if (uVar1 < 10000) {
    do {
      if (*(int *)(*(int *)((int)param_1 + 8) + uVar1 * 4) != 0) {
        return uVar1;
      }
      uVar1 = uVar1 + 1 & 0xffff;
    } while (uVar1 < 10000);
  }
  return 0;
}

/* @k10d find_last_nonzero_array_element @ 0x104773a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint find_last_nonzero_array_element(void *param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = param_2 - 1U & 0xffff;
  if (uVar1 != 0) {
    do {
      if (*(int *)(*(int *)((int)param_1 + 8) + uVar1 * 4) != 0) {
        return uVar1;
      }
      uVar1 = uVar1 - 1 & 0xffff;
    } while (uVar1 != 0);
  }
  return 0;
}

/* @k10d alloc_and_init_0x3c_object @ 0x104773d0
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 0x3c-byte object when param_1 is NULL, calls
 *   copy_null_terminated_string to initialize it, and zeroes offset 0x1e.
 * summary:
 *   Follows the standard Cfront constructor idiom: if param_1 is NULL it calls
 *   heap_alloc(0x3c) and uses the returned pointer in r4. It then calls
 *   copy_null_terminated_string with the object and the global pvRam8000ff30, and sets the
 *   byte at offset 0x1e to 0. The function returns the object pointer in r4. The role of
 *   copy_null_terminated_string and pvRam8000ff30 is not determinable from the given
 *   information.
 * @end */

/* WARNING: Instruction at (ram,0x104773ea) overlaps instruction at (ram,0x104773e8)
    */

__attribute__((noinline, noipa)) int alloc_and_init_0x3c_object(void *param_1)

{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x3c), param_1 != 0)) {
    copy_null_terminated_string((void *)(param_1),(void *)(pvRam8000ff30));
    *(uint8_t *)((int)param_1 + 0x1e) = 0;
  }
  return (int)param_1;
}

/* @k10d free_heap_if_flag_set_1047740c @ 0x1047740c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_1047740c(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d copy_if_flag_set @ 0x10477424
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies the first byte of param_2 to param_1 if count_string_bytes(param_2) returns 1.
 * summary:
 *   Calls count_string_bytes with param_2; if the result equals 1, it copies the first byte
 *   from param_2 to param_1 and returns true, otherwise returns false. The function is used
 *   as virtual method slot 2 across multiple class instances. The specific role of
 *   count_string_bytes is unknown, so the semantic meaning of the condition is
 *   undetermined.
 * @end */

__attribute__((noinline, noipa)) bool copy_if_flag_set(uint8_t *param_1,uint8_t *param_2)

{
  int iVar1;
  
  iVar1 = count_string_bytes(param_2);
  if (iVar1 == 1) {
    *param_1 = *param_2;
  }
  return iVar1 == 1;
}

/* @k10d copy_8_byte_block_if_valid @ 0x1047744a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies an 8-byte block from param_2 to param_1+8 if count_string_bytes returns 8 and
 *   parse_three_digit_ascii_value succeeds.
 * summary:
 *   Checks a condition via count_string_bytes(param_2) expecting value 8. If true, calls
 *   get_or_init_sram_buffer_10478858 and parse_three_digit_ascii_value; on success, copies
 *   8 bytes from param_2 to param_1+8 in two 4-byte chunks. Returns 1 on success, 0
 *   otherwise. The specific role of the 8-byte block and the callees is not determinable
 *   from the provided information.
 * @end */

uint32_t copy_8_byte_block_if_valid(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  
  iVar3 = count_string_bytes(param_2);
  uVar5 = 0;
  if (iVar3 == 8) {
    uVar4 = get_or_init_sram_buffer_10478858();
    iVar3 = parse_three_digit_ascii_value(uVar4,param_2,0);
    if (iVar3 != 0) {
      iVar1 = 0;
      iVar2 = 1;
      iVar3 = 8;
      do {
        *(char *)(param_1 + iVar3) = param_2[iVar1];
        *(char *)(param_1 + iVar3 + 1) = param_2[iVar1 + 1];
        *(char *)(param_1 + iVar3 + 2) = param_2[iVar1 + 2];
        *(char *)(param_1 + iVar3 + 3) = param_2[iVar1 + 3];
        iVar1 = iVar1 + 4;
        iVar2 = iVar2 + -1;
        iVar3 = iVar3 + 4;
      } while (-1 < iVar2);
      uVar5 = 1;
    }
  }
  return uVar5;
}

/* @k10d copy_five_bytes_if_type_is_five @ 0x104774c0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a type code from a helper and copies five bytes from param_2 into param_1 if the
 *   code equals 5.
 * summary:
 *   Calls count_string_bytes with param_2 to obtain an integer. If the result is 5, it
 *   copies the first five bytes of param_2 into param_1 at offsets 0xb through 0xf. Returns
 *   true if the type code was 5, false otherwise. The specific role of the type code and
 *   data is not determinable from the provided context.
 * @end */

bool copy_five_bytes_if_type_is_five(int param_1,char *param_2)

{
  int iVar1;
  
  iVar1 = count_string_bytes(param_2);
  if (iVar1 == 5) {
    *(char *)(param_1 + 0xb) = *param_2;
    *(char *)(param_1 + 0xc) = param_2[1];
    *(char *)(param_1 + 0xd) = param_2[2];
    *(char *)(param_1 + 0xe) = param_2[3];
    *(char *)(param_1 + 0xf) = param_2[4];
  }
  return iVar1 == 5;
}

/* @k10d write_three_digit_decimal @ 0x10477508
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Formats a 3-digit integer (100-999) into ASCII digits at param_1+8..10 and returns 1.
 * summary:
 *   Calls get_or_init_sram_buffer_10478858 first, then checks if param_2 is in the range
 *   100..999. If so, it writes the hundreds, tens, and ones digits as ASCII characters to
 *   offsets 8, 9, and 10 of the buffer pointed to by param_1. Returns 1 on success, 0
 *   otherwise.
 * @end */

/* WARNING: Instruction at (ram,0x10477526) overlaps instruction at (ram,0x10477524)
    */

uint32_t write_three_digit_decimal(int param_1,int param_2)

{
  char cVar1;
  
  get_or_init_sram_buffer_10478858();
  if ((99 < param_2) && (param_2 < 1000)) {
    *(char *)(param_1 + 8) = (char)(param_2 / 100) + '0';
    cVar1 = (char)(param_2 / 10);
    *(char *)(param_1 + 9) = cVar1 + (char)((param_2 / 10) / 10) * -10 + '0';
    *(char *)(param_1 + 10) = (char)param_2 + '0' + cVar1 * -10;
    return 1;
  }
  return 0;
}

/* @k10d copy_12_bytes_if_length_12 @ 0x1047764c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 12 bytes from param_2 to param_1+0x11 if count_string_bytes(param_2) returns 0xc
 *   and validate_iso_code_string succeeds.
 * summary:
 *   Checks a length/size value from count_string_bytes(param_2) against 0xc (12). If
 *   matched, calls get_or_init_sram_buffer_10478858 and validate_iso_code_string with the
 *   result and param_2. On success, copies 12 bytes (3 iterations of 4) from param_2 to
 *   param_1+0x11. Returns 1 on success, 0 otherwise. The specific camera subsystem role is
 *   not determinable from the pseudocode alone.
 * @end */

uint32_t copy_12_bytes_if_length_12(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  
  iVar3 = count_string_bytes(param_2);
  uVar5 = 0;
  if (iVar3 == 0xc) {
    uVar4 = get_or_init_sram_buffer_10478858();
    iVar3 = validate_iso_code_string(uVar4,param_2,(ushort *)0x0);
    if (iVar3 != 0) {
      iVar1 = 0;
      iVar2 = 2;
      iVar3 = 0x11;
      do {
        *(char *)(param_1 + iVar3) = param_2[iVar1];
        *(char *)(param_1 + iVar3 + 1) = param_2[iVar1 + 1];
        *(char *)(param_1 + iVar3 + 2) = param_2[iVar1 + 2];
        *(char *)(param_1 + iVar3 + 3) = param_2[iVar1 + 3];
        iVar1 = iVar1 + 4;
        iVar2 = iVar2 + -1;
        iVar3 = iVar3 + 4;
      } while (-1 < iVar2);
      uVar5 = 1;
    }
  }
  return uVar5;
}

/* @k10d copy_four_bytes_if_len_four @ 0x104776c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

bool copy_four_bytes_if_len_four(int param_1,char *param_2)

{
  int iVar1;
  
  iVar1 = count_string_bytes(param_2);
  if (iVar1 == 4) {
    *(char *)(param_1 + 0x11) = *param_2;
    *(char *)(param_1 + 0x12) = param_2[1];
    *(char *)(param_1 + 0x13) = param_2[2];
    *(char *)(param_1 + 0x14) = param_2[3];
  }
  return iVar1 == 4;
}

/* @k10d format_integer_as_four_digits_10477702 @ 0x10477702
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1047771e) overlaps instruction at (ram,0x1047771c)
    */

__attribute__((noinline, noipa)) uint32_t format_integer_as_four_digits_10477702(void *param_1,int param_2)

{
  char cVar1;
  
  get_or_init_sram_buffer_10478858();
  if ((0 < param_2) && (param_2 < 10000)) {
    *(char *)((int)param_1 + 0x15) = (char)(param_2 / 1000) + '0';
    *(char *)((int)param_1 + 0x16) =
         (char)(param_2 / 100) + (char)((param_2 / 100) / 10) * -10 + '0';
    cVar1 = (char)(param_2 / 10);
    *(char *)((int)param_1 + 0x17) = cVar1 + (char)((param_2 / 10) / 10) * -10 + '0';
    *(char *)((int)param_1 + 0x18) = (char)param_2 + '0' + cVar1 * -10;
    return 1;
  }
  return 0;
}

/* @k10d FUN_104778ee @ 0x104778ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 98 bytes)
 * unit: 167_settings_manager (address-natural: after format_integer_as_four_digits_10477702 0x10477702)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104778ee(int param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if (param_3 < 4) {
    iVar2 = 0;
    if (0 < param_3) {
      param_3 = param_3 + -3;
      iVar3 = 0x1a;
      if (2 < param_3) {
        do {
          *(uint8_t *)(param_1 + iVar3) = *(uint8_t *)(param_2 + iVar2);
          *(uint8_t *)(param_1 + iVar3 + 1) = *(uint8_t *)(param_2 + iVar2 + 1);
          *(uint8_t *)(param_1 + iVar3 + 2) = *(uint8_t *)(param_2 + iVar2 + 2);
          iVar2 = iVar2 + 3;
          param_3 = param_3 + -3;
          iVar3 = iVar3 + 3;
        } while (-1 < param_3);
      }
      for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
        *(uint8_t *)(param_1 + iVar3) = *(uint8_t *)(param_2 + iVar2);
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 1;
      }
    }
    *(uint8_t *)(param_1 + iVar2 + 0x1a) = 0;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_1047796e @ 0x1047796e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 167_settings_manager (address-natural: after format_integer_as_four_digits_10477702 0x10477702)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) char * FUN_1047796e(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 1;
  iVar2 = 0;
  do {
    iVar1 = iVar2;
    iVar3 = param_1 + 0x1e;
    *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + param_1);
    *(uint8_t *)(iVar1 + 1 + iVar3) = *(uint8_t *)(iVar1 + 1 + param_1);
    iVar2 = iVar1 + 3;
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar1 + 2 + iVar3) = *(uint8_t *)(iVar1 + 2 + param_1);
  } while (-1 < iVar4);
  *(uint8_t *)(iVar2 + param_1 + 0x1e) = *(uint8_t *)(iVar2 + param_1);
  *(uint8_t *)(param_1 + 0x1e + iVar1 + 4) = 0;
  /* stock 0x10477996/98: r4 = param_1 + 0x1e at the return -- the copied, terminated name */
  return (char *)(param_1 + 0x1e);
}

/* @k10d FUN_104779aa @ 0x104779aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104779aa(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = 0;
  iVar4 = 3;
  do {
    iVar3 = param_1 + 0x1e;
    *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + param_1);
    *(uint8_t *)(iVar1 + 1 + iVar3) = *(uint8_t *)(iVar1 + 1 + param_1);
    iVar2 = iVar1 + 3;
    *(uint8_t *)(iVar1 + 2 + iVar3) = *(uint8_t *)(iVar1 + 2 + param_1);
    iVar1 = iVar1 + 4;
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar2 + iVar3) = *(uint8_t *)(iVar2 + param_1);
  } while (-1 < iVar4);
  *(uint8_t *)(param_1 + 0x1e + iVar1) = 0;
  return param_1 + 0x1e;
}

/* @k10d FUN_10477a34 @ 0x10477a34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
short FUN_10477a34(int param_1)

{
  return (*(byte *)(param_1 + 8) - 0x30) * 100 + (*(byte *)(param_1 + 9) - 0x30) * 10 +
         (*(byte *)(param_1 + 10) - 0x30);
}

/* @k10d FUN_10477a62 @ 0x10477a62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10477a62(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = 0;
  iVar4 = 0x1a;
  do {
    iVar5 = iVar4;
    iVar1 = param_1 + 0x1e;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_1);
    iVar3 = iVar2 + 2;
    *(uint8_t *)(iVar2 + 1 + iVar1) = *(uint8_t *)(iVar2 + 1 + param_1);
    iVar2 = iVar2 + 3;
    iVar4 = iVar5 + -3;
    *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(iVar3 + param_1);
  } while (-1 < iVar4);
  iVar5 = iVar5 + -1;
  do {
    *(uint8_t *)(iVar2 + param_1 + 0x1e) = *(uint8_t *)(iVar2 + param_1);
    iVar5 = iVar5 + -1;
    iVar2 = iVar2 + 1;
  } while (-1 < iVar5);
  *(uint8_t *)(param_1 + 0x1e + iVar2) = 0;
  return param_1 + 0x1e;
}

/* @k10d FUN_10477aaa @ 0x10477aaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 78 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10477aaa(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar4 = 2;
  iVar1 = 0x11;
  do {
    iVar3 = param_1 + 0x1e;
    *(uint8_t *)(iVar3 + iVar2) = *(uint8_t *)(param_1 + iVar1);
    *(uint8_t *)(iVar3 + iVar2 + 1) = *(uint8_t *)(param_1 + iVar1 + 1);
    *(uint8_t *)(iVar3 + iVar2 + 2) = *(uint8_t *)(param_1 + iVar1 + 2);
    *(uint8_t *)(iVar3 + iVar2 + 3) = *(uint8_t *)(param_1 + iVar1 + 3);
    iVar2 = iVar2 + 4;
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar4);
  *(uint8_t *)(param_1 + 0x1e + iVar2) = 0;
  return param_1 + 0x1e;
}

/* @k10d copy_buffer_of_length @ 0x10477b38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a byte buffer from a global pointer into a destination offset by param_1.
 * summary:
 *   Reads the length from count_string_bytes applied to global pcRam8000ff34, then loops
 *   copying that many bytes from pcRam8000ff34 into memory at param_1 + 8. The destination
 *   is a byte-addressed region offset by the caller-supplied param_1. No camera-specific
 *   subsystem is evident from the code or the single unnamed callee.
 * @end */

void copy_buffer_of_length(int param_1)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = pcRam8000ff34;
  iVar2 = count_string_bytes(pcRam8000ff34);
  while (iVar2 != 0) {
    iVar2 = iVar2 + -1;
    *(char *)(iVar2 + param_1 + 8) = pcVar1[iVar2];
  }
  return;
}

/* @k10d copy_string_to_offset_10477b66 @ 0x10477b66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void copy_string_to_offset_10477b66(int param_1)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = pcRam8000ff38;
  iVar2 = count_string_bytes(pcRam8000ff38);
  while (iVar2 != 0) {
    iVar2 = iVar2 + -1;
    *(char *)(iVar2 + param_1 + 0xb) = pcVar1[iVar2];
  }
  return;
}

/* @k10d copy_string_to_offset_10477b94 @ 0x10477b94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void copy_string_to_offset_10477b94(void *param_1)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = pcRam8000ff3c;
  iVar2 = count_string_bytes(pcRam8000ff3c);
  while (iVar2 != 0) {
    *(char *)((int)param_1 + iVar2 + 0x10) = pcVar1[iVar2 + -1];
    iVar2 = iVar2 + -1;
  }
  return;
}

/* @k10d copy_string_to_offset_10477bc4 @ 0x10477bc4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void copy_string_to_offset_10477bc4(int param_1)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = pcRam8000ff40;
  iVar2 = count_string_bytes(pcRam8000ff40);
  while (iVar2 != 0) {
    iVar2 = iVar2 + -1;
    *(char *)(iVar2 + param_1 + 0x15) = pcVar1[iVar2];
  }
  return;
}

/* @k10d write_field_at_offset_0x1a @ 0x10477bf4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes the global pvRam8000ff44 into the object field at offset 0x1a.
 * summary:
 *   Takes an object pointer in param_1 and calls copy_null_terminated_string with the
 *   address of the field at offset 0x1a and the global pvRam8000ff44. The callee's role is
 *   unknown, so the operation is described mechanically as a store to that offset. This
 *   function is invoked as virtual slot 2 of two different classes.
 * @end */

void write_field_at_offset_0x1a(int param_1)

{
  copy_null_terminated_string((char *)(param_1 + 0x1a),(void *)pvRam8000ff44);
  return;
}

/* @k10d cls_105aa568_new @ 0x10477c10
 * name: verified (structural evidence: heap_alloc(0x8c) when NULL; stores vtable 0x105aa568; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa568 (vtable 0x105aa568, 0x8c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8c) when NULL; stores vtable 0x105aa568; returns param_1
 * @end */

uint32_t * cls_105aa568_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x8c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    *param_1 = 0x105aa568/*ROM*/;
    param_1[1] = 0x105aa598/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    alloc_and_init_0x3c_object(param_1 + 10);
    param_1[0x19] = 0;
    param_1[0x1a] = 0;
    param_1[0x1b] = 0;
    param_1[0x1c] = 0;
    dcf_reply_buf_new((DcfReplyBuf *)(param_1 + 0x1d));
    param_1[0x22] = 0;
  }
  return param_1;
}

/* @k10d cls_105aa568_delete @ 0x10477cac
 * name: verified (structural evidence: stores vtable 0x105aa568 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa568 (vtable 0x105aa568): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa568 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa568_delete(cls_105aa568 *param_1, uint param_2)

{
  if (param_1 != (cls_105aa568 *)0x0) {
    param_1->field_0x0 = 0x105aa568/*ROM*/;
    param_1->field_0x4 = 0x105aa598/*ROM*/;
    dcf_reply_buf_delete((DcfReplyBuf *)((char *)param_1 + 0x74),2);
    free_heap_if_flag_set_1047740c(((char *)param_1 + 0x28),2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_nine_words_into_object @ 0x10477d16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t copy_nine_words_into_object(void *param_1,uint32_t *param_2)

{
  uint8_t *puVar1;
  
  *(uint32_t *)((int)param_1 + 8) = *param_2;
  *(uint32_t *)((int)param_1 + 0xc) = param_2[1];
  *(uint32_t *)((int)param_1 + 0x10) = param_2[2];
  *(uint32_t *)((int)param_1 + 0x14) = param_2[3];
  *(uint32_t *)((int)param_1 + 0x18) = param_2[4];
  *(uint32_t *)((int)param_1 + 0x1c) = param_2[5];
  *(uint32_t *)((int)param_1 + 0x20) = param_2[6];
  puVar1 = (uint8_t *)param_2[7];
  *(uint8_t **)((int)param_1 + 0x24) = puVar1;
  copy_if_flag_set((uint8_t *)((int)param_1 + 0x28),puVar1);
  return 1;
}

/* @k10d return_true_constant_10477d6a @ 0x10477d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_constant_10477d6a(void)

{
  return 1;
}

/* @k10d empty_stub_10477d6e @ 0x10477d6e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after return_true_constant_10477d6a 0x10477d6a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10477d6e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_command_by_id_10477d70 @ 0x10477d70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_command_by_id_10477d70(int param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 == 0x61000) || (param_2 == 0x62000)) {
    *(uint32_t *)(param_1 + 0x80) = param_3;
  }
  else if (param_2 == 0x61001) {
    uVar1 = invoke_virtual_method_with_params(param_1,param_3);
  }
  else if (param_2 == 0x62001) {
    uVar1 = invoke_virtual_method_0x60003(param_1);
  }
  return uVar1;
}

/* @k10d increment_two_counters_on_nonzero_check @ 0x10477dba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a field at offset 0x1c and, if the result is non-zero, increments two
 *   counters at offsets 0x68 and 0x70.
 * summary:
 *   Reads the 4-byte value at param_1+0x1c and passes it to
 *   process_event_and_update_state_10473420. If the returned value is non-zero, it
 *   increments the integers stored at param_1+0x68 and param_1+0x70. The function returns
 *   the result of process_event_and_update_state_10473420. The caller is
 *   build_and_send_status_packet_1047b38a.
 * @end */

int increment_two_counters_on_nonzero_check(int param_1, uint32_t param_2, uint32_t param_3)

{
  int iVar1;
  
  iVar1 = process_event_and_update_state_10473420(*(uint32_t *)(param_1 + 0x1c),(uint32_t *)(param_2),(char *)(param_3));
  if (iVar1 != 0) {
    *(int *)(param_1 + 0x68) = *(int *)(param_1 + 0x68) + 1;
    *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + 1;
  }
  return iVar1;
}

/* @k10d increment_counters_on_nonzero_check @ 0x10477dea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a struct field and increments two counters if the helper returns non-
 *   zero.
 * summary:
 *   Reads the 4-byte value at offset 0x20 of the object pointed to by param_1 and passes it
 *   to register_event_handler_104745d0. If the returned value is non-zero, it increments
 *   the integers at offsets 0x64 and 0x6c of the same object. Returns the helper's result
 *   in r4.
 * @end */

int increment_counters_on_nonzero_check(int param_1, uint32_t param_2)

{
  int iVar1;
  
  iVar1 = register_event_handler_104745d0(*(uint32_t *)(param_1 + 0x20),(uint32_t *)(param_2));
  if (iVar1 != 0) {
    *(int *)(param_1 + 100) = *(int *)(param_1 + 100) + 1;
    *(int *)(param_1 + 0x6c) = *(int *)(param_1 + 0x6c) + 1;
  }
  return iVar1;
}

/* @k10d decrement_counter_on_nonzero_result @ 0x10477e18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

int decrement_counter_on_nonzero_result(int param_1, uint32_t param_2)

{
  int iVar1;
  
  iVar1 = invoke_virtual_method_on_object_10473510(*(uint32_t *)(param_1 + 0x1c),(uint32_t *)(param_2));
  if (iVar1 != 0) {
    *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + -1;
  }
  return iVar1;
}

/* @k10d decrement_counter_on_success @ 0x10477e40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a pointer from offset 0x20 and decrements a counter at offset 0x6c
 *   if the helper returns non-zero.
 * summary:
 *   The function reads a pointer from param_1 + 0x20 and passes it to
 *   invoke_virtual_method_slot_5. If the return value is non-zero, it decrements the
 *   integer stored at param_1 + 0x6c. The return value of the helper is propagated back to
 *   the caller. The specific role of the counter and the helper is not determinable from
 *   the provided information.
 * @end */

int decrement_counter_on_success(int param_1, uint32_t param_2)

{
  int iVar1;
  
  iVar1 = invoke_virtual_method_slot_5(*(uint32_t *)(param_1 + 0x20),(uint32_t *)(param_2));
  if (iVar1 != 0) {
    *(int *)(param_1 + 0x6c) = *(int *)(param_1 + 0x6c) + -1;
  }
  return iVar1;
}

/* @k10d forward_field_at_offset_0x10 @ 0x10477e68
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the pointer at offset 0x10 of the object in param_1 and forwards it plus r5/r6 to
 *   dispatch_three_way_on_param2, returning its result.
 * summary:
 *   A one-line trampoline that dereferences the fourth word (offset 0x10) of the structure
 *   passed in r4 and passes that value, along with the incoming r5 and r6 registers, to
 *   dispatch_three_way_on_param2. The return value of dispatch_three_way_on_param2 is
 *   returned unchanged. No other side effects are visible in this function.
 * @end */

uint32_t forward_field_at_offset_0x10(int param_1,int r5_in,void *r6_in)

{
  uint32_t uVar1;
  
  uVar1 = dispatch_three_way_on_param2(*(uint32_t *)(param_1 + 0x10),r5_in,r6_in);
  return uVar1;
}

/* @k10d call_with_offset_c_field_10477e7a @ 0x10477e7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_with_offset_c_field_10477e7a(int param_1, uint32_t param_2, uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = execute_three_step_operation(*(uint32_t *)(param_1 + 0xc),(uint16_t *)(param_2),(int *)(param_3));
  return uVar1;
}

/* @k10d call_helper_with_offset_c_10477e9e @ 0x10477e9e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at param_1+0xc and passes it to check_flag_at_offset_8,
 *   returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences the field at offset 0xc of the object
 *   pointed to by param_1 and forwards it as the sole argument to check_flag_at_offset_8.
 *   The return value of the callee is returned directly. No other side effects or globals
 *   are touched.
 * @end */

uint32_t call_helper_with_offset_c_10477e9e(int param_1, uint32_t param_2, uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = check_flag_at_offset_8(*(uint32_t *)(param_1 + 0xc),param_2,(int *)(param_3));
  return uVar1;
}

/* @k10d unlink_node_and_call_handler @ 0x10477eb0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Removes a node from a linked list at offset 0x14 and invokes a handler on the removed
 *   node.
 * summary:
 *   The function calls an unknown helper on param_1+0x74, then performs a standard linked-
 *   list unlink operation by copying the next pointer from param_2+0x14 into param_1+0x88
 *   and updating param_2's next pointer to param_1+4. It then calls
 *   dispatch_param_by_type_id with the original next pointer and param_2, returning the
 *   result. The specific subsystem is not identifiable from the provided code and callees.
 * @end */

uint32_t unlink_node_and_call_handler(int param_1,int param_2)

{
  uint32_t uVar1;
  
  dcf_reply_buf_reset((DcfReplyBuf *)(param_1 + 0x74));
  *(uint32_t *)(param_1 + 0x88) = *(uint32_t *)(param_2 + 0x14);
  *(int *)(param_2 + 0x14) = param_1 + 4;
  uVar1 = dispatch_param_by_type_id(*(uint32_t *)(param_1 + 0x14),param_2);
  return uVar1;
}

/* @k10d link_object_into_list_10477ee6 @ 0x10477ee6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Links an object into a list by updating a pointer field and calling a helper.
 * summary:
 *   The function calls dcf_reply_buf_reset on a field at offset 0x74 of param_1. It
 *   then copies a pointer from param_2+0x14 to param_1+0x88 and sets param_2+0x14 to point
 *   to param_1+4. Finally, it calls dispatch_by_type_field_10473d3c with a field from
 *   param_1+0x18 and param_2, returning the result. The pattern suggests inserting or
 *   linking a structure into a list or queue.
 * @end */

uint32_t link_object_into_list_10477ee6(int param_1,int param_2)

{
  uint32_t uVar1;
  
  dcf_reply_buf_reset((DcfReplyBuf *)(param_1 + 0x74));
  *(uint32_t *)(param_1 + 0x88) = *(uint32_t *)(param_2 + 0x14);
  *(int *)(param_2 + 0x14) = param_1 + 4;
  uVar1 = dispatch_by_type_field_10473d3c(*(uint32_t *)(param_1 + 0x18),param_2);
  return uVar1;
}

/* @k10d call_helper_on_field_c @ 0x10477f1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0xc of the object in param_1 and passes it to
 *   dispatch_param_by_type_10476604, returning the result.
 * summary:
 *   A one-line thunk that dereferences param_1 + 0xc and forwards that value as the sole
 *   argument to dispatch_param_by_type_10476604, returning whatever that callee returns. No
 *   other side effects are visible in this function. The role of
 *   dispatch_param_by_type_10476604 and the object layout are unknown, so no camera-
 *   subsystem term is applied.
 * @end */

uint32_t call_helper_on_field_c(int param_1, uint32_t param_2, uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = dispatch_param_by_type_10476604(*(uint32_t *)(param_1 + 0xc),param_2,param_3);
  return uVar1;
}

/* @k10d call_helper_with_offset_c_10477f30 @ 0x10477f30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at param_1+0xc and passes it to
 *   iterate_and_process_list_entries, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences the field at offset 0xc of the object
 *   pointed to by param_1 and forwards it as the sole argument to
 *   iterate_and_process_list_entries. The return value of the callee is returned directly
 *   to the caller. No other side effects or globals are touched.
 * @end */

uint32_t call_helper_with_offset_c_10477f30(int param_1, uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = iterate_and_process_list_entries(*(uint32_t *)(param_1 + 0xc),param_2);
  return uVar1;
}

/* @k10d call_helper_with_field_0x1c @ 0x10477f42
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x1c of the object in param_1 and passes it to
 *   compute_exposure_compensation_value_10473590, returning the result.
 * summary:
 *   This is a thin wrapper that extracts a pointer or value from offset 0x1c of the
 *   structure pointed to by param_1. It passes this value along with the implicit r5
 *   register to the callee compute_exposure_compensation_value_10473590 and returns the
 *   callee's return value directly. No other side effects or global state modifications are
 *   visible in this function.
 * @end */

__attribute__((noinline, noipa)) int call_helper_with_field_0x1c(int param_1,char *r5_in)

{
  int iVar1;
  
  iVar1 = compute_exposure_compensation_value_10473590(*(int *)(param_1 + 0x1c),r5_in);
  return iVar1;
}

/* @k10d FUN_10477f54 @ 0x10477f54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 167_settings_manager (address-natural: after call_helper_with_field_0x1c 0x10477f42)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10477f54(int param_1)

{
  uint32_t uVar1;
  
  if ((*(int *)(param_1 + 0x6c) == 0) && (*(int *)(param_1 + 0x70) == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d call_with_offset_0x1c @ 0x10477f70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x1c of the input object and passes it to a helper
 *   function.
 * summary:
 *   This function extracts a 32-bit value from the memory location at param_1 + 0x1c. It
 *   then calls check_two_condition_flags_104733da with that value as its argument and
 *   returns the result. The specific role of the object or the helper function is not
 *   determinable from the provided context.
 * @end */

uint32_t call_with_offset_0x1c(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = check_two_condition_flags_104733da(*(uint32_t *)(param_1 + 0x1c));
  return uVar1;
}

/* @k10d call_helper_with_offset_c_10477f82 @ 0x10477f82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_helper_with_offset_c_10477f82(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = call_helper_on_field_at_offset_8_10476348(*(int *)(param_1 + 0xc));
  return uVar1;
}

/* @k10d call_two_helpers_on_field_c @ 0x10477f94
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using the 4-byte value at offset 0xc of the passed
 *   structure.
 * summary:
 *   Reads the pointer/value stored at param_1 + 0xc and passes it as the sole argument to
 *   call_helper_with_offset8_value_104763ac, then to
 *   call_subroutine_with_offset_c_104763be. No other state is modified and no return value
 *   is produced. The role of the two callees is unknown, so the subsystem cannot be
 *   determined.
 * @end */

void call_two_helpers_on_field_c(int param_1)

{
  call_helper_with_offset8_value_104763ac(*(uint32_t *)(param_1 + 0xc));
  call_subroutine_with_offset_c_104763be(*(uint32_t *)(param_1 + 0xc));
  return;
}

/* @k10d accumulate_until_pointer_matches @ 0x10477fb8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops calling two helpers on a pointer from param_1+0xc, accumulating results until a
 *   helper returns the initial value.
 * summary:
 *   Reads a pointer from param_1+0xc and calls call_function_at_offset_8_104767d4 to get an
 *   initial value. In a do-while loop it calls call_helper_or_fallback with the pointer and
 *   current value, adds the result to an accumulator, then calls
 *   call_helper_on_field_at_offset_8_1047681c to get the next value, repeating until that
 *   value equals the initial one. Returns the accumulated sum. The specific subsystem role
 *   of the three callees is unknown.
 * @end */

__attribute__((noinline, noipa)) int accumulate_until_pointer_matches(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int cur;
  
  uVar3 = 0;
  iVar1 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 0xc));
  cur = iVar1;
  do {
    iVar2 = call_helper_or_fallback(*(uint32_t *)(param_1 + 0xc),cur);
    uVar3 = iVar2 + uVar3;
    cur = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 0xc),cur);
  } while (cur != iVar1);
  return uVar3;
}

/* @k10d FUN_10477ffe @ 0x10477ffe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 167_settings_manager (address-natural: after accumulate_until_pointer_matches 0x10477fb8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10477ffe(uint32_t param_1,short *param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*param_2 == 999) && (param_2[1] == 9999)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d call_helper_with_offset_0x1c @ 0x1047801c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at offset 0x1c of the object pointed to by param_1 and passes it
 *   to check_value_in_range_100_999, returning the result.
 * summary:
 *   This is a one-line wrapper that extracts a field from a struct (offset 0x1c) and
 *   forwards it to an unknown callee. The role of the field and the callee is not
 *   determinable from the provided information, so no camera-specific naming is applied.
 * @end */

uint32_t call_helper_with_offset_0x1c(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = check_value_in_range_100_999(*(uint32_t *)(param_1 + 0x1c));
  return uVar1;
}

/* @k10d invoke_virtual_method_with_params @ 0x1047802e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_method_with_params(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0x74) = 3;
  *(int *)(param_1 + 0x7c) = *(int *)(param_1 + 0x7c) + 1;
  iVar2 = **(int **)(param_1 + 0x88);
  (((vtbl_entry*)(iVar2))[2].fn)
            ((int)*(int **)(param_1 + 0x88) + (int)((vtbl_entry*)(iVar2))[2].adj,0x60000,param_2);
  iVar2 = **(int **)(param_1 + 0x88);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x88) + (int)((vtbl_entry*)(iVar2))[2].adj,0x60001,
                     (uint32_t *)(param_1 + 0x74));
  return uVar1;
}

/* @k10d invoke_virtual_method_0x60003 @ 0x10478080
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a state field to 3, increments a counter, and calls virtual slot 2 on an object
 *   pointer with argument 0x60003.
 * summary:
 *   The function writes the constant 3 to offset 0x74 of the object in param_1 and
 *   increments the integer at offset 0x7c. It then dereferences the pointer at offset 0x88
 *   to get an object, and invokes its virtual method at slot 2 (offset 0x14) with the
 *   argument 0x60003. The return value of this virtual call is returned to the caller. No
 *   specific camera subsystem is identifiable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_method_0x60003(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0x74) = 3;
  *(int *)(param_1 + 0x7c) = *(int *)(param_1 + 0x7c) + 1;
  iVar2 = **(int **)(param_1 + 0x88);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x88) + (int)((vtbl_entry*)(iVar2))[2].adj,0x60003,
                     (uint32_t *)(param_1 + 0x74));
  return uVar1;
}

/* @k10d init_zeroed_heap_struct @ 0x104780b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void init_zeroed_heap_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return;
}

