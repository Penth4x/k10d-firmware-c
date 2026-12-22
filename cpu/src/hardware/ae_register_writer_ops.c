/* AeRegisterWriterOps (55 flat C AE register writer helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "ae_param_mgr.h"
#include "mode_state_ctrl_107.h"
#include "ae_metering_sensor_ops.h"
#include "display_channel_manager.h"
#include "syscall_traps.h"
#include "ae_register_writer_ops.h"
#include "ae_ev_offset_control_ops.h"
#include "ae_metering_pipe_ops.h"

/* @k10d FUN_10514cd4 @ 0x10514cd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_dispatch_event_queue_items 0x105143f8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void arw_FUN_10514cd4(void)

{
  __trap_terminate_task_by_id_100108f0(0xf);
  return;
}

/* @k10d FUN_10514e52 @ 0x10514e52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_process_entry_list_until_sentinel 0x10514de8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void arw_FUN_10514e52(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x2b8) = param_2;
  return;
}

/* @k10d FUN_10514e9c @ 0x10514e9c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_FUN_10514e52 0x10514e52)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t arw_FUN_10514e9c(int param_1)

{
  uint32_t uVar1;
  
  if (*(char *)(param_1 + 0x2c0) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 700);
  }
  return uVar1;
}

/* @k10d ae_reg_writer_a @ 0x105157f8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_ae_register_command)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Constructs and dispatches an AE register command packet to the image processor.
 * summary:
 *   The function prepares a command structure at param_2, setting the command ID to
 *   0xa00005 or 0xa00009 based on a flag at offset 0x2f. It calculates a data pointer using
 *   a table at offset 0x20 and an index at 0x24, and invokes a virtual method on an object
 *   at offset 0x8d4 to process the data. Finally, it calls rtos_msg_task_send to transmit
 *   the command.
 * @end */
#include "rtos_msg_task.h"

/* AE module register-command writer: reads AE-RAM A (state+0xb0), param table
   [ae_mod+0x20]+0xa0+2i, emits cmd 0xa00005 via 0x10459abe. [ae_mod+0x8d4]=composite state ptr. */

void arw_ae_reg_writer_a(int param_1,void *param_2)

{
  uint32_t uVar1;
  
  if (*(char *)((int)param_2 + 0x2f) == '\0') {
    *(uint32_t *)((int)param_2 + 0x10) = 0xa00009;
    *(int *)((int)param_2 + 8) = param_1 + 4;
    uVar1 = 0;
  }
  else {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[22].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[22].adj + (int)param_2,
               *(uint16_t *)
                (*(int *)((int)param_2 + 0x24) * 2 + *(int *)((int)param_2 + 0x20) + 0xa0));
    *(uint32_t *)((int)param_2 + 0x10) = 0xa00005;
    *(int *)((int)param_2 + 8) = param_1 + 4;
    uVar1 = *(uint32_t *)((int)param_2 + 0x7f0);
  }
  *(uint32_t *)((int)param_2 + 0xc) = uVar1;
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x48) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d ae_reg_writer_b @ 0x1051587e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_virtual_command_and_update_state)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object pointer and updates several fields in the target
 *   structure.
 * summary:
 *   The function performs a virtual call using a vtable pointer at offset 0x8d4 of param_2,
 *   passing a computed address as the second argument. It then writes specific constants
 *   and values to offsets 0x10, 0x8, 0xc, and 0x14 of param_2. Finally, it calls
 *   rtos_msg_task_send with a value derived from param_1.
 * @end */
#include "rtos_msg_task.h"

/* AE register writer for AE-RAM B slot (state+0xb8), cmd field 0x7f4. */

void arw_ae_reg_writer_b(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[23].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[23].adj + (int)param_2,
             *(uint16_t *)
              (*(int *)((int)param_2 + 0x24) * 2 + *(int *)((int)param_2 + 0x20) + 0xa0));
  *(uint32_t *)((int)param_2 + 0x10) = 0xa00005;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x7f4);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x48) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d build_feature_flag_mask @ 0x10515532
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Constructs a 32-bit flag mask from a data structure and stores it in a parameter-
 *   dependent offset.
 * summary:
 *   The function calls several unknown helpers (eventflag_clr_flg, rtos_msg_task_send,
 *   eventflag_wai_flg) on a pointer derived from param_1. It then invokes a function at
 *   0x10507948 and check_struct_has_nonzero_bytes to retrieve a pointer to a byte array. It
 *   inspects specific bytes of this array to set bits 24-31 of a local mask variable.
 *   Finally, it stores this mask at param_1 + 0x33c or param_1 + 0x340 depending on
 *   param_2, and calls a virtual method on a local object.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint arw_build_feature_flag_mask(int param_1,int param_2)

{
  struct {
    int iStack_1c;
    int iStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  int iVar1;
  int iVar2;
  uint32_t *puVar3;
  uint uVar4;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  _cfg_1c.uStack_14 = 0x800004;
  _cfg_1c.iStack_1c = param_1 + 4;
  puVar3 = (uint32_t *)(param_1 + 0x34c);
  _cfg_1c.uStack_10 = 0;
  _cfg_1c.iStack_18 = param_2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x40);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), &_cfg_1c.iStack_1c, 0x2);
  uVar4 = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x40, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x40);
  iVar1 = FUN_10507948((int)(*(uint32_t *)(param_1 + 0x44)), (int)(param_2));
  if ((iVar1 != 0) && (iVar2 = check_struct_has_nonzero_bytes(iVar1), iVar2 != 0)) {
    if (*(char *)(iVar1 + 1) == '\0') {
      uVar4 = 0x1000000;
    }
    if (*(char *)(iVar1 + 3) == '\0') {
      uVar4 = uVar4 | 0x2000000;
    }
    if (*(char *)(iVar1 + 5) == '\0') {
      uVar4 = uVar4 | 0x4000000;
    }
    if (*(char *)(iVar1 + 6) == '\x01') {
      uVar4 = uVar4 | 0x8000000;
    }
    if (*(char *)(iVar1 + 7) == '\x01') {
      uVar4 = uVar4 | 0x10000000/*ROM*/;
    }
    if (*(char *)(iVar1 + 0x10) == '\x01') {
      uVar4 = uVar4 | 0x20000000;
    }
    if (*(char *)(iVar1 + 0x11) == '\x01') {
      uVar4 = uVar4 | 0x40000000;
    }
    if (*(char *)(iVar1 + 4) == '\x01') {
      uVar4 = uVar4 | 0x80000000/*SDRAM*/;
    }
  }
  if (param_2 == 0) {
    *(uint *)(param_1 + 0x33c) = uVar4;
  }
  else {
    *(uint *)(param_1 + 0x340) = uVar4;
  }
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return uVar4;
}

/* @k10d call_helper_with_constant_0x17 @ 0x10514034
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from get_or_init_singleton_object_1051d40e and passes it to
 *   update_camera_state_flags with arguments 0x17 and 0.
 * summary:
 *   The function calls get_or_init_singleton_object_1051d40e to obtain a void pointer. It
 *   then calls update_camera_state_flags, passing the retrieved pointer as the first
 *   argument, the constant 0x17 as the second, and 0 as the third. It returns the integer
 *   1. The specific roles of the callees and the meaning of the constant 0x17 are not
 *   determinable from the provided information.
 * @end */

uint32_t arw_call_helper_with_constant_0x17(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x17,0);
  return 1;
}

/* @k10d call_subroutine_on_field_0x44 @ 0x1051567e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x44 of the object pointed to by param_1 to
 *   check_aperture_blade_state.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0x44 and passes that 32-bit
 *   value as the sole argument to check_aperture_blade_state. No other operations, side
 *   effects, or flags are visible. The role of the field and the callee is unknown, so no
 *   camera-specific term is applied.
 * @end */

void arw_call_subroutine_on_field_0x44(int param_1)

{
  check_aperture_blade_state(*(uint32_t *)(param_1 + 0x44));
  return;
}

/* @k10d call_subroutine_with_offset_10515fa6 @ 0x10515fa6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument offset by 0x178 and the second argument
 *   unchanged.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   remove_entry_from_array_105169e8. It adds 0x178 to the first parameter before passing
 *   it, suggesting it is operating on a specific field within a larger structure pointed to
 *   by param_1. No other side effects or global state modifications are visible in the
 *   pseudocode.
 * @end */

void arw_call_subroutine_with_offset_10515fa6(int param_1,int param_2)

{
  remove_entry_from_array_105169e8(param_1 + 0x178,param_2);
  return;
}

/* @k10d call_two_helpers_on_object_10514cfa @ 0x10514cfa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using a field at offset 0x58 and the object pointer
 *   itself.
 * summary:
 *   The function takes an object pointer in param_1. It reads the integer at offset 0x58
 *   and passes it as the first argument to link_object_into_list_1051332e, along with the
 *   value in r5. It then calls arw_set_flag_at_offset_0x34c with the original object pointer.
 *   The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a sequence of two calls on an object structure.
 * @end */

void arw_call_two_helpers_on_object_10514cfa(int param_1,int r5_in)

{
  
  capture_ring_pool_mark_ready((CaptureRingPool *)(uintptr_t)(*(int *)(param_1 + 0x58)), (void *)(uintptr_t)r5_in);
  arw_set_flag_at_offset_0x34c(param_1);
  return;
}

/* @k10d check_and_dispatch_event_10515eac @ 0x10515eac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Conditionally calls a handler with ID 0x17 if a flag is set and two shorts differ, then
 *   always calls a second handler.
 * summary:
 *   The function checks a byte at offset 0x2c and compares two shorts at offsets 0x678 and
 *   0x67a in the param_2 structure. If the byte is non-zero and the shorts differ, it calls
 *   find_index_in_ushort_array with param_2 and the constant 0x17. It then unconditionally
 *   calls arw_call_two_helpers_on_object_10514cfa with param_1. The specific roles of the
 *   callees and the structure fields are not known from the provided context.
 * @end */

