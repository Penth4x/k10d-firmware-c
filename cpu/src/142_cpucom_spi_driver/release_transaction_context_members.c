/* @k10d release_transaction_context_members @ 0x10466bf0
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Releases and resets member objects of a transaction context structure.
 * summary:
 *   The function takes a pointer to a context object and calls release/destroy functions on
 *   members at offsets 0x18, 0x1c, and 0x30. It invokes virtual methods on the object at
 *   offset 0x20 (slots 2, 5, and 10) and calls clear_flag_if_active on that same member.
 *   The pattern is consistent with a cleanup routine for a multi-member context object, but
 *   the specific subsystem (e.g., CPUcom) is not verifiable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t release_transaction_context_members(void *ctx)

{
  void *member_obj;
  int  *vtbl;

  call_kernel_with_short_id(*(uint32_t **)((int)ctx + 0x30));
  set_flag_with_notify(*(void **)((int)ctx + 0x1c));
  set_flag2_with_notify(*(void **)((int)ctx + 0x1c));
  clear_flag_with_notify(*(void **)((int)ctx + 0x18));
  set_flag2_with_notify(*(void **)((int)ctx + 0x18));

  member_obj = *(void **)((int)ctx + 0x20);
  vtbl = *(int **)((int)member_obj + 4);
  ((vtbl_entry *)vtbl)[12].fn((void *)((int)member_obj + (int)((vtbl_entry *)vtbl)[12].adj));

  clear_flag_if_active(*(void **)((int)ctx + 0x20));

  member_obj = *(void **)((int)ctx + 0x20);
  vtbl = *(int **)((int)member_obj + 4);
  ((vtbl_entry *)vtbl)[9].fn((void *)((int)member_obj + (int)((vtbl_entry *)vtbl)[9].adj));

  member_obj = *(void **)((int)ctx + 0x20);
  vtbl = *(int **)((int)member_obj + 4);
  ((vtbl_entry *)vtbl)[16].fn((void *)((int)member_obj + (int)((vtbl_entry *)vtbl)[16].adj));

  check_kernel_call_success_10459d88(*(uint32_t **)((int)ctx + 0x30));
  return 1;
}
