/*
 * StateBufOpsB (56 state/buffer object helpers from 252_, VA 0x104e452e..0x104e5dd0)
 * Consolidated from 252_factory_diagnostic_screen (56 functions).
 * VA range: 0x104e452e..0x104e5dd0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_buf_ops_b.h"
#include "rtos_heap_pool.h"
#include "state_buf_ops_a.h"
#include "sd_dir_find.h"
#include "sdfs_locked.h"
#include "exif_subsystem_facade.h"
#include "storage_subsystem.h"
#include "sd_file_info.h"
#include "dcf_ext_registry.h"
#include "event_node_ops_a.h"
#include "runtime_list_ops.h"
#include "settings_core_ops_d.h"
#include "settings_core_ops_e.h"

/* @k10d init_buffer_pool_context @ 0x104e452e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool init_buffer_pool_context(int *param_1)

{
  bool bVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  uint32_t auStack_1c[3];
  
  piVar9 = (int *)auStack_1c;
  param_1[4] = 0;
  param_1[6] = 0;
  param_1[8] = 0;
  *param_1 = 20000;
  iVar8 = param_1[1] + 20000;
  param_1[3] = iVar8;
  param_1[2] = iVar8;
  pvVar3 = (void *)(param_1[1] * 9 + 260000);
  param_1[7] = (int)pvVar3;
  iVar8 = mempool_get_block((void *)param_1[0x12],pvVar3,0);
  param_1[0xd] = iVar8;
  iVar8 = *param_1;
  *piVar9 = (int)allocate_block_from_pool_zero_104e402c;
  iVar7 = 0;
  piVar9[1] = 0;
  piVar9[2] = 0;
  iVar8 = forward_six_args_to_helper_10546f88((int)(iVar8), (int)(0x2c), (void *)(construct_cls_105c03c8_object), (uint32_t)(0), (void *)(*piVar9));
  param_1[0xc] = iVar8;
  iVar8 = param_1[2];
  *piVar9 = (int)allocate_block_from_pool_zero_104e639a;
  piVar9[1] = 0;
  piVar9[2] = 0;
  iVar8 = forward_six_args_to_helper_10546f88((int)(iVar8), (int)(8), (void *)(alloc_or_zero_two_words), (uint32_t)(0), (void *)(*piVar9));
  param_1[10] = iVar8;
  if (0 < *param_1) {
    iVar8 = 0;
    do {
      iVar2 = param_1[0xc];
      iVar4 = param_1[0x10];
      iVar5 = param_1[0x11];
      iVar6 = param_1[0xe];
      *piVar9 = param_1[0xf];
      FUN_104e3996((int)(iVar2 + iVar8), (uint32_t)(iVar4), (uint32_t)(iVar5), (uint32_t)(iVar6), (uint32_t)(*piVar9));
      iVar8 = iVar8 + 0x2c;
      iVar7 = iVar7 + 1;
    } while (iVar7 < *param_1);
  }
  bVar1 = false;
  if (((param_1[0xc] == 0) || (param_1[0xd] == 0)) || (param_1[10] == 0)) {
    bVar1 = true;
  }
  return !bVar1;
}

/* @k10d init_fixed_size_queue @ 0x104e4628
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t init_fixed_size_queue(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 4) = 2000;
  iVar2 = forward_six_args_to_helper_10546f88((int)(2000), (int)(0x20), (void *)(construct_cls_105c0d78_object), (uint32_t)(0), (void *)(allocate_block_from_pool_zero_104e6270));
  *(int *)(param_1 + 0x2c) = iVar2;
  if (iVar2 != 0) {
    iVar2 = 0;
    uVar3 = 1;
    if (0 < *(int *)(param_1 + 4)) {
      iVar1 = 0;
      do {
        *(uint32_t *)(*(int *)(param_1 + 0x2c) + iVar1 + 8) = *(uint32_t *)(param_1 + 0x40);
        iVar1 = iVar1 + 0x20;
        iVar2 = iVar2 + 1;
      } while (iVar2 < *(int *)(param_1 + 4));
    }
  }
  return uVar3;
}

/* @k10d allocate_and_zero_buffer @ 0x104e46a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int allocate_and_zero_buffer(int param_1)

{
  uint32_t *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = mempool_get_block(*(void **)(param_1 + 0x48),(void *)0x157c0,0);
  puVar1 = (uint32_t *)(iVar3 + 0x157bc);
  iVar2 = 0x1ca4;
  do {
    *puVar1 = 0;
    puVar1[-1] = 0;
    puVar1[-2] = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -3;
  } while (-1 < iVar2);
  return iVar3;
}

/* @k10d allocate_buffer_from_pool @ 0x104e46d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool allocate_buffer_from_pool(int param_1)

{
  int iVar1;
  
  iVar1 = mempool_get_block(*(void **)(param_1 + 0x48),(void *)0x80000,0);
  *(int *)(param_1 + 0x38) = iVar1;
  *(uint32_t *)(param_1 + 0x3c) = 0x20000;
  return iVar1 != 0;
}

/* @k10d release_pool_block_if_present @ 0x104e470c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Releases a heap block from the pool stored at offset 0x48 of the object if the pointer
 *   is non-null.
 * summary:
 *   Checks whether param_2 is non-null; if so, dereferences the pool pointer at
 *   param_1+0x48 and calls mempool_release_block to free the block. No other side effects
 *   or flags are touched. The caller at 0x104e5408 is unnamed, so the specific subsystem
 *   role is not determinable.
 * @end */

__attribute__((noinline, noipa)) void release_pool_block_if_present(int param_1,void *param_2)

{
  if (param_2 != 0) {
    mempool_release_block(*(void **)(param_1 + 0x48),param_2);
  }
  return;
}

/* @k10d release_pointer_at_offset_0x2c @ 0x104e4722
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_pointer_at_offset_0x2c(int param_1)

{
  if (*(int *)(param_1 + 0x2c) != 0) {
    call_lens_update_helper_1054705e((int)(*(int *)(param_1 + 0x2c)), (int)(0xffffffff), (int)(0x20), (void *)(init_object_with_vtable_and_flag), (uint32_t)(free_heap_block_if_valid), (uint32_t)(0));
    *(uint32_t *)(param_1 + 0x2c) = 0;
  }
  return;
}

/* @k10d release_struct_resources @ 0x104e4760
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_struct_resources(int param_1)

{
  int iVar1;
  code **ppcVar2;
  code **ppcVar3;
  struct {   /* stock frame layout: SP-0x10 .. SP-0x8 (0x8 bytes) */
    code *pcStack_10;  /* +0x00 */
    uint32_t uStack_c;  /* +0x04 */
  } _cfg_10;
  
  ppcVar2 = &_cfg_10.pcStack_10;
  ppcVar3 = &_cfg_10.pcStack_10;
  if (*(int *)(param_1 + 0x28) != 0) {
    _cfg_10.pcStack_10 = (code *)(void *)release_heap_block_if_valid;
    _cfg_10.uStack_c = 0;
    call_lens_update_helper_1054705e((int)(*(int *)(param_1 + 0x28)), (int)(0xffffffff), (int)(8), (void *)(call_helper_if_flag_set_104e438c), (uint32_t)(release_heap_block_if_valid), (uint32_t)(0));   /* stack arg: stock stores it at @(r15+0/+4) */
    *(uint32_t *)(param_1 + 0x28) = 0;
    ppcVar3 = ppcVar2;
  }
  iVar1 = *(int *)(param_1 + 0x30);
  if (iVar1 != 0) {
    *ppcVar3 = (code *)(void *)free_heap_block;
    ppcVar3[1] = (code *)0x0;
    call_lens_update_helper_1054705e((int)(iVar1), (int)(0xffffffff), (int)(0x2c), (void *)(init_object_with_vtable_and_flags), (uint32_t)(free_heap_block), (uint32_t)(0));   /* stack arg: stock stores it at @(r15+0/+4) */
    *(uint32_t *)(param_1 + 0x30) = 0;
  }
  if (*(void **)(param_1 + 0x34) != 0) {
    mempool_release_block(*(void **)(param_1 + 0x48),*(void **)(param_1 + 0x34));
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d release_object_buffer @ 0x104e47e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Releases the heap-allocated buffer stored at offset 0x38 of the object if it is non-
 *   NULL.
 * summary:
 *   Checks the pointer at param_1+0x38; if non-zero, calls mempool_release_block with the
 *   pool handle at param_1+0x48 and the buffer pointer, then nulls the field. No other side
 *   effects. The caller context is not provided, so the specific subsystem role is not
 *   determinable.
 * @end */

__attribute__((noinline, noipa)) void release_object_buffer(int param_1)

{
  if (*(void **)(param_1 + 0x38) != 0) {
    mempool_release_block(*(void **)(param_1 + 0x48),*(void **)(param_1 + 0x38));
    *(uint32_t *)(param_1 + 0x38) = 0;
  }
  return;
}

/* @k10d get_shared_sram_buffer @ 0x104e480c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM buffer, initializing it once on first call.
 * summary:
 *   Checks the global flag iRam80059f48; if zero, sets it to 1 and calls two initialization
 *   functions with SDRAM addresses 0x80059ec4 and 0x80010bd0. Always returns the pointer
 *   0x80059ec4. The pattern suggests a lazy-initialization accessor for a shared data
 *   structure or buffer located in SDRAM.
 * @end */

uint32_t get_shared_sram_buffer(void)

{
  if (iRam80059f48 == 0) {
    iRam80059f48 = 1;
    allocate_and_init_0x84_struct((void *)0x80059ec4/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010bd0/*SDRAM*/);
  }
  return 0x80059ec4/*SDRAM*/;
}

/* @k10d dispatch_by_two_state_flags @ 0x104e4844
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Selects one of two offsets based on two probe results and calls a virtual method with
 *   the selected value.
 * summary:
 *   The function initializes two output pointers to zero. It calls
 *   compare_null_terminated_strings twice with different RAM addresses (0x80010bac and
 *   0x80010bb4) to determine an index (4 or 6). It then dereferences a pointer at param_1 +
 *   0x54 + index*4 and invokes the function at that address, passing the initialized
 *   pointers as arguments. The role of the specific subsystem is unclear without more
 *   context on the RAM addresses or the virtual method.
 * @end */

uint32_t dispatch_by_two_state_flags(int param_1,uint32_t *param_2,uint32_t *param_3,void *param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  *param_2 = 0;
  *param_3 = 0;
  iVar1 = compare_null_terminated_strings((void *)(param_4),(void *)(pvRam80010bac));
  if (iVar1 == 0) {
    iVar1 = 4;
  }
  else {
    iVar1 = compare_null_terminated_strings((void *)(param_4),(void *)(pvRam80010bb4));
    if (iVar1 != 0) {
      return 0;
    }
    iVar1 = 6;
  }
  uVar2 = FUN_104e652e((int)(*(uint32_t *)(param_1 + 0x54 + iVar1 * 4)), (uint32_t *)(param_2), (uint32_t *)(param_3));
  return uVar2;
}

/* @k10d dispatch_param_by_index_104e48a8 @ 0x104e48a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Selects a function pointer from a table based on a lookup result and invokes it with
 *   the provided arguments.
 * summary:
 *   The function calls compare_null_terminated_strings twice with different global pointers
 *   (pvRam80010ba8 and pvRam80010bb0) to determine an index (3 or 5). It then dereferences
 *   a function pointer from a table located at param_1 + 0x54 + index*4 and calls it with
 *   param_2 and param_3. The return value of the called function is returned.
 * @end */

uint32_t dispatch_param_by_index_104e48a8(int param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = compare_null_terminated_strings((void *)(param_4),(void *)(pvRam80010ba8));
  if (iVar1 == 0) {
    iVar1 = 3;
  }
  else {
    iVar1 = compare_null_terminated_strings((void *)(param_4),(void *)(pvRam80010bb0));
    if (iVar1 != 0) {
      return 0;
    }
    iVar1 = 5;
  }
  uVar2 = FUN_104e64d0((int)(*(uint32_t *)(param_1 + 0x54 + iVar1 * 4)), (uint32_t)(param_2), (uint32_t)(param_3));
  return uVar2;
}

/* @k10d select_and_run_mode_handler @ 0x104e4906
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Selects one of three handler functions based on a state check and executes it with a
 *   mode parameter.
 * summary:
 *   The function retrieves a pointer from an object at offset 0x224 and uses
 *   compare_null_terminated_strings to test it against three different constants
 *   (pvRam80010bac, pvRam80010bb4, _DAT_80010ba4). Depending on which test succeeds, it
 *   sets an index (4, 6, or 2) and calls allocate_buffer_from_descriptor_104e653e with a
 *   value from an array in param_1 and the object pointer. The selected index is stored in
 *   param_3 if provided. The specific camera subsystem is not identifiable from the
 *   provided callees or constants.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t select_and_run_mode_handler(int param_1,int param_2,int *param_3)

{
  int iVar1;
  uint32_t uVar2;
  void *pvVar3;
  int iVar4;
  
  iVar4 = 0;
  if (param_2 == 0) {
    pvVar3 = (void *)0x0;
  }
  else {
    pvVar3 = *(void **)(param_2 + 0x224);
  }
  iVar1 = compare_null_terminated_strings((void *)(pvVar3),(void *)(pvRam80010bac));
  if (iVar1 == 0) {
    iVar4 = 4;
  }
  else {
    iVar1 = compare_null_terminated_strings((void *)(pvVar3),(void *)(pvRam80010bb4));
    if (iVar1 == 0) {
      iVar4 = 6;
    }
    else {
      iVar1 = compare_null_terminated_strings((void *)(pvVar3),(void *)(_DAT_80010ba4/*SDRAM*/));
      if (iVar1 != 0) {
        uVar2 = 0;
        goto LAB_104e498c;
      }
      iVar4 = 2;
    }
  }
  uVar2 = allocate_buffer_from_descriptor_104e653e(*(uint32_t *)(param_1 + 0x54 + iVar4 * 4),param_2);
