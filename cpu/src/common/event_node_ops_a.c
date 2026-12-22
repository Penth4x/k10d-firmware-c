/*
 * EventNodeOpsA (52 event/node state helpers from 253_, VA 0x104e604a..0x104e6842)
 * Consolidated from 253_factory_screen_manager (52 functions).
 * VA range: 0x104e604a..0x104e6842.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_node_ops_a.h"
#include "state_buf_ops_a.h"
#include "rtos_heap_pool.h"
#include "sys_buf_state_ops_b.h"
#include "settings_handle_mgr.h"
#include "sd_card_csd_base.h"

/* @k10d process_pending_event_list @ 0x104e604a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of event pointers and dispatches each non-null entry via a
 *   callback.
 * summary:
 *   The function reads a list head from param_1+0x40 and walks up to param_4 entries
 *   starting at index param_2-100. For each non-null 4-byte entry, it calls an unknown
 *   function at 0x104e3858 (likely a validity or lock check) and, if that returns non-zero,
 *   calls a dispatch function at 0x104e62b2 with the list head and the entry value. The
 *   loop is unrolled by 3 for performance. No camera-specific subsystem is identifiable
 *   from the code alone.
 * @end */

void process_pending_event_list(void *param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  
  if (param_4 != 0) {
    uVar5 = *(uint32_t *)(*(int *)((int)param_1 + 0x40) + (param_2 + -100) * 4);
    uVar2 = (param_3 - 1) + param_4;
    if (param_3 <= uVar2) {
      iVar4 = (uVar2 - param_3) + -2;
      iVar3 = uVar2 * 4;
      if (2 < iVar4) {
        do {
          if ((*(int *)(*(int *)((int)param_1 + 0x40) + iVar3) != 0) &&
             (iVar1 = FUN_104e3858(*(int *)(*(int *)((int)param_1 + 0x40) + iVar3)), iVar1 != 0)) {
            FUN_104e62b2((int)(uVar5), (int)(*(uint32_t *)(*(int *)((int)param_1 + 0x40) + iVar3)));
          }
          if ((*(int *)(*(int *)((int)param_1 + 0x40) + iVar3 + -4) != 0) &&
             (iVar1 = FUN_104e3858(*(int *)(*(int *)((int)param_1 + 0x40) + iVar3 + -4)), iVar1 != 0)) {
            FUN_104e62b2((int)(uVar5), (int)(*(uint32_t *)(*(int *)((int)param_1 + 0x40) + iVar3 + -4)))
            ;
          }
          if ((*(int *)(*(int *)((int)param_1 + 0x40) + iVar3 + -8) != 0) &&
             (iVar1 = FUN_104e3858(*(int *)(*(int *)((int)param_1 + 0x40) + iVar3 + -8)), iVar1 != 0)) {
            FUN_104e62b2((int)(uVar5), (int)(*(uint32_t *)(*(int *)((int)param_1 + 0x40) + iVar3 + -8)))
            ;
          }
          iVar4 = iVar4 + -3;
          iVar3 = iVar3 + -0xc;
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        if ((*(int *)(*(int *)((int)param_1 + 0x40) + iVar3) != 0) &&
           (iVar1 = FUN_104e3858(*(int *)(*(int *)((int)param_1 + 0x40) + iVar3)), iVar1 != 0)) {
          FUN_104e62b2((int)(uVar5), (int)(*(uint32_t *)(*(int *)((int)param_1 + 0x40) + iVar3)));
        }
        iVar3 = iVar3 + -4;
      }
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_14_104e612e @ 0x104e612e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_14_104e612e(void *param_1,int param_2)

{
  (((vtbl_entry*)(*(int *)(param_2 + 0x18)))[14].fn)
            (((vtbl_entry*)(*(int *)(param_2 + 0x18)))[14].adj + param_2,param_2);
  return;
}

/* @k10d invoke_virtual_slot_14_104e6148 @ 0x104e6148
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_slot_14_104e6148(void *param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x18)))[14].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x18)))[14].adj + (int)param_2,param_2);
  return;
}

/* @k10d empty_stub_104e6162 @ 0x104e6162
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after invoke_virtual_slot_14_104e6148 0x104e6148)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e6162(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_noop_stub_104e6164 @ 0x104e6164
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

uint32_t empty_noop_stub_104e6164(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d free_object_if_flag_set_104e6166 @ 0x104e6166
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Writes a fixed pointer into the first word of an object and frees it if the low bit of
 *   the second argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x105c0a20 into *param_1, and if
 *   (param_2 & 1) is true calls heap_free on param_1. The stored constant likely points to
 *   a vtable or type descriptor used by the heap_free/operator-delete path. No camera-
 *   specific behavior is evident from the code or callees.
 * @end */

__attribute__((noinline, noipa)) void free_object_if_flag_set_104e6166(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c0a20/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d FUN_104e6186 @ 0x104e6186
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 253_factory_screen_manager (address-natural: after free_object_if_flag_set_104e6166 0x104e6166)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e6186(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d construct_cls_105c0d78_object @ 0x104e618c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105c0d78 object by allocating or reusing memory and initializing its
 *   base class and vtable pointer.
 * summary:
 *   If param_1 is NULL, it calls allocate_heap_block_104e622e to allocate 0x20 bytes. It
 *   then calls cls_105c0074_new to initialize the base class. It sets the vtable pointer at
 *   offset 0x18 (param_1[6]) to 0x105c0d78 and clears the field at offset 0x1c
 *   (param_1[7]). Returns the object pointer in r4.
 * @end */

int construct_cls_105c0d78_object(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)allocate_heap_block_104e622e((void *)0x20), (cls_105c0074 *)param_1 != (cls_105c0074 *)0x0)) {
    cls_105c0074_new((cls_105c0074 *)param_1);
    ((cls_105c0074 *)param_1)->field_0x18 = 0x105c0d78/*ROM*/;
    ((cls_105c0074 *)((int)param_1 + 0x1c))->field_0x0 = 0;
  }
  return (int)(cls_105c0074 *)param_1;
}

/* @k10d init_object_with_vtable_and_flag @ 0x104e61c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting its vtable pointer and conditionally calling a setup
 *   routine.
 * summary:
 *   If the object pointer is non-null, writes the vtable address 0x105c0d78 to offset 0x18.
 *   Calls virtual method slot 1 of the base class cls_105c0074 with argument 0. If the
 *   second parameter's least significant bit is set, calls release_heap_block_104e624e on
 *   the object.
 * @end */

__attribute__((noinline, noipa)) void init_object_with_vtable_and_flag(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)((int)param_1 + 0x18) = 0x105c0d78/*ROM*/;
    reset_vtable_and_free_if_flagged_104e33c2(param_1,0);
    if ((param_2 & 1) != 0) {
      release_heap_block_104e624e(param_1);
    }
  }
  return;
}

/* @k10d FUN_104e61f4 @ 0x104e61f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_object_with_vtable_and_flag 0x104e61c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e61f4(int param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = 1;
    if (*(ushort *)(param_1 + 0x14) != param_2) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d FUN_104e620a @ 0x104e620a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_object_with_vtable_and_flag 0x104e61c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e620a(int param_1, int param_2, int param_3, int param_4)

{
  (void)param_1;
  (void)param_2;
  (void)param_3;
  *(uint16_t *)(param_4 + 700) = 0x3001;
  *(uint16_t *)(param_4 + 0x2be) = 0;
  *(uint16_t *)(param_4 + 0x2e4) = 1;
  return 1;
}

/* @k10d FUN_104e6226 @ 0x104e6226
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_object_with_vtable_and_flag 0x104e61c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e6226(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d return_0_stub_104e622a @ 0x104e622a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_object_with_vtable_and_flag 0x104e61c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e622a(void)

{
  return 0;
}

/* @k10d allocate_heap_block_104e622e @ 0x104e622e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from the system heap's default pool (pool 0).
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and calls mempool_get_block
 *   with pool index 0. Returns the allocated block pointer or 0 on failure. Used by a class
 *   constructor/destructor body.
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_heap_block_104e622e(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_1,0);
  return uVar2;
}

/* @k10d release_heap_block_104e624e @ 0x104e624e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_104e624e(void *param_1)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,param_1);
  }
  return;
}

/* @k10d allocate_block_from_pool_zero_104e6270 @ 0x104e6270
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from pool 0 of the system heap for the given request.
 * summary:
 *   Fetches the system heap descriptor via get_system_heap and passes it to
 *   mempool_get_block with param_1 and pool index 0. The returned block pointer is
 *   discarded, so the function acts as a side-effecting allocation trigger. No camera-
 *   specific behavior is evident from the code or callees.
 * @end */

__attribute__((noinline, noipa)) void allocate_block_from_pool_zero_104e6270(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,param_1,0);
  return;
}

