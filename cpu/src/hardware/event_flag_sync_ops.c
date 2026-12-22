/* EventFlagSyncOps (19 flat C event flag sync helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_flag_sync_ops.h"

/* @k10d call_helper_with_offset_and_flag_104279d4 @ 0x104279d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Invokes a helper function with a pointer offset by 8, a flag of 1, a null pointer, and
 *   a global constant.
 * summary:
 *   The function takes a single integer parameter and calls eventflag_wai_flg. It passes
 *   the address of the parameter plus 8 as the first argument, the integer 1 as the second,
 *   a null pointer as the third, and the global variable _DAT_105a2af0 as the fourth. The
 *   function itself performs no other operations.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void efs_call_helper_with_offset_and_flag_104279d4(int param_1)

{
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d call_helper_with_zero_flag_104279f0 @ 0x104279f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Calls eventflag_wai_flg with a pointer to param_1+8, a constant 1, a zero flag, and a
 *   RAM address.
 * summary:
 *   The function sets a local variable to 0 and passes it by reference to
 *   eventflag_wai_flg. The first argument is a pointer offset by 8 bytes from the input
 *   parameter. The fourth argument is a fixed RAM address (iRam105a2af4). The role of
 *   eventflag_wai_flg is unknown, so the specific subsystem cannot be determined.
 * @end */

#include "rtos_event_flag.h"
void efs_call_helper_with_zero_flag_104279f0(int param_1)

{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 1, (uint32_t *)(void *)(&uStack_c), iRam105a2af4);
  return;
}

/* @k10d call_helper_with_zeroed_stack_arg @ 0x10427b2e
 * name: model (proposed by the local model from the decompile, confidence 0.30)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Calls eventflag_wai_flg with a pointer to param_1+8, size 0x10, a zeroed stack value,
 *   and a RAM address.
 * summary:
 *   The function sets a local stack variable to 0 and passes it, along with a pointer
 *   offset by 8 from param_1, the constant 0x10, and the RAM address iRam105a2af4, to the
 *   callee eventflag_wai_flg. The role of the callee and the data structures involved are
 *   not determinable from the provided information.
 * @end */

#include "rtos_event_flag.h"
void efs_call_helper_with_zeroed_stack_arg(int param_1)

{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 0x10, (uint32_t *)(void *)(&uStack_c), iRam105a2af4);
  return;
}

/* @k10d call_two_helpers_and_return_10427b54 @ 0x10427b54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper, then calls a second helper with the input argument and returns
 *   its result.
 * summary:
 *   The function performs no local computation. It first invokes
 *   dispatch_virtual_slot_two_and_set_flag with no arguments, then invokes
 *   check_flag_in_struct_field passing param_1, and returns the value produced by
 *   check_flag_in_struct_field. The roles of both callees are unknown, so the overall
 *   subsystem cannot be determined.
 * @end */

uint32_t efs_call_two_helpers_and_return_10427b54(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  efs_dispatch_virtual_slot_two_and_set_flag(param_1,param_2);
  uVar1 = efs_check_flag_in_struct_field(param_1);
  return uVar1;
}

/* @k10d call_two_unnamed_helpers_10427a84 @ 0x10427a84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Invokes two adjacent helper functions, passing the input argument to the second one.
 * summary:
 *   The function is a thin wrapper that calls init_object_with_id_and_flag with no
 *   arguments, then calls write_four_bytes_to_param_offset with param_1. No local state is
 *   modified and no return value is produced. The specific subsystem role cannot be
 *   determined because both callees are unnamed and their behavior is unknown.
 * @end */

void efs_call_two_unnamed_helpers_10427a84(uint32_t param_1, uint32_t param_x1)

{
  efs_init_object_with_id_and_flag((uint32_t *)param_1,param_x1);
  efs_write_four_bytes_to_param_offset(param_1);
  return;
}

/* @k10d check_and_clear_event_flag @ 0x10427c14
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Checks a flag in a 0x28-byte object and clears it if set, returning a boolean status.
 * summary:
 *   The function calls eventflag_wai_flg to inspect a 0x28-byte structure at param_1+8. If
 *   the call succeeds and the returned flag value (uStack_c) has bit 5 (0x20) clear, it
 *   returns 1. If bit 5 is set, it calls eventflag_clr_flg to clear the state, calls
 *   set_flg_obj, and returns 0. The specific meaning of the flag and the object type is not
 *   determinable from the provided context.
 * @end */

#include "rtos_event_flag.h"
uint32_t efs_check_and_clear_event_flag(void *param_1)

{
  uint32_t *puVar1;
  bool bVar2;
  uint32_t uVar3;
  uint uStack_c;
  
  uStack_c = 0;
  puVar1 = (uint32_t *)((int)param_1 + 8);
  uVar3 = 0;
  bVar2 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x28, (uint32_t *)(void *)(&uStack_c), iRam105a2af4);
  if (bVar2) {
    if ((uStack_c & 0x20) == 0) {
      uVar3 = 1;
    }
    else {
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x28);
      rtos_event_flag_set((RtosEventFlag *)(void *)(puVar1), 0x40);
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d check_flag_at_offset_eight @ 0x10427a5e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Checks a condition at offset 8 of the input object and returns a boolean result.
 * summary:
 *   The function calls eventflag_wai_flg with a pointer to param_1 + 8, the value 4, a
 *   local stack variable initialized to 0, and a global pointer iRam105a2af4. It returns
 *   the boolean result of this call. The specific role of eventflag_wai_flg is unknown, but
 *   the wrapper appears to perform a simple check or query on a field within the object
 *   passed as param_1.
 * @end */

#include "rtos_event_flag.h"
uint efs_check_flag_at_offset_eight(int param_1)

{
  bool bVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  bVar1 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 4, (uint32_t *)(void *)(&uStack_c), iRam105a2af4);
  return (uint)bVar1;
}