LAB_104e498c:
  if (param_3 != (int *)0x0) {
    *param_3 = iVar4;
  }
  return uVar2;
}

/* @k10d dereference_and_call_pointer @ 0x104e499a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Loads a pointer from an array element and calls the function it points to.
 * summary:
 *   The function calculates an offset into an array of pointers using param_1, param_4, and
 *   a fixed offset of 0x54. It dereferences the resulting address to obtain a function
 *   pointer and executes it. The return value of the called function is passed back to the
 *   caller. No other side effects or specific hardware interactions are visible in this
 *   wrapper.
 * @end */

uint32_t dereference_and_call_pointer(int param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  
  uVar1 = FUN_104e64ea((int)(*(uint32_t *)(param_1 + 0x54 + param_4 * 4)), (int)(param_2), (int)(param_3));
  return uVar1;
}

/* @k10d call_on_array_element @ 0x104e49b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Indexes an array at offset 0x54 in param_1 by param_3 and calls a helper on that
 *   element.
 * summary:
 *   Reads the 32-bit value at param_1 + 0x54 + param_3*4 and passes it as the sole argument
 *   to invoke_callback_if_param2_nonzero. param_2 is unused. The callee's role is unknown,
 *   so the operation is described mechanically as invoking a helper on a selected array
 *   entry.
 * @end */

void call_on_array_element(int param_1,uint32_t param_2,int param_3)
{
  invoke_callback_if_param2_nonzero(*(uint32_t *)(param_1 + 0x54 + param_3 * 4), (uint32_t)param_2);
  return;
}

/* @k10d indirect_call_via_table @ 0x104e49c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Performs an indirect function call through a pointer table indexed by param_4.
 * summary:
 *   The function loads a function pointer from an array located at param_1 + 0x54, using
 *   param_4 as the index. It then calls the function at that address, passing param_2 and
 *   param_3 as arguments. The return value of the called function is returned directly. The
 *   specific role of the table or the called functions is not determinable from the
 *   provided pseudocode and lack of callee information.
 * @end */

__attribute__((noinline, noipa)) uint32_t indirect_call_via_table(int param_1,void *param_2,void *param_3,int param_4)

{
  uint32_t uVar1;
  
  uVar1 = FUN_104e652e((int)(*(uint32_t *)(param_1 + 0x54 + param_4 * 4)), (uint32_t *)(param_2), (uint32_t *)(param_3));
  return uVar1;
}

/* @k10d search_string_in_object_list @ 0x104e49dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t search_string_in_object_list(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iStack_118;
  uint8_t auStack_108 [256];
  
  iVar1 = count_string_bytes(param_2);
  iStack_118 = 0;
  if (iVar1 < 0x100) {
    fill_byte_array(auStack_108,0,0x100);
    iVar5 = 0;
    if (0 < *(int *)(param_1 + 0x1c)) {
      iVar4 = 0;
      do {
        if ((*(int *)(*(int *)(param_1 + 0x40) + iVar4) != 0) &&
           (iVar2 = FUN_104e3858(*(int *)(*(int *)(param_1 + 0x40) + iVar4)), iVar2 != 0)) {
          iVar2 = *(int *)(*(int *)(param_1 + 0x40) + iVar4);
          iVar6 = *(int *)(iVar2 + 0x18);
          iStack_118 = (((vtbl_entry*)(iVar6))[11].fn)(iVar2 + ((vtbl_entry*)(iVar6))[11].adj,auStack_108);
          if ((iStack_118 == iVar1) && (iVar2 = compare_null_terminated_strings(param_2,auStack_108), iVar2 == 0)) {
            iVar1 = *(int *)(*(int *)(param_1 + 0x40) + iVar5 * 4);
            iVar5 = *(int *)(iVar1 + 0x18);
            uVar3 = (((vtbl_entry*)(iVar5))[10].fn)(iVar1 + ((vtbl_entry*)(iVar5))[10].adj);
            return uVar3;
          }
        }
        fill_byte_array(auStack_108,0,iStack_118);
        iVar5 = iVar5 + 1;
        iVar4 = iVar4 + 4;
      } while (iVar5 < *(int *)(param_1 + 0x1c));
    }
  }
  return 0;
}

/* @k10d iterate_object_array_virtual @ 0x104e4ac4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates an array of object pointers, invoking virtual slots 2 and 3 on each, and
 *   returns a value from slot 6 of the first successful match.
 * summary:
 *   The function loops through an array of pointers stored at offset 0x40 of the object in
 *   param_1, up to the count at offset 0x1c. For each non-null object, it calls virtual
 *   slot 2 (offset 0x1c) and then virtual slot 3 (offset 0x14) with param_2 and param_3. If
 *   slot 3 returns non-zero, it calls virtual slot 6 (offset 0x54) on the same object and
 *   returns that result, optionally storing the iteration count in param_4. The role of the
 *   specific objects and the meaning of the virtual calls are not determinable from the
 *   pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_object_array_virtual(int param_1,uint32_t param_2,uint32_t param_3,int *param_4)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  iVar5 = 0;
  if (0 < *(int *)(param_1 + 0x1c)) {
    iVar3 = 0;
    do {
      if ((*(int *)(*(int *)(param_1 + 0x40) + iVar3) != 0) &&
         (iVar1 = FUN_104e3858(*(int *)(*(int *)(param_1 + 0x40) + iVar3)), iVar1 != 0)) {
        iVar1 = *(int *)(*(int *)(param_1 + 0x40) + iVar3);
        iVar6 = *(int *)(iVar1 + 0x18);
        iVar1 = (((vtbl_entry*)(iVar6))[3].fn)(iVar1 + ((vtbl_entry*)(iVar6))[3].adj);
        if (iVar1 != 0) {
          iVar5 = iVar5 + 1;
        }
        iVar1 = *(int *)(*(int *)(param_1 + 0x40) + iVar3);
        iVar6 = *(int *)(iVar1 + 0x18);
        iVar1 = (((vtbl_entry*)(iVar6))[2].fn)(iVar1 + ((vtbl_entry*)(iVar6))[2].adj,param_2,param_3);
        if (iVar1 != 0) {
          iVar4 = *(int *)(*(int *)(param_1 + 0x40) + iVar4 * 4);
          iVar3 = *(int *)(iVar4 + 0x18);
          uVar2 = (((vtbl_entry*)(iVar3))[10].fn)(iVar4 + ((vtbl_entry*)(iVar3))[10].adj);
          if (param_4 == (int *)0x0) {
            return uVar2;
          }
          *param_4 = iVar5;
          return uVar2;
        }
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 4;
    } while (iVar4 < *(int *)(param_1 + 0x1c));
  }
  return 0;
}

/* @k10d FUN_104e4b88 @ 0x104e4b88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e4b88(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d FUN_104e4b8e @ 0x104e4b8e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104e4b8e(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 + -100) * 4);
  iVar1 = 0;
  if (iVar2 != 0) {
    for (iVar2 = *(int *)(iVar2 + 0x1c); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0xc)) {
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}

/* @k10d FUN_104e4bb6 @ 0x104e4bb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104e4bb6(int param_1)

{
  return *(int *)(param_1 + 4) - *(int *)(param_1 + 0x18);
}

/* @k10d FUN_104e4bc4 @ 0x104e4bc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e4bc4(int param_1)

{
  return *(uint32_t *)(param_1 + 0x18);
}

/* @k10d iterate_object_array_until_match @ 0x104e4bca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104e4c24) overlaps instruction at (ram,0x104e4c22)
    */

