/* Target #179A: AE exposure/table lookup helper (0x1045a22e..0x1045a89c) verbatim consolidation (20 -> 1).
 * Consolidated from cpu/src/127_rtos_kernel_services/.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_lib_ops.h"
#include "ae_exposure_table_helper.h"

/* @k10d heap_alloc_one_byte_1045a22e @ 0x1045a22e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a single byte from the system heap when the argument is zero.
 * summary:
 *   Checks if param_1 is zero; if so, calls heap_alloc(1) to obtain a one-byte allocation.
 *   The allocated pointer is returned in r4 but discarded by the caller's void return type.
 *   Part of the rtos_wrappers_and_heap module.
 * @end */

void heap_alloc_one_byte_1045a22e(int existing_block)

{
  if (existing_block == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_1045a242 @ 0x1045a242
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1045a242(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d get_or_init_heap_block @ 0x1045a25a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_heap_block(void)
{
  if (_DAT_8002f090 == 0) {
    _DAT_8002f090 = 1;
    heap_alloc_one_byte_1045a22e(0x8002f08c);
    prepend_to_singly_linked_list((uint32_t *)0x8000fe34);
  }
  return 0x8002f08c;
}

/* @k10d classify_heap_alloc_result @ 0x1045a28c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Maps the return value of compute_exposure_compensation_value_1045a2a6 into a 3-state
 *   code (1, 2, or 3) based on its sign and magnitude.
 * summary:
 *   Calls compute_exposure_compensation_value_1045a2a6 and inspects the integer result. If
 *   the result is negative, it returns 1. If the result is between 0 and 0x1f inclusive, it
 *   returns 2. If the result is 0x20 or greater, it returns 3. The function acts as a
 *   simple state classifier for the value returned by its sole callee.
 * @end */

uint32_t classify_heap_alloc_result(uint32_t param_x0, uint32_t param_x1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = compute_exposure_compensation_value_1045a2a6((uint32_t)param_x0, (uint32_t)param_x1);
  if (iVar1 < 0x20) {
    uVar2 = 1;
    if (-1 < iVar1) {
      uVar2 = 2;
    }
  }
  else {
    uVar2 = 3;
  }
  return uVar2;
}

/* @k10d compute_exposure_compensation_value_1045a2a6 @ 0x1045a2a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Calculates an exposure compensation offset from a quantized input parameter using a
 *   lookup table.
 * summary:
 *   The function uses a local 8-byte lookup table to map the lower 3 bits of param_2 to a
 *   base value. It then applies a linear scaling factor based on the upper bits of param_2
 *   to produce a signed short result. This behavior is consistent with calculating an EV
 *   (Exposure Value) compensation step or offset for the camera's exposure system.
 * @end */

int compute_exposure_compensation_value_1045a2a6(uint32_t param_1,uint param_2)

{
  uint uVar1;
  short sVar2;
  byte abStack_c [8];
  
  abStack_c[0] = 0x32;
  abStack_c[1] = 0x28;
  abStack_c[2] = 0x3c;
  abStack_c[3] = 0x46;
  abStack_c[4] = 0x14;
  abStack_c[5] = 0x1e;
  abStack_c[6] = 10;
  abStack_c[7] = 0;
  uVar1 = ((int)(param_2 & 0xf8) >> 3) * 5;
  if (uVar1 < 0x29) {
    sVar2 = abStack_c[param_2 & 7] - 10;
  }
  else {
    sVar2 = (ushort)abStack_c[param_2 & 7] + (short)uVar1 + -0x32;
  }
  return (int)sVar2;
}

/* @k10d compute_scaled_offset @ 0x1045a2f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns a 16-bit value computed as param_2 * 5 - 50.
 * summary:
 *   The function performs a simple arithmetic operation on param_2, multiplying by 5 and
 *   subtracting 0x32 (50), then truncating to a 16-bit signed integer. It has no callees
 *   and no side effects. The specific purpose of this scaling factor is not determinable
 *   from the pseudocode alone.
 * @end */

int compute_scaled_offset(uint32_t param_1,short param_2)

{
  return (int)(short)(param_2 * 5 + -0x32);
}

/* @k10d compute_exposure_value_from_table @ 0x1045a370
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

int compute_exposure_value_from_table(uint32_t param_1,int param_2,uint param_3,int param_4,short param_5)

{
  int iVar1;
  
  iVar1 = (uint)*(ushort *)(DAT_105a33e4/*ROM*/ + (param_2 + -0x40) * 2) * 100;
  if (((param_4 == 5) && (param_5 == 0xd)) && (param_2 == 0x75)) {
    iVar1 = 7000;
  }
  if (((param_4 == 6) && (param_5 == 5)) && (param_2 == 0x4e)) {
    iVar1 = 20000;
  }
  if (((param_4 == 3) && (param_5 == 0x23)) && (param_2 == 0xb8)) {
    iVar1 = 0xaf0;
  }
  if (((param_4 == 4) && (param_5 == 0x18)) && (param_2 == 0x7d)) {
    iVar1 = 0x1e14;
  }
  if (param_4 == 7) {
    if ((param_3 & 0x80) == 0) {
      iVar1 = *(int *)(DAT_105a30e4/*ROM*/ + (param_2 + -0x40) * 4) +
              *(int *)(DAT_105a3564/*ROM*/ + (param_3 & 0x7f) * 4);
    }
    else {
      iVar1 = *(int *)(DAT_105a30e4/*ROM*/ + (param_2 + -0x40) * 4) -
              *(int *)(DAT_105a3564/*ROM*/ + (param_3 & 0x7f) * 4);
    }
  }
  if (((param_4 == 2) || (param_4 == 1)) || (param_4 == 0)) {
    iVar1 = 0;
  }
  if (param_2 < 0x40) {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d call_kernel_with_two_params @ 0x1045a420
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes a kernel entry via three helper calls and returns the low 16 bits of the final
 *   result.
 * summary:
 *   The function calls abs_uint32 with param_2, then passes the high and low 32-bit halves
 *   of that result along with two constants (0x3fe570a3, 0xd70a3d71) to
 *   multiply_two_floats. It then calls normalize_fixed_point_value_105448ac with the return
 *   values from the previous call (r4, r5) and returns the lower 16 bits of that final
 *   result. Given the module context (rtos_wrappers_and_heap), this is likely a wrapper for
 *   a specific RTOS kernel primitive, but the specific operation is not identifiable from
 *   the pseudocode alone.
 * @end */

uint call_kernel_with_two_params(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint64_t uVar2;
  uint64_t uVar3;
  
  uVar2 = rt_itod(param_2);
  uVar3 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,0x3fe570a3,0xd70a3d71);
  uVar1 = normalize_fixed_point_value_105448ac((uint)(uVar3 >> 32),(uint)uVar3);
  return uVar1 & 0xffff;
}

/* @k10d allocate_heap_block_and_mask_result @ 0x1045a44e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a heap block of size param_2, passes the result to an unknown helper, and
 *   returns the low 16 bits of that helper's return value.
 * summary:
 *   The function calls abs_uint32 with param_2, then passes the high and low 32-bit halves
 *   of that result along with constants 0x3ff80000 and 0 to multiply_two_floats. It then
 *   calls normalize_fixed_point_value_105448ac with the return values from the previous
 *   call (r4 and r5) and returns the lower 16 bits of that final result. The module context
 *   suggests RTOS/heap operations, but the specific role of the intermediate calls is not
 *   clear from the pseudocode alone.
 * @end */

uint allocate_heap_block_and_mask_result(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint64_t uVar2;
  uint64_t uVar3;
  
  uVar2 = rt_itod(param_2);
  uVar3 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,0x3ff80000,0);
  uVar1 = normalize_fixed_point_value_105448ac((uint)(uVar3 >> 32),(uint)uVar3);
  return uVar1 & 0xffff;
}

/* @k10d lookup_table_entry_by_index_1045a478 @ 0x1045a478
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint16_t lookup_table_entry_by_index_1045a478(uint32_t param_1,int param_2,uint param_3,int param_4,byte param_5)

{
  uint uVar1;
  uint16_t uVar2;
  
  uVar2 = *(uint16_t *)(DAT_105a3764/*ROM*/ + (param_2 + -0x43) * 2 + (param_3 & 0xffff) * 0xd8);
  if (param_3 == 1) {
    uVar1 = (uint)param_5;
    if (param_4 < (int)uVar1) {
      if (param_2 <= param_4) {
        uVar2 = *(uint16_t *)(DAT_105a3764/*ROM*/ + (uVar1 - 0x43) * 2);
      }
    }
    else if (param_2 <= (int)uVar1) {
      uVar2 = *(uint16_t *)(DAT_105a3764/*ROM*/ + (uVar1 - 0x43) * 2);
    }
  }
  if (param_3 == 0) {
    if (0x42 < param_2) {
      if (param_2 < 0xaf) {
        return uVar2;
      }
      return 0;
    }
  }
  else if (param_3 == 1) {
    if (0x42 < param_2) {
      if (param_2 < 0xae) {
        return uVar2;
      }
      return 0;
    }
  }
  else {
    if (param_3 != 2) {
      return 0;
    }
    if ((0x42 < param_2) && (param_2 < 0x77)) {
      return uVar2;
    }
  }
  return 0;
}