void arw_check_and_dispatch_event_10515eac(int param_1,void *param_2)

{
  if ((*(char *)((int)param_2 + 0x2c) != '\0') &&
     (*(short *)((int)param_2 + 0x678) != *(short *)((int)param_2 + 0x67a))) {
    find_index_in_ushort_array(param_2,0x17);
  }
  arw_call_two_helpers_on_object_10514cfa(param_1,(int)param_2);
  return;
}

/* @k10d check_flag_and_call_helper_10515bb2 @ 0x10515bb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */

bool arw_check_flag_and_call_helper_10515bb2(int param_1,void *param_2)

{
  bool bVar1;
  
  bVar1 = *(char *)((int)param_2 + 0x30) != '\0';
  if (bVar1) {
    arw_call_two_helpers_on_object_10514cfa(param_1,(int)param_2);
  }
  return bVar1;
}

/* @k10d check_mode_flag_or_byte @ 0x10514d16
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a callee on a struct field is non-zero or a specific byte is zero, else 0.
 * summary:
 *   Reads the 4-byte value at offset 0x58 of the input object and passes it to
 *   count_active_entries_in_seven_slots_105136e0. If the callee returns non-zero, or if the
 *   byte at offset 0x29f is zero, the function returns 1. Otherwise it returns 0. The
 *   specific meaning of the fields and the callee is unknown.
 * @end */

uint32_t arw_check_mode_flag_or_byte(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)));
  if ((iVar1 != 0) || (uVar2 = 0, *(char *)(param_1 + 0x29f) == '\0')) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d dispatch_event_by_id_10514056 @ 0x10514056
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */
#include "rtos_event_flag.h"
#include "rtos_mutex.h"

/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

uint32_t arw_dispatch_event_by_id_10514056(cls_105d624c *param_1,int param_2,int *param_3)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)&param_1->field_0x344);
  if (param_2 != 0xa00004) {
    if (param_2 < 0xa00005) {
      if (param_2 == 0x700004) goto code_r0x105143aa;
      if (param_2 < 0x700005) {
        if (param_2 == 0x600001) {
          (((vtbl_entry*)(param_3[0x235]))[26].fn)
                    ((int)((vtbl_entry*)(param_3[0x235]))[26].adj + (int)param_3);
        }
        else if (param_2 < 0x600002) {
          if (param_2 == 1) {
            (((vtbl_entry*)(param_3[0x235]))[39].fn)
                      ((int)((vtbl_entry*)(param_3[0x235]))[39].adj + (int)param_3);
          }
          else if ((param_2 != 2) && (param_2 != 3)) goto code_r0x105143aa;
        }
        else {
          if (((param_2 == 0x600002) || (param_2 == 0x600003)) || (param_2 != 0x700003))
          goto code_r0x105143aa;
          if (*(char *)(param_3[0x1ff] + 0x20) != '\0') {
            iVar1 = *(int *)*param_3;
            (((vtbl_entry*)(iVar1))[2].fn)(*param_3 + (int)((vtbl_entry*)(iVar1))[2].adj,0xf00004,param_3);
          }
        }
      }
      else {
        if (param_2 == 0x800003) {
          accumulate_lens_data_values((int)(param_1),(int)(0));
          rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x34c), 0x20);
          goto code_r0x105143aa;
code_r0x10514390:
          rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x34c), 0x40);
          goto code_r0x105143aa;
        }
        if (param_2 < 0x800004) {
          if (param_2 == 0x700005) goto code_r0x105143aa;
          if (param_2 == 0x800001) {
            (((vtbl_entry*)(param_3[0x235]))[34].fn)
                      ((int)((vtbl_entry*)(param_3[0x235]))[34].adj + (int)param_3);
            (((vtbl_entry*)(param_3[0x235]))[36].fn)
                      ((int)((vtbl_entry*)(param_3[0x235]))[36].adj + (int)param_3);
            if (*(char *)(param_3 + 0x1a9) != '\0') {
              build_status_bitmask_and_notify((int)(param_1),(int *)(*param_3),(int)(0));
            }
            if (*(char *)((int)param_3 + 0x6a5) != '\0') {
              build_status_bitmask_and_notify((int)(param_1),(int *)(*param_3),(int)(1));
            }
          }
          else if (param_2 != 0x800002) goto code_r0x105143aa;
        }
        else {
          if (param_2 == 0x800004) goto code_r0x10514390;
          if (((param_2 != 0xa00001) && (param_2 != 0xa00002)) && (param_2 != 0xa00003))
          goto code_r0x105143aa;
        }
      }
    }
    else {
      if (param_2 == 0xc00005) goto code_r0x105143aa;
      if (param_2 < 0xc00006) {
        if (param_2 != 0xa00008) {
          if (param_2 < 0xa00009) {
            if (((param_2 != 0xa00005) && (param_2 != 0xa00006)) && (param_2 != 0xa00007))
            goto code_r0x105143aa;
          }
          else if ((param_2 != 0xa00009) && (param_2 != 0xa0000a)) {
            if (param_2 != 0xc00003) goto code_r0x105143aa;
            (((vtbl_entry*)(param_3[0x235]))[31].fn)
                      ((int)((vtbl_entry*)(param_3[0x235]))[31].adj + (int)param_3);
          }
        }
      }
      else if (param_2 != 0x10f0002) {
        if (param_2 < 0x10f0003) {
          if ((param_2 == 0xc00008) || ((param_2 != 0x10e0001 && (param_2 != 0x10f0001))))
          goto code_r0x105143aa;
        }
        else if ((((param_2 != 0x10f0003) && (param_2 != 0x1100001)) && (param_2 != 0x1130001)) &&
                (param_2 != 0x1180001)) goto code_r0x105143aa;
      }
    }
  }
  arw_call_two_helpers_on_object_10514cfa((int)param_1,(int)param_3);
code_r0x105143aa:
  rtos_mutex_unlock((RtosMutex *)(void *)&param_1->field_0x344);
  return 0;
}

/* @k10d dispatch_event_or_fallback @ 0x10515e4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */

void arw_dispatch_event_or_fallback(int param_1,int *param_2)

{
  int iVar1;
  
  if (((*(char *)((int)param_2 + 0x2d) == '\0') ||
      (*(short *)(param_2 + 0x1a4) == *(short *)((int)param_2 + 0x692))) ||
     (iVar1 = find_index_in_ushort_array(param_2,0x15), iVar1 == 0)) {
    arw_call_two_helpers_on_object_10514cfa(param_1,(int)param_2);
  }
  else {
    iVar1 = *(int *)*param_2;
    (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,0xf00005,param_2);
  }
  return;
}