int iterate_object_array_until_match(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iStack_10;
  
  iStack_10 = 0;
  iVar3 = 0;
  iVar4 = 0;
  if (0 < *(int *)(param_1 + 0x1c)) {
    iVar2 = 0;
    do {
      if ((((*(int *)(*(int *)(param_1 + 0x40) + iVar2) != 0) &&
           (iVar1 = FUN_104e3858(*(int *)(*(int *)(param_1 + 0x40) + iVar2)), iVar1 != 0)) &&
          (iVar1 = *(int *)(*(int *)(param_1 + 0x40) + iVar2), iVar5 = *(int *)(iVar1 + 0x18),
          iStack_10 = (((vtbl_entry*)(iVar5))[3].fn)(iVar1 + ((vtbl_entry*)(iVar5))[3].adj), iStack_10 != 0)
          ) && (iVar4 = iVar4 + 1, iVar4 == param_2)) break;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 4;
    } while (iVar3 < *(int *)(param_1 + 0x1c));
  }
  *(int *)(param_1 + 0x20) = iVar3;
  return iStack_10;
}

/* @k10d iterate_object_array_for_nonzero_result @ 0x104e4c3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates through an array of object pointers, calling a virtual method on each until
 *   one returns non-zero.
 * summary:
 *   The function reads a current index from offset 0x20 and a limit from offset 0x1c of the
 *   input structure. It loops through an array of pointers located at offset 0x40, checking
 *   if each pointer is non-NULL. For valid pointers, it calls a function at 0x104e3858
 *   (likely a lock or state check) and then invokes a virtual method (slot 3) on the
 *   object. The loop breaks if the virtual call returns non-zero. The final index is stored
 *   back to offset 0x20, and the result of the last virtual call is returned.
 * @end */

/* WARNING: Instruction at (ram,0x104e4c8e) overlaps instruction at (ram,0x104e4c8c)
    */

int iterate_object_array_for_nonzero_result(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(param_1 + 0x20) + 1;
  iVar4 = 0;
  if (iVar3 < *(int *)(param_1 + 0x1c)) {
    iVar2 = iVar3 * 4;
    do {
      if (((*(int *)(*(int *)(param_1 + 0x40) + iVar2) != 0) &&
          (iVar1 = FUN_104e3858(*(int *)(*(int *)(param_1 + 0x40) + iVar2)), iVar1 != 0)) &&
         (iVar4 = *(int *)(*(int *)(param_1 + 0x40) + iVar2), iVar1 = *(int *)(iVar4 + 0x18),
         iVar4 = (((vtbl_entry*)(iVar1))[3].fn)(iVar4 + ((vtbl_entry*)(iVar1))[3].adj), iVar4 != 0)) break;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 4;
    } while (iVar3 < *(int *)(param_1 + 0x1c));
  }
  *(int *)(param_1 + 0x20) = iVar3;
  return iVar4;
}

/* @k10d invoke_virtual_slot_10_104e4ca6 @ 0x104e4ca6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_10_104e4ca6(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)(param_1 + 0x48);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[10].fn)
                      (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[10].adj + iVar1);
  }
  return uVar2;
}

/* @k10d lookup_and_call_entry @ 0x104e4cce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t lookup_and_call_entry(int param_1,uint param_2,void *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  if (((param_2 < 100) || (*(uint *)(param_1 + 0x1c) <= param_2 - 100)) ||
     (iVar1 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 - 100) * 4), iVar1 == 0)) {
    uVar2 = 0;
  }
  else {
    uVar2 = build_and_write_param_struct(iVar1,param_3);
  }
  return uVar2;
}

/* @k10d dispatch_param_by_index_104e4d00 @ 0x104e4d00
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Dispatches param_3 to a handler selected by param_2, using either a fixed table or a
 *   virtual call on a table entry.
 * summary:
 *   If param_2 is 1, 3, or 5, it calls invoke_callback_if_param2_nonzero with a value from
 *   a table at param_1+0x54. If param_2 is greater than 99, it dereferences a table at
 *   param_1+0x40, checks the entry is non-null, and performs a virtual call (slot 3) on
 *   that entry with param_3. Returns the result of the dispatched call or 0.
 * @end */

uint32_t dispatch_param_by_index_104e4d00(int param_1,uint param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (((param_2 == 3) || (param_2 == 5)) || (param_2 == 1)) {
    uVar1 = invoke_callback_if_param2_nonzero(*(uint32_t *)(param_1 + 0x54 + param_2 * 4),param_3);
  }
  else if ((99 < param_2) &&
          (iVar2 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 - 100) * 4), iVar2 != 0)) {
    uVar1 = (((vtbl_entry*)(*(int *)(iVar2 + 0x18)))[4].fn)
                      (((vtbl_entry*)(*(int *)(iVar2 + 0x18)))[4].adj + iVar2,param_3);
  }
  return uVar1;
}

/* @k10d query_object_array_for_value @ 0x104e4d58
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates an object array to find the first non-zero result from a virtual method call.
 * summary:
 *   The function checks if param_3 is zero or if param_5 is non-zero (delegating to
 *   iterate_vtable_entries_104e506e). Otherwise, it iterates through an array of object
 *   pointers stored at param_1+0x40. For each object, it calls virtual slot 11 (offset
 *   0x4c) to check a condition, and if true, calls virtual slot 12 (offset 0x54) to
 *   retrieve a value. The first non-zero value is stored in param_2 and the function
 *   returns 1. If no value is found, it returns 0.
 * @end */

uint32_t query_object_array_for_value(int param_1,int param_2,uint param_3,uint32_t *param_4,int param_5)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t uStack_c;
  
  iVar6 = 0;
  *param_4 = 0;
  uStack_c = 1;
  if (param_3 == 0) {
    uStack_c = 1;
  }
  else if (param_5 == 0) {
    if (param_3 < (uint)((*(int *)(param_1 + 0xc) + -1) * 4)) {
      uStack_c = 0;
    }
    else {
      *param_4 = 1;
      iVar5 = 1;
      if (1 < *(int *)(param_1 + 0x1c)) {
        iVar3 = 4;
        iVar4 = 0;
        do {
          iVar1 = *(int *)(*(int *)(param_1 + 0x40) + iVar3);
          if ((iVar1 != 0) &&
             (iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[9].fn)
                                (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[9].adj + iVar1,param_2,param_3,param_4), iVar1 != 0)) {
            iVar1 = *(int *)(*(int *)(param_1 + 0x40) + iVar3);
            iVar7 = *(int *)(iVar1 + 0x18);
            uVar2 = (((vtbl_entry*)(iVar7))[10].fn)(iVar1 + ((vtbl_entry*)(iVar7))[10].adj);
            iVar6 = iVar6 + 1;
            *(uint32_t *)(param_2 + iVar4) = uVar2;
            iVar4 = iVar4 + 4;
            if (*(int *)(param_1 + 0xc) <= iVar6) {
              return 1;
            }
          }
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + 4;
        } while (iVar5 < *(int *)(param_1 + 0x1c));
      }
    }
  }
  else {
    uStack_c = iterate_vtable_entries_104e506e(param_1,param_2,param_3,param_5);
  }
  return uStack_c;
}

/* @k10d extract_bitfield_from_word @ 0x104e4e18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t extract_bitfield_from_word(int param_1,uint *param_2)

{
  struct {
    int iStack_14;
    uint uStack_10;
    uint uStack_c;
  } _cfg_14;
  byte bVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  sd_dir_find_new((SdDirFind *)&_cfg_14.iStack_14);
  iVar3 = sdfs_locked_get_free_space((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x4c)), uRam80010bb8, &_cfg_14.iStack_14);
  uVar4 = 0;
  if (iVar3 != 0) {
    uVar2 = 0x1f;
    do {
      if ((_cfg_14.iStack_14 - 1U >> (uVar2 & 0x1f) & 1) != 0) break;
      uVar2 = uVar2 - 1;
    } while (-1 < (int)uVar2);
    uVar5 = 0x20 - (uVar2 + 1);
    *param_2 = _cfg_14.uStack_10 >> (uVar5 & 0x1f);
    bVar1 = (byte)(uVar2 + 1);
    param_2[1] = _cfg_14.uStack_10 << (bVar1 & 0x1f);
    param_2[2] = _cfg_14.uStack_c >> (uVar5 & 0x1f);
    param_2[3] = _cfg_14.uStack_c << (bVar1 & 0x1f);
    uVar4 = 1;
  }
  sd_dir_find_delete((SdDirFind *)&_cfg_14.iStack_14,2);
  return uVar4;
}

/* @k10d dispatch_buffer_copy_by_index @ 0x104e4e9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Copies param_5 bytes from param_3 to param_4, either directly for small indices or via
 *   a table lookup for indices >= 100.
 * summary:
 *   The function branches on param_2. If param_2 is 3 or 5, it calls
 *   indirect_call_via_table to obtain a source pointer and then performs a byte-wise copy
 *   loop. If param_2 is >= 100, it indexes a table at *(param_1 + 0x40) using (param_2 -
 *   100) to get a pointer iVar1, and if non-null, calls dispatch_three_virtual_ops with
 *   that pointer and the copy parameters. The return value is the result of the callee or
 *   0.
 * @end */

