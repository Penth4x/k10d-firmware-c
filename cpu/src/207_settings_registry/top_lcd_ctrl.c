#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_svc_channel.h"
#include "cpucom_pkt_x.h"
#include "cpucom_status_ctx.h"
#include "top_lcd_ctrl.h"

/* @k10d cls_105b6d94_new @ 0x104a9cc6
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105b6d94; returns param_1)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6d94 (vtable 0x105b6d94, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105b6d94; returns param_1
 * @end */
uint32_t * top_lcd_ctrl_new(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x4c), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    cls_1059e458_new((cls_1059e458 *)(param_1 + 1));
    cls_1059e478_new(param_1 + 2);
    cls_105a2a8c_new((cls_105a2a8c *)(param_1 + 3));
    *param_1 = 0x105b6d94/*ROM*/;
    param_1[1] = 0x105b6ddc/*ROM*/;
    param_1[2] = 0x105b6dfc/*ROM*/;
    param_1[4] = 0x105b6e14/*ROM*/;
    param_1[5] = 0;
    *(uint8_t *)(param_1 + 6) = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[0xf] = 0;
    param_1[0x12] = 0;
    iVar1 = 0;
    iVar2 = 1;
    do {
      *(uint8_t *)((int)param_1 + iVar1 + 0x34) = 0;
      *(uint8_t *)((int)param_1 + iVar1 + 0x35) = 0;
      *(uint8_t *)((int)param_1 + iVar1 + 0x36) = 0;
      *(uint8_t *)((int)param_1 + iVar1 + 0x37) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 4;
    } while (-1 < iVar2);
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
  }
  return param_1;
}