/* @k10d dispatch_event_queue_items @ 0x105143f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "rtos_cyclic.h"

/* WARNING: Instruction at (ram,0x10514782) overlaps instruction at (ram,0x10514780)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

void arw_dispatch_event_queue_items(cls_105d624c *param_1)

{
  short sVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  void *pvVar5;
  int iVar6;
  bool bVar8;
  bool bVar9;
  int *piVar7;
  uint32_t *puVar10;
  int iVar11;
  int *piVar12;
  uint32_t uVar13;
  int iVar14;
  uint uStack_34;
  uint uStack_28;
  int iStack_18;
  uint uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x34c), 0x8);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(&param_1->field_0x34c), 0x10, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  invoke_dual_object_slot2((int)(param_1),(uint32_t)(0xf00001),(uint32_t)(0));
  do {
    while( true ) {
      puVar10 = &param_1->field_0x34c;
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 3, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), uStack_c & 3);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 8, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
      rtos_mutex_lock((RtosMutex *)(void *)&param_1->field_0x344);
      iVar4 = 7;
      iVar14 = 0;
      do {
        *(uint32_t *)((int)&param_1->field_0x1f8 + iVar14) = 0;
        *(uint32_t *)((int)&param_1->field_0x1fc + iVar14) = 0;
        *(uint32_t *)((int)&param_1->field_0x200 + iVar14) = 0;
        *(uint32_t *)((int)&param_1->field_0x204 + iVar14) = 0;
        *(uint32_t *)((int)&param_1->field_0x208 + iVar14) = 0;
        iVar4 = iVar4 + -1;
        iVar14 = iVar14 + 0x14;
      } while (-1 < iVar4);
      uStack_34 = capture_ring_pool_claim_ready((CaptureRingPool *)(uintptr_t)(param_1->field_0x58), (void **)(&param_1->field_0x1f8), 0x28);
      uVar13 = *(uint32_t *)(param_1->field_0x58 + 0x161c8);
      iVar4 = (int)(uintptr_t)capture_ring_pool_find_first_in_flight((CaptureRingPool *)(uintptr_t)param_1->field_0x58);
      rtos_mutex_unlock((RtosMutex *)(void *)&param_1->field_0x344);
      if ((uStack_34 != 0) && (param_1->field_0x29f != '\0')) {
        param_1->field_0x29f = '\0';
        pvVar5 = (void *)get_or_init_singleton_object_1051d40e();
        update_camera_state_flags(pvVar5,0x17,1);
        invoke_dual_object_slot2((int)(param_1),(uint32_t)(0xf00002),(uint32_t)(0));
        rtos_cyclic_start((RtosCyclic *)(&param_1->field_0x28),0);
      }
      iVar14 = read_first_byte_10516be8(&param_1->field_0x2b8);
      if (iVar14 != 0) {
        update_object_link_and_flags((int)(param_1),(int)(uVar13));
      }
      if (param_1->field_0x355 == '\0') break;
      process_event_queue_and_check_status((int)(param_1),(int)(uStack_34));
    }
    if (0 < (int)uStack_34) {
      iVar14 = 0;
      do {
        iVar11 = *(int *)((int)&param_1->field_0x1f8 + iVar14);
        if (iVar11 == 0) break;
        sVar1 = *(short *)(*(int *)(iVar11 + 0x20) + *(int *)(iVar11 + 0x24) * 2);
        while (sVar1 == 1) {
          iVar6 = read_first_byte_10516be8(&param_1->field_0x2b8);
          if (((iVar6 == 0) || (iVar6 = get_field_at_offset_four_10516bec((int)&param_1->field_0x2b8), iVar6 != iVar11))
             || (iVar11 == 0)) {
            arw_release_buffer_slot_by_index((int)param_1,iVar11,
                         (uint)*(ushort *)
                                (*(int *)(iVar11 + 0x20) + 0xa0 + *(int *)(iVar11 + 0x24) * 2));
          }
          else {
            iVar6 = *(int *)(iVar11 + 0x24) * 2;
            uVar2 = (uint)*(ushort *)(*(int *)(iVar11 + 0x20) + 0xa0 + iVar6);
            if (((uVar2 == 4) || (*(short *)(*(int *)(iVar11 + 0x20) + 0xa0 + iVar6) == 5)) ||
               (uVar2 == 9)) {
              arw_release_buffer_slot_by_index((int)param_1,iVar11,uVar2);
            }
            else {
              call_subroutine_on_offset_field_1051654c((int)(param_1),(uint32_t)(uVar2));
            }
          }
          iVar6 = *(int *)(iVar11 + 0x24) + 1;
          *(int *)(iVar11 + 0x24) = iVar6;
          sVar1 = *(short *)(*(int *)(iVar11 + 0x20) + iVar6 * 2);
        }
        iVar14 = iVar14 + 4;
      } while (iVar14 < (int)(uStack_34 << 2));
    }
    if (*(short *)(*(int *)(iVar4 + 0x20) + 0x140) == 2) {
      if (0 < (int)uStack_34) {
        iVar14 = 0;
        uStack_28 = uStack_34;
        do {
          iVar11 = *(int *)((int)&param_1->field_0x1f8 + iVar14);
          if (iVar4 != iVar11) {
            capture_ring_pool_mark_ready((CaptureRingPool *)(uintptr_t)param_1->field_0x58, (void *)(uintptr_t)iVar11);
          }
          iVar14 = iVar14 + 4;
          uVar2 = uStack_28 - 1;
          bVar9 = 0 < (int)uStack_28;
          uStack_28 = uVar2;
        } while (bVar9 && uVar2 != 0);
      }
      uStack_34 = (uint)(iVar4 == (int)param_1->field_0x1f8);
    }
    if (0 < (int)uStack_34) {
      iStack_18 = 0;
      do {
        piVar12 = *(int **)((int)&param_1->field_0x1f8 + iStack_18);
        if (piVar12 == (int *)0x0) break;
        iStack_18 = iStack_18 + 4;
        if (param_1->field_0x70 == '\0') {
LAB_105146f6:
          bVar9 = false;
          sVar1 = *(short *)(piVar12[8] + piVar12[9] * 2);
          while (sVar1 == 2) {
            bVar8 = dispatch_three_param_via_vtable((int)param_1,piVar12,
                                 (uint)*(ushort *)(piVar12[8] + 0xa0 + piVar12[9] * 2));
            if (!bVar8) {
              bVar9 = true;
              break;
            }
            iVar4 = piVar12[9];
            piVar12[9] = iVar4 + 1;
            sVar1 = *(short *)(piVar12[8] + (iVar4 + 1) * 2);
          }
          if (bVar9) goto LAB_1051474a;
          bVar9 = false;
          sVar1 = *(short *)(piVar12[8] + piVar12[9] * 2);
          if ((sVar1 != 0x13) && (sVar1 != 0x14)) {
            do {
              switch(*(uint16_t *)(piVar12[8] + piVar12[9] * 2)) {
              case 3:
                arw_dispatch_event_via_vtable_10515690((int)param_1,piVar12);
                break;
              case 4:
                iVar14 = piVar12[0xf];
                iVar11 = piVar12[0xd];
                iVar4 = piVar12[0x18];
                if (iVar4 == 0) goto switchD_105147bc_caseD_13;
                do {
                  iVar4 = iVar4 + -1;
                  *(uint8_t *)(iVar4 + iVar14) = *(uint8_t *)(iVar4 + iVar11);
                } while (iVar4 != 0);
                goto LAB_10514ad0;
              case 5:
                arw_update_object_state_and_notify_1051576a((int)param_1,piVar12);
                break;
              case 6:
                arw_ae_reg_writer_a((int)param_1,piVar12);
                break;
              case 7:
                arw_ae_reg_writer_b((int)param_1,piVar12);
                break;
              case 8:
                arw_dispatch_event_with_flags((int)param_1,piVar12);
                break;
              case 9:
                arw_init_object_with_virtual_call_10515968((int)param_1,piVar12);
                break;
              case 10:
                arw_dispatch_event_via_vtable_105159bc((int)param_1,piVar12);
                break;
              case 0xb:
                arw_init_object_with_vcall_and_state((int)param_1,piVar12);
                break;
              case 0xc:
                arw_init_object_with_vtable_call((int)param_1,piVar12);
                break;
              case 0xd:
                arw_queue_event_with_state((int)param_1,piVar12);
                break;
              case 0xe:
                bVar9 = arw_check_flag_and_call_helper_10515bb2((int)param_1,piVar12);
                bVar9 = !bVar9;
                break;
              case 0xf:
                arw_dispatch_state_to_virtual_slot((int)param_1,piVar12);
                break;
              case 0x10:
                arw_initialize_event_node((int)param_1,piVar12);
                break;
              case 0x11:
                arw_initialize_event_node_and_dispatch((int)param_1,piVar12);
                break;
              case 0x12:
                arw_init_object_and_dispatch_virtual((int)param_1,piVar12);
                break;
              case 0x13:
              case 0x14:
              case 0x17:
                goto switchD_105147bc_caseD_13;
              case 0x15:
                *(short *)(piVar12 + 0x1a4) = *(short *)(piVar12 + 0x1a4) + 1;
                (((vtbl_entry*)(piVar12[0x235]))[43].fn)
                          ((int)((vtbl_entry*)(piVar12[0x235]))[43].adj + (int)piVar12);
                iVar4 = *(int *)*piVar12;
                (((vtbl_entry*)(iVar4))[2].fn)
                          (*piVar12 + (int)((vtbl_entry*)(iVar4))[2].adj,0xf00005,piVar12);
                break;
              case 0x16:
                arw_dispatch_event_or_fallback((int)(param_1),(int *)(piVar12));
                break;
              case 0x18:
                arw_check_and_dispatch_event_10515eac((int)param_1,piVar12);
                break;
              case 0x19:
                capture_ring_pool_mark_done((CaptureRingPool *)(uintptr_t)param_1->field_0x58, (void *)piVar12);
                iVar4 = *(int *)*piVar12;
                (((vtbl_entry*)(iVar4))[2].fn)
                          (*piVar12 + (int)((vtbl_entry*)(iVar4))[2].adj,0xf0000a,piVar12);
                param_1->field_0x29f = '\x01';
                break;
              case 0x1a:
                iVar4 = read_first_byte_10516be8(&param_1->field_0x2b8);
                if (((iVar4 != 0) &&
                    (piVar3 = (int *)get_field_at_offset_four_10516bec((int)&param_1->field_0x2b8), piVar3 == piVar12))
                   && (piVar12 != (int *)0x0)) {
                  param_1->field_0x2c1 = 1;
                  iVar4 = *(int *)*piVar12;
                  (((vtbl_entry*)(iVar4))[2].fn)
                            (*piVar12 + (int)((vtbl_entry*)(iVar4))[2].adj,0xf00004,piVar12);
                  goto LAB_10514ad0;
                }
                goto switchD_105147bc_caseD_13;
              case 0x1b:
                arw_initialize_event_object((int)param_1,piVar12);
                break;
              case 0x1c:
                arw_init_object_with_virtual_call_10515eea((int)param_1,piVar12);
                break;
              case 0x1d:
                (((vtbl_entry*)(piVar12[0x235]))[42].fn)
                          ((int)((vtbl_entry*)(piVar12[0x235]))[42].adj + (int)piVar12);
                piVar12[4] = 0x600001;
                piVar12[2] = (int)&param_1->field_0x4;
                piVar12[3] = piVar12[0x1fe];
                piVar12[5] = (int)piVar12;
                rtos_msg_task_send((RtosMsgTask *)(param_1->field_0x38 + 8), (char *)(piVar12 + 2), 0x2);
                break;
              case 0x1e:
                arw_init_object_and_call_virtual((int)param_1,piVar12);
                break;
              default:
switchD_105147bc_caseD_13:
LAB_10514ad0:
                arw_call_two_helpers_on_object_10514cfa((int)param_1,(int)piVar12);
              }
              if (bVar9) break;
              iVar4 = piVar12[9];
              piVar12[9] = iVar4 + 1;
              sVar1 = *(short *)(piVar12[8] + (iVar4 + 1) * 2);
              if ((sVar1 == 0x13) || (sVar1 == 0x14)) break;
            } while( true );
          }
          sVar1 = *(short *)(piVar12[8] + piVar12[9] * 2);
          if (sVar1 == 0x13) {
            piVar12[9] = piVar12[9] + 1;
          }
          else if (sVar1 == 0x14) {
            FUN_10511b1e((int)(piVar12));
            piVar3 = (int *)*piVar12;
            iVar4 = read_first_byte_10516be8(&param_1->field_0x2b8);
            if (((iVar4 == 0) ||
                (piVar7 = (int *)get_field_at_offset_four_10516bec((int)&param_1->field_0x2b8), piVar7 != piVar12)) ||
               (piVar12 == (int *)0x0)) {
              arw_forward_param_to_callee_10515fbc((int)param_1,piVar12);
            }
            else {
              release_object_if_allocated_1051655c((int)(param_1));
            }
            param_1->field_0x74 = (uint32_t)((int *)0x0);
            iVar4 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)param_1->field_0x58);
            iVar14 = capture_ring_pool_count_ready((CaptureRingPool *)(uintptr_t)param_1->field_0x58);
            capture_ring_pool_count_done((CaptureRingPool *)(uintptr_t)param_1->field_0x58);
            if (iVar14 != 0) {
              arw_set_flag_at_offset_0x34c((int)(param_1));
            }
            if (piVar3 != (int *)0x0) {
              (((vtbl_entry*)(*piVar3))[2].fn)
                        ((int)((vtbl_entry*)(*piVar3))[2].adj + (int)piVar3,0xf00003,piVar12);
            }
            if ((iVar4 != 0) && (iVar14 == 0)) {
              iVar11 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)param_1->field_0x58);
              iVar14 = heap_alloc_2((iVar11 + 1) * 4);
              capture_ring_pool_list_in_flight((CaptureRingPool *)(uintptr_t)param_1->field_0x58, (void **)(uintptr_t)iVar14, iVar11 + 1);
              if ((0 < iVar11) && (iVar11 = iVar11 + -3, 2 < iVar11)) {
                do {
                  iVar11 = iVar11 + -3;
                } while (-1 < iVar11);
              }
              heap_free_2((cls_105c0074 *)iVar14);
            }
            if (iVar4 == 0) {
              arw_empty_stub_10515ee8((uint32_t)(param_1));
              param_1->field_0x320 = 250000;
              param_1->field_0x29f = '\x01';
              invoke_dual_object_slot2((int)(param_1),(uint32_t)(0xf00001),(uint32_t)(0));
              pvVar5 = (void *)get_or_init_singleton_object_1051d40e();
              update_camera_state_flags(pvVar5,0x17,0);
              get_or_init_singleton_object_1051d40e();
              empty_stub_1051d6a8((uint32_t)(0));
              rtos_cyclic_stop((RtosCyclic *)(&param_1->field_0x28));
            }
          }
        }
        else {
          if (param_1->field_0x74 == (uint32_t)((int *)0x0)) {
            param_1->field_0x74 = (uint32_t)(piVar12);
            goto LAB_105146f6;
          }
          if (param_1->field_0x74 == (uint32_t)(piVar12)) goto LAB_105146f6;
LAB_1051474a:
          capture_ring_pool_mark_ready((CaptureRingPool *)(uintptr_t)param_1->field_0x58, (void *)piVar12);
        }
      } while (iStack_18 < (int)(uStack_34 << 2));
    }
    if (param_1->field_0x298 != 0) {
      check_kernel_call_success_10459fea(param_1->field_0x298);
    }
  } while( true );
}

/* @k10d dispatch_event_via_vtable_10515690 @ 0x10515690
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and updates a linked-list node structure with a
 *   new state and pointer.
 * summary:
 *   The function performs a virtual call on an object located at param_2 + 0x8d4, passing a
 *   boolean derived from a table lookup. It then modifies fields at offsets 0x8, 0xc, 0x10,
 *   and 0x14 of param_2, setting a state value of 0x10e0001 and linking the node to itself.
 *   Finally, it calls rtos_msg_task_send with a pointer derived from param_1.
 * @end */