uint32_t dispatch_buffer_copy_by_index(int param_1,uint param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t auStack_10[2];
  
  uVar2 = 0;
  if ((param_2 < 100) || (*(int *)(param_1 + 0x1c) + 100U <= param_2)) {
    if ((param_2 == 3) || (param_2 == 5)) {
      auStack_10[0] = 0;
      (*(int *)&auStack_10[1]) = 0;
      uVar2 = indirect_call_via_table(param_1,(int *)&auStack_10[1],&auStack_10[0],param_2);
      while (param_5 != 0) {
        param_5 = param_5 + -1;
        *(uint8_t *)(param_5 + param_4) = *(uint8_t *)(param_5 + (*(int *)&auStack_10[1]) + param_3);
      }
    }
  }
  else {
    iVar1 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 - 100) * 4);
    if (iVar1 != 0) {
      uVar2 = dispatch_three_virtual_ops(iVar1,param_3,param_4,param_5);
    }
  }
  return uVar2;
}

/* @k10d dispatch_via_table_entry @ 0x104e4f18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t
dispatch_via_table_entry(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 + -100) * 4);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = dispatch_virtual_method_chain_104e3e50(iVar1,param_3,param_4,param_5);
  }
  return uVar2;
}

/* @k10d init_object_with_heap_buffer_104e4f44 @ 0x104e4f44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Populates an object struct with pointers from global getters and allocates a 0x4c-byte
 *   heap buffer.
 * summary:
 *   The function initializes a structure at param_1 by copying values from several global
 *   accessor functions into offsets 0x4c, 0x70, 0x78, and 0x50. It allocates a 0x4c-byte
 *   heap block, initializes it via allocate_and_zero_struct_104e43a4, and stores the
 *   pointer at offset 0x74. Finally, it calls a function at 0x104e4422 with the new buffer
 *   and other struct fields, and calls allocate_and_link_buffer_chain on the object.
 * @end */

__attribute__((noinline, noipa)) void init_object_with_heap_buffer_104e4f44(void *param_1)

{
  void *pv_alloc_;
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = storage_subsystem_get_instance();
  *(uint32_t *)((int)param_1 + 0x4c) = *(uint32_t *)(iVar1 + 0xc);
  iVar1 = get_or_create_sram_object_10478100();
  *(uint32_t *)((int)param_1 + 0x70) = *(uint32_t *)(iVar1 + 0xc);
  iVar1 = (int)(uintptr_t)exif_subsystem_facade_get_instance();
  *(uint32_t *)((int)param_1 + 0x78) = *(uint32_t *)(iVar1 + 4);
  uVar2 = get_or_init_sram_buffer_10478858();
  *(uint32_t *)((int)param_1 + 0x50) = uVar2;
  puRam80010bb8 = (uint8_t *)sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x4c)), 0);
  iVar1 = alloc_and_init_0x3c_object((void *)0x0);
  *(int *)((int)param_1 + 0x7c) = iVar1;
  pv_alloc_ = heap_alloc((void *)0x4c);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    allocate_and_zero_struct_104e43a4((uint32_t *)(iVar1));
  }
  *(int *)((int)param_1 + 0x74) = iVar1;
  FUN_104e4422
            (iVar1,*(uint32_t *)((int)param_1 + 0x4c),*(uint32_t *)((int)param_1 + 0x78));
  if (*(uint8_t **)((int)param_1 + 0x7c) != (uint8_t *)0x0) {
    copy_if_flag_set(*(uint8_t **)((int)param_1 + 0x7c),puRam80010bb8);
  }
  allocate_and_link_buffer_chain((int)param_1);
  return;
}

/* @k10d call_single_helper_104e4ffa @ 0x104e4ffa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

void call_single_helper_104e4ffa(uint32_t param_x0)

{
  clear_struct_and_call_four_helpers((char *)param_x0);
  return;
}

/* @k10d init_struct_with_flag_and_callback @ 0x104e5002
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x40-byte struct with specific flags and calls a helper and a conditional
 *   callback.
 * summary:
 *   Checks if the first byte of the input struct is zero. If so, it clears most of the
 *   struct (bytes 4-0x33, 0x34-0x37, 0x24-0x27), sets byte 0x3c to 1 and byte 0x37 to 2,
 *   and clears global uRam80010b74. It then calls process_object_state_update with the
 *   struct pointer. If that call returns 1, it sets the first byte of the struct to 1 and
 *   calls the function at 0x104e6162 with the struct pointer. Returns 1.
 * @end */

uint32_t init_struct_with_flag_and_callback(char *param_1)

{
  int iVar1;
  
  if (*param_1 == '\0') {
    param_1[4] = '\0';
    param_1[5] = '\0';
    param_1[6] = '\0';
    param_1[7] = '\0';
    param_1[8] = '\0';
    param_1[9] = '\0';
    param_1[10] = '\0';
    param_1[0xb] = '\0';
    param_1[0xc] = '\0';
    param_1[0xd] = '\0';
    param_1[0xe] = '\0';
    param_1[0xf] = '\0';
    param_1[0x10] = '\0';
    param_1[0x11] = '\0';
    param_1[0x12] = '\0';
    param_1[0x13] = '\0';
    param_1[0x14] = '\0';
    param_1[0x15] = '\0';
    param_1[0x16] = '\0';
    param_1[0x17] = '\0';
    param_1[0x18] = '\0';
    param_1[0x19] = '\0';
    param_1[0x1a] = '\0';
    param_1[0x1b] = '\0';
    param_1[0x1c] = '\0';
    param_1[0x1d] = '\0';
    param_1[0x1e] = '\0';
    param_1[0x1f] = '\0';
    param_1[0x20] = '\0';
    param_1[0x21] = '\0';
    param_1[0x22] = '\0';
    param_1[0x23] = '\0';
    param_1[0x30] = '\0';
    param_1[0x31] = '\0';
    param_1[0x32] = '\0';
    param_1[0x33] = '\0';
    param_1[0x38] = '\0';
    param_1[0x39] = '\0';
    param_1[0x3a] = '\0';
    param_1[0x3b] = '\0';
    param_1[0x3c] = '\x01';
    param_1[0x34] = '\0';
    param_1[0x35] = '\0';
    param_1[0x36] = '\0';
    param_1[0x37] = '\x02';
    uRam80010b74 = 0;
    param_1[0x24] = '\0';
    param_1[0x25] = '\0';
    param_1[0x26] = '\0';
    param_1[0x27] = '\0';
    iVar1 = process_object_state_update(param_1);
    *param_1 = '\x01';
    if (iVar1 == 1) {
      empty_stub_104e6162((uint32_t)(param_1));
    }
  }
  return 1;
}

/* @k10d iterate_vtable_entries_104e506e @ 0x104e506e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of objects, calling a virtual method on each and storing the
 *   results into an output buffer.
 * summary:
 *   The function dereferences a pointer array at param_1+0x40 using param_4-25 as an index
 *   to find a list head. It then traverses a singly-linked list (next pointer at offset
 *   0xc) and invokes virtual slot 10 (offset 0x54) on each node. The return value of each
 *   virtual call is written sequentially to the memory block pointed to by param_2. It
 *   returns 1 if the list was non-empty, 0 otherwise.
 * @end */

__attribute__((noinline, noipa)) uint32_t iterate_vtable_entries_104e506e(int param_1,int param_2,uint32_t param_3,int param_4)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x40) + (param_4 + -100) * 4);
  uVar4 = 0;
  if (iVar1 != 0) {
    iVar1 = *(int *)(iVar1 + 0x1c);
    uVar4 = 1;
    if (iVar1 != 0) {
      iVar3 = 0;
      do {
        uVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[10].fn)
                          (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[10].adj + iVar1,param_2,param_3);
        *(uint32_t *)(param_2 + iVar3) = uVar2;
        iVar1 = *(int *)(iVar1 + 0xc);
        iVar3 = iVar3 + 4;
      } while (iVar1 != 0);
    }
  }
  return uVar4;
}

/* @k10d invoke_dynamic_handler_and_decrement_counters @ 0x104e50bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object retrieved from a table indexed by param_2, then
 *   decrements two counters in param_1 if the call succeeds.
 * summary:
 *   The function checks if param_2 is greater than 99. If so, it dereferences a pointer at
 *   param_1+0x40 and uses (param_2 - 100) as an index to fetch an object pointer. It then
 *   performs a virtual call (slot 13) on that object, passing a value from param_1+0x80. If
 *   the virtual call returns non-zero, it decrements the integers stored at param_1+4 and
 *   param_1+0xc. The specific role of the object or the counters is not determinable from
 *   the provided context.
 * @end */

int invoke_dynamic_handler_and_decrement_counters(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (((99 < param_2) &&
      (iVar1 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 - 100) * 4), iVar1 != 0)) &&
     (iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[13].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[13].adj + iVar1,
                         *(uint32_t *)(param_1 + 0x80)), iVar2 != 0)) {
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + -1;
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  }
  return iVar2;
}