/* @k10d free_heap_block_if_valid @ 0x104e6290
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_block_if_valid(void *param_1)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,param_1);
  }
  return;
}

/* @k10d FUN_104e62b2 @ 0x104e62b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 253_factory_screen_manager (address-natural: after free_heap_block_if_valid 0x104e6290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_104e62b2(int param_1,int param_2)

{
  if (*(int *)(param_1 + 0x1c) != 0) {
    *(int *)(param_2 + 0xc) = *(int *)(param_1 + 0x1c);
  }
  *(int *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d empty_stub_104e62c4 @ 0x104e62c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after FUN_104e62b2 0x104e62b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e62c4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d alloc_or_zero_two_words @ 0x104e62c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Ensures a 2-word buffer is allocated (8 bytes) and zeroed, using the caller's pointer
 *   or a fresh allocation.
 * summary:
 *   If param_1 is NULL, it calls alloc_system_heap_block(8) to obtain an 8-byte buffer. It
 *   then writes 0 to the first 32-bit word and 0 to the first byte of the second word,
 *   effectively zeroing the first 5 bytes of the 8-byte region. The function returns void,
 *   so the newly allocated pointer is not returned to the caller.
 * @end */

void alloc_or_zero_two_words(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)alloc_system_heap_block((void *)8), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    *(uint8_t *)(param_1 + 1) = 0;
  }
  return;
}

