#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "mode_ctx_mgr_114.h"
#include "event_ctx_mgr_119.h"
#include "mode_event_disp_115.h"
#include "shooting_mode_ctrl.h"
#include "rtos_event_flag.h"
#include "top_lcd_ctrl.h"
#include "key_record.h"
#include "event_context_ops.h"
#include "event_ctx_mgr_ops.h"
#include "mode_state_ops.h"
#include "rtos_semaphore.h"
#include "rtos_task.h"
#include "rtos_alarm.h"
#include "rtos_mailbox.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"
#include "console_uart.h"
#include "mode_event_ops.h"
#include "event_state_router.h"

/* @k10d dispatch_mode_event_handler_10430944 @ 0x10430944
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 115_mode_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches camera mode change events based on event ID and sub-state, updating internal
 *   flags and calling subsystem handlers.
 * summary:
 *   The function acts as a central dispatcher for mode-related events, branching on param_2
 *   (event ID) and param_3 (sub-state). For event 0x2000000, it handles three distinct sub-
 *   states involving object creation, flag updates, and calls to various subsystem
 *   functions like apply_settings_and_dispatch and apply_settings_change. It manages state
 *   flags at offsets 0x2c, 0x2d, 0x41, and 0xa0 within the object pointed to by param_1.
 *   Other event IDs trigger specific cleanup or status update routines.
 * @end */

/* WARNING: Instruction at (ram,0x10430960) overlaps instruction at (ram,0x1043095e)
    */

bool dispatch_mode_event_handler_10430944(void *param_1,int param_2,int param_3)