/* @k10d call_slot_handler_if_index_valid @ 0x104e510a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Indexes a table of pointers by param_2-100 and calls a handler with param_3 if the
 *   entry is non-null.
 * summary:
 *   Checks that param_2 is greater than 99. If so, it dereferences a pointer array located
 *   at *(param_1 + 0x40) using the offset (param_2 - 100) * 4. If the resulting pointer is
 *   non-zero, it calls toggle_object_flag_bit with that pointer and param_3, returning the
 *   result. Otherwise, it returns 0. This acts as a guarded dispatcher for a specific range
 *   of indices.
 * @end */

uint32_t call_slot_handler_if_index_valid(int param_1,uint param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if ((99 < param_2) &&
     (iVar2 = *(int *)(*(int *)(param_1 + 0x40) + (param_2 - 100) * 4), iVar2 != 0)) {
    uVar1 = toggle_object_flag_bit(iVar2,param_3);
  }
  return uVar1;
}

/* @k10d allocate_and_init_0x84_struct @ 0x104e5134
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint8_t * allocate_and_init_0x84_struct(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x84), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
    *(uint32_t *)(param_1 + 0x10) = 0;
    *(uint32_t *)(param_1 + 0x14) = 0;
    *(uint32_t *)(param_1 + 0x18) = 0;
    *(uint32_t *)(param_1 + 0x1c) = 0;
    *(uint32_t *)(param_1 + 0x20) = 0;
    *(uint32_t *)(param_1 + 0x28) = 0;
    *(uint32_t *)(param_1 + 0x2c) = 0;
    *(uint32_t *)(param_1 + 0x30) = 0;
    *(uint32_t *)(param_1 + 0x34) = 0;
    *(uint32_t *)(param_1 + 0x38) = 0;
    param_1[0x3c] = 1;
    *(uint32_t *)(param_1 + 0x40) = 0;
    *(uint32_t *)(param_1 + 0x44) = 0;
    *(uint32_t *)(param_1 + 0x48) = 0;
    *(uint32_t *)(param_1 + 0x4c) = 0;
    *(uint32_t *)(param_1 + 0x50) = 0;
    *(uint32_t *)(param_1 + 0x70) = 0;
    *(uint32_t *)(param_1 + 0x74) = 0;
    *(uint32_t *)(param_1 + 0x78) = 0;
    *(uint32_t *)(param_1 + 0x7c) = 0;
    *(uint32_t *)(param_1 + 0x80) = 0;
    *(uint32_t *)(param_1 + 0x54) = 0;
    *(uint32_t *)(param_1 + 0x58) = 0;
    *(uint32_t *)(param_1 + 0x5c) = 0;
    *(uint32_t *)(param_1 + 0x60) = 0;
    *(uint32_t *)(param_1 + 100) = 0;
    *(uint32_t *)(param_1 + 0x68) = 0;
    *(uint32_t *)(param_1 + 0x6c) = 0;
    *(uint32_t *)(param_1 + 0x24) = 0;
    init_object_with_heap_buffer_104e4f44(param_1);
  }
  return param_1;
}

/* @k10d free_heap_if_flag_set_104e51e4 @ 0x104e51e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_104e51e4(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d allocate_and_link_entry @ 0x104e51fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int * allocate_and_link_entry(int param_1,int param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)advance_pairwise_buffer_pointers((int *)(*(uint32_t *)(param_1 + 0x74)));
  *piVar1 = param_3 + 100;
  *(int **)(*(int *)(param_1 + 0x40) + param_3 * 4) = piVar1;
  (((vtbl_entry*)(piVar1[6]))[7].fn)
            ((int)((vtbl_entry*)(piVar1[6]))[7].adj + (int)piVar1,
             *(uint32_t *)(*(int *)(param_1 + 0x40) + (param_2 + -100) * 4));
  increment_field_at_offset_0x10(param_1);
  return piVar1;
}

/* @k10d insert_node_into_array @ 0x104e5250
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int * insert_node_into_array(int param_1,int param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)advance_buffer_read_pointer_104e44ae(*(uint32_t *)(param_1 + 0x74));
  *piVar1 = param_3 + 100;
  *(int **)(*(int *)(param_1 + 0x40) + param_3 * 4) = piVar1;
  if (param_2 == -1) {
    (((vtbl_entry*)(piVar1[6]))[7].fn)((int)((vtbl_entry*)(piVar1[6]))[7].adj + (int)piVar1,0);
  }
  else {
    (((vtbl_entry*)(piVar1[6]))[7].fn)
              ((int)((vtbl_entry*)(piVar1[6]))[7].adj + (int)piVar1,
               *(uint32_t *)(*(int *)(param_1 + 0x40) + (param_2 + -100) * 4));
  }
  increment_field_at_offset_0x14(param_1);
  return piVar1;
}

/* @k10d check_two_struct_fields_nonzero @ 0x104e52be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t check_two_struct_fields_nonzero(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(int *)(param_1 + 0x70) != 0) && (*(int *)(param_1 + 0x4c) != 0)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d increment_field_at_offset_0x18 @ 0x104e52d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void increment_field_at_offset_0x18(int param_1)

{
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;
  return;
}

/* @k10d increment_field_at_offset_0x14 @ 0x104e52e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void increment_field_at_offset_0x14(int param_1)

{
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  return;
}

/* @k10d increment_field_at_offset_0x10 @ 0x104e52ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void increment_field_at_offset_0x10(int param_1)

{
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
  return;
}

/* @k10d process_object_state_update @ 0x104e52f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Validates and updates an object's state fields based on helper results and a virtual
 *   call.
 * summary:
 *   The function checks a pointer at offset 0x74 of the input object. If valid, it calls
 *   several helpers to update fields at 0x40 and 0x44. It then performs a virtual call on
 *   the object at 0x44 if non-null, passing a stack-allocated structure. Finally, it
 *   updates counters at offsets 4, 8, 0xc, and 0x1c based on the results of further helper
 *   calls.
 * @end */

__attribute__((noinline, noipa)) int process_object_state_update(void *param_1)

{
  struct {
    uint8_t uStack_16;
    uint8_t uStack_15;
    uint8_t uStack_14;
    int iStack_10;
    int iStack_c;
  } _cfg_16;
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  iVar1 = allocate_buffer_from_pool(*(uint32_t *)((int)param_1 + 0x74));
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = check_two_struct_fields_nonzero((int)param_1);
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      init_fixed_size_queue(*(uint32_t *)((int)param_1 + 0x74));
      init_buffer_pool_context((int *)(*(uint32_t *)((int)param_1 + 0x74)));
      uVar2 = allocate_and_zero_buffer(*(int *)((int)param_1 + 0x74));
      *(uint32_t *)((int)param_1 + 0x40) = uVar2;
      uVar3 = allocate_queue_slot((int)param_1);
      uVar2 = (uintptr_t)(insert_node_into_array((int)(param_1),(int)(0xffffffff),(int)(uVar3)));
      *(uint32_t *)((int)param_1 + 0x44) = uVar2;
      copy_null_terminated_string((void *)(&_cfg_16.uStack_16),(void *)(pvRam80010bb8));
      _cfg_16.uStack_15 = 0x3a;
      _cfg_16.uStack_14 = 0;
      iVar1 = *(int *)((int)param_1 + 0x44);
      if (iVar1 != 0) {
        (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[8].fn)
                  (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[8].adj + iVar1,&_cfg_16.uStack_16);
        invoke_virtual_slot_14_104e6148(param_1,*(void **)((int)param_1 + 0x44));
      }
      _cfg_16.iStack_10 = 1;
      increment_field_at_offset_0x10((int)param_1);
      _cfg_16.iStack_c = 0;
      process_two_event_objects((int)param_1,&_cfg_16.iStack_10,&_cfg_16.iStack_c);
      iVar1 = process_file_path_entry((int)param_1);
      if (iVar1 == 0) {
        iVar1 = 0;
      }
      else {
        _cfg_16.iStack_10 = _cfg_16.iStack_10 + 1;
        iVar1 = process_buffered_items(param_1,&_cfg_16.iStack_10,&_cfg_16.iStack_c);
      }
      *(int *)((int)param_1 + 4) = _cfg_16.iStack_c;
      *(int *)((int)param_1 + 8) = _cfg_16.iStack_10;
      *(int *)((int)param_1 + 0xc) = _cfg_16.iStack_c + _cfg_16.iStack_10;
      *(int *)((int)param_1 + 0x1c) = *(int *)((int)param_1 + 0x10) + *(int *)((int)param_1 + 0x14);
    }
  }
  return iVar1;
}

/* @k10d clear_struct_and_call_four_helpers @ 0x104e5408
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   If the first byte is non-zero, calls four helpers with a pointer at offset 0x74, then
 *   zeroes most of the struct.
 * summary:
 *   Gated on *param_1 != 0, it dereferences the 4-byte value at param_1+0x74 and passes it
 *   to release_object_buffer, release_pointer_at_offset_0x2c, release_struct_resources, and
 *   release_pool_block_if_present (the last also receives the value at param_1+0x40). It
 *   then clears bytes 0x40-0x43, 4-0x2f, and 0x44-0x47, and finally sets *param_1 to 0. The
 *   callees are unnamed, so the subsystem role is not determinable.
 * @end */

__attribute__((noinline, noipa)) void clear_struct_and_call_four_helpers(char *param_1)