#include "rtos_msg_task.h"

void arw_dispatch_event_via_vtable_10515690(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[19].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[19].adj + (int)param_2,
             *(short *)(*(int *)((int)param_2 + 0x20) + 0xa0 + *(int *)((int)param_2 + 0x24) * 2) ==
             1);
  *(uint32_t *)((int)param_2 + 0x10) = 0x10e0001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x82c);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x50) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d dispatch_event_via_vtable_105159bc @ 0x105159bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and updates a linked-list node structure.
 * summary:
 *   The function performs a virtual call on an object pointed to by param_2, using a vtable
 *   pointer at offset 0x8d4 and slot offset 0xe4. It then modifies fields at offsets 0x10,
 *   0x8, 0xc, and 0x14 of param_2, appearing to link it into a list or update state.
 *   Finally, it calls rtos_msg_task_send with a value derived from param_1.
 * @end */
#include "rtos_msg_task.h"

void arw_dispatch_event_via_vtable_105159bc(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[28].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[28].adj + (int)param_2,
             *(uint16_t *)
              (*(int *)((int)param_2 + 0x24) * 2 + *(int *)((int)param_2 + 0x20) + 0xa0));
  *(uint32_t *)((int)param_2 + 0x10) = 0x1100001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x834);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x5c) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d dispatch_event_with_flags @ 0x105158e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit flag word from a table and invokes a virtual method on an object with
 *   three boolean arguments derived from those flags.
 * summary:
 *   The function calculates an index using values at offsets 0x24 and 0xa0 of param_2 to
 *   fetch a ushort. It then calls virtual slot 24 (offset 0xc4) on the object pointer at
 *   param_2+0x8d4, passing the low three bits of the fetched word as boolean arguments. It
 *   updates several fields in param_2 (offsets 0x8, 0x10, 0xc, 0x14) and calls
 *   rtos_msg_task_send with a pointer derived from param_1. The specific camera subsystem
 *   is not identifiable from the provided context.
 * @end */
#include "rtos_msg_task.h"

void arw_dispatch_event_with_flags(int param_1,void *param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*(int *)((int)param_2 + 0x20) + 0xa0 + *(int *)((int)param_2 + 0x24) * 2);
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[24].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[24].adj + (int)param_2,(uVar1 & 1) != 0,
             (uVar1 & 2) != 0,(uVar1 & 4) != 0);
  *(uint32_t *)((int)param_2 + 0x10) = 0x600001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x7f8);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x38) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d dispatch_state_to_virtual_slot @ 0x10515bce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Reads a 2-bit state from a table and calls a virtual method with corresponding flags,
 *   then updates object fields.
 * summary:
 *   The function calculates an index using values at offsets 0x24 and 0xa0 of a table
 *   pointer (param_2 + 0x20) to read a short state value. It then performs a virtual call
 *   to slot 2 (offset 0x104) of an object at param_2 + 0x8d4, passing different
 *   combinations of flags (1,1,0), (1,0,0), (0,1,0), or (1,0,1) based on the state value
 *   (0-4). Finally, it initializes several fields in param_2 (offsets 0x8, 0x10, 0xc, 0x14)
 *   and calls rtos_msg_task_send with a value derived from param_1.
 * @end */
#include "rtos_msg_task.h"

/* The slot-32 handler (build_event_record_and_dispatch) takes a FIFTH argument, a byte on the stack: stock
 * stores it with `stb r0,@(3,r15)` before every call -- 1 for state 4, else 0 (0x10515c1a..0x10515cd8).
 * Leaving it out made the handler read a stale stack byte and set the exposure mode to 6. */
void arw_dispatch_state_to_virtual_slot(int param_1,void *param_2)

{
  short sVar1;
  
  sVar1 = *(short *)(*(int *)((int)param_2 + 0x20) + 0xa0 + *(int *)((int)param_2 + 0x24) * 2);
  if (sVar1 == 1) {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,1,0,0,0);
  }
  else if (sVar1 == 2) {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,0,1,0,0);
  }
  else if (sVar1 == 3) {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,1,0,1,0);
  }
  else if (sVar1 == 4) {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,1,0,0,1);
  }
  else {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,1,1,0,0);
  }
  *(uint32_t *)((int)param_2 + 0x10) = 0x800001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x804);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d empty_stub_10514050 @ 0x10514050
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_call_helper_with_constant_0x17 0x10514034)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t arw_empty_stub_10514050(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10514cde @ 0x10514cde
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_dispatch_event_queue_items 0x105143f8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void arw_empty_stub_10514cde(void)

{
  return;
}

/* @k10d empty_stub_10515ee8 @ 0x10515ee8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_check_and_dispatch_event_10515eac 0x10515eac)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t arw_empty_stub_10515ee8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10516398 @ 0x10516398
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_release_buffer_slot_by_index 0x10515fce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void arw_empty_stub_10516398(void)

{
  return;
}

/* @k10d forward_param_to_callee_10515fbc @ 0x10515fbc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x58 of param_1 and param_2 to remove_node_from_list.
 * summary:
 *   This is a thin wrapper that dereferences param_1 at offset 0x58 and forwards that value
 *   along with param_2 to the callee remove_node_from_list. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The specific role of the
 *   callee and the data at offset 0x58 are unknown.
 * @end */

void arw_forward_param_to_callee_10515fbc(int param_1,void *param_2)

{
  capture_ring_pool_release((CaptureRingPool *)(uintptr_t)(*(int *)(param_1 + 0x58)), (uint32_t *)param_2);
  return;
}

/* @k10d forward_two_params_with_offset_10515f7e @ 0x10515f7e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Forwards two parameters to a callee, adding 0x78 to the first argument.
 * summary:
 *   This is a thin wrapper that calls remove_entry_from_array_105169e8 with param_1 + 0x78
 *   and param_2 unchanged. It performs no other operations, side effects, or state
 *   modifications. The caller is arw_release_buffer_slot_by_index.
 * @end */

void arw_forward_two_params_with_offset_10515f7e(int param_1,int param_2)

{
  remove_entry_from_array_105169e8(param_1 + 0x78,param_2);
  return;
}

/* @k10d forward_two_params_with_offset_10515f92 @ 0x10515f92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Forwards two parameters to a callee, adding 0xf8 to the first argument.
 * summary:
 *   This function is a thin wrapper that calls remove_entry_from_array_105169e8 with
 *   param_1 + 0xf8 and param_2. It performs no other operations, side effects, or state
 *   modifications. The caller is arw_release_buffer_slot_by_index.
 * @end */

void arw_forward_two_params_with_offset_10515f92(int param_1,int param_2)

{
  remove_entry_from_array_105169e8(param_1 + 0xf8,param_2);
  return;
}

/* @k10d get_value_if_flag_set_10514eb4 @ 0x10514eb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */

uint32_t arw_get_value_if_flag_set_10514eb4(int param_1)

{
  uint32_t uVar1;
  
  if (*(char *)(param_1 + 0x2c1) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 700);
  }
  return uVar1;
}