{
  uint8_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint32_t uVar7;
  bool bVar9;
  int *piVar8;
  uint32_t uVar10;
  int iVar11;
  bool bVar12;
  /* stock frame offsets 0x130..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_130[64];
    uint8_t auStack_f0[64];
    uint8_t auStack_b0[20];
    uint8_t auStack_9c[20];
    uint32_t uStack_88;
    uint8_t uStack_84;
    uint8_t pad_0_[3];
    uint32_t uStack_80;
    uint32_t auStack_7c[5];
    uint8_t auStack_68[20];
    uint32_t uStack_54;
    uint8_t uStack_50;
    uint8_t pad_1_[3];
    uint32_t uStack_4c;
    uint8_t auStack_48[64];
  } frame_;
  if (param_2 == 0x2000000) {
    bVar12 = false;
    if (param_3 == 1) {
      iVar2 = FUN_1042fe12((int)(*(uint32_t *)((int)param_1 + 0x38)));
      iVar3 = FUN_1042fe0a((int)(*(uint32_t *)((int)param_1 + 0x38)));
      iVar4 = read_field_at_offset_0x44(*(uint32_t *)((int)param_1 + 0x38));
      iVar5 = read_field_at_offset_0x90(*(uint32_t *)((int)param_1 + 0x38));
      if ((iVar3 == 0) || (iVar3 == 4)) {
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
      }
      *(uint8_t *)((int)param_1 + 0xa4) = uVar1;
      if ((iVar4 == 0) || (iVar4 == 4)) {
        iVar11 = 0;
      }
      else {
        iVar11 = 1;
      }
      if (iVar11 == 0) {
        FUN_1043462c((int)(*(uint32_t *)((int)param_1 + 0x30)));
      }
      if ((iVar3 != 2) || (bVar9 = true, iVar11 != 0)) {
        bVar9 = false;
      }
      if (*(char *)((int)param_1 + 0x41) == '\0') {
        key_record_new((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_130)));
        ecm_copy_struct_under_semaphore((int)param_1,frame_.auStack_130);
        if (((iVar4 == 4) && (iVar5 == 0)) && (*(int *)((int)param_1 + 0xa0) != 0)) {
          iVar4 = *(int *)((int)param_1 + 0x30);
          uVar6 = extract_status_bitfield((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_130)), 0x2e);
          apply_settings_and_dispatch(iVar4,uVar6 & 0xff,iVar11);
          bVar9 = true;
        }
        else {
          uVar7 = *(uint32_t *)((int)param_1 + 0x30);
          uVar6 = extract_status_bitfield((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_130)), 0x2e);
          apply_settings_change(uVar7,uVar6 & 0xff,iVar11);
        }
        if (bVar9) {
          ecm_set_flag_at_offset_0x7c_1043209a(param_1,1);
        }
        key_record_delete((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_130)), 2);
      }
      if ((iVar3 == 4) && ((iVar2 == 3 || (iVar2 == 0)))) {
        dispatch_event_with_timeout_10435380(*(uint32_t *)((int)param_1 + 0x30),0,0);
      }
      uVar10 = *(uint32_t *)((int)param_1 + 0x38);
      uVar7 = FUN_1042fe0a((int)(uVar10));
      uVar6 = get_field_at_offset_eight(uVar10,uVar7);
      if (((uVar6 & 1) != 0) && (iVar3 = dispatch_power_off_steps(param_1,uVar6), iVar3 != 0)) {
        key_record_new((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_f0)));
        ecm_copy_struct_under_semaphore((int)param_1,frame_.auStack_f0);
        iVar3 = *(int *)((int)param_1 + 0x30);
        uVar6 = extract_status_bitfield((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_f0)), 0x2e);
        apply_settings_and_dispatch(iVar3,uVar6 & 0xff,0);
        ecm_set_flag_at_offset_0x7c_1043209a(param_1,1);
        bVar9 = true;
        key_record_delete((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_f0)), 2);
      }
      copy_sr_debug_flags_to_struct(*(void **)((int)param_1 + 0x30));
      ec_evaluate_status_and_dispatch_result(param_1);
      if ((iVar5 == 0) || (iVar2 == 0)) {
        iVar2 = get_byte_at_offset_c(*(uint32_t *)((int)param_1 + 0x38),iVar2);
        if (iVar2 == 0) {
          *(uint32_t *)((int)param_1 + 0xa0) = 0;
        }
        else {
          iVar2 = read_byte_at_offset_0x16(*(uint32_t *)((int)param_1 + 0x30));
          if (iVar2 == 0) {
            *(uint32_t *)((int)param_1 + 0xa0) = 1;
          }
          else {
            *(uint32_t *)((int)param_1 + 0xa0) = 2;
          }
        }
        invoke_virtual_on_nine_objects(*(uint32_t *)((int)param_1 + 0x38),0x50001,
                     *(uint32_t *)((int)param_1 + 0xa0));
      }
      iVar2 = ecm_FUN_10432dce((int)(param_1));
      if (iVar2 != 0) {
        ecm_poll_event_until_clear(param_1,0);
        iVar2 = ecm_FUN_10432df0((int)(param_1));
        if (iVar2 == 3) {
          set_flag_and_call_helper_10435224(*(uint32_t *)((int)param_1 + 0x30),0);
          uVar7 = *(uint32_t *)((int)param_1 + 0x30);
          uVar10 = 1;
        }
        else {
          uVar7 = *(uint32_t *)((int)param_1 + 0x30);
          if (iVar2 == 2) {
            uVar10 = 0;
          }
          else {
            uVar10 = 1;
          }
        }
        set_flag_and_call_helper_10435224(uVar7,uVar10);
        ec_clear_struct_field_at_0x3c(param_1);
      }
      *(uint8_t *)((int)param_1 + 0x41) = 0;
      if (((bVar9) && (*(char *)((int)param_1 + 0x2c) == '\0')) &&
         (bVar9 = ecm_query_status_flag_0x400(param_1,1), bVar9)) {
        ecm_set_flag_at_offset_0x7c_1043209a(param_1,1);
        ecm_query_status_flag_0x400(param_1,1);
        bVar12 = false;
      }
    }
    else if (param_3 == 2) {
      if ((*(char *)((int)param_1 + 0x2d) != '\0') && (*(char *)((int)param_1 + 0x9c) == '\0')) {
        *(uint8_t *)((int)param_1 + 0x9d) = 0;
        ecm_set_flag_at_offset_0x7c_1043209a(param_1,0);
        top_lcd_ctrl_set_backlight((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)),0,0);
        *(uint8_t *)((int)param_1 + 0x2d) = 0;
        *(uint8_t *)((int)param_1 + 0x2c) = 0;
      }
      cls_1059f170_new((void*)(frame_.auStack_b0));
      cls_1059f170_new((void*)(frame_.auStack_9c));
      frame_.uStack_88 = 0;
      frame_.uStack_84 = 0;
      frame_.uStack_80 = 0;
      ecm_copy_five_values_between_objects((int)param_1,frame_.auStack_b0);
      update_status_flags_from_params(*(int *)((int)param_1 + 0x30),frame_.auStack_b0,1);
      uVar10 = *(uint32_t *)((int)param_1 + 0x34);
      uVar7 = get_standby_timeout_ms(*(uint32_t *)((int)param_1 + 0x30));
      top_lcd_ctrl_set_timer_ms((TopLcdCtrl *)(uintptr_t)((int)(uVar10)), (uint32_t)(uVar7));
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x8);
      cls_1059f170_destructor(frame_.auStack_9c,2);
      cls_1059f170_destructor(frame_.auStack_b0,2);
      bVar12 = false;
    }
    else if (param_3 == 3) {
      cls_1059f170_new((void*)(frame_.auStack_7c));
      cls_1059f170_new((void*)(frame_.auStack_68));
      frame_.uStack_54 = 0;
      frame_.uStack_50 = 0;
      frame_.uStack_4c = 0;
      ecm_copy_five_values_between_objects((int)param_1,frame_.auStack_7c);
      update_status_flags_from_params(*(int *)((int)param_1 + 0x30),frame_.auStack_7c,1);
      uVar10 = *(uint32_t *)((int)param_1 + 0x34);
      uVar7 = get_standby_timeout_ms(*(uint32_t *)((int)param_1 + 0x30));
      top_lcd_ctrl_set_timer_ms((TopLcdCtrl *)(uintptr_t)((int)(uVar10)), (uint32_t)(uVar7));
      iVar2 = ec_read_first_word_10433098(frame_.auStack_7c);
      if (((iVar2 == 2) &&
          (piVar8 = (int *)app_mode_activate(*(uint32_t *)((int)param_1 + 0x38),2),
          piVar8 != (int *)0x0)) &&
         (iVar2 = (((vtbl_entry*)(*piVar8))[5].fn)((int)((vtbl_entry*)(*piVar8))[5].adj + (int)piVar8),
         iVar2 != 0)) {
        key_record_new((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_48)));
        ecm_copy_struct_under_semaphore((int)param_1,frame_.auStack_48);
        (((vtbl_entry*)(*piVar8))[6].fn)((int)((vtbl_entry*)(*piVar8))[6].adj + (int)piVar8,frame_.auStack_48);
        key_record_delete((KeyRecord *)(uintptr_t)((void*)(frame_.auStack_48)), 2);
      }
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x8);
      cls_1059f170_destructor(frame_.auStack_68,2);
      cls_1059f170_destructor(frame_.auStack_7c,2);
      bVar12 = false;
    }
    else {
      bVar12 = false;
    }
  }
  else {
    bVar12 = false;
    if (param_2 == 0x2000001) {
      iVar2 = ecm_execute_power_off_sequence_10432a9c(param_1,param_3);
      bVar12 = iVar2 != 0;
    }
    else if (param_2 == 0x2000002) {
      dispatch_event_with_timeout_10435380(*(uint32_t *)((int)param_1 + 0x30),0,0);
    }
  }
  return bVar12;
}

/* @k10d dispatch_mode_transition_1043068c @ 0x1043068c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 115_mode_event_dispatcher (unit names are model-proposed)
 * @end */

uint32_t dispatch_mode_transition_1043068c(void *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  uint8_t uVar5;
  int *piVar3;
  int *piVar4;
  uint32_t uVar6;
  bool bVar7;
  /* stock frame offsets 0x3c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[5];
    uint32_t auStack_28[5];
    uint32_t uStack_14;
    uint8_t uStack_10;
    uint8_t pad_0_[3];
    uint32_t uStack_c;
  } frame_;
  ecm_ec_event_enqueue((int)(param_1)/* B-3: stock r4 = param_1 */, (uint32_t)param_2);
  query_object_state_and_set_flag(*(uint32_t *)((int)param_1 + 0x30),param_2);
  iVar1 = mode_ctrl_lock((void *)param_1,0);
  if (iVar1 == 0) {
    return 1;
  }
  iVar1 = check_object_state_and_invoke_slot(*(uint32_t *)((int)param_1 + 0x30),param_2);
  if (iVar1 != 0) {
    smc_invoke_virtual_if_flag_clear((uint32_t)app_mode_activate(*(uint32_t *)((int)param_1 + 0x38),2));
  }
  iVar2 = ecm_check_two_conditions_on_object(param_1);
  if (iVar2 != 0) goto LAB_10430930;
  uVar6 = *(uint32_t *)((int)param_1 + 0x30);
  uVar5 = (((vtbl_entry*)(*param_2))[7].fn)((int)((vtbl_entry*)(*param_2))[7].adj + (int)param_2,0x2e);
  update_mode_state_if_valid(uVar6,uVar5);
  cls_1059f170_new((void*)(frame_.auStack_3c));
  cls_1059f170_new((void*)(frame_.auStack_28));
  frame_.uStack_14 = 0;
  frame_.uStack_10 = 0;
  frame_.uStack_c = 0;
  ecm_copy_five_values_between_objects((int)param_1,frame_.auStack_3c);
  iVar2 = ec_read_first_word_10433098(frame_.auStack_3c);
  uVar6 = ec_read_first_word_10433098(frame_.auStack_28);
  if ((iVar1 == 0) || (iVar2 == 3)) {
    iVar1 = clear_pointer_at_offset_0x44(*(uint32_t *)((int)param_1 + 0x30),0);
    if ((iVar1 == 0) || (iVar2 == 3)) {
      if (iVar2 == 0) {
        iVar1 = mode0_activate(param_1,frame_.auStack_3c,param_2);
        goto LAB_10430864;
      }
      if (iVar2 == 1) {
        iVar1 = mode1_activate_ready(param_1,frame_.auStack_3c,param_2);
        goto LAB_10430864;
      }
      if (iVar2 == 2) {
        iVar1 = mode2_activate(param_1,frame_.auStack_3c,param_2);
        goto LAB_10430864;
      }
      if (iVar2 == 3) {
        iVar1 = mode3_activate_menu(param_1,frame_.auStack_3c);
        goto LAB_10430864;
      }
      if (iVar2 == 4) {
        iVar1 = mode4_activate(param_1,frame_.auStack_3c,param_2);
        goto LAB_10430864;
      }
      bVar7 = true;
    }
    else {
      mso_send_message_with_optional_payload(*(uint32_t *)((int)param_1 + 0x30),frame_.auStack_3c,1);
      mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),frame_.auStack_3c,1);
      iVar1 = 1;
LAB_10430864:
      bVar7 = iVar1 == 0;
    }
    if (bVar7) {
      piVar3 = (int *)app_mode_activate(*(uint32_t *)((int)param_1 + 0x38),iVar2);
      piVar4 = (int *)get_or_init_cached_value(*(uint32_t *)((int)param_1 + 0x38),uVar6);
      iVar1 = ec_check_and_release_object((int)param_1,param_2,piVar3,piVar4);
      if (iVar1 == 0) {
        if ((piVar4 != (int *)0x0) &&
           (iVar1 = (((vtbl_entry*)(*piVar4))[5].fn)((int)((vtbl_entry*)(*piVar4))[5].adj + (int)piVar4),
           iVar1 != 0)) {
          (**(code **)(*piVar4 + 0x34))((int)*(short *)(*piVar4 + 0x30) + (int)piVar4,param_2);
        }
        if ((piVar3 != (int *)0x0) &&
           (iVar1 = (((vtbl_entry*)(*piVar3))[5].fn)((int)((vtbl_entry*)(*piVar3))[5].adj + (int)piVar3),
           iVar1 != 0)) {
          (**(code **)(*piVar3 + 0x34))((int)*(short *)(*piVar3 + 0x30) + (int)piVar3,param_2);
        }
      }
      else {
        ecm_mode_ctrl_on_status_h_104329b0((int)param_1,(void *)0x1);
      }
    }
    else {
      ecm_clone_object_with_sem_guard((int)param_1,frame_.auStack_3c);
    }
  }
  else {
    ecm_mode_ctrl_on_status_h_104329b0((int)param_1,(void *)0x3);
  }
  cls_1059f170_destructor(frame_.auStack_28,2);
  cls_1059f170_destructor(frame_.auStack_3c,2);