{
  if (*param_1 != '\0') {
    release_object_buffer(*(uint32_t *)(param_1 + 0x74));
    release_pointer_at_offset_0x2c(*(uint32_t *)(param_1 + 0x74));
    release_struct_resources(*(uint32_t *)(param_1 + 0x74));
    release_pool_block_if_present((int)(*(uint32_t *)(param_1 + 0x74)),(char *)(*(uint32_t *)(param_1 + 0x40)));
    param_1[0x40] = '\0';
    param_1[0x41] = '\0';
    param_1[0x42] = '\0';
    param_1[0x43] = '\0';
    param_1[4] = '\0';
    param_1[5] = '\0';
    param_1[6] = '\0';
    param_1[7] = '\0';
    param_1[8] = '\0';
    param_1[9] = '\0';
    param_1[10] = '\0';
    param_1[0xb] = '\0';
    param_1[0xc] = '\0';
    param_1[0xd] = '\0';
    param_1[0xe] = '\0';
    param_1[0xf] = '\0';
    param_1[0x10] = '\0';
    param_1[0x11] = '\0';
    param_1[0x12] = '\0';
    param_1[0x13] = '\0';
    param_1[0x14] = '\0';
    param_1[0x15] = '\0';
    param_1[0x16] = '\0';
    param_1[0x17] = '\0';
    param_1[0x18] = '\0';
    param_1[0x19] = '\0';
    param_1[0x1a] = '\0';
    param_1[0x1b] = '\0';
    param_1[0x1c] = '\0';
    param_1[0x1d] = '\0';
    param_1[0x1e] = '\0';
    param_1[0x1f] = '\0';
    param_1[0x20] = '\0';
    param_1[0x21] = '\0';
    param_1[0x22] = '\0';
    param_1[0x23] = '\0';
    param_1[0x24] = '\0';
    param_1[0x25] = '\0';
    param_1[0x26] = '\0';
    param_1[0x27] = '\0';
    param_1[0x28] = '\0';
    param_1[0x29] = '\0';
    param_1[0x2a] = '\0';
    param_1[0x2b] = '\0';
    param_1[0x2c] = '\0';
    param_1[0x2d] = '\0';
    param_1[0x2e] = '\0';
    param_1[0x2f] = '\0';
    param_1[0x44] = '\0';
    param_1[0x45] = '\0';
    param_1[0x46] = '\0';
    param_1[0x47] = '\0';
    *param_1 = '\0';
  }
  return;
}

/* @k10d process_two_event_objects @ 0x104e5488
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Processes two sequential event objects by constructing them, dispatching virtual calls,
 *   and updating counters.
 * summary:
 *   The function constructs two temporary objects (auStack_48 and auStack_28) and uses
 *   sdfs_locked_stat to process data from param_1. It performs virtual
 *   dispatches on objects retrieved via insert_node_into_array and stored in param_1+0x48.
 *   It increments counters in param_2 and param_3 and calls cleanup functions like
 *   invoke_virtual_slot_14_104e6148 and invoke_virtual_slot_14_104e612e. The specific
 *   camera subsystem is not identifiable from the provided callees.
 * @end */

/* WARNING: Restarted to delay deadcode elimination for space: ram */

__attribute__((noinline, noipa)) bool process_two_event_objects(int param_1,int *param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  void *pvVar3;
  uint uVar4;
  uint32_t uVar5;
  bool bVar6;
  char acStack_88 [64];
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    cls_105ab468 cStack_48;  /* +0x00 */
    cls_105ab468 cStack_28;  /* +0x20 */
  
  uint8_t tail_[28];
} _cfg_48;
  
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_48));
  bVar6 = false;
  copy_null_terminated_string((void *)(acStack_88),(void *)(pvRam80010bb8));
  copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc4));
  copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bbc));
  iVar1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x4c)), acStack_88, &_cfg_48.cStack_48);
  if (iVar1 != 0) {
    uVar2 = allocate_queue_slot(param_1);
    pvVar3 = (void *)insert_node_into_array(param_1,100, uVar2);
    *param_2 = *param_2 + 1;
    (((vtbl_entry*)(*(int *)((int)pvVar3 + 0x18)))[8].fn)
              ((int)((vtbl_entry*)(*(int *)((int)pvVar3 + 0x18)))[8].adj + (int)pvVar3,pvRam80010bbc);
    copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc8));
    copy_string_to_buffer((char *)(acStack_88),(void *)(pvRam80010bc0));
    invoke_virtual_slot_14_104e6148((void *)param_1,pvVar3);
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_28));
    iVar1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x4c)), acStack_88, &_cfg_48.cStack_28);
    bVar6 = iVar1 != 0;
    if (bVar6) {
      uVar4 = allocate_queue_slot(param_1);
      iRam80010b74 = uVar4 + 100;
      uVar5 = (uintptr_t)(allocate_and_link_entry(param_1,uVar2 + 100, uVar4));
      *(uint32_t *)(param_1 + 0x48) = uVar5;
      *param_3 = *param_3 + 1;
      increment_field_at_offset_0x18(param_1);
      iVar1 = *(int *)(*(int *)(param_1 + 0x48) + 0x18);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar1))[8].adj,pvRam80010bc0);
      invoke_virtual_slot_14_104e612e((void *)param_1,*(int *)(param_1 + 0x48));
      FUN_104e62b2((int)(pvVar3), (int)(*(uint32_t *)(param_1 + 0x48)));
    }
    FUN_104e62b2((int)(**(uint32_t **)(param_1 + 0x40)), (int)(pvVar3));
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_28), 2);
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_48), 2);
  return bVar6;
}

/* @k10d allocate_queue_slot @ 0x104e5628
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Increments a queue index and clears the next slot if capacity allows, returning the new
 *   index or -1.
 * summary:
 *   Reads a current index from offset 0x24 of the object and compares it against a capacity
 *   limit stored at offset 0xc of the object pointed to by offset 0x74. If the index is
 *   below the limit, it increments the index, writes zero to the corresponding slot in the
 *   array pointed to by offset 0x40, and returns the new index. Otherwise, it returns
 *   0xffffffff (-1). No callees are invoked.
 * @end */

__attribute__((noinline, noipa)) uint allocate_queue_slot(int param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(param_1 + 0x24);
  if (uVar1 < *(uint *)(*(int *)(param_1 + 0x74) + 0xc)) {
    *(uint *)(param_1 + 0x24) = uVar1 + 1;
    *(uint32_t *)(*(int *)(param_1 + 0x40) + (uVar1 + 1) * 4) = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* @k10d process_file_path_entry @ 0x104e5656
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Resolves a file path from an object, extracts the filename, and dispatches it to a
 *   handler.
 * summary:
 *   The function constructs a string buffer (likely a path) using fill_byte_array and
 *   copy_null_terminated_string. It calls sdfs_locked_stat to process the
 *   path; if successful, it calculates a timeout (allocate_queue_slot + 100), retrieves a
 *   target object (insert_node_into_array), and parses the string to find the last
 *   backslash ('\') to isolate the filename. It then invokes a virtual method on the target
 *   object with the filename and updates the object state via
 *   invoke_virtual_slot_14_104e6148 and a function at 0x104e62b2.
 * @end */

__attribute__((noinline, noipa)) uint32_t process_file_path_entry(int param_1)

{
  void *pvVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint32_t uStack_6c;
  struct {   /* stock frame layout: SP-0x68 .. SP-0x8 (0x60 bytes) */
    char cStack_68;  /* +0x00 */
    uint8_t auStack_67[63];  /* +0x01 */
    cls_105ab468 cStack_28;  /* +0x40 */
  
  uint8_t tail_[28];
} _cfg_68;
  
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_68.cStack_28));
  fill_byte_array(&_cfg_68.cStack_68,0,0x40);
  uStack_6c = 0;
  pvVar2 = (void *)FUN_1047796e((int)(*(uint32_t *)(param_1 + 0x7c)));
  copy_null_terminated_string(&_cfg_68.cStack_68,pvVar2);
  iVar3 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 0x4c)), &_cfg_68.cStack_68, &_cfg_68.cStack_28);
  if (iVar3 != 0) {
    uVar4 = allocate_queue_slot(param_1);
    *(uint *)(param_1 + 0x30) = uVar4 + 100;
    pvVar2 = (void *)insert_node_into_array(param_1,100,uVar4);
    iVar3 = count_string_bytes(&_cfg_68.cStack_68);
    iVar5 = iVar3 + -1;
    while ((&_cfg_68.cStack_68)[iVar5] != '\\') {
      iVar5 = iVar5 + -1;
    }
    (((vtbl_entry*)(*(int *)((int)pvVar2 + 0x18)))[8].fn)
              ((int)((vtbl_entry*)(*(int *)((int)pvVar2 + 0x18)))[8].adj + (int)pvVar2,_cfg_68.auStack_67 + iVar5
              );
    uStack_6c = 1;
    invoke_virtual_slot_14_104e6148((void *)param_1,pvVar2);
    FUN_104e62b2((int)(**(uint32_t **)(param_1 + 0x40)), (int)(pvVar2));
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_68.cStack_28), 2);
  return uStack_6c;
}

/* @k10d allocate_and_link_buffer_chain @ 0x104e5752
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Allocates a chain of 800-byte buffers and stores their pointers in a struct at
 *   param_1+0x54.
 * summary:
 *   Calls get_lens_fw_update_status to obtain a base address. If non-zero, it iterates
 *   three times, allocating 800-byte blocks via copy_string_to_struct_offset and storing
 *   the resulting pointers at offsets 4, 8, and 12 from param_1+0x54. The function also
 *   contains switch statements that appear to be decompilation artifacts or early-exit
 *   paths, but the primary logic is the sequential buffer allocation and pointer storage.
 *   Returns 1 on success or 0 if the initial allocation check fails.
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_and_link_buffer_chain(int param_1)

{
  int buf;
  uint i;

  buf = get_lens_fw_update_status(0, 7, 0x320, (vec_ctor_fn)cls_105c1150_new);
  if (buf == 0) {
    return 0;
  }
  /* six 800-byte records after the first, each linked at param_1 + 0x58 + 4*i and named from
     factory_diag_strings[i] (stock: an unrolled-by-3 loop that picks the name through a jump table) */
  for (i = 0; i < 6; i++) {
    *(int *)(param_1 + 0x58 + i * 4) = buf + 800 * (i + 1);
    copy_string_to_struct_offset(buf + 800 * (i + 1), factory_diag_strings[i]);
  }
  return 1;
}