/* @k10d cls_105b6d94_delete @ 0x104a9da0
 * name: verified (structural evidence: stores vtable 0x105b6d94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6d94 (vtable 0x105b6d94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6d94 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void top_lcd_ctrl_delete(cls_105b6d94 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6d94 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b6d94/*ROM*/);
    param_1->field_0x4 = 0x105b6ddc/*ROM*/;
    param_1->field_0x8 = 0x105b6dfc/*ROM*/;
    param_1->field_0x10 = 0x105b6e14/*ROM*/;
    cls_105a2a8c_delete(&param_1->field_0xc,0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_owned_10428142(&param_1->base_1059e458,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_context @ 0x104a9e1e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Copies pointers from a context object into the target object and calls initialization
 *   routines on them.
 * summary:
 *   Retrieves a context pointer via cpucom_channel_mgr_get_instance and extracts two
 *   sub-objects from offsets 0x1c and 0x20. It stores these into the target object
 *   (param_1) at corresponding offsets and invokes cpucom_listener_alloc_slot and
 *   cpucom_status_alloc_listener_slot with specific flags (0, 1, and 0x15) to configure
 *   them. Finally, it calls create_kernel_object on a sub-structure at offset 0xc of the
 *   target.
 * @end */
uint32_t top_lcd_ctrl_init(cls_105b6d94 *param_1)

{
  int iVar1;
  void *pvVar2;
  uint32_t *puVar3;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  pvVar2 = *(void **)(iVar1 + 0x20);
  puVar3 = &param_1->field_0x4;
  param_1->field_0x1c = (uintptr_t)(pvVar2);
  cpucom_listener_alloc_slot((CpucomCtrlChannel *)(uintptr_t)((void *)(pvVar2)), (int)(0),(uint32_t)(puVar3));
  cpucom_listener_alloc_slot((CpucomCtrlChannel *)(uintptr_t)((void *)(param_1->field_0x1c)), (int)(1),(uint32_t)(puVar3));
  pvVar2 = *(void **)(iVar1 + 0x1c);
  param_1->field_0x20 = (uintptr_t)(pvVar2);
  cpucom_status_alloc_listener_slot((CpucomStatusChannel *)(uintptr_t)((void *)(pvVar2)),(int)(0x15),(uint32_t)(puVar3));
  create_kernel_object(&param_1->field_0xc);
  return 1;
}

/* @k10d return_true_constant_104a9e7e @ 0x104a9e7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t top_lcd_ctrl_is_ready(void)

{
  return 1;
}

/* @k10d empty_stub_104a9e82 @ 0x104a9e82
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 207_settings_registry (address-natural: after return_true_constant_104a9e7e 0x104a9e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t top_lcd_ctrl_shutdown(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_104a9e84 @ 0x104a9e84
 * unit: 207_settings_registry (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t top_lcd_ctrl_on_event_noop(void)

{
  return 1;
}

/* @k10d dispatch_event_to_object_slots @ 0x104a9e88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t top_lcd_ctrl_on_cpucom_event(cls_105b6d94 *param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  cls_105a7014 cStack_14;
  
  if (param_2 == 0xb0001) {
    empty_stub_function_103b76f0(0);
    empty_noop_stub_103b76f2(0);
    piVar1 = (int *)(param_1->field_0x24);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0001,param_3);
    }
  }
  else if (param_2 == 0xb0002) {
    empty_stub_function_103b76f0(0);
    empty_noop_stub_103b76f2(0);
    piVar1 = (int *)(param_1->field_0x28);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0002,param_3);
    }
  }
  else if (param_2 == 0xa0014) {
    cpucom_pkt_x_new((CpucomPktX *)(uintptr_t)(&cStack_14));
    cpucom_status_get_pkt_x((CpucomStatusChannel *)(uintptr_t)((int)param_1->field_0x20),&cStack_14);
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 0);
    param_1->field_0x3c = uVar2;
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 2);
    param_1->field_0x40 = uVar2;
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 1);
    param_1->field_0x44 = uVar2;
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 3);
    param_1->field_0x48 = uVar2;
    piVar1 = (int *)(param_1->field_0x30);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0004,0);
    }
    cpucom_pkt_x_delete((CpucomPktX *)(uintptr_t)(&cStack_14), 2);
  }
  return 1;
}

/* @k10d return_0_stub_104a9fba @ 0x104a9fba
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 207_settings_registry (address-natural: after dispatch_event_to_object_slots 0x104a9e88)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t top_lcd_ctrl_on_reply_noop(void)

{
  return 0;
}

/* @k10d write_field_at_offset_104a9fbe @ 0x104a9fbe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t top_lcd_ctrl_set_listener(void *param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)((int)param_1 + param_2 * 4 + 0x24) = param_3;
  return 1;
}

/* @k10d finalize_object_with_count @ 0x104a9fdc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a sub-structure based on a count field, then clears a trailing byte.
 * summary:
 *   Checks the integer at offset 0x14 of the object passed in param_1. If it is less than
 *   1, it calls check_kernel_object_id_valid with the pointer at offset 0xc; otherwise, it
 *   calls check_heap_alloc_success with that pointer and the count value. Finally, it
 *   writes 0 to the byte at offset 0x18. The specific roles of the callees and the object
 *   structure are not determinable from the provided information.
 * @end */
void top_lcd_ctrl_start_timer(int param_1)

{
  if (*(int *)(param_1 + 0x14) < 1) {
    check_kernel_object_id_valid((int *)(param_1 + 0xc));
  }
  else {
    check_heap_alloc_success((int *)(param_1 + 0xc),*(int *)(param_1 + 0x14));
  }
  *(uint8_t *)(param_1 + 0x18) = 0;
  return;
}

/* @k10d call_helper_with_offset_pointer_104aa00e @ 0x104aa00e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Passes a pointer offset by 0xc from the input argument to a single helper function.
 * summary:
 *   The function takes a single integer parameter, adds 0xc to it, and passes the result to
 *   check_kernel_object_id_valid. It acts as a thin wrapper or thunk that adjusts the
 *   pointer before delegating to the callee. No other operations or side effects are
 *   visible in this function itself.
 * @end */
void top_lcd_ctrl_stop_timer(int param_1)

{
  check_kernel_object_id_valid((int *)(param_1 + 0xc));
  return;
}

/* @k10d FUN_104aa01e @ 0x104aa01e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 207_settings_registry (address-natural: after call_helper_with_offset_pointer_104aa00e 0x104aa00e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void top_lcd_ctrl_set_timer_ms(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  return;
}

/* @k10d get_flag_if_count_positive @ 0x104aa024
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint8_t top_lcd_ctrl_is_timer_expired(int param_1)

{
  uint8_t uVar1;
  
  if (*(int *)(param_1 + 0x14) < 1) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint8_t *)(param_1 + 0x18);
  }
  return uVar1;
}

/* @k10d call_two_helpers_with_flag @ 0x104aa036
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing a boolean derived from param_3 to the second.
 * summary:
 *   The function first calls call_helper_with_constant_three_104aa08c with param_1 and
 *   param_2. It then obtains a pointer from cpucom_channel_mgr_get_instance and calls
 *   cpucom_status_ctx_set_field with the value at offset 8 of that pointer, the constant 10,
 *   and a boolean indicating whether param_3 is non-zero. No direct memory writes or
 *   complex logic are visible in this function itself.
 * @end */
void top_lcd_ctrl_set_backlight(uint32_t param_1,uint8_t param_2,int param_3)

{
  int iVar1;
  
  top_lcd_ctrl_set_mode_flag(param_1,param_2);
  iVar1 = cpucom_channel_mgr_get_instance();
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 8))), 10,param_3 != 0);
  return;
}

