/* ModeStateOps (12 flat C mode state init/select/message/write helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_record_helpers.h"
#include "display_sync_init_125.h"
#include "mode_state_ops.h"
#include "event_state_router.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

/* @k10d clamp_index_to_range_10434fca @ 0x10434fca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 123_menu_state_init (unit names are model-proposed)
 * @end */

uint32_t mso_clamp_index_to_range_10434fca(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 1) {
    uVar1 = 0;
  }
  else if (param_2 == 2) {
    uVar1 = 1;
  }
  else if (param_2 == 3) {
    uVar1 = 2;
  }
  else if (param_2 == 4) {
    uVar1 = 3;
  }
  return uVar1;
}

/* @k10d get_mode_specific_data_ptr @ 0x10435016
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Returns a pointer from a global table based on a mode index (1 or 2).
 * summary:
 *   The function checks if param_2 is 1 or 2. If so, it returns the value stored at
 *   _DAT_105bb628 or _DAT_105bb62c respectively. Otherwise, it returns 0. It acts as a
 *   simple lookup or selector for one of two global data pointers based on a small integer
 *   parameter.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t mso_get_mode_specific_data_ptr(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = _DAT_105bb628/*ROM*/;
  if ((param_2 != 1) && (uVar1 = _DAT_105bb62c/*ROM*/, param_2 != 2)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d init_and_set_value_10434ee8 @ 0x10434ee8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Initializes a target object and conditionally sets a computed value on it.
 * summary:
 *   Calls store_value_to_pointer_1043554a to initialize param_2 with a constant argument of
 *   1. If param_3 is non-zero, it computes a value using select_global_by_index with
 *   param_1 and param_3, then passes that result to write_field_at_offset_four_1043554e
 *   along with param_2. Always returns 1.
 * @end */

uint32_t mso_init_and_set_value_10434ee8(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a(param_2,1);
  if (param_3 != 0) {
    uVar1 = mso_select_global_by_index(param_1,param_3);
    write_field_at_offset_four_1043554e((int)param_2,uVar1);
  }
  return 1;
}

/* @k10d return_zero_stub_10435066 @ 0x10435066
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 123_menu_state_init (unit names are model-proposed)
 * @end */

uint32_t mso_return_zero_stub_10435066(uint32_t param_x0, uint32_t param_x1)

{
  return 0;
}

/* @k10d select_global_by_index @ 0x10434f10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 123_menu_state_init (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t mso_select_global_by_index(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = _DAT_105bb5d4/*ROM*/;
  if (((param_2 != 1) && (uVar1 = _DAT_105bb5d8/*ROM*/, param_2 != 2)) &&
     (uVar1 = _DAT_105bb5dc/*ROM*/, param_2 != 3)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d select_pointer_by_index @ 0x10434f66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 123_menu_state_init (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t mso_select_pointer_by_index(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = _DAT_105bb5f4/*ROM*/;
  if ((((param_2 != 1) && (uVar1 = _DAT_105bb5f8/*ROM*/, param_2 != 2)) &&
      (uVar1 = _DAT_105bb5fc/*ROM*/, param_2 != 3)) && (uVar1 = _DAT_105bb600/*ROM*/, param_2 != 4)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d select_value_by_two_indices @ 0x10434dbc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 123_menu_state_init (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t mso_select_value_by_two_indices(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x30)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  if (param_2 == 1) {
    uVar2 = _DAT_105bb5b4/*ROM*/;
    if (((iVar1 != 1) && (uVar2 = _DAT_105bb5b4/*ROM*/, iVar1 != 2)) && (uVar2 = _DAT_105bb5a0/*ROM*/, iVar1 == 3)
       ) {
      uVar2 = _DAT_105bb5b4/*ROM*/;
    }
  }
  else {
    uVar2 = _DAT_105bb5a4/*ROM*/;
    if (param_2 != 2) {
      if (param_2 == 3) {
        uVar2 = _DAT_105bb5b8/*ROM*/;
        if (((iVar1 != 1) && (uVar2 = _DAT_105bb5b8/*ROM*/, iVar1 != 2)) &&
           (uVar2 = _DAT_105bb5a8/*ROM*/, iVar1 == 3)) {
          uVar2 = _DAT_105bb5b8/*ROM*/;
        }
      }
      else if (param_2 == 4) {
        uVar2 = _DAT_105bb5bc/*ROM*/;
        if (((iVar1 != 1) && (iVar1 != 2)) && (uVar2 = _DAT_105bb5ac/*ROM*/, iVar1 == 3)) {
          uVar2 = _DAT_105bb5bc/*ROM*/;
        }
      }
      else {
        uVar2 = _DAT_105bb5b0/*ROM*/;
        if (param_2 != 5) {
          uVar2 = 0;
        }
      }
    }
  }
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return uVar2;
}

/* @k10d send_message_with_optional_payload @ 0x10434f3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Initializes a message object and conditionally attaches a payload before returning
 *   success.
 * summary:
 *   Calls store_value_to_pointer_1043554a to initialize param_2 with a type or size of 2.
 *   If param_3 is non-zero, it calls select_pointer_by_index to process param_1 and
 *   param_3, then passes the result to write_field_at_offset_four_1043554e along with
 *   param_2. Always returns 1.
 * @end */

uint32_t mso_send_message_with_optional_payload(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a(param_2,2);
  if (param_3 != 0) {
    uVar1 = mso_select_pointer_by_index(param_1,param_3);
    write_field_at_offset_four_1043554e((int)param_2,uVar1);
  }
  return 1;
}

/* @k10d send_message_with_payload @ 0x10434fa2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Sends a message of type 3 to a destination, optionally including a computed payload.
 * summary:
 *   Calls store_value_to_pointer_1043554a with the destination (param_2) and a constant
 *   type 3. If param_3 is non-zero, it calls clamp_index_to_range_10434fca with param_1 and
 *   param_3 to generate a value, then passes that value to
 *   write_field_at_offset_four_1043554e along with the destination. Returns 1
 *   unconditionally. The callees are not named, so the specific subsystem (e.g., lens comm,
 *   AE, etc.) cannot be determined from the provided information.
 * @end */

uint32_t mso_send_message_with_payload(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a(param_2,3);
  if (param_3 != 0) {
    uVar1 = mso_clamp_index_to_range_10434fca(param_1,param_3);
    write_field_at_offset_four_1043554e((int)param_2,uVar1);
  }
  return 1;
}

/* @k10d set_field_at_offset_0x14_1043506a @ 0x1043506a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Writes a value to the field at offset 0x14 of a structure, optionally computing it from
 *   two parameters.
 * summary:
 *   The function first calls store_value_to_pointer_1043554a with the address of the field
 *   at offset 0x14 (param_2 + 0x14) and 0, likely clearing or initializing it. If param_3
 *   is non-zero, it calls dispatch_param_two_recursive with param_1 and param_3, then
 *   stores the result into that same field via write_field_at_offset_four_1043554e. It
 *   always returns 1. The specific roles of the callees and the data structures are
 *   unknown.
 * @end */

uint32_t mso_set_field_at_offset_0x14_1043506a(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a((uint32_t *)(param_2 + 0x14),(uint32_t)(0));
  if (param_3 != 0) {
    uVar1 = dispatch_param_two_recursive(param_1,param_3);
    write_field_at_offset_four_1043554e(param_2 + 0x14,uVar1);
  }
  return 1;
}

/* @k10d write_param_to_buffer @ 0x10434fee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer and conditionally writes a computed value to it.
 * summary:
 *   Calls store_value_to_pointer_1043554a to initialize param_2 with size 4. If param_3 is
 *   non-zero, calls get_mode_specific_data_ptr with param_1 and param_3, then writes the
 *   result to param_2 via write_field_at_offset_four_1043554e. Always returns 1.
 * @end */

uint32_t mso_write_param_to_buffer(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a(param_2,4);
  if (param_3 != 0) {
    uVar1 = mso_get_mode_specific_data_ptr(param_1,param_3);
    write_field_at_offset_four_1043554e((int)param_2,uVar1);
  }
  return 1;
}

/* @k10d write_struct_field_with_optional_value @ 0x10435036
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 123_menu_state_init (unit names are model-proposed)
 * purpose:
 *   Writes a constant and an optional computed value to a struct field at offset 0x14.
 * summary:
 *   The function takes a base pointer (param_2) and writes the constant 3 to the field at
 *   offset 0x14 via store_value_to_pointer_1043554a, then writes 0 to the same field via
 *   store_byte_at_offset_0xc_1043555a. If param_3 is non-zero, it calls
 *   mso_return_zero_stub_10435066 with param_1 and param_3, and writes the result to the field
 *   at offset 0x14 via write_field_at_offset_four_1043554e. It always returns 1. The
 *   specific roles of the callee functions and the struct are not determinable from the
 *   provided information.
 * @end */

uint32_t mso_write_struct_field_with_optional_value(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = (int)param_2 + 0x14;
  store_value_to_pointer_1043554a((uint32_t *)(iVar2),(uint32_t)(3));
  store_byte_at_offset_0xc_1043555a(iVar2,0);
  if (param_3 != 0) {
    uVar1 = mso_return_zero_stub_10435066(param_1,param_3);
    write_field_at_offset_four_1043554e(iVar2,uVar1);
  }
  return 1;
}