/* @k10d init_object_and_call_virtual @ 0x105156fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object struct with specific fields and calls a virtual method on a
 *   related object.
 * summary:
 *   The function first performs a virtual call on an object pointed to by *(param_2 +
 *   0x8d4), passing a boolean derived from a lookup in a table at *(param_2 + 0x20). It
 *   then initializes several fields of the object at param_2: sets a constant at offset
 *   0x10, stores param_1+4 at offset 8, copies a value from offset 0x7e8 to 0xc, and sets a
 *   self-pointer at 0x14. Finally, it calls rtos_msg_task_send with a value derived from
 *   param_1.
 * @end */
#include "rtos_msg_task.h"

void arw_init_object_and_call_virtual(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[20].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[20].adj + (int)param_2,
             *(short *)(*(int *)((int)param_2 + 0x20) + 0xa0 + *(int *)((int)param_2 + 0x24) * 2) ==
             1);
  *(uint32_t *)((int)param_2 + 0x10) = 0xa0000a;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x7e8);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x48) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d init_object_and_dispatch_virtual @ 0x10515de6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes object fields at offsets 0x8-0x14 and invokes a virtual method via a vtable
 *   pointer.
 * summary:
 *   The function performs a virtual call using a vtable pointer stored at param_2+0x8d4,
 *   specifically slot 37 (offset 300/8). It then writes specific values to the object
 *   structure: 0x800002 at offset 0x10, param_1+4 at offset 0x8, a value from offset 0x818
 *   to offset 0xc, and a self-pointer at offset 0x14. Finally, it calls rtos_msg_task_send
 *   with an argument derived from param_1+0x44.
 * @end */
#include "rtos_msg_task.h"

void arw_init_object_and_dispatch_virtual(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[37].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[37].adj + (int)param_2,
             *(uint16_t *)
              (*(int *)((int)param_2 + 0x24) * 2 + *(int *)((int)param_2 + 0x20) + 0xa0));
  *(uint32_t *)((int)param_2 + 0x10) = 0x800002;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x818);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d init_object_with_four_helpers_10513fda @ 0x10513fda
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling four helper functions on its fields and setting a flag
 *   at offset 0x298.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization by
 *   calling four unnamed helper functions on specific offsets: 0x14, 0x34c, 0x344, and
 *   0x28. It then sets the 4-byte value at offset 0x298 to 1 and returns 1. The callees are
 *   not named, so their specific roles are unknown, but the pattern suggests a standard
 *   object initialization routine.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_task.h"
#include "rtos_cyclic.h"

/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

uint32_t arw_init_object_with_four_helpers_10513fda(cls_105d624c *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&((uint32_t *)&(param_1->field_0xc))[2]),0xd,0x1000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x34c), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x344, 1, 0x1f);
  rtos_cyclic_create((RtosCyclic *)(&param_1->field_0x28),5);
  param_1->field_0x298 = 1;
  return 1;
}

/* @k10d init_object_with_vcall_and_state @ 0x10515a22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure by setting specific fields and invoking a virtual
 *   method with a computed boolean flag.
 * summary:
 *   The function performs a virtual call on an object pointed to by param_2, using a vtable
 *   pointer at offset 0x8d4. It passes a boolean derived from a byte at param_1+0x29c and a
 *   bit check on a value at param_2+0x20/0x24. It then writes constants and pointers to
 *   offsets 0x10, 0x8, 0xc, and 0x14 of param_2, and finally calls rtos_msg_task_send with
 *   an argument derived from param_1+0x3c.
 * @end */
#include "rtos_msg_task.h"

void arw_init_object_with_vcall_and_state(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[29].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[29].adj + (int)param_2,
             *(char *)(param_1 + 0x29c) != '\0' &&
             (*(ushort *)(*(int *)((int)param_2 + 0x20) + 0xa0 + *(int *)((int)param_2 + 0x24) * 2)
             & 1) != 0);
  *(uint32_t *)((int)param_2 + 0x10) = 0x700003;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x7fc);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x3c) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d init_object_with_virtual_call_10515968 @ 0x10515968
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure by calling a virtual method and setting several fields
 *   from a source parameter.
 * summary:
 *   The function performs a virtual call on an object pointed to by param_2 using a vtable
 *   entry at offset 0x8d4. It then writes specific values to offsets 0x10, 0x8, 0xc, and
 *   0x14 of the object, copying data from param_1 and the object's own memory. Finally, it
 *   calls rtos_msg_task_send with a value derived from param_1.
 * @end */
#include "rtos_msg_task.h"

void arw_init_object_with_virtual_call_10515968(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[27].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[27].adj + (int)param_2,param_2);
  *(uint32_t *)((int)param_2 + 0x10) = 0x10f0003;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x830);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x4c) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d init_object_with_virtual_call_10515eea @ 0x10515eea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure by calling a virtual method and setting several fields
 *   from a source pointer.
 * summary:
 *   The function performs a virtual call on an object pointed to by param_2, using a vtable
 *   pointer at offset 0x8d4. It then writes specific values to offsets 0x10, 0x8, 0xc, and
 *   0x14 of param_2, copying data from param_1 and another field of param_2. Finally, it
 *   calls rtos_msg_task_send with a value derived from param_1.
 * @end */
#include "rtos_msg_task.h"

void arw_init_object_with_virtual_call_10515eea(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[41].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[41].adj + (int)param_2,param_2);
  *(uint32_t *)((int)param_2 + 0x10) = 0x1180001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x83c);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 100) + 4), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d init_object_with_vtable_call @ 0x10515a9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object struct by calling a virtual method and setting several fields
 *   from a source pointer.
 * summary:
 *   The function first performs a virtual call on an object pointed to by *(param_2 +
 *   0x8d4), using slot offset 0xf4. It then writes a constant 0xc00003 to param_2+0x10,
 *   sets param_2+8 to param_1+4, copies a value from param_2+0x800 to param_2+0xc, and sets
 *   param_2+0x14 to param_2 itself. Finally, it calls rtos_msg_task_send with an argument
 *   derived from param_1+0x40. The role of the specific subsystem is not determinable from
 *   the pseudocode alone.
 * @end */
#include "rtos_msg_task.h"

void arw_init_object_with_vtable_call(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[30].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[30].adj + (int)param_2,param_2);
  *(uint32_t *)((int)param_2 + 0x10) = 0xc00003;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x800);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d init_three_buffer_pools @ 0x10514ecc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes three buffer pool structures by allocating and assigning memory blocks to
 *   their sub-objects.
 * summary:
 *   The function waits for a condition, allocates a temporary array of 7 object pointers,
 *   and iterates through them to call virtual methods (likely 'init' or 'attach') on 5 sub-
 *   objects per entry. It then copies configuration data from the first entry to the main
 *   structure, releases any existing memory blocks, allocates new blocks from a system heap
 *   pool, and assigns them to the sub-objects via virtual calls. Finally, it initializes
 *   three specific pool structures (at offsets 0x78, 0xf8, 0x178) and sets a flag if all
 *   succeed.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"

/* WARNING: Instruction at (ram,0x1051516e) overlaps instruction at (ram,0x1051516c)
    */