/* @k10d call_helper_with_constant_three_104aa08c @ 0x104aa08c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls set_bitfield_in_table_entry with param_1, the constant 3, and param_2.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   set_bitfield_in_table_entry, inserting the constant value 3 as the second parameter. It
 *   has no other logic or side effects. The specific role of set_bitfield_in_table_entry is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */
void top_lcd_ctrl_set_mode_flag(uint32_t param_1,uint8_t param_2)

{
  top_lcd_ctrl_set_bitfield(param_1,3,param_2);
  return;
}

/* @k10d call_subroutine_with_arg3 @ 0x104aa09a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls extract_bitfield_from_table with param_1 and constant 3, returning its result.
 * summary:
 *   This is a thin wrapper that forwards its single argument to extract_bitfield_from_table
 *   along with the constant 3. The return value of the callee is passed directly back to
 *   the caller. No other side effects or state modifications are visible in this function.
 * @end */
uint32_t top_lcd_ctrl_get_mode_flag(uint32_t param_1)

{
  uint32_t uVar1;
  
  uVar1 = top_lcd_ctrl_get_bitfield(param_1,3);
  return uVar1;
}

/* @k10d write_three_values_to_target_104aa0a4 @ 0x104aa0a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Writes three parameters to a target object via a helper function with indices 0, 1, and
 *   2.
 * summary:
 *   The function calls set_bitfield_in_table_entry three times, passing param_1 as the
 *   first argument and param_2, param_3, and param_4 as the third argument, with the second
 *   argument being 0, 1, and 2 respectively. This pattern suggests it is setting three
 *   distinct fields or values within a structure or object identified by param_1. The
 *   specific role of the target object is not determinable from the pseudocode alone.
 * @end */
void top_lcd_ctrl_set_header_fields(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  top_lcd_ctrl_set_bitfield(param_1,0,param_2);
  top_lcd_ctrl_set_bitfield(param_1,1,param_3);
  top_lcd_ctrl_set_bitfield(param_1,2,param_4);
  return;
}

/* @k10d set_two_bit_flags @ 0x104aa0cc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Sets two distinct bit positions (4 and 5) in a target object based on a 3-state input
 *   parameter.
 * summary:
 *   The function takes a pointer (param_1) and a state value (param_2). It calls
 *   set_bitfield_in_table_entry twice: first to set bit 5 (index 5) to 1 or 0 depending on
 *   whether param_2 is 1, 2, or 3, and second to set bit 4 (index 4) to 1 or 0 based on the
 *   same condition. The specific mapping is: param_2==1 sets bit5=1, bit4=0; param_2==2
 *   sets bit5=0, bit4=1; param_2==3 sets bit5=1, bit4=1; otherwise both are 0. The role of
 *   the target object and the specific hardware or logical meaning of these bits is not
 *   determinable from the provided pseudocode and unknown callee.
 * @end */
void top_lcd_ctrl_set_icon_pair(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 1) {
    top_lcd_ctrl_set_bitfield(param_1,5,1);
    uVar1 = 0;
  }
  else if (param_2 == 2) {
    top_lcd_ctrl_set_bitfield(param_1,5,0);
    uVar1 = 1;
  }
  else if (param_2 == 3) {
    top_lcd_ctrl_set_bitfield(param_1,5,1);
    uVar1 = 1;
  }
  else {
    top_lcd_ctrl_set_bitfield(param_1,5,0);
    uVar1 = 0;
  }
  top_lcd_ctrl_set_bitfield(param_1,4,uVar1);
  return;
}