/* @k10d copy_and_clamp_byte_value @ 0x104e62e2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Copies a pointer from param_1 to param_2 and returns a clamped byte value based on a
 *   callee's result.
 * summary:
 *   The function dereferences param_1 and stores the pointer in param_2. It calls
 *   count_string_bytes with the dereferenced pointer as an argument. The return value of
 *   the callee is compared against the byte at offset 4 of param_1; if the byte is less
 *   than the callee's result, it returns 0, otherwise it returns the callee's result masked
 *   to 8 bits. The role of count_string_bytes is unknown, so the specific domain context is
 *   unclear.
 * @end */

uint copy_and_clamp_byte_value(uint32_t *param_1,uint32_t *param_2)

{
  uint uVar1;
  
  *param_2 = *param_1;
  uVar1 = count_string_bytes((char *)*param_1);
  if ((int)(uint)*(byte *)(param_1 + 1) < (int)uVar1) {
    uVar1 = 0;
  }
  else {
    uVar1 = uVar1 & 0xff;
  }
  return uVar1;
}

/* @k10d append_char_to_buffer @ 0x104e630a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Appends a single character from a source string to a destination buffer if capacity
 *   allows.
 * summary:
 *   The function calls count_string_bytes to determine a length or index from param_2,
 *   masking the result to 8 bits. It compares this value against the current length stored
 *   at param_1[1]. If there is sufficient space, it calls fill_byte_array (likely a memory
 *   move or clear operation) and then copies the character from param_2 into the buffer at
 *   the position indicated by the length. It returns 1 on success and 0 if the buffer is
 *   full.
 * @end */