/* @k10d dispatch_rtos_call_with_conditional_args @ 0x1045a4f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Calls a helper, then conditionally invokes a second helper with a stack-built argument
 *   struct based on parameter flags.
 * summary:
 *   The function first calls lookup_table_entry_by_index_1045a478 with the first five
 *   parameters. It then evaluates a complex condition involving param_4, param_2, param_5,
 *   and param_9. If the condition is true, it constructs a small structure on the stack
 *   using param_7, param_8, and param_9, and passes it to
 *   wrap_kernel_call_with_flag_override along with param_1, param_5, and param_6. If
 *   param_2 is zero, the return value is forced to 0. The module context suggests these are
 *   RTOS wrappers, likely for message passing or kernel object manipulation.
 * @end */

uint dispatch_rtos_call_with_conditional_args(uint32_t param_1,uint param_2,uint param_3,int param_4,byte param_5,byte param_6
                 ,uint8_t param_7,uint16_t param_8,byte param_9)

{
  ushort uVar2;
  uint uVar1;
  uint8_t *puVar3;
  uint16_t *puVar3_h;
  uint32_t auStack_24[3];   /* grown: written through an alias up to +12 */
  
  puVar3 = (uint8_t *)auStack_24;
  
  puVar3_h = (uint16_t *)auStack_24;
  uVar2 = lookup_table_entry_by_index_1045a478(param_1,param_2,param_3,(uint)param_9,param_5);
  uVar1 = (uint)uVar2;
  if (((param_4 == 1) || ((int)param_2 < (int)(uint)param_5)) ||
     (((uint)param_5 < (uint)param_9 && (param_9 == param_2)))) {
    puVar3[3] = param_7;
    puVar3_h[3] = param_8;
    puVar3[0xb] = param_9;
    uVar1 = wrap_kernel_call_with_flag_override(param_1,param_5,0,(uint)param_6,puVar3[3],((int16_t *)puVar3_h)[3],
                         puVar3[0xb]);
  }
  if (param_2 == 0) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d wrap_kernel_call_with_flag_override @ 0x1045a54a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Calls a kernel wrapper, optionally forcing a parameter, and overrides the result based
 *   on two input flags.
 * summary:
 *   The function first checks bit 1 of param_4; if set, it forces param_3 to 2. It then
 *   calls lookup_table_entry_by_index_1045a478 with the modified parameters. If param_5 is
 *   4, it overrides the return value to 0x13 if param_6 is 3, or 0x12 if param_6 is 0x18.
 *   This pattern is typical of a thin wrapper around a REALOS/µITRON kernel primitive (like
 *   task or mailbox operations) where specific return codes or parameters are adjusted for
 *   higher-level logic.
 * @end */

uint wrap_kernel_call_with_flag_override(uint32_t param_1,byte param_2,uint param_3,uint param_4,char param_5,
                 short param_6,byte param_7)

{
  ushort uVar2;
  uint uVar1;
  
  if ((param_4 & 2) != 0) {
    param_3 = 2;
  }
  uVar2 = lookup_table_entry_by_index_1045a478(param_1,(uint)param_2,param_3,(uint)param_7,param_2);
  uVar1 = (uint)uVar2;
  if (param_5 == '\x04') {
    if (param_6 == 3) {
      uVar1 = 0x13;
    }
    if (param_6 == 0x18) {
      uVar1 = 0x12;
    }
  }
  return uVar1;
}

/* @k10d forward_five_args_to_helper_1045a57a @ 0x1045a57a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Passes five incoming arguments through to lookup_table_entry_by_index_1045a478 and
 *   returns its 16-bit result as a 32-bit value.
 * summary:
 *   A thin one-call wrapper in the rtos_wrappers_and_heap module. It forwards r4-r7 and a
 *   stack byte to lookup_table_entry_by_index_1045a478, then zero-extends the returned
 *   ushort into r4. No local state is modified beyond the call.
 * @end */

uint forward_five_args_to_helper_1045a57a(uint32_t r4_in,int r5_in,uint r6_in,int r7_in,byte param_5)

{
  ushort uVar1;
  
  uVar1 = lookup_table_entry_by_index_1045a478(r4_in,r5_in,r6_in,r7_in,param_5);
  return (uint)uVar1;
}

/* @k10d validate_and_lookup_pair @ 0x1045a58c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Validates input parameters and retrieves a 32-bit pair from a lookup table based on the
 *   validated indices.
 * summary:
 *   The function checks if param_2 is within the range 0x1b to 0xa4 and param_3 is 0 or 1.
 *   It performs virtual calls on param_7 to query state flags (slots 2) with arguments 7
 *   and 9. If valid, it calculates an index into a table at DAT_105a39ec using param_2 and
 *   param_3, and stores two 16-bit values into param_5 and param_6. It returns 1 on success
 *   and 0 on failure, overriding the output values with 0x01b4 in specific edge cases.
 * @end */

uint32_t
validate_and_lookup_pair(uint32_t param_1,int param_2,uint param_3,int param_4,uint16_t *param_5,
            uint16_t *param_6,int *param_7)

{
  int iVar1;
  char cVar2;
  char cVar3;
  uint32_t uVar4;
  
  uVar4 = 1;
  cVar2 = (((vtbl_entry*)(*param_7))[2].fn)((int)((vtbl_entry*)(*param_7))[2].adj + (int)param_7,7,param_3,param_4);
  cVar3 = (((vtbl_entry*)(*param_7))[2].fn)((int)param_7 + (int)((vtbl_entry*)(*param_7))[2].adj,9);
  iVar1 = (param_2 + -0x1b) * 4 + (param_3 & 0xffff) * 0x228;
  *param_5 = *(uint16_t *)(DAT_105a39ec/*ROM*/ + iVar1);
  *param_6 = *(uint16_t *)(DAT_105a39ee/*ROM*/ + iVar1);
  if ((param_2 == param_4) && (param_4 == 0x80)) {
    *param_5 = 1;
    *param_6 = 0xb4;
  }
  if (((cVar2 != '\n') && (cVar2 != '\x0f')) && (0x7f < param_2)) {
    *param_5 = 1;
    *param_6 = 0xb4;
  }
  if (((cVar3 != '\x06') && (cVar3 != '\r')) &&
     ((cVar3 != '\x16' && ((cVar3 != '?' && (0x7f < param_2)))))) {
    *param_5 = 1;
    *param_6 = 0xb4;
  }
  if ((param_3 != 0) && (param_3 != 1)) {
    *param_5 = 0;
    *param_6 = 0;
    uVar4 = 0;
  }
  if ((param_2 < 0x1b) || (0xa4 < param_2)) {
    *param_5 = 0;
    *param_6 = 0;
    uVar4 = 0;
  }
  return uVar4;
}

/* @k10d lookup_two_byte_table_entry_1045a690 @ 0x1045a690
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint16_t lookup_two_byte_table_entry_1045a690(uint32_t param_1,int param_2,int param_3,int param_4)

{
  uint16_t uVar1;
  void *puVar2;
  
  uVar1 = 0;
  if (param_2 < 0x52) {
    if (param_3 == 0) {
      puVar2 = &DAT_105a3ede/*ROM*/;
      param_2 = param_2 << 1;
    }
    else {
      param_2 = param_2 * 2;
      if (param_4 == 0) {
        return *(uint16_t *)(DAT_105a4022/*ROM*/ + param_2);
      }
      puVar2 = &DAT_105a3f80/*ROM*/;
    }
    uVar1 = *(uint16_t *)((char*)puVar2 + param_2);
  }
  return uVar1;
}