/* @k10d write_two_words_to_channel @ 0x104aa11a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
void top_lcd_ctrl_set_numeric_pair(uint32_t param_1,uint param_2,uint param_3)

{
  top_lcd_ctrl_set_bitfield(param_1,6,(int)param_2 >> 8 & 0xff);
  top_lcd_ctrl_set_bitfield(param_1,7,param_2 & 0xff);
  top_lcd_ctrl_set_bitfield(param_1,8,(int)param_3 >> 8 & 0xff);
  top_lcd_ctrl_set_bitfield(param_1,9,param_3 & 0xff);
  return;
}

/* @k10d read_two_16bit_values @ 0x104aa154
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two 16-bit big-endian values from an object at indices 6-7 and 8-9 into output
 *   pointers.
 * summary:
 *   Calls extract_bitfield_from_table four times with indices 6, 7, 8, and 9 to retrieve
 *   8-bit values. Combines the first pair into a 16-bit big-endian value stored in *param_2
 *   and the second pair into *param_3. The callee extract_bitfield_from_table is not named,
 *   so the specific data source is unknown.
 * @end */
void top_lcd_ctrl_get_numeric_pair(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = top_lcd_ctrl_get_bitfield(param_1,6);
  uVar2 = top_lcd_ctrl_get_bitfield(param_1,7);
  *param_2 = sVar1 << 8 | uVar2;
  sVar1 = top_lcd_ctrl_get_bitfield(param_1,8);
  uVar2 = top_lcd_ctrl_get_bitfield(param_1,9);
  *param_3 = sVar1 << 8 | uVar2;
  return;
}

/* @k10d forward_three_struct_fields @ 0x104aa18e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Passes three fields from a struct to a helper function.
 * summary:
 *   The function reads a pointer from offset 0x1c of the input struct and passes it along
 *   with pointers to offsets 8 and 0x34 to cpucom_ctrl_cmd_0x70. It acts as a
 *   thin wrapper that forwards specific struct members to a callee. No other side effects
 *   or global state modifications are visible in the pseudocode.
 * @end */
void top_lcd_ctrl_flush(int param_1)

{
  cpucom_ctrl_cmd_0x70((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), (char *)(param_1 + 8),(uint32_t)(param_1 + 0x34));
  return;
}

/* @k10d FUN_104aa1aa @ 0x104aa1aa
 * unit: 207_settings_registry (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t top_lcd_ctrl_get_pkt_x_field0(int param_1)

{
  return *(uint32_t *)(param_1 + 0x3c);
}

/* @k10d FUN_104aa1b0 @ 0x104aa1b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 207_settings_registry (address-natural: after FUN_104aa1aa 0x104aa1aa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t top_lcd_ctrl_get_pkt_x_flags(int param_1)

{
  uint32_t uVar1;
  
  if ((*(int *)(param_1 + 0x40) < 1) || (*(int *)(param_1 + 0x44) < 1)) {
    if (*(int *)(param_1 + 0x40) < 1) {
      uVar1 = 2;
      if (*(int *)(param_1 + 0x44) < 1) {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}

/* @k10d FUN_104aa1ee @ 0x104aa1ee
 * unit: 207_settings_registry (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t top_lcd_ctrl_get_pkt_x_field3(int param_1)

{
  return *(uint32_t *)(param_1 + 0x48);
}

/* @k10d set_flag_and_invoke_virtual_slot_104aa1f4 @ 0x104aa1f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
void top_lcd_ctrl_on_timer(cls_105b6d94 *param_1)

{
  int *piVar1;
  
  param_1->field_0x18 = 1;
  piVar1 = (int *)(param_1->field_0x2c);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0003,0);
  }
  return;
}

/* @k10d set_bitfield_in_table_entry @ 0x104aa224
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
void top_lcd_ctrl_set_bitfield(int param_1,int param_2,int param_3)

{
  param_2 = param_2 * 8;
  *(byte *)(*(int *)(DAT_105b6d44/*ROM*/ + param_2) + param_1 + 0x34) =
       *(byte *)(*(int *)(DAT_105b6d44/*ROM*/ + param_2) + param_1 + 0x34) &
       (DAT_105b6d48[param_2] ^ 0xff) |
       (byte)(param_3 << (DAT_105b6d49[param_2] & 0xf)) & DAT_105b6d48[param_2];
  return;
}

/* @k10d extract_bitfield_from_table @ 0x104aa252
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
int top_lcd_ctrl_get_bitfield(int param_1,int param_2)

{
  param_2 = param_2 * 8;
  return (int)(uint)(*(byte *)(param_1 + 0x34 + *(int *)(DAT_105b6d44/*ROM*/ + param_2)) &
                    DAT_105b6d48[param_2]) >> (DAT_105b6d49[param_2] & 0x1f);
}