LAB_10430930:
  mode_ctrl_unlock(param_1);
  return 1;
}

/* @k10d empty_stub_1043052c @ 0x1043052c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 115_mode_event_dispatcher (address-natural: after return_one_stub_10430528 0x10430528)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043052c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d initialize_object_state_10430446 @ 0x10430446
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 115_mode_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Initializes fields of a 0xa8-byte object by calling helper functions on sub-objects and
 *   allocating a new heap object.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs a series of
 *   initialization steps. It calls rtos_mailbox_init_default,
 *   forward_three_args_to_helper_10459edc, and wait_flg_obj on various offsets within the
 *   object, likely initializing sub-objects or flags. It allocates 0x40 bytes from the heap
 *   using heap_alloc, constructs a cls_105a8a1c object in that memory, and stores the
 *   pointer at offset 0x98. Finally, it retrieves a pointer from
 *   cpucom_channel_mgr_get_instance and calls cpucom_status_alloc_listener_slot
 *   twice with that pointer and the current object.
 * @end */

void initialize_object_state_10430446(cls_1059f088 *obj)

{
  void *pv_alloc_;
  int heap_ptr;
  void *table_base;

  rtos_mailbox_init_default((RtosMailbox *)((int)obj + 0x64));
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)((int)obj + 0x6c)), 2, 2);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)((int)obj + 0x74)), 1, 1);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)((int)obj + 0x7c)), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)((int)obj + 0x84)), 0);
  rtos_task_alloc_and_create((RtosTask *)(((int)obj + 8)), 10, 0x2000, 4);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)((int)obj + 0x44)), 1, 1);
  pv_alloc_ = heap_alloc((void *)0x40);
  heap_ptr = (uintptr_t)pv_alloc_;
  if (heap_ptr == 0) {
    heap_ptr = 0;
  }
  else {
    key_record_new((KeyRecord *)(uintptr_t)((cls_105a8a1c *)heap_ptr));
  }
  *(int *)((int)obj + 0x98) = heap_ptr;
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)((int)obj + 0x90)), 1, 1);
  rtos_alarm_create((RtosAlarm *)((int)obj + 0x24));
  table_base = *(void **)(cpucom_channel_mgr_get_instance() + 0x1c);
  cpucom_status_alloc_listener_slot((CpucomStatusChannel *)(uintptr_t)(table_base), 9, (int)obj + 4);
  cpucom_status_alloc_listener_slot((CpucomStatusChannel *)(uintptr_t)(table_base), 0xb, (int)obj + 4);
  return;
}