/* @k10d lookup_two_byte_table_entry_1045a6c0 @ 0x1045a6c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint16_t lookup_two_byte_table_entry_1045a6c0(uint32_t param_1,int param_2,int param_3,int param_4,char param_5)

{
  int iVar1;
  void *puVar2;
  
  if (0x51 < param_2) {
    return 0;
  }
  if ((((param_3 == 0) && (param_5 != '\x0f')) && (param_5 != '\r')) && (param_5 != '\x0e')) {
    puVar2 = &DAT_105a3ede/*ROM*/;
    iVar1 = param_2 << 1;
  }
  else {
    iVar1 = param_2 * 2;
    if (param_4 == 0) {
      return *(uint16_t *)(DAT_105a4022/*ROM*/ + iVar1);
    }
    puVar2 = &DAT_105a3f80/*ROM*/;
  }
  return *(uint16_t *)((char*)puVar2 + iVar1);
}

/* @k10d lookup_two_byte_table_entry_1045a74a @ 0x1045a74a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint16_t lookup_two_byte_table_entry_1045a74a(uint32_t param_1,int param_2,int param_3,int param_4,char param_5)

{
  int iVar1;
  void *puVar2;
  
  if (0x51 < param_2) {
    return 0;
  }
  if ((((param_3 == 0) && (param_5 != '\x0f')) && (param_5 != '\r')) && (param_5 != '\x0e')) {
    puVar2 = DAT_105a40c4/*ROM*/;
    iVar1 = param_2 << 1;
  }
  else {
    iVar1 = param_2 * 2;
    if (param_4 == 0) {
      return *(uint16_t *)(DAT_105a4208/*ROM*/ + iVar1);
    }
    puVar2 = DAT_105a4166/*ROM*/;
  }
  return *(uint16_t *)((char*)puVar2 + iVar1);
}