uint32_t arw_init_three_buffer_pools(int param_1,uint8_t *param_2,void *param_3)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  int *piVar5;
  void *pvVar6;
  uint32_t uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iStack_24;
  uint32_t uStack_14;
  int iStack_10;
  
  iVar4 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)));
  while (iVar4 != 0) {
    check_kernel_call_success_10459fea(0x1);
    iVar4 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)));
  }
  piVar5 = (int *)heap_alloc_2(0xa4);
  capture_ring_pool_get_all_ptrs((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)), (void **)piVar5);
  iStack_24 = 7;
  iVar4 = 0;
  do {
    iVar8 = *(int *)(*(int *)((int)piVar5 + iVar4) + 0x8d4);
    (((vtbl_entry*)(iVar8))[13].fn)
              (*(int *)((int)piVar5 + iVar4) + (int)((vtbl_entry*)(iVar8))[13].adj,param_3);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 4);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[13].fn)(iVar8 + ((vtbl_entry*)(iVar9))[13].adj,param_3);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 8);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[13].fn)(iVar8 + ((vtbl_entry*)(iVar9))[13].adj,param_3);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 0xc);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[13].fn)(iVar8 + ((vtbl_entry*)(iVar9))[13].adj,param_3);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 0x10);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[13].fn)(iVar8 + ((vtbl_entry*)(iVar9))[13].adj,param_3);
    iVar4 = iVar4 + 0x14;
    iStack_24 = iStack_24 + -1;
  } while (-1 < iStack_24);
  *(uint32_t *)(param_1 + 0x2a0) = *(uint32_t *)(*piVar5 + 0x60);
  *(uint32_t *)(param_1 + 0x2a4) = *(uint32_t *)(*piVar5 + 100);
  *(uint32_t *)(param_1 + 0x2a8) = *(uint32_t *)(*piVar5 + 0x68);
  *(uint32_t *)(param_1 + 0x2ac) = *(uint32_t *)(*piVar5 + 0x6c);
  *(uint32_t *)(param_1 + 0x2b0) = *(uint32_t *)(*piVar5 + 0x74);
  *(uint32_t *)(param_1 + 0x2b4) = *(uint32_t *)(*piVar5 + 0x78);
  iVar8 = 7;
  iVar4 = 0;
  while( true ) {
    if (*(int *)(*(int *)((int)piVar5 + iVar4) + 0x4c) != 0) {
      pvVar6 = (void *)get_system_heap();
      mempool_release_block(pvVar6,*(void **)(*(int *)((int)piVar5 + iVar4) + 0x4c));
      iVar9 = *(int *)(*(int *)((int)piVar5 + iVar4) + 0x8d4);
      (((vtbl_entry*)(iVar9))[8].fn)(*(int *)((int)piVar5 + iVar4) + (int)((vtbl_entry*)(iVar9))[8].adj,0);
    }
    iVar9 = iVar4 + 4;
    if (*(int *)(*(int *)((int)piVar5 + iVar9) + 0x4c) != 0) {
      pvVar6 = (void *)get_system_heap();
      mempool_release_block(pvVar6,*(void **)(*(int *)((int)piVar5 + iVar9) + 0x4c));
      iVar10 = *(int *)(*(int *)((int)piVar5 + iVar9) + 0x8d4);
      (((vtbl_entry*)(iVar10))[8].fn)(*(int *)((int)piVar5 + iVar9) + (int)((vtbl_entry*)(iVar10))[8].adj,0)
      ;
    }
    iVar9 = iVar4 + 8;
    if (*(int *)(*(int *)((int)piVar5 + iVar9) + 0x4c) != 0) {
      pvVar6 = (void *)get_system_heap();
      mempool_release_block(pvVar6,*(void **)(*(int *)((int)piVar5 + iVar9) + 0x4c));
      iVar10 = *(int *)(*(int *)((int)piVar5 + iVar9) + 0x8d4);
      (((vtbl_entry*)(iVar10))[8].fn)(*(int *)((int)piVar5 + iVar9) + (int)((vtbl_entry*)(iVar10))[8].adj,0)
      ;
    }
    iVar9 = iVar4 + 0xc;
    if (*(int *)(*(int *)((int)piVar5 + iVar9) + 0x4c) != 0) {
      pvVar6 = (void *)get_system_heap();
      mempool_release_block(pvVar6,*(void **)(*(int *)((int)piVar5 + iVar9) + 0x4c));
      iVar10 = *(int *)(*(int *)((int)piVar5 + iVar9) + 0x8d4);
      (((vtbl_entry*)(iVar10))[8].fn)(*(int *)((int)piVar5 + iVar9) + (int)((vtbl_entry*)(iVar10))[8].adj,0)
      ;
    }
    iVar9 = iVar4 + 0x10;
    if (*(int *)(*(int *)((int)piVar5 + iVar9) + 0x4c) != 0) {
      pvVar6 = (void *)get_system_heap();
      mempool_release_block(pvVar6,*(void **)(*(int *)((int)piVar5 + iVar9) + 0x4c));
      iVar10 = *(int *)(*(int *)((int)piVar5 + iVar9) + 0x8d4);
      (((vtbl_entry*)(iVar10))[8].fn)(*(int *)((int)piVar5 + iVar9) + (int)((vtbl_entry*)(iVar10))[8].adj,0)
      ;
    }
    iVar8 = iVar8 + -1;
    if (iVar8 < 0) break;
    iVar4 = iVar4 + 0x14;
  }
  iStack_10 = 7;
  iVar4 = 0;
  do {
    pvVar6 = (void *)get_system_heap();
    uVar7 = mempool_get_block(pvVar6,*(void **)(param_1 + 0x2a8),0);
    iVar8 = *(int *)(*(int *)((int)piVar5 + iVar4) + 0x8d4);
    (((vtbl_entry*)(iVar8))[8].fn)(*(int *)((int)piVar5 + iVar4) + (int)((vtbl_entry*)(iVar8))[8].adj,uVar7)
    ;
    pvVar6 = (void *)get_system_heap();
    uVar7 = mempool_get_block(pvVar6,*(void **)(param_1 + 0x2a8),0);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 4);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[8].fn)(iVar8 + ((vtbl_entry*)(iVar9))[8].adj,uVar7);
    pvVar6 = (void *)get_system_heap();
    uVar7 = mempool_get_block(pvVar6,*(void **)(param_1 + 0x2a8),0);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 8);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[8].fn)(iVar8 + ((vtbl_entry*)(iVar9))[8].adj,uVar7);
    pvVar6 = (void *)get_system_heap();
    uVar7 = mempool_get_block(pvVar6,*(void **)(param_1 + 0x2a8),0);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 0xc);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[8].fn)(iVar8 + ((vtbl_entry*)(iVar9))[8].adj,uVar7);
    pvVar6 = (void *)get_system_heap();
    uVar7 = mempool_get_block(pvVar6,*(void **)(param_1 + 0x2a8),0);
    iVar8 = *(int *)((int)piVar5 + iVar4 + 0x10);
    iVar9 = *(int *)(iVar8 + 0x8d4);
    (((vtbl_entry*)(iVar9))[8].fn)(iVar8 + ((vtbl_entry*)(iVar9))[8].adj,uVar7);
    iVar4 = iVar4 + 0x14;
    iStack_10 = iStack_10 + -1;
  } while (-1 < iStack_10);
  heap_free_2((void *)piVar5);
  iVar10 = param_1 + 0x78;
  call_helper_on_five_slots(iVar10);
  iVar4 = param_1 + 0xf8;
  call_helper_on_five_slots(iVar4);
  iVar8 = param_1 + 0x178;
  call_helper_on_five_slots(iVar8);
  bVar1 = true;
  *(uint8_t *)(param_1 + 0x70) = *param_2;
  *(uint32_t *)(param_1 + 0xf4) = *(uint32_t *)(param_2 + 4);
  *(uint32_t *)(param_1 + 0x174) = *(uint32_t *)(param_2 + 8);
  *(uint32_t *)(param_1 + 500) = *(uint32_t *)(param_2 + 0xc);
  *(uint32_t *)(param_1 + 0xf0) = *(uint32_t *)(param_1 + 0x2a4);
  *(uint32_t *)(param_1 + 0x170) = *(uint32_t *)(param_1 + 0x2ac);
  *(uint32_t *)(param_1 + 0x1f0) = *(uint32_t *)(param_1 + 0x2b0);
  *(uint32_t *)(param_1 + 0x74) = 0;
  uStack_14 = 1;
  bVar2 = true;
  bVar3 = true;
  iVar9 = FUN_10516a20((int)(iVar10));
  if ((iVar9 != 0) && (iVar9 = fill_array_with_source_value(iVar10), iVar9 == 0)) {
    bVar1 = false;
  }
  iVar9 = FUN_10516a20((int)(iVar4));
  if ((iVar9 != 0) && (iVar9 = fill_array_with_source_value(iVar4), iVar9 == 0)) {
    bVar2 = false;
  }
  iVar9 = FUN_10516a20((int)(iVar8));
  if ((iVar9 != 0) && (iVar9 = fill_array_with_source_value(iVar8), iVar9 == 0)) {
    bVar3 = false;
  }
  if (((bVar1) && (bVar2)) && (bVar3)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34c)), 0x10);
  }
  else {
    call_helper_on_five_slots(iVar10);
    call_helper_on_five_slots(iVar4);
    call_helper_on_five_slots(iVar8);
    uStack_14 = 0;
  }
  return uStack_14;
}

/* @k10d initialize_event_node @ 0x10515d1a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an event node structure and dispatches a virtual notification to a
 *   registered handler.
 * summary:
 *   The function performs a virtual call on an object pointer stored at offset 0x8d4 of
 *   param_2, passing param_2 as the 'this' pointer along with arguments 1, 0, and 0. It
 *   then initializes several fields of the param_2 structure: sets a flag at offset 0x10 to
 *   0x800001, stores a pointer (param_1 + 4) at offset 0x8, copies a value from offset
 *   0x804 to offset 0xc, and sets a self-referential pointer at offset 0x14. Finally, it
 *   calls rtos_msg_task_send with a value derived from param_1 + 0x44. The structure layout
 *   and virtual call pattern suggest this is initializing a node in a linked list or event
 *   queue.
 * @end */
#include "rtos_msg_task.h"

void arw_initialize_event_node(int param_1,void *param_2)

{
  /* Stock (0x10515d3e): stb r0,@(3,r15) passes 5th stack arg param_5=0 to slot 32 (build_event_record_and_dispatch). */
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,1,0,0,0);
  *(uint32_t *)((int)param_2 + 0x10) = 0x800001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x804);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d initialize_event_node_and_dispatch @ 0x10515d80
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an event node structure at param_2 and triggers a virtual callback on an
 *   associated object.
 * summary:
 *   The function performs a virtual method call on an object pointer stored at offset 0x8d4
 *   of param_2, passing param_2 as the 'this' pointer. It then initializes fields in the
 *   param_2 structure: sets a flag at offset 0x10 to 0x800001, stores a pointer (param_1 +
 *   4) at offset 0x8, copies a value from offset 0x804 to offset 0xc, and sets a self-
 *   reference at offset 0x14. Finally, it calls rtos_msg_task_send with a value derived
 *   from param_1 + 0x44. The role of the specific event or subsystem is not determinable
 *   from the provided context.
 * @end */