/* @k10d mode_ctrl_on_event @ 0x10430532
 * name: verified (structural evidence: d313: decompile switch; registered in the settings manager's listener table for 'H' and 'B' (snapshot of 0x8054d7bc+0x1ac))
 * unit: 115_mode_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Mode controller event handler: 0x10002/3 set flag bits 2/4, 0xa0009 ('H' status) and
 *   0xa000b ('B' status) handlers, 0x50000/0xd000x/0xe0001 transitions.
 * summary:
 *   VERIFIED: d313: decompile switch; registered in the settings manager's listener table
 *   for 'H' and 'B' (snapshot of 0x8054d7bc+0x1ac)
 * @end */

/* WARNING: Instruction at (ram,0x10430548) overlaps instruction at (ram,0x10430546)
    */

uint32_t mode_ctrl_on_event(int param_1,int param_2,uint32_t *param_3)

{
  int iVar1;
  void *pvVar2;
  
  if (param_2 == 0xa0009) {
    ecm_mode_ctrl_on_status_h_10432030(param_1);
  }
  else if (param_2 < 0xa000a) {
    if (param_2 == 0x10001) {
      pvVar2 = (void *)param_3[4];
      console_printf(&DAT_1059f180/*ROM*/,(void *)*param_3,(char *)(uint)*(byte *)(param_3 + 3),pvVar2);
      console_printf(&DAT_1059f1b4/*ROM*/,(char *)(uint)*(byte *)(param_3 + 1),(void *)param_3[2],pvVar2);
    }
    else if (param_2 == 0x10002) {
      /* B-15 FIX (d329): the original 0x10002 and 0x10003 cases set DIFFERENT flag bits (asm
       * 0x104305bc: bra:d with delay-slot ldi #0x2,r5 -> set_flg bit 0x2; 0x104305c0: ldi #0x4,r5
       * -> bit 0x4). The decompiler merged both cases into one arm setting only 0x4, losing the 0x2
       * case. The waiter (ecm_check_bit2_of_field_at_offset_0x7c) OR-waits on mask 0x6 and discriminates
       * on which bit (returns (flgptn & 4)==0), so the two events steer different downstream paths. */
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x2);
    }
    else if (param_2 == 0x10003) {
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x4);
    }
    else if (param_2 == 0x50000) {
      mode_ctrl_process_event(param_1,param_3);
    }
  }
  else if (param_2 == 0xd0002) {
    iVar1 = ecm_check_two_byte_flags_clear(param_1);
    if (iVar1 != 0) {
      ecm_set_flag_and_call_two_helpers_10432c64(param_1);
    }
  }
  else if (param_2 < 0xd0003) {
    if (param_2 == 0xa000b) {
      ecm_mode_ctrl_on_status_b(param_1);
      if (*(char *)(param_1 + 0xa4) != '\0') {
        process_mode_setting_updates(*(uint32_t *)(param_1 + 0x30),0);
      }
    }
    else if (param_2 == 0xd0001) {
      ecm_mode_ctrl_on_status_h_104329b0(param_1,param_3);
    }
  }
  else if (param_2 == 0xd0004) {
    ecm_ec_post_evt_0x10(param_1);
  }
  else if ((param_2 == 0xe0001) && (param_3 == (uint32_t *)0x1)) {
    ecm_mode_ctrl_on_status_h_104329b0(param_1,(void *)0x2);
  }
  return 1;
}

/* @k10d return_1_stub_1043052e @ 0x1043052e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 115_mode_event_dispatcher (address-natural: after return_one_stub_10430528 0x10430528)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1043052e(void)

{
  return 1;
}

/* @k10d return_1_stub_10430688 @ 0x10430688
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 115_mode_event_dispatcher (address-natural: after mode_ctrl_on_event 0x10430532)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10430688(void)

{
  return 1;
}

/* @k10d return_one_stub_10430528 @ 0x10430528
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 115_mode_event_dispatcher (unit names are model-proposed)
 * @end */

uint32_t return_one_stub_10430528(void)

{
  return 1;
}
