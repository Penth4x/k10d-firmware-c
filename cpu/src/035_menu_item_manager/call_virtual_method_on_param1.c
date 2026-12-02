/* @k10d call_virtual_method_on_param1 @ 0x10373ace
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on param_1 and, if it fails, calls a virtual method on an object
 *   stored at param_1+0x38.
 * summary:
 *   Calls retry_virtual_call_with_timeout_10373b24 with param_1 and several
 *   constants/fields. If the return value is not 1, it dereferences the pointer at
 *   param_1+0x38, reads a vtable pointer at offset 0x14, and invokes virtual slot 2 (offset
 *   0x14) with a this-adjustment from offset 0x10. Returns true only if
 *   retry_virtual_call_with_timeout_10373b24 returned 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool call_virtual_method_on_param1(int param_1)

{
  int retry_result;
  int target_obj;
  int vtable_ptr;
  int vtbl_adj;
  int vtbl_fn;

  retry_result = retry_virtual_call_with_timeout_10373b24(
      param_1, 0, (void *)0x80018058, *(int *)(param_1 + 0x38), 0, 0);

  if (retry_result != 1) {
    target_obj = *(int *)(param_1 + 0x38);
    vtable_ptr = *(int *)(target_obj + 0x14);
    /* vtable entry[2]: adj at +0x10 (signed 16-bit), fn at +0x14 */
    vtbl_adj = (int)(short)*(uint16_t *)(vtable_ptr + 0x10);
    vtbl_fn  = *(int *)(vtable_ptr + 0x14);
    ((void (*)(int))vtbl_fn)(target_obj + vtbl_adj);
  }

  return retry_result == 1;
}