/* @k10d chain_two_helper_calls_104e58d4 @ 0x104e58d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Calls a helper to get a value, then passes it with two pointers to a second helper and
 *   returns the result.
 * summary:
 *   The function calls get_or_init_sram_buffer_10478858 with no arguments to obtain an
 *   initial value. It then calls parse_three_digit_ascii_value, passing the initial value
 *   along with param_2 and param_3. The return value of the second call is returned
 *   directly. The specific roles of the callees and parameters are unknown.
 * @end */

__attribute__((noinline, noipa)) uint32_t chain_two_helper_calls_104e58d4(uint32_t param_1,void *param_2,void *param_3)

{
  uint32_t uVar1;
  
  uVar1 = get_or_init_sram_buffer_10478858();
  uVar1 = parse_three_digit_ascii_value(uVar1,param_2,param_3);
  return uVar1;
}

/* @k10d call_two_step_helper @ 0x104e58f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Calls a getter then passes its result with two parameters to a second function,
 *   returning the final value.
 * summary:
 *   The function invokes get_or_init_sram_buffer_10478858 with no arguments to obtain a
 *   value. It then passes that value along with param_2 and param_3 to
 *   validate_iso_code_string. The return value of validate_iso_code_string is returned
 *   directly. The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a chained call.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_two_step_helper(void *param_1,void *param_2,void *param_3)

{
  uint32_t uVar1;
  
  uVar1 = get_or_init_sram_buffer_10478858();
  uVar1 = validate_iso_code_string(uVar1,param_2,param_3);
  return uVar1;
}

/* @k10d recursively_traverse_directory_tree @ 0x104e5918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

/* WARNING: Type propagation algorithm not settling */

__attribute__((noinline, noipa)) uint32_t recursively_traverse_directory_tree(int param_1,char *param_2,int param_3,int *param_4,int *param_5)

{
  struct {   /* stock SP-0x4c .. SP-0x14: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t uStack_4c;
    uint32_t uStack_48;
    uint8_t uStack_44;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_34;
  } _cfg_4c;
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint32_t *puVar6;
  uint32_t auStack_18c[1];
  uint uStack_170;
  char acStack_14c [256];
  uint32_t auStack_14[2];
  uint16_t uStack_a;
  
  puVar6 = (uint32_t *)auStack_18c;
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + 1;
  iVar1 = count_string_bytes(param_2);
  iVar3 = iVar1;
  if (iVar1 < 0x100) {
    while (iVar3 != 0) {
      acStack_14c[iVar3 + -1] = param_2[iVar3 + -1];
      iVar3 = iVar3 + -1;
    }
    fill_byte_array(acStack_14c + iVar1,0,0x100 - iVar1);
    acStack_14c[iVar1] = '\\';
    _cfg_4c.uStack_4c = 0;
    _cfg_4c.uStack_48 = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_4c.cStack_34));
    _cfg_4c.uStack_44 = 0;
    auStack_14[0] = 0;
    uStack_170 = 0;
    (*(int *)&auStack_14[1]) = 0;
    if (*(int *)(param_1 + 0x38) < *(int *)(param_1 + 0x34)) {
      iVar3 = *(int *)(param_1 + 0x4c);
      *puVar6 = (uintptr_t)(&_cfg_4c.uStack_4c);
      iVar3 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar3)), (void *)(param_2), (char *)(uRam80010b98), (uint32_t)(1), (uint32_t)(*puVar6));
      if (iVar3 == 1) {
        do {
          uStack_a = 0;
          uVar2 = (uintptr_t)&_cfg_4c.cStack_34;
          iVar3 = chain_two_helper_calls_104e58d4(param_1,(void *)uVar2,&uStack_a);
          if (iVar3 == 1) {
            uVar4 = allocate_queue_slot(param_1);
            if (uVar4 == 0xffffffff) break;
            auStack_14[0] = auStack_14[0] + 1;
            if (uStack_170 == 0) {
              uStack_170 = uVar4;
            }
            piVar5 = (int *)insert_node_into_array(param_1,param_3,uVar4);
            *(uint16_t *)(piVar5 + 5) = uStack_a;
            *piVar5 = uVar4 + 100;
            (((vtbl_entry*)(piVar5[6]))[8].fn)((int)((vtbl_entry*)(piVar5[6]))[8].adj + (int)piVar5,uVar2);
            invoke_virtual_slot_14_104e6148((void *)param_1,piVar5);
            insert_sorted_list_entry((void *)param_1,auStack_14[0],uVar4,(int *)&auStack_14[1]);
            iVar3 = count_string_bytes((char *)uVar2);
            fill_byte_array(acStack_14c + iVar1 + 1,0,0xff - iVar1);
            while (iVar3 != 0) {
              iVar3 = iVar3 + -1;
              (acStack_14c + iVar1 + 1)[iVar3] = *(char *)(uVar2 + iVar3);
            }
            *puVar6 = (uintptr_t)((int *)&auStack_14[1]);
            iVar3 = recursively_traverse_directory_tree(param_1,acStack_14c,uVar4,(int *)&auStack_14[0],(int *)*puVar6);
            if (iVar3 == 0) break;
          }
          iVar3 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 0x4c)), &_cfg_4c.uStack_4c);
        } while (iVar3 != 0);
        sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 0x4c)), &_cfg_4c.uStack_4c);
      }
    }
    empty_noop_stub_104e6164(param_1,uStack_170,auStack_14[0]);
    *param_4 = *param_4 + auStack_14[0];
    *param_5 = *param_5 + (*(int *)&auStack_14[1]);
    process_pending_event_list((void *)param_1,param_3,uStack_170,auStack_14[0]);
    *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + -1;
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_4c.cStack_34), 2);   /* fp-8 + (-0x2c) = fp-0x34, the object built above */
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d scan_directory_for_files @ 0x104e5b28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates through files in a directory, filters by extension, and registers matching
 *   entries.
 * summary:
 *   The function retrieves a directory path from an object at offset 0x40, initializes a
 *   file iterator, and loops through entries. It filters filenames by checking for a
 *   specific extension (after the last dot) and calls helper functions to process valid
 *   files. It updates a counter in param_3 and calls a finalization routine with the count
 *   of processed files.
 * @end */

__attribute__((noinline, noipa)) uint32_t scan_directory_for_files(void *param_1,int param_2,int *param_3)

{
  char cVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint32_t *puVar6;
  uint32_t auStack_178[1];
  uint uStack_164;
  uint uStack_160;
  uint32_t uStack_150;
  char acStack_148 [256];
  struct {   /* stock SP-0x48 .. SP-0x10: 0x18-byte find header + 0x20-byte cls_105ab468 */
    uint32_t auStack_48[2];
    uint8_t uStack_40;
    uint8_t pad_0_[0x18 - 9];
    cls_105ab468 cStack_30;
  } _cfg_48;
  int iStack_10;
  uint16_t uStack_a;
  
  puVar6 = (uint32_t *)auStack_178;
  fill_byte_array(acStack_148,0,0x100);
  iVar4 = (param_2 + -100) * 4;
  invoke_virtual_slot_14_104e6148(param_1,*(void **)(*(int *)((int)param_1 + 0x40) + iVar4));
  iVar4 = *(int *)(*(int *)((int)param_1 + 0x40) + iVar4);
  iVar5 = *(int *)(iVar4 + 0x18);
  (((vtbl_entry*)(iVar5))[11].fn)(iVar4 + ((vtbl_entry*)(iVar5))[11].adj,acStack_148);
  iVar4 = count_string_bytes(acStack_148);
  if (iVar4 < 0x100) {
    acStack_148[iVar4] = '\\';
    uStack_150 = 1;
    _cfg_48.auStack_48[0] = 0;
    _cfg_48.auStack_48[1] = 0;
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_30));
    _cfg_48.uStack_40 = 0;
    uStack_164 = 0;
    uStack_160 = 0;
    iStack_10 = 0;
    iVar4 = *(int *)((int)param_1 + 0x4c);
    *puVar6 = (uintptr_t)(&_cfg_48.auStack_48[0]);
    iVar4 = sdfs_locked_find_first((SdFsLocked *)(uintptr_t)((int)(iVar4)), (void *)(acStack_148), (char *)(uRam80010b9c), (uint32_t)(0), (uint32_t)(*puVar6));
    if (iVar4 == 1) {
      uStack_164 = 0;
      uStack_160 = 0;
      do {
        uStack_a = 0;
        iVar4 = call_two_step_helper(param_1,&_cfg_48.cStack_30,&uStack_a);
        if (iVar4 == 1) {
          pvVar2 = (void *)dcf_ext_registry_get_instance();
          iVar4 = 0;
          cVar1 = _cfg_48.cStack_30.field_0x0;
          while (cVar1 != '.') {
            cVar1 = ((uint8_t *)&_cfg_48.cStack_30 + 1)[iVar4];
            iVar4 = iVar4 + 1;
          }
          iVar4 = dcf_ext_registry_find_by_ext((DcfExtRegistry *)pvVar2,((uint8_t *)&_cfg_48.cStack_30 + 1) + iVar4);
          if (iVar4 == 0) {
            uVar3 = allocate_queue_slot((int)param_1);
            if (uVar3 == 0xffffffff) {
              uStack_150 = 0;
              break;
            }
            uStack_164 = uStack_164 + 1;
            if (uStack_160 == 0) {
              uStack_160 = uVar3;
            }
            iVar4 = (uintptr_t)(allocate_and_link_entry((int)(param_1),(int)(param_2),(int)(uVar3)));
            *(uint16_t *)(iVar4 + 0x14) = uStack_a;
            (((vtbl_entry*)(*(int *)(iVar4 + 0x18)))[8].fn)
                      (((vtbl_entry*)(*(int *)(iVar4 + 0x18)))[8].adj + iVar4,&_cfg_48.cStack_30);
            store_result_at_offset_0x1c(iVar4,&_cfg_48.cStack_30);
            invoke_virtual_slot_14_104e612e(param_1,iVar4);
            insert_sorted_list_entry(param_1,uStack_164,uVar3,&iStack_10);
          }
        }
        iVar4 = sdfs_locked_find_next((SdFsLocked *)(uintptr_t)(*(int *)((int)param_1 + 0x4c)), &_cfg_48.auStack_48[0]);
      } while (iVar4 != 0);
      sdfs_locked_find_close((SdFsLocked *)(uintptr_t)(*(int *)((int)param_1 + 0x4c)), &_cfg_48.auStack_48[0]);
    }
    *param_3 = (*param_3 + uStack_164) - iStack_10;
    process_pending_event_list(param_1,param_2,uStack_160,uStack_164);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_48.cStack_30), 2);
  }
  else {
    uStack_150 = 0;
  }
  return uStack_150;
}