/* @k10d lookup_three_byte_table_entry_1045a78c @ 0x1045a78c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void lookup_three_byte_table_entry_1045a78c(uint32_t param_1,int param_2,int param_3,int param_4,uint8_t *param_5,
                 uint8_t *param_6,uint8_t *param_7)

{
  int iVar1;
  
  *param_5 = 0;
  *param_6 = 0;
  *param_7 = 0;
  if (param_2 < 0x52) {
    if (param_3 == 0) {
      iVar1 = param_2 * 2;
      *param_5 = (char)*(uint16_t *)(DAT_105a40c4/*ROM*/ + iVar1);
      *param_6 = (char)*(uint16_t *)(DAT_105a43ee/*ROM*/ + iVar1);
      *param_7 = (char)*(uint16_t *)(DAT_105a434c/*ROM*/ + iVar1);
    }
    else {
      iVar1 = param_2 * 2;
      if (param_4 == 0) {
        *param_5 = (char)*(uint16_t *)(DAT_105a42aa/*ROM*/ + iVar1);
        *param_6 = (char)*(uint16_t *)(DAT_105a4208/*ROM*/ + iVar1);
        *param_7 = (char)*(uint16_t *)(DAT_105a434c/*ROM*/ + iVar1);
      }
      else {
        *param_5 = (char)*(uint16_t *)(DAT_105a42aa/*ROM*/ + iVar1);
        *param_6 = (char)*(uint16_t *)(DAT_105a43ee/*ROM*/ + iVar1);
        *param_7 = (char)*(uint16_t *)(DAT_105a4166/*ROM*/ + iVar1);
      }
    }
  }
  return;
}