#include "rtos_msg_task.h"

void arw_initialize_event_node_and_dispatch(int param_1,void *param_2)

{
  /* Stock (0x10515da4): stb r0,@(3,r15) passes 5th stack arg param_5=0 to slot 32 (build_event_record_and_dispatch). */
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,0,1,0,0);
  *(uint32_t *)((int)param_2 + 0x10) = 0x800001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x804);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d initialize_event_object @ 0x10515b60
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an event object structure and triggers a virtual callback on a related
 *   object.
 * summary:
 *   The function performs a virtual call on an object pointed to by a field at offset 0x8d4
 *   of param_2. It then sets fields in param_2: offset 0x10 to 2, offset 0x08 to param_1+4,
 *   offset 0x0c to the value at param_2+0x828, and offset 0x14 to param_2 itself. Finally,
 *   it calls rtos_msg_task_send with an argument derived from param_1+0x54. The specific
 *   role of the event or the callee is not determinable from the provided context.
 * @end */
#include "rtos_msg_task.h"

void arw_initialize_event_object(int param_1,void *param_2)

{
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[40].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[40].adj + (int)param_2,param_2);
  *(uint32_t *)((int)param_2 + 0x10) = 2;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x828);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x54) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d prepare_and_dispatch_event_10515402 @ 0x10515402
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an event structure in memory and dispatches it via a helper function.
 * summary:
 *   The function checks param_5; if non-zero, it initializes a block of memory at param_1 +
 *   0x34c using eventflag_clr_flg and eventflag_wai_flg, and sets several fields in the
 *   object at param_1 (offsets 0x328-0x334). It then calls build_status_bitmask_and_notify.
 *   Finally, it constructs a local structure on the stack using param_7, param_8, and
 *   values from param_1, and passes it along with other parameters to
 *   compute_clamped_division_value.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint arw_prepare_and_dispatch_event_10515402(int param_1,int *param_2,int param_3,int param_4,char param_5,int param_6,
                 int param_7,uint param_8)

{
  uint uVar1;
  int iVar2;
  uint32_t *puVar3;
  uint8_t *puVar4;
  uint *puVar5;
  uint8_t auStack_2c [16];
  
  puVar5 = (uint *)auStack_2c;
  puVar4 = auStack_2c;
  if (param_5 == '\0') {
    accumulate_lens_data_values(param_1,1);
  }
  else {
    puVar3 = (uint32_t *)(param_1 + 0x34c);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x20);
    *(uint32_t *)(param_1 + 0x330) = 0x800003;
    *(int *)(param_1 + 0x328) = param_1 + 4;
    *(int *)(param_1 + 0x32c) = param_3;
    *(uint32_t *)(param_1 + 0x334) = 0;
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), (char *)(param_1 + 0x328), 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x20, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x20);
    puVar5 = (uint *)puVar4;
  }
  build_status_bitmask_and_notify(param_1,param_2,param_3);
  uVar1 = *(uint *)(param_1 + 0x44);
  iVar2 = *(int *)(param_1 + 800);
  *puVar5 = *(int *)(param_1 + 0x324) + param_7;
  *(uint8_t *)((int)puVar5 + 7) = 0;
  *(bool *)((int)puVar5 + 0xb) = param_8 != 0;
  puVar5[3] = param_8;
  return compute_clamped_division_value(uVar1,param_3,param_4,iVar2 + param_6,*puVar5,*(char *)((int)puVar5 + 7),
               *(char *)((int)puVar5 + 0xb),puVar5[3]);
}

/* @k10d prepare_and_dispatch_event_105154de @ 0x105154de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Reads fields from an object, packs them into a local struct, and passes it to a handler
 *   function.
 * summary:
 *   The function calls accumulate_lens_data_values with the first argument and a constant
 *   1. It then extracts several fields from the object pointed to by param_1 (at offsets
 *   0x44, 0x324, and 800) and combines them with the remaining parameters (param_2,
 *   param_3, param_4, param_5) into a local 16-byte structure. Finally, it calls
 *   compute_clamped_division_value, passing the extracted fields and the packed structure
 *   as arguments. The specific subsystem is not identifiable from the provided context.
 * @end */

uint arw_prepare_and_dispatch_event_105154de(int param_1,int param_2,int param_3,uint8_t param_4,uint param_5)

{
  uint uVar1;
  uint32_t uVar2;
  uint *puVar3;
  uint8_t local_28 [16];
  
  puVar3 = (uint *)local_28;
  accumulate_lens_data_values(param_1,1);
  uVar1 = *(uint *)(param_1 + 0x44);
  uVar2 = *(uint32_t *)(param_1 + 800);
  *puVar3 = *(uint32_t *)(param_1 + 0x324);
  *(uint8_t *)((int)puVar3 + 7) = param_4;
  *(bool *)((int)puVar3 + 0xb) = param_5 != 0;
  puVar3[3] = param_5;
  return compute_clamped_division_value(uVar1,param_2,param_3,uVar2,*puVar3,*(char *)((int)puVar3 + 7),
               *(char *)((int)puVar3 + 0xb),puVar3[3]);
}

/* @k10d process_entry_list_until_sentinel @ 0x10514de8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of entries, calling a handler for entries with type 1 until a
 *   sentinel value 0x14 is reached.
 * summary:
 *   The function reads a base pointer and an index from offsets 0x20 and 0x24 of param_2.
 *   It loops, reading a 16-bit type field from the entry at the current index. If the type
 *   is 1, it calls arw_release_buffer_slot_by_index with a parameter read from offset 0xa0 of
 *   the entry. The index is incremented each iteration. The loop terminates when the type
 *   field equals 0x14. Finally, it calls arw_forward_param_to_callee_10515fbc with the original
 *   parameters.
 * @end */

void arw_process_entry_list_until_sentinel(int param_1,void *param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 != 0) {
    iVar3 = *(int *)((int)param_2 + 0x20);
    iVar2 = *(int *)((int)param_2 + 0x24);
    sVar1 = *(short *)(iVar3 + iVar2 * 2);
    while (sVar1 != 0x14) {
      if (*(short *)(iVar3 + iVar2 * 2) == 1) {
        arw_release_buffer_slot_by_index(param_1,(int)param_2,(uint)*(ushort *)(iVar3 + 0xa0 + iVar2 * 2));
      }
      iVar2 = *(int *)((int)param_2 + 0x24) + 1;
      *(int *)((int)param_2 + 0x24) = iVar2;
      iVar3 = *(int *)((int)param_2 + 0x20);
      sVar1 = *(short *)(iVar3 + iVar2 * 2);
    }
    arw_forward_param_to_callee_10515fbc(param_1,param_2);
  }
  return;
}

/* @k10d process_event_if_type_three @ 0x10514da6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Checks if an event object has type 3 and non-null flag, then updates its state and
 *   calls two helpers.
 * summary:
 *   The function validates that the integer at offset 0x1c of param_2 is 3 and the byte at
 *   0x2d is non-zero. If true, it copies a 16-bit value from offset 0x692 to 0x690, calls
 *   find_index_in_ushort_array with param_2 and 0x16 (22), increments the integer at offset
 *   0x24 by 2, and finally calls arw_call_two_helpers_on_object_10514cfa with param_1. The
 *   specific subsystem is not identifiable from the provided context.
 * @end */

void arw_process_event_if_type_three(int param_1,void *param_2)

{
  if ((*(int *)((int)param_2 + 0x1c) == 3) && (*(char *)((int)param_2 + 0x2d) != '\0')) {
    *(uint16_t *)((int)param_2 + 0x690) = *(uint16_t *)((int)param_2 + 0x692);
    find_index_in_ushort_array(param_2,0x16);
    *(int *)((int)param_2 + 0x24) = *(int *)((int)param_2 + 0x24) + 2;
    arw_call_two_helpers_on_object_10514cfa(param_1,(int)param_2);
  }
  return;
}

/* @k10d queue_event_with_state @ 0x10515af2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an event structure at param_2 and enqueues it via rtos_msg_task_send.
 * summary:
 *   The function checks a byte at offset 0x28 of the object pointed to by param_2. If null,
 *   it sets offset 0x10 to 3 and offset 0x8 to param_1 + 4. Otherwise, it performs a
 *   virtual call on an object at offset 0x8d4, sets offset 0x10 to 1, and copies a value
 *   from offset 0x828. It then sets offset 0xc to the determined value, sets offset 0x14 to
 *   param_2, and calls rtos_msg_task_send with a pointer derived from param_1 + 0x54 + 8.
 * @end */
#include "rtos_msg_task.h"

void arw_queue_event_with_state(int param_1,void *param_2)

{
  uint32_t uVar1;
  
  if (*(char *)((int)param_2 + 0x28) == '\0') {
    *(uint32_t *)((int)param_2 + 0x10) = 3;
    *(int *)((int)param_2 + 8) = param_1 + 4;
    uVar1 = 0;
  }
  else {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[38].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[38].adj + (int)param_2,param_2);
    *(uint32_t *)((int)param_2 + 0x10) = 1;
    *(int *)((int)param_2 + 8) = param_1 + 4;
    uVar1 = *(uint32_t *)((int)param_2 + 0x828);
  }
  *(uint32_t *)((int)param_2 + 0xc) = uVar1;
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x54) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}

/* @k10d read_field_at_offset_0x178 @ 0x10515f68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Returns the value of a field at offset 0x178 in the object pointed to by param_1.
 * summary:
 *   This function is a simple accessor that calls iterate_struct_array_for_nonzero with an
 *   address calculated as param_1 + 0x178. It returns the result of that call directly. The
 *   specific role of the field at offset 0x178 is unknown because the callee
 *   iterate_struct_array_for_nonzero is not named.
 * @end */