/* @k10d check_flag_in_struct_field @ 0x10427ae0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Reads a 0x50-byte field from a struct and returns 1 if a specific bit is set.
 * summary:
 *   Calls eventflag_wai_flg to read data from offset 8 of the input structure into a local
 *   variable, then calls eventflag_clr_flg with a size of 0x40. Returns 1 if the read
 *   operation succeeded and bit 4 (0x10) of the read data is set, otherwise returns 0. The
 *   specific meaning of the flag is not determinable from the provided context.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t efs_check_flag_in_struct_field(int param_1)

{
  bool bVar2;
  uint32_t uVar1;
  uint uStack_c;
  
  uStack_c = 0;
  bVar2 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 0x50, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 0x40);
  uVar1 = 0;
  if ((bVar2) && ((uStack_c & 0x10) != 0)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d dispatch_virtual_slot_two_and_set_flag @ 0x10427a96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
void efs_dispatch_virtual_slot_two_and_set_flag(int param_1,uint32_t param_2)

{
  (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[2].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[2].adj + param_1,param_2);
  *(uint32_t *)(param_1 + 4) = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 0x8);
  (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[3].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[3].adj + param_1,param_2);
  return;
}

/* @k10d empty_stub_10427c6e @ 0x10427c6e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 106_event_flag_sync (address-natural: after check_and_clear_event_flag 0x10427c14)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t efs_empty_stub_10427c6e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10427c70 @ 0x10427c70
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 106_event_flag_sync (address-natural: after check_and_clear_event_flag 0x10427c14)
 * purpose:
 *   Reached from the candidate only through 9 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t efs_empty_stub_10427c70(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10427c72 @ 0x10427c72
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 106_event_flag_sync (address-natural: after empty_stub_10427c70 0x10427c70)
 * purpose:
 *   Reached from the candidate only through 6 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t efs_empty_stub_10427c72(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10427c74 @ 0x10427c74
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 106_event_flag_sync (address-natural: after empty_stub_10427c70 0x10427c70)
 * purpose:
 *   Reached from the candidate only through 9 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t efs_empty_stub_10427c74(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d init_object_with_id_and_flag @ 0x10427a16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
void efs_init_object_with_id_and_flag(uint32_t *param_1,uint32_t param_2)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)(param_1 + 2), 0x60);
  *param_1 = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)(param_1 + 2), 0x2);
  return;
}

/* @k10d init_object_with_two_ids_10427bba @ 0x10427bba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Initializes an object at param_1+8 by calling two setup helpers and a flag setter.
 * summary:
 *   The function takes a pointer param_1, offsets it by 8 bytes, and passes that sub-object
 *   pointer to three callees. It calls eventflag_clr_flg with size 0xc, then set_flg_obj,
 *   then eventflag_wai_flg with arguments 2, NULL, and a global pointer, and finally calls
 *   eventflag_clr_flg again with size 0x12. The specific roles of the callees are unknown,
 *   so the operation is described mechanically as object initialization.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void efs_init_object_with_two_ids_10427bba(void *param_1)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)((int)param_1 + 8);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0xc);
  rtos_event_flag_set((RtosEventFlag *)(void *)(puVar1), 0x10);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 2, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x12);
  return;
}

/* @k10d invoke_virtual_slots_3_and_4 @ 0x10427b66
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Calls virtual slots 3 and 4 of an object's vtable with a flag-setting call in between.
 * summary:
 *   The function performs two virtual calls on the object pointed to by param_1. It first
 *   calls virtual slot 3 (vtable offset 0x24), then calls set_flg_obj on the field at
 *   offset 8, and finally calls virtual slot 4 (vtable offset 0x2c). The vtable pointer is
 *   stored at offset 0x10 of the object. No specific camera subsystem behavior is evident
 *   from the code alone.
 * @end */

#include "rtos_event_flag.h"
void efs_invoke_virtual_slots_3_and_4(int param_1)

{
  (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[4].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[4].adj + param_1);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 0x20);
  (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[5].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[5].adj + param_1);
  return;
}

/* @k10d set_flag_at_offset_eight_10427ba8 @ 0x10427ba8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Sets a flag on the object pointed to by param_1 at offset 8.
 * summary:
 *   The function takes a single pointer argument and calls set_flg_obj on the memory
 *   location at offset 8 from that pointer. No other operations or side effects are visible
 *   in the pseudocode. The specific role of the flag or the object type is not determinable
 *   from the provided code.
 * @end */

#include "rtos_event_flag.h"
void efs_set_flag_at_offset_eight_10427ba8(void *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 8)), 0x1);
  return;
}

/* @k10d set_flag_at_offset_eight_10427c02 @ 0x10427c02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
void efs_set_flag_at_offset_eight_10427c02(void *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 8)), 0x4);
  return;
}

/* @k10d write_four_bytes_to_param_offset @ 0x10427a42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 106_event_flag_sync (unit names are model-proposed)
 * purpose:
 *   Writes four bytes to the memory location at param_1 + 8 using a helper function.
 * summary:
 *   The function calls eventflag_wai_flg with the address param_1 + 8 as the first
 *   argument, 4 as the second argument, 0 as the third, and a global pointer _DAT_105a2af0
 *   as the fourth. The specific behavior of eventflag_wai_flg is unknown, but the call
 *   structure suggests a memory write or initialization operation on a 4-byte field within
 *   the object pointed to by param_1.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void efs_write_four_bytes_to_param_offset(int param_1)

{
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 8)), 4, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  return;
}