/* @k10d lookup_three_byte_table_entry_1045a814 @ 0x1045a814
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void lookup_three_byte_table_entry_1045a814(uint32_t param_1,int param_2,int param_3,int param_4,uint8_t *param_5,
                 uint8_t *param_6,uint8_t *param_7)

{
  int iVar1;
  
  *param_5 = 0;
  *param_6 = 0;
  *param_7 = 0;
  if (param_2 < 0x52) {
    if (param_3 == 0) {
      iVar1 = param_2 * 2;
      *param_5 = (char)*(uint16_t *)(DAT_105a40c4/*ROM*/ + iVar1);
      *param_6 = (char)*(uint16_t *)(DAT_105a45d4/*ROM*/ + iVar1);
      *param_7 = (char)*(uint16_t *)(DAT_105a4532/*ROM*/ + iVar1);
    }
    else {
      iVar1 = param_2 * 2;
      if (param_4 == 0) {
        *param_5 = (char)*(uint16_t *)(DAT_105a4490/*ROM*/ + iVar1);
        *param_6 = (char)*(uint16_t *)(DAT_105a4208/*ROM*/ + iVar1);
        *param_7 = (char)*(uint16_t *)(DAT_105a4532/*ROM*/ + iVar1);
      }
      else {
        *param_5 = (char)*(uint16_t *)(DAT_105a4490/*ROM*/ + iVar1);
        *param_6 = (char)*(uint16_t *)(DAT_105a45d4/*ROM*/ + iVar1);
        *param_7 = (char)*(uint16_t *)(DAT_105a4166/*ROM*/ + iVar1);
      }
    }
  }
  return;
}

/* @k10d lookup_two_byte_table_entry_1045a89c @ 0x1045a89c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from a 2D table at DAT_105a4692 using two index parameters with
 *   bounds checks.
 * summary:
 *   The function indexes into a table of 16-bit entries located at DAT_105a4692. It uses
 *   param_3 as the row index (0-127) and param_2 as the column index (0-1), calculating the
 *   offset as param_3 * 2 + (param_2 & 0xffff) * 0x102. If either index is out of range, it
 *   returns 0. The caller context (rtos_wrappers_and_heap) does not clarify the specific
 *   data being looked up, so the role is limited to a generic table access.
 * @end */

int lookup_two_byte_table_entry_1045a89c(uint32_t param_1,uint param_2,int param_3)

{
  int iVar1;
  
  if ((int)param_2 < 2) {
    iVar1 = (int)*(short *)(DAT_105a4692/*ROM*/ + param_3 * 2 + (param_2 & 0xffff) * 0x102);
  }
  else {
    iVar1 = 0;
  }
  if (0x80 < param_3) {
    iVar1 = 0;
  }
  return iVar1;
}
