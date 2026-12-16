/* @k10d check_and_update_pair_fields_10373a3e @ 0x10373a3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pair of 16-bit fields from an object, queries a helper, and updates them if
 *   they differ.
 * summary:
 *   The function first checks that two 16-bit values at offsets 0x2c and 0x2e of param_1
 *   are non-zero. It then calls dispatch_event_and_return_offset with param_1 and a local
 *   integer (initialized to 0) to retrieve a pointer or handle. If the returned value is
 *   non-zero, it compares the 16-bit values at offsets 4 and 6 of the returned object
 *   against the original values in param_1. If they differ, it calls
 *   dispatch_three_params_and_return_offset to update the fields in param_1 with the new
 *   values. The specific subsystem is not identifiable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void check_and_update_pair_fields_10373a3e(cls_105584bc *obj)

{
  int source_handle;
  uint16_t pair_lo;
  uint16_t pair_hi;

  /* 16-bit reads at 0x2c/0x2e — struct fields are uint8_t, so cast is required */
  pair_lo = *(uint16_t *)((int)obj + 0x2c);
  pair_hi = *(uint16_t *)((int)obj + 0x2e);

  if ((pair_lo != 0) && (pair_hi != 0)) {
    source_handle = 0;
    dispatch_event_and_return_offset(&obj->base_10557c88, &source_handle, 0xffffffff);
    if (source_handle != 0) {
      /* re-read obj fields after the dispatch call (original re-loads them) */
      pair_lo = *(uint16_t *)((int)obj + 0x2c);
      pair_hi = *(uint16_t *)((int)obj + 0x2e);
      if ((*(uint16_t *)(source_handle + 4) != pair_lo) ||
          (*(uint16_t *)(source_handle + 6) != pair_hi)) {
        /* volatile prevents fcc from CSE-ing this lduh with the compare load above;
           original emits a separate lduh @(r13,r8) at 0x10373a8c for the 3rd arg */
        dispatch_three_params_and_return_offset(obj, pair_lo,
                     *(volatile uint16_t *)((int)obj + 0x2e));
      }
    }
  }
  return;
}