__attribute__((noinline, noipa)) uint32_t append_char_to_buffer(int *param_1,char *param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar2 = count_string_bytes(param_2);
  uVar2 = uVar2 & 0xff;
  if (*(byte *)(param_1 + 1) < uVar2) {
    uVar3 = 0;
  }
  else {
    fill_byte_array((void *)*param_1,0,(uint)*(byte *)(param_1 + 1));
    iVar1 = *param_1;
    while (uVar2 != 0) {
      uVar2 = uVar2 - 1;
      *(char *)(uVar2 + iVar1) = param_2[uVar2];
    }
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d FUN_104e6350 @ 0x104e6350
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 253_factory_screen_manager (address-natural: after append_char_to_buffer 0x104e630a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e6350(uint32_t *param_1,uint32_t param_2,uint8_t param_3)

{
  *param_1 = param_2;
  *(uint8_t *)(param_1 + 1) = param_3;
  return;
}

/* @k10d alloc_system_heap_block @ 0x104e6358
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t alloc_system_heap_block(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_1,0);
  return uVar2;
}

/* @k10d release_heap_block_104e6378 @ 0x104e6378
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_104e6378(void *param_1)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,param_1);
  }
  return;
}

/* @k10d allocate_block_from_pool_zero_104e639a @ 0x104e639a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from pool 0 of the system heap for the given size.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and calls mempool_get_block
 *   with pool index 0 and the size in param_1. The returned block pointer is discarded, so
 *   this acts as a side-effect-only allocation or reservation. No camera-specific behavior
 *   is evident from the code or callees.
 * @end */

__attribute__((noinline, noipa)) void allocate_block_from_pool_zero_104e639a(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,param_1,0);
  return;
}

/* @k10d release_heap_block_if_valid @ 0x104e63ba
 * name: model (proposed by the local model from the decompile, confidence 0.98)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Releases a heap block via the system heap if the pointer is non-NULL.
 * summary:
 *   Checks param_1 for NULL; if non-NULL, obtains the system heap descriptor via
 *   get_system_heap and calls mempool_release_block to free the block. No other side
 *   effects.
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_if_valid(void *param_1)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,param_1);
  }
  return;
}

/* @k10d init_or_alloc_zeroed_block @ 0x104e63dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Zero-initializes a 0x10-byte block, heap-allocating it first if the input pointer is
 *   NULL.
 * summary:
 *   Takes a pointer to a 16-byte (4-word) structure. If the pointer is NULL, it calls
 *   heap_alloc(0x10) to obtain memory. It then writes zero to all four 32-bit words of the
 *   block. The caller cls_105bf53c_new uses this to initialize a newly allocated 0x3c-byte
 *   object, likely as part of its constructor logic.
 * @end */

__attribute__((noinline, noipa)) void init_or_alloc_zeroed_block(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d FUN_104e6404 @ 0x104e6404
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_or_alloc_zeroed_block 0x104e63dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e6404(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d FUN_104e640a @ 0x104e640a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_or_alloc_zeroed_block 0x104e63dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e640a(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d return_0_stub_104e640e @ 0x104e640e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_or_alloc_zeroed_block 0x104e63dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e640e(void)

{
  return 0;
}

/* @k10d cls_105c1150_new @ 0x104e6412
 * name: verified (structural evidence: heap_alloc(0x320) when NULL; stores vtable 0x105c1150; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c1150 (vtable 0x105c1150, 0x320 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x320) when NULL; stores vtable 0x105c1150; returns param_1
 * @end */

int cls_105c1150_new(cls_105c1150 *param_1)

{
  if ((param_1 != (cls_105c1150 *)0x0) ||
     (param_1 = (cls_105c1150 *)heap_alloc((void *)800), param_1 != (cls_105c1150 *)0x0)) {
    cls_105c0074_new((cls_105c0074 *)param_1);
    param_1->field_0x18 = 0x105c1150/*ROM*/;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    init_0x2f4_byte_object(&param_1->field_0x2c);
  }
  return (int)param_1;
}

/* @k10d cls_105c1150_delete @ 0x104e6468
 * name: verified (structural evidence: stores vtable 0x105c1150 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1150 (vtable 0x105c1150): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1150 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c1150_delete(cls_105c1150 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1150 *)0x0) {
    param_1->field_0x18 = 0x105c1150/*ROM*/;
    reset_vtable_and_free_if_flagged_104e33c2(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_string_to_struct_offset @ 0x104e64a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void copy_string_to_struct_offset(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = count_string_bytes(param_2);
  iVar2 = iVar2 + 1;
  iVar1 = *(int *)(param_1 + 0x250);
  while (iVar2 != 0) {
    iVar2 = iVar2 + -1;
    *(char *)(iVar2 + iVar1) = param_2[iVar2];
  }
  return;
}

/* @k10d FUN_104e64d0 @ 0x104e64d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_string_to_struct_offset 0x104e64a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e64d0(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  *(uint32_t *)(param_1 + 0x1c) = param_3;
  *(uint32_t *)(param_1 + 0x20) = param_3;
  *(uint32_t *)(param_1 + 0x2ec) = param_3;
  return 1;
}

/* @k10d FUN_104e64ea @ 0x104e64ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_string_to_struct_offset 0x104e64a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e64ea(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  if (*(uint *)(param_1 + 0x1c) < (uint)(*(int *)(param_1 + 0x20) + param_3)) {
    uVar3 = 0;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x28);
    iVar1 = param_3;
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + iVar2) = *(uint8_t *)(iVar1 + param_2);
    }
    *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + param_3;
    param_3 = *(int *)(param_1 + 0x20) + param_3;
    *(int *)(param_1 + 0x20) = param_3;
    uVar3 = 1;
    if (*(int *)(param_1 + 0x1c) != param_3) {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d FUN_104e652e @ 0x104e652e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_string_to_struct_offset 0x104e64a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e652e(int param_1,uint32_t *param_2,uint32_t *param_3)

{
  *param_2 = *(uint32_t *)(param_1 + 0x24);
  *param_3 = *(uint32_t *)(param_1 + 0x1c);
  return 1;
}

/* @k10d allocate_buffer_from_descriptor_104e653e @ 0x104e653e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

uint32_t allocate_buffer_from_descriptor_104e653e(int param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    FUN_10521296((int)(param_1 + 0x2c), (int)(param_2));
    iVar2 = *(int *)(param_2 + 0x2c0);
    *(int *)(param_1 + 0x1c) = iVar2;
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      if (*(int *)(param_1 + 0x24) != 0) {
        heap_free_2(*(cls_105c0074 **)(param_1 + 0x24));
      }
      uVar1 = heap_alloc_2(*(int *)(param_1 + 0x1c) + 3U & 0xfffffffc);
      *(uint32_t *)(param_1 + 0x24) = uVar1;
      *(uint32_t *)(param_1 + 0x28) = uVar1;
      *(uint32_t *)(param_1 + 0x20) = 0;
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d invoke_callback_if_param2_nonzero @ 0x104e65a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool invoke_callback_if_param2_nonzero(int param_1,int param_2)

{
  if (param_2 != 0) {
    FUN_10521296((int)(param_2), (int)(param_1 + 0x2c));
  }
  return param_2 != 0;
}

/* @k10d FUN_104e65cc @ 0x104e65cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 253_factory_screen_manager (address-natural: after invoke_callback_if_param2_nonzero 0x104e65a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e65cc(uint32_t param_1,uint8_t *param_2)

{
  *param_2 = 0;
  return 0;
}

/* @k10d cls_105c11c8_new @ 0x104e65d4
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105c11c8; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c11c8 (vtable 0x105c11c8, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105c11c8; returns param_1
 * @end */

cls_105a1838 * cls_105c11c8_new(cls_105c11c8 *param_1)

{
  if ((param_1 != (cls_105c11c8 *)0x0) ||
     (param_1 = (cls_105c11c8 *)heap_alloc((void *)0x2c), (cls_105a1838 *)param_1 != (cls_105a1838 *)0x0)) {
    sd_card_service_base_new((SdCardServiceBase *)param_1);
    ((cls_105a1838 *)param_1)->field_0x4 = 0x105c11c8/*ROM*/;
    ((cls_105a1838 *)param_1)->field2_0x8 = 0;
    ((cls_105a1838 *)param_1)->field3_0xc = 0;
    ((cls_105a1838 *)param_1)->field4_0x10 = 0;
    ((cls_105a1838 *)param_1)->field5_0x14 = 0;
    ((cls_105a1838 *)param_1)->field6_0x18 = 0;
    ((cls_105a1838 *)param_1)->field7_0x1c = 0;
    ((cls_105a1838 *)param_1)->field8_0x20 = 0;
    ((cls_105a1838 *)param_1)->field9_0x24 = 0;
    ((cls_105a1838 *)param_1)->field10_0x28 = 0;
  }
  return (cls_105a1838 *)param_1;
}

/* @k10d cls_105c11c8_delete @ 0x104e6630
 * name: verified (structural evidence: stores vtable 0x105c11c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c11c8 (vtable 0x105c11c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c11c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c11c8_delete(cls_105c11c8 *param_1,uint param_2)

{
  if (param_1 != (cls_105c11c8 *)0x0) {
    param_1->field_0x4 = 0x105c11c8/*ROM*/;
    sd_card_service_base_delete((SdCardServiceBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_nine_words_to_object_104e6668 @ 0x104e6668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_nine_words_to_object_104e6668(cls_105c11c8 *param_1,uint32_t *param_2)

{
  param_1->field_0x8 = *param_2;
  param_1->field_0xc = param_2[1];
  param_1->field_0x10 = param_2[2];
  param_1->field_0x14 = param_2[3];
  param_1->field_0x18 = param_2[4];
  param_1->field_0x1c = param_2[5];
  param_1->field_0x20 = param_2[6];
  param_1->field_0x24 = param_2[7];
  param_1->field_0x28 = param_2[8];
  return 1;
}

/* @k10d return_1_stub_104e66b2 @ 0x104e66b2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104e66b2(void)

{
  return 1;
}

/* @k10d empty_stub_104e66b6 @ 0x104e66b6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e66b6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_104e66b8 @ 0x104e66b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e66b8(int param_1,uint32_t param_2,uint32_t param_3)

{
  **(uint16_t **)(param_1 + 0xc) = 0;
  **(uint16_t **)(param_1 + 8) = 0x400;
  **(uint16_t **)(param_1 + 0x10) = 0x142;
  **(uint32_t **)(param_1 + 0x14) = param_2;
  **(uint32_t **)(param_1 + 0x18) = param_3;
  **(uint32_t **)(param_1 + 0x1c) = 0;
  **(uint32_t **)(param_1 + 0x20) = 0;
  **(uint32_t **)(param_1 + 0x24) = 0x200;
  **(uint32_t **)(param_1 + 0x28) = 0;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x8000;
  return 1;
}

/* @k10d FUN_104e6710 @ 0x104e6710
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e6710(int param_1,uint32_t param_2,uint32_t param_3)

{
  **(uint16_t **)(param_1 + 0xc) = 0;
  **(uint16_t **)(param_1 + 8) = 0x400;
  **(uint16_t **)(param_1 + 0x10) = 0x4a;
  **(uint32_t **)(param_1 + 0x14) = param_2;
  **(uint32_t **)(param_1 + 0x18) = param_3;
  **(uint32_t **)(param_1 + 0x1c) = 0;
  **(uint32_t **)(param_1 + 0x20) = 0;
  **(uint32_t **)(param_1 + 0x24) = 0x200;
  **(uint32_t **)(param_1 + 0x28) = 0;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x8000;
  return 1;
}

/* @k10d FUN_104e6766 @ 0x104e6766
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e6766(int param_1)

{
  uint32_t uVar1;
  ushort *puVar2;
  
  uVar1 = 0;
  puVar2 = *(ushort **)(param_1 + 0xc);
  if (((*puVar2 & 0x800) == 0) && ((*puVar2 & 0x1000) == 0)) {
    if ((*puVar2 & 0x100) != 0) {
      uVar1 = 1;
    }
  }
  else {
    **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x800;
  }
  return uVar1;
}

/* @k10d FUN_104e679c @ 0x104e679c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e679c(int param_1)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0x7fff;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x800;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xf7ff;
  **(uint16_t **)(param_1 + 0xc) = 0;
  return 1;
}

/* @k10d FUN_104e67d2 @ 0x104e67d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104e67d2(int param_1)

{
  return (**(ushort **)(param_1 + 0xc) & 0x8000) != 0;
}

/* @k10d cls_105c1218_new @ 0x104e67e6
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105c1218; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c1218 (vtable 0x105c1218, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105c1218; returns param_1
 * @end */

cls_105a1838 * cls_105c1218_new(cls_105c1218 *param_1)

{
  if ((param_1 != (cls_105c1218 *)0x0) ||
     (param_1 = (cls_105c1218 *)heap_alloc((void *)0x2c), (cls_105a1838 *)param_1 != (cls_105a1838 *)0x0)) {
    sd_card_service_base_new((SdCardServiceBase *)param_1);
    ((cls_105a1838 *)param_1)->field_0x4 = 0x105c1218/*ROM*/;
    ((cls_105a1838 *)param_1)->field2_0x8 = 0;
    ((cls_105a1838 *)param_1)->field3_0xc = 0;
    ((cls_105a1838 *)param_1)->field4_0x10 = 0;
    ((cls_105a1838 *)param_1)->field5_0x14 = 0;
    ((cls_105a1838 *)param_1)->field6_0x18 = 0;
    ((cls_105a1838 *)param_1)->field7_0x1c = 0;
    ((cls_105a1838 *)param_1)->field8_0x20 = 0;
    ((cls_105a1838 *)param_1)->field9_0x24 = 0;
    ((cls_105a1838 *)param_1)->field10_0x28 = 0;
  }
  return (cls_105a1838 *)param_1;
}

/* @k10d cls_105c1218_delete @ 0x104e6842
 * name: verified (structural evidence: stores vtable 0x105c1218 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1218 (vtable 0x105c1218): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1218 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c1218_delete(cls_105c1218 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1218 *)0x0) {
    param_1->field_0x4 = 0x105c1218/*ROM*/;
    sd_card_service_base_delete((SdCardServiceBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