/* @k10d process_buffered_items @ 0x104e5d02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Iterates through a list of items defined by a count and base pointer, processing each
 *   via a helper function.
 * summary:
 *   The function initializes a local buffer and calls recursively_traverse_directory_tree
 *   to determine the number of items to process. It then loops through the items, calling
 *   scan_directory_for_files for each one. It updates two output counters (param_2 and
 *   param_3) with the number of processed items and a secondary count (_cfg_14.iStack_c). The
 *   specific subsystem is not identifiable from the provided callees.
 * @end */

__attribute__((noinline, noipa)) int process_buffered_items(void *param_1,int *param_2,int *param_3)

{
  struct {
    int iStack_14;
    int iStack_10;
    int iStack_c;
  } _cfg_14;
  void *pvVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int *piVar8;
  uint32_t auStack_134[1];
  char acStack_114 [256];
  piVar8 = (int *)auStack_134;
  fill_byte_array(acStack_114,0,0x100);
  pvVar1 = (void *)FUN_1047796e((int)(*(uint32_t *)((int)param_1 + 0x7c)));
  copy_string_to_buffer(acStack_114,pvVar1);
  _cfg_14.iStack_14 = 0;
  _cfg_14.iStack_10 = 0;
  uVar4 = *(uint32_t *)((int)param_1 + 0x30);
  *piVar8 = (int)&_cfg_14.iStack_10;
  iVar2 = recursively_traverse_directory_tree((int)param_1,acStack_114,uVar4,&_cfg_14.iStack_14,(int *)*piVar8);
  uVar5 = *(int *)((int)param_1 + 0x30) + 1;
  uVar7 = _cfg_14.iStack_14 + uVar5;
  _cfg_14.iStack_c = 0;
  if ((iVar2 != 0) && (uVar5 < uVar7)) {
    iVar6 = (*(int *)((int)param_1 + 0x30) + -99) * 4;
    do {
      iVar3 = FUN_104e3858((int)(*(uint32_t *)(*(int *)((int)param_1 + 0x40) + iVar6)));
      if ((iVar3 != 0) && (iVar2 = scan_directory_for_files(param_1,uVar5,&_cfg_14.iStack_c), iVar2 == 0)) break;
      uVar5 = uVar5 + 1;
      iVar6 = iVar6 + 4;
    } while (uVar5 < uVar7);
  }
  *param_2 = *param_2 + (_cfg_14.iStack_14 - _cfg_14.iStack_10);
  *param_3 = *param_3 + _cfg_14.iStack_c;
  return iVar2;
}

/* @k10d insert_sorted_list_entry @ 0x104e5dd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104e5de8) overlaps instruction at (ram,0x104e5de6)
    */

__attribute__((noinline, noipa)) void insert_sorted_list_entry(void *param_1,uint param_2,int param_3,int *param_4)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  uint uStack_14;
  
  uStack_14 = 0;
  if (1 < param_2) {
    iVar2 = *(int *)((int)param_1 + 0x40);
    piVar7 = *(int **)(param_3 * 4 + iVar2);
    uVar3 = (param_3 + 1) - param_2;
    uVar5 = param_3 - 1;
    iVar6 = 0;
    if (uVar3 <= uVar5) {
      iVar4 = uVar5 * 4;
      do {
        if (*(int *)(iVar2 + iVar4) != 0) {
          uVar1 = *(ushort *)(*(int *)(iVar2 + iVar4) + 0x14);
          if (*(ushort *)(piVar7 + 5) == uVar1) {
            iVar2 = FUN_104e3858((int)(*(uint32_t *)(iVar2 + uVar5 * 4)));
            if (iVar2 != 0) {
              *(uint8_t *)(*(int *)(uVar5 * 4 + *(int *)((int)param_1 + 0x40)) + 0x16) = 0;
            }
            uStack_14 = (uint)(iVar2 != 0);
            iVar2 = FUN_104e3858((int)(piVar7));
            if (iVar2 != 0) {
              uStack_14 = uStack_14 + 1;
              *(uint8_t *)((int)piVar7 + 0x16) = 0;
            }
            if (0 < iVar6) {
              move_array_elements_and_update_refs((int)(param_1),(uint)(uVar5 + 1),(uint)(uVar5 + 2),(int)(iVar6));
              *(int **)(*(int *)((int)param_1 + 0x40) + (uVar5 + 1) * 4) = piVar7;
              *piVar7 = uVar5 + 0x65;
            }
            break;
          }
          if (uVar1 < *(ushort *)(piVar7 + 5)) {
            move_array_elements_and_update_refs((int)(param_1),(uint)(uVar5 + 1),(uint)(uVar5 + 2),(int)(iVar6));
            *(int **)(*(int *)((int)param_1 + 0x40) + (uVar5 + 1) * 4) = piVar7;
            *piVar7 = uVar5 + 0x65;
            break;
          }
          if (uVar3 == uVar5) {
            move_array_elements_and_update_refs((int)(param_1),(uint)(uVar5),(uint)(uVar5 + 1),(int)(iVar6 + 1));
            *(int **)(*(int *)((int)param_1 + 0x40) + uVar5 * 4) = piVar7;
            *piVar7 = uVar5 + 100;
            break;
          }
        }
        iVar6 = iVar6 + 1;
        uVar5 = uVar5 - 1;
        iVar4 = iVar4 + -4;
      } while (uVar3 <= uVar5);
    }
  }
  *param_4 = *param_4 + uStack_14;
  return;
}


/* @k10d move_array_elements_and_update_refs @ 0x104e5efe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Shifts a block of 12-byte records within an array and updates embedded pointer values.
 * summary:
 *   The function performs an in-place move of elements in an array pointed to by *(param_1
 *   + 0x40). It handles both forward and backward shifts depending on the relationship
 *   between param_2 and param_3. Each element is a 12-byte structure containing three
 *   pointers; the function copies the structure and then dereferences each pointer to write
 *   a sequential integer value (starting from param_3 + 100).
 * @end */

/* WARNING: Instruction at (ram,0x104e5f26) overlaps instruction at (ram,0x104e5f24)
    */

__attribute__((noinline, noipa)) void move_array_elements_and_update_refs(int param_1,uint param_2,uint param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  
  if (0 < param_4) {
    uVar1 = (param_2 - 1) + param_4;
    if (param_3 < param_2) {
      if (param_2 <= uVar1) {
        iVar2 = param_3 << 2;
        iVar4 = param_2 << 2;
        iVar3 = (uVar1 - param_2) + -2;
        iVar6 = param_3 + 100;
        if (2 < iVar3) {
          do {
            *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2) =
                 *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4);
            piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar2);
            if (piVar5 != (int *)0x0) {
              *piVar5 = iVar6;
            }
            *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2 + 4) =
                 *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4 + 4);
            piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar2 + 4);
            if (piVar5 != (int *)0x0) {
              *piVar5 = iVar6 + 1;
            }
            *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2 + 8) =
                 *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4 + 8);
            piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar2 + 8);
            if (piVar5 != (int *)0x0) {
              *piVar5 = iVar6 + 2;
            }
            iVar6 = iVar6 + 3;
            iVar2 = iVar2 + 0xc;
            iVar3 = iVar3 + -3;
            iVar4 = iVar4 + 0xc;
          } while (-1 < iVar3);
        }
        for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
          *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2) =
               *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4);
          piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar2);
          if (piVar5 != (int *)0x0) {
            *piVar5 = iVar6;
          }
          iVar6 = iVar6 + 1;
          iVar2 = iVar2 + 4;
          iVar4 = iVar4 + 4;
        }
      }
    }
    else {
      iVar3 = param_4 + -1 + param_3;
      if (param_2 <= uVar1) {
        iVar4 = iVar3 * 4;
        iVar6 = uVar1 * 4;
        iVar2 = (uVar1 - param_2) + -2;
        iVar3 = iVar3 + 100;
        if (2 < iVar2) {
          do {
            *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4) =
                 *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar6);
            piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar4);
            if (piVar5 != (int *)0x0) {
              *piVar5 = iVar3;
            }
            *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4 + -4) =
                 *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar6 + -4);
            piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar4 + -4);
            if (piVar5 != (int *)0x0) {
              *piVar5 = iVar3 + -1;
            }
            *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4 + -8) =
                 *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar6 + -8);
            piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar4 + -8);
            if (piVar5 != (int *)0x0) {
              *piVar5 = iVar3 + -2;
            }
            iVar3 = iVar3 + -3;
            iVar4 = iVar4 + -0xc;
            iVar2 = iVar2 + -3;
            iVar6 = iVar6 + -0xc;
          } while (-1 < iVar2);
        }
        for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
          *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar4) =
               *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar6);
          piVar5 = *(int **)(*(int *)(param_1 + 0x40) + iVar4);
          if (piVar5 != (int *)0x0) {
            *piVar5 = iVar3;
          }
          iVar3 = iVar3 + -1;
          iVar4 = iVar4 + -4;
          iVar6 = iVar6 + -4;
        }
      }
    }
  }
  return;
}