uint32_t arw_read_field_at_offset_0x178(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = iterate_struct_array_for_nonzero(param_1 + 0x178);
  return uVar1;
}

/* @k10d read_field_at_offset_0x78 @ 0x10515f40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Returns the value of a field at offset 0x78 in the object pointed to by param_1.
 * summary:
 *   This function is a thin wrapper that calls iterate_struct_array_for_nonzero with an
 *   address computed as param_1 + 0x78. It returns the result of that call directly. The
 *   specific role of the field at offset 0x78 and the behavior of
 *   iterate_struct_array_for_nonzero are unknown, so the function is named mechanically
 *   based on the offset accessed.
 * @end */

uint32_t arw_read_field_at_offset_0x78(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = iterate_struct_array_for_nonzero(param_1 + 0x78);
  return uVar1;
}

/* @k10d read_field_at_offset_248 @ 0x10515f54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from the object at offset 0xf8 via a helper.
 * summary:
 *   Takes a pointer in param_1, adds offset 0xf8, and passes the result to
 *   iterate_struct_array_for_nonzero. Returns the helper's result directly. No other side
 *   effects are visible.
 * @end */

uint32_t arw_read_field_at_offset_248(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = iterate_struct_array_for_nonzero(param_1 + 0xf8);
  return uVar1;
}

/* @k10d release_buffer_slot_by_index @ 0x10515fce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Releases a heap-allocated buffer at a specific offset in param_2 and invokes a virtual
 *   callback on the object.
 * summary:
 *   Switches on param_3 (1-14) to select a buffer pointer from param_2 (offsets 0x34-0x5c).
 *   For cases 1-3, it calls specific helper functions
 *   (arw_forward_two_params_with_offset_10515f7e/92/a6) instead of releasing memory. For cases
 *   4-14, it releases the buffer via mempool_release_block. In all cases, it performs a
 *   virtual call on the object pointed to by param_2+0x8d4, using a vtable offset derived
 *   from the case index. Finally, for cases 4-14, it calls invoke_dual_object_slot2 with a
 *   constant 0xf0000b and the case index.
 * @end */
#include "rtos_heap_pool.h"

/* WARNING: Instruction at (ram,0x10515fe2) overlaps instruction at (ram,0x10515fe0)
    */

void arw_release_buffer_slot_by_index(int param_1,int param_2,uint32_t param_3)

{
  void *pvVar1;
  uint32_t uVar2;
  
  switch(param_3) {
  case 1:
    if (*(int *)(param_2 + 0x3c) == 0) {
      return;
    }
    if (*(int *)(param_1 + 0xf4) == 0) {
      return;
    }
    arw_forward_two_params_with_offset_10515f7e(param_1,*(int *)(param_2 + 0x3c));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[4].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[4].adj + param_2,0);
    return;
  case 2:
    if (*(int *)(param_2 + 0x50) == 0) {
      return;
    }
    if (*(int *)(param_1 + 0x174) == 0) {
      return;
    }
    arw_forward_two_params_with_offset_10515f92(param_1, *(int *)(param_2 + 0x50));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[9].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[9].adj + param_2,0);
    return;
  case 3:
    if (*(int *)(param_2 + 0x54) == 0) {
      return;
    }
    if (*(int *)(param_1 + 500) == 0) {
      return;
    }
    arw_call_subroutine_with_offset_10515fa6(param_1, *(int *)(param_2 + 0x54));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[10].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[10].adj + param_2,0);
    return;
  case 4:
    if (*(int *)(param_2 + 0x34) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x34));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[2].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[2].adj + param_2,0);
    uVar2 = 4;
    break;
  case 5:
    if (*(int *)(param_2 + 0x38) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x38));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[3].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[3].adj + param_2,0);
    uVar2 = 5;
    break;
  case 6:
    if (*(int *)(param_2 + 0x3c) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x3c));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[4].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[4].adj + param_2,0);
    uVar2 = 6;
    break;
  case 7:
    if (*(int *)(param_2 + 0x40) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x40));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[5].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[5].adj + param_2,0);
    uVar2 = 7;
    break;
  case 8:
    if (*(int *)(param_2 + 0x44) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x44));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[6].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[6].adj + param_2,0);
    uVar2 = 8;
    break;
  case 9:
    if (*(int *)(param_2 + 0x48) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x48));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[7].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[7].adj + param_2,0);
    uVar2 = 9;
    break;
  case 10:
    if (*(int *)(param_2 + 0x4c) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x4c));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[8].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[8].adj + param_2,0);
    uVar2 = 10;
    break;
  case 0xb:
    if (*(int *)(param_2 + 0x50) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x50));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[9].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[9].adj + param_2,0);
    uVar2 = 0xb;
    break;
  case 0xc:
    if (*(int *)(param_2 + 0x54) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x54));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[10].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[10].adj + param_2,0);
    uVar2 = 0xc;
    break;
  case 0xd:
    if (*(int *)(param_2 + 0x58) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x58));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[11].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[11].adj + param_2,0);
    uVar2 = 0xd;
    break;
  case 0xe:
    if (*(int *)(param_2 + 0x5c) == 0) {
      return;
    }
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,*(void **)(param_2 + 0x5c));
    (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[12].fn)
              (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[12].adj + param_2,0);
    uVar2 = 0xe;
    break;
  default:
    return;
  }
  invoke_dual_object_slot2(param_1,0xf0000b,uVar2);
  return;
}

/* @k10d return_0_stub_10514052 @ 0x10514052
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_call_helper_with_constant_0x17 0x10514034)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t arw_return_0_stub_10514052(void)

{
  return 0;
}

/* @k10d return_1_stub_105143bc @ 0x105143bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 273_ae_register_writer (address-natural: after arw_dispatch_event_by_id_10514056 0x10514056)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t arw_return_1_stub_105143bc(void)

{
  return 1;
}

/* @k10d set_flag_and_call_helper_10514d72 @ 0x10514d72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Sets a boolean flag at offset 0x29e and conditionally calls a helper or sets another
 *   flag.
 * summary:
 *   The function takes an object pointer and a boolean-like parameter. If the parameter is
 *   zero, it calls set_flg_obj on a field at offset 0x34c. Otherwise, it calls
 *   eventflag_clr_flg. In both cases, it stores the non-zero status of the parameter into a
 *   boolean field at offset 0x29e. The specific subsystem is not identifiable from the
 *   provided code and callees.
 * @end */

#include "rtos_event_flag.h"
void arw_set_flag_and_call_helper_10514d72(int param_1,int param_2)

{
  if (param_2 == 0) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34c)), 0x8);
  }
  else {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34c)), 0x8);
  }
  *(bool *)(param_1 + 0x29e) = param_2 != 0;
  return;
}

/* @k10d set_flag_at_offset_0x34c @ 0x10514ce2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
void arw_set_flag_at_offset_0x34c(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34c)), 0x1);
  return;
}

/* @k10d set_mode_state_and_notify @ 0x10514d40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */

void arw_set_mode_state_and_notify(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_2 == 0) {
    iVar1 = 0;
  }
  else if (param_3 == 0) {
    iVar1 = 1;
  }
  else {
    iVar1 = 2;
  }
  aeev_issue_sequential_channel_commands(*(void **)(param_1 + 0x34),iVar1);
  *(char *)(param_1 + 0x29d) = (char)param_2;
  return;
}

/* @k10d set_two_flags_and_call_helper_twice @ 0x105143c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

uint32_t arw_set_two_flags_and_call_helper_twice(cls_105d624c *param_1,int param_2)

{
  if (param_2 == 0x150001) {
    param_1->field_0x354 = 1;
    param_1->field_0x355 = 1;
    arw_set_flag_at_offset_0x34c((int)param_1);
    arw_set_flag_at_offset_0x34c((int)param_1);
  }
  return 1;
}

/* @k10d update_object_state_and_notify_1051576a @ 0x1051576a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Updates state fields in a struct based on a flag, calls a virtual method if needed, and
 *   notifies a linked object.
 * summary:
 *   The function checks a byte at offset 0x29 in the object pointed to by param_2. If zero,
 *   it sets offset 0x10 to 0xa00009 and offset 0x8 to param_1+4. Otherwise, it invokes a
 *   virtual method (slot 17) on an object at offset 0x8d4, passing a boolean derived from a
 *   lookup, then sets offset 0x10 to 0xa00005 and offset 0x8 to param_1+4. It stores a
 *   value from offset 0x7ec (or 0) into offset 0xc, sets offset 0x14 to param_2, and
 *   finally calls rtos_msg_task_send with a pointer derived from param_1+0x48.
 * @end */
#include "rtos_msg_task.h"
#include "ae_ev_offset_control_ops.h"

void arw_update_object_state_and_notify_1051576a(int param_1,void *param_2)

{
  uint32_t uVar1;
  
  if (*(char *)((int)param_2 + 0x29) == '\0') {
    *(uint32_t *)((int)param_2 + 0x10) = 0xa00009;
    *(int *)((int)param_2 + 8) = param_1 + 4;
    uVar1 = 0;
  }
  else {
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[21].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[21].adj + (int)param_2,
               *(short *)(*(int *)((int)param_2 + 0x20) + 0xa0 + *(int *)((int)param_2 + 0x24) * 2)
               == 1);
    *(uint32_t *)((int)param_2 + 0x10) = 0xa00005;
    *(int *)((int)param_2 + 8) = param_1 + 4;
    uVar1 = *(uint32_t *)((int)param_2 + 0x7ec);
  }
  *(uint32_t *)((int)param_2 + 0xc) = uVar1;
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x48) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}
