#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "rtos_heap_pool.h"
#include "calendar_date.h"
#include "fat_drive_desc.h"
#include "sdfs_locked.h"
#include "format_service.h"
#include "rtos_event_flag.h"
#include "sd_file_info.h"
#include "cluster_map.h"
#include "dcf_settings_proxy.h"
#include "exif_photo_info.h"
#include "cpucom_status_ctx.h"
#include "cpucom_channel_mgr.h"
#include "sd_dir_find.h"
#include "fat_geom_req.h"
#include "settings_core_ops_d.h"
#include "settings_core_ops_e.h"
#include "settings_core_ops_f.h"

/* @k10d alloc_heap_block_pool2 @ 0x1047c578
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t alloc_heap_block_pool2(uint32_t param_1,void *param_2)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_2,2);
  return uVar2;
}

/* @k10d build_event_from_params @ 0x1047c36c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a local event structure from input parameters and dispatches it via a
 *   helper.
 * summary:
 *   The function initializes a local buffer using alloc_and_init_0x68_struct, then
 *   populates it with values from param_2, param_3, param_4, and param_5. It clamps a value
 *   from param_4 to a maximum of 99 and copies additional bytes. It calls
 *   copy_eight_bytes_1045c584 and copy_null_terminated_string to process sub-structures,
 *   retrieves a value via call_helper_with_second_field_1047a608, and finally calls
 *   free_object_if_flag_set_1047a4c0 with the constructed buffer and a size of 2, returning
 *   the result of call_helper_with_second_field_1047a608.
 * @end */

uint32_t
build_event_from_params(int param_1,uint16_t *param_2,uint32_t param_3,ushort *param_4,int *param_5)

{
  struct {
    ushort uStack_70;
    uint8_t uStack_6e;
    uint8_t uStack_6d;
    uint8_t auStack_6c[80];  /* +0x04 */
    uint32_t uStack_1c;  /* +0x54 */
    uint16_t uStack_18;  /* +0x58 */
    uint16_t uStack_16;  /* +0x5a */
    uint16_t uStack_14;  /* +0x5c */
    uint16_t auStack_12[5];  /* +0x5e */
  } _cfg_70;
  uint32_t uVar1;
  
  alloc_and_init_0x68_struct(&_cfg_70.uStack_70);
  _cfg_70.uStack_18 = *param_2;
  _cfg_70.uStack_16 = param_2[1];
  _cfg_70.uStack_14 = (uint16_t)param_5[0x67];
  _cfg_70.uStack_1c = param_3;
  calendar_date_copy(_cfg_70.auStack_12,(uint16_t *)(param_5 + 0x6a));
  copy_null_terminated_string(_cfg_70.auStack_6c,(char *)(*param_5 + 0x19));
  _cfg_70.uStack_70 = *param_4;
  if (99 < _cfg_70.uStack_70) {
    _cfg_70.uStack_70 = 0;
  }
  _cfg_70.uStack_6e = *(uint8_t *)((int)param_4 + 3);
  _cfg_70.uStack_6d = *(uint8_t *)(param_4 + 1);
  uVar1 = call_helper_with_second_field_1047a608(*(int *)(param_1 + 0x54),(short *)&_cfg_70.uStack_70);
  free_object_if_flag_set_1047a4c0(&_cfg_70.uStack_70,2);
  return uVar1;
}

/* @k10d check_and_cleanup_object_field @ 0x1047bd92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

bool check_and_cleanup_object_field(void *param_1)

{
  int iVar1;
  
  iVar1 = FUN_10477f54((int)(*(uint32_t *)((int)param_1 + 0x50)));
  if (iVar1 == 0) {
    call_two_helpers_on_field_c(*(uint32_t *)((int)param_1 + 0x50));
    sdfs_locked_unmount((SdFsLocked *)(uintptr_t)(*(int *)((int)param_1 + 0x58)), *(void **)((int)param_1 + 100));
    *(uint8_t *)((int)param_1 + 0x48) = 0;
    fat_drive_desc_reset((FatDriveDesc *)(uintptr_t)((uint8_t *)((int)param_1 + 0x48)));
  }
  return iVar1 == 0;
}

/* @k10d check_and_execute_object_action @ 0x1047bde0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates object state via helper calls and conditionally executes an action routine.
 * summary:
 *   The function performs a series of checks on the object pointed to by param_1. It first
 *   calls an unknown function at 0x10477f54 with a field at offset 0x50. If that returns 0,
 *   it calls another function at 0x1047e63e with a field at offset 0x48. If that is non-
 *   zero, it calls check_and_cleanup_object_field. If that returns true, it calls
 *   format_service_run_format with fields at offsets 0x5c, 0x20, and 0x64. Finally, if
 *   the field at offset 0x34 is 0, it calls process_status_flags_and_dispatch and returns
 *   its result; otherwise, it returns 0.
 * @end */

int check_and_execute_object_action(void *param_1)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar1 = FUN_10477f54((int)(*(uint32_t *)((int)param_1 + 0x50)));
  iVar3 = 0;
  if ((((iVar1 == 0) && (iVar1 = fat_drive_desc_is_present((FatDriveDesc *)(uintptr_t)((int)param_1 + 0x48)), iVar1 != 0)) &&
      (bVar2 = check_and_cleanup_object_field(param_1), bVar2)) &&
     (format_service_run_format((FormatService *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x5c)),(int)param_1 + 0x20,
                   *(uint32_t *)((int)param_1 + 100)), *(int *)((int)param_1 + 0x34) == 0)) {
    iVar3 = process_status_flags_and_dispatch(param_1);
  }
  return iVar3;
}

/* @k10d clear_field_if_two_checks_pass_1047bc58 @ 0x1047bc58
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two conditions on an object and clears a 4-byte field at offset 0x34 if both
 *   succeed.
 * summary:
 *   Calls fat_drive_desc_is_valid with a pointer to offset 0x48 of the input object; if non-
 *   zero, calls query_status_and_fill_result with the object and a value derived from a
 *   pointer at offset 0x70. If both calls return non-zero, writes 0 to the 4-byte field at
 *   offset 0x34 of the input object. No camera-specific subsystem is identifiable from the
 *   available information.
 * @end */

void clear_field_if_two_checks_pass_1047bc58(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) &&
     (iVar1 = query_status_and_fill_result(param_1, (void *)**(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc)), iVar1 != 0))
  {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d configure_and_dispatch_event @ 0x1047be3c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates object state, updates fields at offsets 0x8c-0x92, and dispatches a virtual
 *   call with a constructed parameter block.
 * summary:
 *   The function checks a status via call_subroutine_with_offset_c_10477e8c and
 *   increment_counters_on_nonzero_check. If valid, it copies two 16-bit values from param_2
 *   to the object and stores param_3 at offset 0x8c. It then calls alloc_heap_block_pool2,
 *   populates a local array (param_4) with pointers and constants, and invokes a virtual
 *   method (slot 7) on the object's vtable. Finally, it calls eventflag_wai_flg,
 *   eventflag_clr_flg, decrement_counter_on_success, and release_heap_block_1047c598 before
 *   returning the byte at offset 0x6c.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint8_t configure_and_dispatch_event(int param_1,uint16_t *param_2,uint32_t param_3,int *param_4)

{
  uint8_t uVar1;
  int iVar2;
  int iVar3;
  cls_105ab468 cStack_28;
  
  uVar1 = 0;
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&cStack_28));
  iVar2 = call_subroutine_with_offset_c_10477e8c(*(int *)(param_1 + 0x50),(uint32_t)param_2,param_3,(uint32_t)&cStack_28);
  if (iVar2 != 0) {
    if ((uint16_t *)(param_1 + 0x90) != param_2) {
      *(uint16_t *)(param_1 + 0x90) = *param_2;
      *(uint16_t *)(param_1 + 0x92) = param_2[1];
    }
    *(uint32_t *)(param_1 + 0x8c) = param_3;
    iVar2 = increment_counters_on_nonzero_check(*(int *)(param_1 + 0x50),param_1 + 0x88);
    if ((iVar2 != 0) && (iVar2 = alloc_heap_block_pool2(param_1,(void *)0x10000), iVar2 != 0)) {
      *param_4 = param_1 + 0x88;
      param_4[1] = -1;
      param_4[3] = iVar2;
      param_4[4] = 0x10000;
      iVar3 = **(int **)(param_1 + 0x60);
      (((vtbl_entry*)(iVar3))[7].fn)
                ((int)*(int **)(param_1 + 0x60) + (int)((vtbl_entry*)(iVar3))[7].adj,param_1 + 0x20,
                 param_4);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), 1);
      decrement_counter_on_success(*(int *)(param_1 + 0x50),param_1 + 0x88);
      release_heap_block_1047c598((uint32_t)(param_1),(void *)(iVar2));
      uVar1 = *(uint8_t *)(param_1 + 0x6c);
    }
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&cStack_28), 2);
  return uVar1;
}

/* @k10d copy_and_notify_state_change @ 0x1047c6c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t copy_and_notify_state_change(int param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  int iVar4;
  
  puVar3 = (uint32_t *)(param_1 + 0x34);
  iVar4 = 0x14;
  do {
    iVar4 = iVar4 + -4;
    *(uint32_t *)(iVar4 + (int)puVar3) = *(uint32_t *)(iVar4 + param_2);
  } while (iVar4 != 0);
  piVar1 = *(int **)(*(int *)(param_1 + 0x70) + 8);
  iVar4 = *piVar1;
  (((vtbl_entry*)(iVar4))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar4))[2].adj,0x10009,puVar3);
  if (*(char *)(param_1 + 0x44) == '\0') {
    uVar2 = 0;
  }
  else {
    *puVar3 = 2;
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

/* @k10d copy_struct_and_invoke_virtual @ 0x1047c5b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t copy_struct_and_invoke_virtual(int param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = 0x14;
  do {
    iVar3 = iVar3 + -4;
    *(uint32_t *)(iVar3 + param_1 + 0x34) = *(uint32_t *)(iVar3 + param_2);
  } while (iVar3 != 0);
  if (*(int *)(param_1 + 0x34) == 3) {
    piVar1 = *(int **)(*(int *)(param_1 + 0x70) + 8);
    iVar3 = *piVar1;
    uVar2 = (((vtbl_entry*)(iVar3))[2].fn)
              ((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,0x10034,(uint32_t *)(param_1 + 0x34));
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d create_and_configure_object_1047c406 @ 0x1047c406
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Creates a cls_105aaebc object, configures it via virtual calls, and conditionally
 *   registers it.
 * summary:
 *   Checks a condition via allocate_and_init_buffer_1047a5b8 on a field at offset 0x54. If
 *   true, allocates a cls_105aaebc object on the stack, calls virtual slots 2, 4, 3, and 1
 *   in sequence. Conditionally calls call_helper_with_second_field_1047a6ac if
 *   call_helper_with_offset_c_10477f30 returns non-zero on field 0x50. The object is then
 *   destroyed via the virtual destructor call (slot 1).
 * @end */

void create_and_configure_object_1047c406(void *param_1)

{
  uint32_t stk_frame[6];   /* frame slots Ghidra left untyped (stack0xffffffe8..) */
  int iVar1;

  iVar1 = allocate_and_init_buffer_1047a5b8(*(uint32_t *)((int)param_1 + 0x54));
  if (iVar1 != 0) {
    cluster_map_new((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    cluster_map_alloc((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)), 2, (void *)0x3e8);
    cluster_map_clear((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    iVar1 = call_helper_with_offset_c_10477f30(*(int *)((int)param_1 + 0x50),(uint32_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    if (iVar1 != 0) {
      call_helper_with_second_field_1047a6ac((int)(*(uint32_t *)((int)param_1 + 0x54)),(uint32_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    }
    cluster_map_release((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    cluster_map_delete((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)), 2);
  }
  return;
}

/* @k10d create_and_configure_object_1047c484 @ 0x1047c484
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Instantiates a cls_105aaebc object, configures it with parameters 2 and 10000, and
 *   conditionally passes it to a handler based on a field check.
 * summary:
 *   Allocates a stack instance of cls_105aaebc and calls its virtual slot 2 with arguments
 *   2 and 10000. It then calls virtual slot 4. It reads a pointer from param_1+0x50, checks
 *   it via call_helper_on_field_c, and if non-zero, calls
 *   call_helper_with_second_field_1047a6be with param_1+0x54, param_2, and the new object.
 *   Finally, it calls virtual slots 3 and 1 on the object, likely for cleanup or
 *   finalization.
 * @end */

void create_and_configure_object_1047c484(int param_1,uint32_t param_2)

{
  uint32_t stk_frame[6];   /* frame slots Ghidra left untyped (stack0xffffffe8..) */
  int iVar1;
  
  cluster_map_new((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
  cluster_map_alloc((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)), 2, (void *)0x2710);
  cluster_map_clear((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
  iVar1 = call_helper_on_field_c(*(int *)(param_1 + 0x50),param_2,(uint32_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
  if (iVar1 != 0) {
    call_helper_with_second_field_1047a6be((int)(*(uint32_t *)(param_1 + 0x54)),(uint32_t)(param_2),(uint32_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
  }
  cluster_map_release((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
  cluster_map_delete((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)), 2);
  return;
}

/* @k10d dispatch_event_if_pending @ 0x1047c650
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_event_if_pending(int param_1,uint16_t *param_2)

{
  int iVar1;
  /* stock frame offsets 0x70..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint16_t auStack_70[44];
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t tail_[12];
  } frame_;
  iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
  if ((*(int *)(iVar1 + 4) != 0) ||
     (iVar1 = FUN_1047a6a2((uint32_t)(*(uint32_t *)(param_1 + 0x54)), (int)(*(uint32_t *)(iVar1 + 0xc))),
     iVar1 != 0)) {
    alloc_and_init_0x68_struct(frame_.auStack_70);
    frame_.uStack_18 = *param_2;
    frame_.uStack_16 = param_2[1];
    frame_.auStack_70[0] = 0;
    call_helper_with_second_field_1047a608(*(int *)(param_1 + 0x54),(short *)frame_.auStack_70);
    free_object_if_flag_set_1047a4c0(frame_.auStack_70,2);
  }
  return 0;
}

/* @k10d dispatch_state_transition_1047bfb0 @ 0x1047bfb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_state_transition_1047bfb0(int param_1,short *param_2,short *param_3)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  iVar1 = call_helper_with_second_field_1047a570(*(int *)(param_1 + 0x54));
  uVar3 = 0;
  if (iVar1 != 0) {
    uVar2 = accumulate_until_pointer_matches(*(uint32_t *)(param_1 + 0x50));
    uVar3 = FUN_1047a950((uint)(uVar2), (uint)(999));
    *(uint32_t *)(param_1 + 0x40) = uVar3;
    *(uint32_t *)(param_1 + 0x34) = 3;
    call_helper_with_second_field_1047a5f6(*(uint32_t *)(param_1 + 0x54));
    allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
    if (*param_3 == 0) {
      uVar3 = 1;
    }
    else {
      if (((*param_2 == 0) || (param_2[1] == 0)) || (uVar2 < 1000)) {
        poll_state_until_stable(param_1,param_3);
      }
      else {
        poll_and_process_event_pair(param_1,param_2,param_3);
      }
      if (*(char *)(param_1 + 0x44) == '\0') {
        uVar3 = allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
      }
      else {
        call_helper_with_second_field_1047a5f6(*(uint32_t *)(param_1 + 0x54));
        *(uint32_t *)(param_1 + 0x34) = 2;
        uVar3 = 0;
      }
    }
  }
  return uVar3;
}

/* @k10d free_if_flag_set_1047c8f8 @ 0x1047c8f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

void free_if_flag_set_1047c8f8(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d init_object_with_three_queries @ 0x1047c7a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries three values from a helper object and stores them in the target struct if all
 *   are non-zero.
 * summary:
 *   The function first calls eventflag_wai_flg with a pointer to offset 0x2c of the input
 *   object. If that call fails, it proceeds to call dcf_settings_proxy_get_instance to get
 *   a handle, then calls dcf_settings_proxy_get_slot_field_a,
 *   dcf_settings_proxy_get_slot_field_b, and dcf_settings_proxy_get_slot_field_c with that
 *   handle and a value from offset 0x68. If all three results are non-zero, it sets several
 *   byte flags at offsets 0x48-0x49 and stores the three results at offsets 0x74, 0x78, and
 *   0x7c. It also calls dcf_settings_proxy_get_slot_state and stores the result at 0x84. Finally,
 *   it calls set_flg_obj on the pointer at offset 0x2c.
 * @end */

void init_object_with_three_queries(int param_1)

{
  uint32_t *puVar1;
  bool bVar6;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint32_t uStack_c;
  
  uStack_c = 0;
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  bVar6 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 2, (uint32_t *)(void *)(&uStack_c), iRam105a2af4);
  if (!bVar6) {
    iVar2 = dcf_settings_proxy_get_instance();
    iVar3 = dcf_settings_proxy_get_slot_field_a((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
    iVar4 = dcf_settings_proxy_get_slot_field_b((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
    iVar5 = dcf_settings_proxy_get_slot_field_c((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
    if (((iVar3 != 0) && (iVar4 != 0)) && (iVar5 != 0)) {
      *(uint8_t *)(param_1 + 0x49) = 1;
      *(uint8_t *)(param_1 + 0x4c) = 0;
      *(uint8_t *)(param_1 + 0x4b) = 1;
      *(uint8_t *)(param_1 + 0x48) = 1;
      *(uint8_t *)(param_1 + 0x4a) = 0;
      *(int *)(param_1 + 0x74) = iVar3;
      *(int *)(param_1 + 0x78) = iVar4;
      *(int *)(param_1 + 0x7c) = iVar5;
      iVar2 = dcf_settings_proxy_get_slot_state((DcfSettingsProxy *)(uintptr_t)iVar2,*(uint32_t *)(param_1 + 0x68));
      *(int *)(param_1 + 0x84) = iVar2;
      *(bool *)(param_1 + 0x80) = iVar2 != 0;
      rtos_event_flag_set((RtosEventFlag *)(void *)(puVar1), 0x1);
    }
    rtos_event_flag_set((RtosEventFlag *)(void *)(puVar1), 0x2);
  }
  return;
}

/* @k10d init_pair_zero_minus_one @ 0x1047c8d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Ensures a pointer to an 8-byte pair is valid, allocating it if NULL, then sets the
 *   first word to 0 and the second to 0xffffffff.
 * summary:
 *   Takes a pointer parameter; if it is NULL, allocates 8 bytes via heap_alloc. If the
 *   resulting pointer is non-NULL, writes 0 to the first 32-bit word and 0xffffffff to the
 *   second. The caller is a virtual method slot, suggesting this initializes a small object
 *   or state pair, but the specific camera subsystem role is not determinable from the code
 *   alone.
 * @end */

void init_pair_zero_minus_one(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0xffffffff;
  }
  return;
}

/* @k10d poll_and_process_event_pair @ 0x1047c162
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a state object until a target pair of ushort values is reached, processing
 *   intermediate states via helper calls.
 * summary:
 *   The function initializes a local buffer from param_2 and enters a loop that calls
 *   configure_and_dispatch_event to check state. If the state is active (non-zero return),
 *   it calls build_event_from_params, increments a counter at param_1+0x3c, and invokes a
 *   virtual method with argument 0x1000d. It then calls forward_field_at_offset_0x10 on an
 *   object at param_1+0x50. The loop continues until the local state variables (auStack_c[0],
 *   auStack_c[1]) match the target values in param_2. If the state changes unexpectedly or a
 *   flag at param_1+0x44 is set, it may re-enter a similar processing loop or return early.
 * @end */

void poll_and_process_event_pair(int param_1,ushort *param_2,ushort *param_3)

{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint32_t *puVar5;
  uint32_t auStack_3a4[1];
  struct {   /* stock frame layout: SP-0x37c .. SP-0x8 (0x374 bytes) */
    cls_105b572c cStack_37c;  /* +0x00 */
    cls_105b572c cStack_1c4;  /* +0x1b8 */
    ushort auStack_c[2];  /* +0x370 */
  } _cfg_37c;
  
  puVar5 = (uint32_t *)auStack_3a4;
  iVar3 = 4;
  do {
    iVar4 = iVar3 + -1;
    *(uint8_t *)((int)&_cfg_37c.cStack_1c4.field_0x1b4 + iVar3 + 3) =
         *(uint8_t *)(iVar4 + (int)param_2);
    iVar3 = iVar4;
  } while (iVar4 != 0);
  iVar3 = 1;
  while( true ) {
    exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&_cfg_37c.cStack_37c));
    iVar4 = configure_and_dispatch_event(param_1, &_cfg_37c.auStack_c[0], 0, (int *)&_cfg_37c.cStack_37c);
    if (iVar4 != 0) {
      *puVar5 = (uintptr_t)(&_cfg_37c.cStack_37c);
      iVar3 = build_event_from_params(param_1,&_cfg_37c.auStack_c[0],0,param_3,(int *)*puVar5);
      *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + 1;
      piVar2 = *(int **)(*(int *)(param_1 + 0x70) + 8);
      iVar4 = *piVar2;
      (((vtbl_entry*)(iVar4))[2].fn)
                ((int)piVar2 + (int)((vtbl_entry*)(iVar4))[2].adj,0x1000d,(uint32_t *)(param_1 + 0x34));
    }
    forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),0x1,(void *)_cfg_37c.auStack_c);
    if ((_cfg_37c.auStack_c[0] <= *param_2) && (_cfg_37c.auStack_c[1] <= param_2[1])) break;
    exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&_cfg_37c.cStack_37c),2);
    if ((iVar3 != 1) || (*(char *)(param_1 + 0x44) != '\0')) {
      uVar1 = *param_2;
LAB_1047c25c:
      if (((_cfg_37c.auStack_c[0] != uVar1) || (_cfg_37c.auStack_c[1] != param_2[1])) && (iVar3 == 1)) {
        if (&_cfg_37c.auStack_c[0] != param_2) {
          _cfg_37c.auStack_c[0] = *param_2;
          _cfg_37c.auStack_c[1] = param_2[1];
        }
        forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),0x2,(void *)_cfg_37c.auStack_c);
        iVar3 = 1;
        while( true ) {
          exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&_cfg_37c.cStack_1c4));
          iVar4 = configure_and_dispatch_event(param_1, &_cfg_37c.auStack_c[0], 0, (int *)&_cfg_37c.cStack_1c4);
          if (iVar4 != 0) {
            *puVar5 = (uintptr_t)(&_cfg_37c.cStack_1c4);
            iVar3 = build_event_from_params(param_1,&_cfg_37c.auStack_c[0],0,param_3,(int *)*puVar5);
            *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + 1;
            piVar2 = *(int **)(*(int *)(param_1 + 0x70) + 8);
            iVar4 = *piVar2;
            (((vtbl_entry*)(iVar4))[2].fn)
                ((int)piVar2 + (int)((vtbl_entry*)(iVar4))[2].adj,0x1000d,(uint32_t *)(param_1 + 0x34));
          }
          forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),0x2,(void *)_cfg_37c.auStack_c);
          if ((*param_2 == _cfg_37c.auStack_c[0]) && (param_2[1] == _cfg_37c.auStack_c[1])) break;
          exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&_cfg_37c.cStack_1c4),2);
          if (iVar3 != 1) {
            return;
          }
          if (*(char *)(param_1 + 0x44) != '\0') {
            return;
          }
        }
        exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&_cfg_37c.cStack_1c4),2);
      }
      return;
    }
  }
  exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&_cfg_37c.cStack_37c),2);
  uVar1 = *param_2;
  goto LAB_1047c25c;
}

/* @k10d poll_state_until_stable @ 0x1047c070
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a state function in a loop until the returned pair of shorts stabilizes or a flag
 *   is set.
 * summary:
 *   The function first checks a condition via forward_field_at_offset_0x10. If true, it
 *   enters a loop that calls configure_and_dispatch_event to update a local state structure
 *   (auStack_1c8) and compares the resulting shorts (sStack_10/_cfg_e.uStack_e) against previous
 *   values (_cfg_e.sStack_c/_cfg_e.sStack_a). It increments a counter at param_1+0x3c and invokes a
 *   virtual method (slot 2) on an object retrieved from param_1+0x70. The loop continues as
 *   long as the state values change, a local flag (iStack_1d0) is 1, and a byte at
 *   param_1+0x44 is 0. It uses exif_image_rec_new/delete for object lifecycle management
 *   within the loop.
 * @end */

void poll_state_until_stable(int param_1,ushort *param_2)

{
  struct {
    short sStack_10;
    uint16_t uStack_e;
    short sStack_c;
    short sStack_a;
  } _cfg_e;
  int iVar1;
  int *piVar2;
  uint32_t *puVar4;
  uint32_t auStack_1e4[1];
  int iStack_1d0;
  cls_105b572c cStack_1c8;
  puVar4 = (uint32_t *)auStack_1e4;
  _cfg_e.sStack_10 = 0;
  _cfg_e.uStack_e = 0;
  iVar1 = forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),0x0,(void *)&_cfg_e.sStack_10);
  if (iVar1 != 0) {
    forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),0x1,(void *)&_cfg_e.sStack_10);
    iStack_1d0 = 1;
    _cfg_e.sStack_c = _cfg_e.sStack_10;
    _cfg_e.sStack_a = (short)_cfg_e.uStack_e;
    do {
      exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&cStack_1c8));
      iVar1 = configure_and_dispatch_event(param_1,(uint16_t *)&_cfg_e.sStack_10,0,(int *)&cStack_1c8);
      if (iVar1 != 0) {
        *puVar4 = (uintptr_t)(&cStack_1c8);
        iStack_1d0 = build_event_from_params(param_1,(uint16_t *)&_cfg_e.sStack_10,0,param_2,(int *)*puVar4);
      }
      *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + 1;
      piVar2 = *(int **)(*(int *)(param_1 + 0x70) + 8);
      iVar1 = *piVar2;
      (((vtbl_entry*)(iVar1))[2].fn)
                ((int)piVar2 + (int)((vtbl_entry*)(iVar1))[2].adj,0x1000d,param_1 + 0x34);
      forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),0x1,(void *)&_cfg_e.sStack_10);
      exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&cStack_1c8),2);
    } while ((((_cfg_e.sStack_c != _cfg_e.sStack_10) || (_cfg_e.sStack_a != (short)_cfg_e.uStack_e)) && (iStack_1d0 == 1)) &&
            (*(char *)(param_1 + 0x44) == '\0'));
  }
  return;
}

/* @k10d process_object_with_helper_chain @ 0x1047bf3a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a temporary object, calls two processing helpers in sequence, and returns a
 *   status from a final helper.
 * summary:
 *   The function initializes a stack-allocated object via exif_image_rec_new. It checks a
 *   value derived from param_1+0x54, then calls configure_and_dispatch_event and
 *   build_event_from_params with the object and other parameters. If successful, it calls
 *   allocate_and_init_buffer_1047a664 to get a return value. The object is deleted before
 *   returning.
 * @end */

uint32_t process_object_with_helper_chain(int param_1,uint16_t *param_2,ushort *param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint32_t auStack_1d8[1];
  cls_105b572c cStack_1c0;
  
  puVar3 = (uint32_t *)auStack_1d8;
  exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&cStack_1c0));
  iVar1 = call_helper_with_second_field_1047a570(*(int *)(param_1 + 0x54));
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar1 = configure_and_dispatch_event(param_1, param_2, 0, (int *)&cStack_1c0), iVar1 != 0)) {
    *puVar3 = (uintptr_t)(&cStack_1c0);
    iVar1 = build_event_from_params(param_1,param_2,0,param_3,(int *)*puVar3);
    if (iVar1 != 0) {
      uVar2 = allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
    }
  }
  exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&cStack_1c0),2);
  return uVar2;
}

/* @k10d process_status_flags_and_dispatch @ 0x1047bc94
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Evaluates a sequence of status checks on an object, sets corresponding flag bytes, and
 *   conditionally calls a handler.
 * summary:
 *   The function takes an object pointer and reads fields at offsets 0x58 and 0x64 to call
 *   a series of status-checking functions (sdfs_locked_is_mounted,
 *   sdfs_locked_is_write_protected, sdfs_locked_mount, sdfs_locked_get_last_error). Based on
 *   the return values, it sets specific flag bytes at offsets 0x49 through 0x4d and 0x80.
 *   If a specific error path is taken (call_with_offset_0x1c returns non-zero), it calls
 *   create_and_configure_object_1047c406. Finally, it sets a completion flag at offset 0x48
 *   and returns the result of the last check.
 * @end */

int process_status_flags_and_dispatch(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = sdfs_locked_is_mounted((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x58)), *(void **)((int)param_1 + 100));
  iVar2 = 0;
  if (iVar1 != 0) {
    *(uint8_t *)((int)param_1 + 0x49) = 1;
    iVar1 = sdfs_locked_is_write_protected((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x58)), *(uint32_t *)((int)param_1 + 100));
    if (iVar1 == 0) {
      *(uint8_t *)((int)param_1 + 0x4c) = 1;
    }
    iVar1 = sdfs_locked_mount((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x58)), *(void **)((int)param_1 + 100));
    if (iVar1 == 0) {
      iVar1 = sdfs_locked_get_last_error((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x58)));
      if (iVar1 == 1) {
        *(uint8_t *)((int)param_1 + 0x4a) = 0;
      }
      else {
        iVar1 = sdfs_locked_get_last_error((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x58)));
        if (iVar1 == 0x13) {
          *(uint8_t *)((int)param_1 + 0x4d) = 1;
          *(uint8_t *)((int)param_1 + 0x4a) = 0;
        }
        else {
          iVar1 = cpucom_channel_mgr_get_instance();
          cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 8))), (int)(0x10),(uint)(1));
          *(uint8_t *)((int)param_1 + 0x4a) = 1;
        }
      }
    }
    else {
      *(uint8_t *)((int)param_1 + 0x4b) = 1;
      iVar1 = call_with_offset_0x1c(*(int *)((int)param_1 + 0x50));
      if (iVar1 != 0) {
        *(uint8_t *)((int)param_1 + 0x4a) = 0;
        iVar2 = call_helper_with_offset_c_10477f82(*(int *)((int)param_1 + 0x50));
        iVar1 = call_helper_with_offset_0x1c(*(int *)((int)param_1 + 0x50));
        if (iVar1 == 0) {
          *(uint8_t *)((int)param_1 + 0x80) = 0;
        }
        else {
          *(uint8_t *)((int)param_1 + 0x80) = 1;
        }
      }
    }
  }
  if (iVar2 != 0) {
    create_and_configure_object_1047c406(param_1);
  }
  *(uint8_t *)((int)param_1 + 0x48) = 1;
  return iVar2;
}

/* @k10d query_status_and_fill_result @ 0x1047c4f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t query_status_and_fill_result(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint uStack_c;
  } _cfg_14;
  int iVar1;
  uint32_t uVar2;
  sd_dir_find_new((SdDirFind *)&_cfg_14.uStack_14);
  uVar2 = 1;
  if (*(char *)(param_1 + 0x4c) == '\0') {
    iVar1 = sdfs_locked_get_free_space((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)), *(uint32_t *)(param_1 + 100), &_cfg_14.uStack_14);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      *param_2 = _cfg_14.uStack_10;
      if (_cfg_14.uStack_c < 6) {
        iVar1 = 0;
      }
      else {
        iVar1 = _cfg_14.uStack_c - 5;
      }
      param_2[1] = iVar1;
      param_2[2] = _cfg_14.uStack_14;
    }
  }
  else {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
  }
  sd_dir_find_delete((SdDirFind *)&_cfg_14.uStack_14,2);
  return uVar2;
}

/* @k10d release_heap_block_1047c598 @ 0x1047c598
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

void release_heap_block_1047c598(uint32_t param_1,void *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_2);
  return;
}

/* @k10d send_struct_via_handler @ 0x1047c748
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a local message struct from parameters and passes it to a handler function.
 * summary:
 *   The function initializes a local stack structure, setting the first field to 1 and
 *   copying two 16-bit values from param_2 and param_3 into the struct. It then calls
 *   link_object_into_list_10477ee6 with a pointer derived from param_1 (offset 0x50) and
 *   the address of this local struct. Finally, it calls fat_geom_req_delete with
 *   the struct and the value 2, likely for cleanup or completion signaling. The return
 *   value of link_object_into_list_10477ee6 is returned to the caller.
 * @end */

uint32_t send_struct_via_handler(int param_1,uint16_t *param_2,uint32_t param_3)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint32_t uStack_14;
    uint8_t _pad_10[4];  /* +0x10 */
    int iStack_c;  /* +0x14 */
  } _cfg_20;
  uint32_t uVar1;
  
  fat_geom_req_new((FatGeomReq *)(uintptr_t)(&_cfg_20.uStack_20));
  _cfg_20.iStack_c = param_1 + 0x20;
  _cfg_20.uStack_20 = 1;
  _cfg_20.uStack_1c = 0;
  _cfg_20.uStack_18 = *param_2;
  _cfg_20.uStack_16 = param_2[1];
  _cfg_20.uStack_14 = param_3;
  uVar1 = link_object_into_list_10477ee6(*(int *)(param_1 + 0x50),(int)&_cfg_20.uStack_20);
  fat_geom_req_delete((FatGeomReq *)(uintptr_t)(&_cfg_20.uStack_20), 2);
  return uVar1;
}

/* @k10d set_flag_from_state_and_update @ 0x1047c70e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

uint32_t set_flag_from_state_and_update(int param_1,int *param_2)

{
  if (*param_2 == 0) {
    *(uint8_t *)(param_1 + 0x6c) = 1;
  }
  else {
    if (*param_2 != 1) {
      return 0;
    }
    *(uint8_t *)(param_1 + 0x6c) = 0;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), 0x1);
  return 0;
}

/* @k10d set_mode_flag_from_state @ 0x1047c87a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */

void set_mode_flag_from_state(void *param_1)

{
  uint8_t uVar1;
  int iVar2;
  
  iVar2 = sdfs_locked_get_last_error((SdFsLocked *)(uintptr_t)(*(void **)((int)param_1 + 0x58)));
  if (iVar2 == 0x10) {
    uVar1 = 1;
    iVar2 = 4;
  }
  else if (iVar2 == 1) {
    uVar1 = 0;
    iVar2 = 3;
  }
  else {
    if (iVar2 == 0xf) {
      fat_drive_desc_clear((FatDriveDesc *)(uintptr_t)((char *)((int)param_1 + 0x48)));
      return;
    }
    if ((iVar2 != 0xd) && (iVar2 != 0x16)) {
      return;
    }
    uVar1 = 1;
    iVar2 = 2;
  }
  *(uint8_t *)((int)param_1 + iVar2 + 0x48) = uVar1;
  return;
}

/* @k10d update_object_state_and_notify_1047c5f4 @ 0x1047c5f4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies 5 words from param_2 to param_1+0x34 if a status field equals 0x200, then
 *   invokes a virtual method on a linked object.
 * summary:
 *   The function checks if the integer at *(param_1+0x70)+4 is 0x200. If so, it copies 20
 *   bytes (5 words) from param_2 to the memory at param_1+0x34. It then retrieves a pointer
 *   from *(param_1+0x70)+8 and calls virtual slot 2 (offset 0x14) on that object with
 *   arguments 0x10008 and the destination pointer. If the byte at param_1+0x44 is non-zero,
 *   it sets the first word of the copied data to 2 and returns -1, otherwise it returns 0.
 *   No specific camera subsystem is identifiable from the code alone.
 * @end */

uint32_t update_object_state_and_notify_1047c5f4(int param_1,int param_2)

{
  int *piVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  int iVar4;
  
  uVar3 = 0;
  if (*(int *)(*(int *)(param_1 + 0x70) + 4) == 0x200) {
    puVar2 = (uint32_t *)(param_1 + 0x34);
    iVar4 = 0x14;
    do {
      iVar4 = iVar4 + -4;
      *(uint32_t *)(iVar4 + (int)puVar2) = *(uint32_t *)(iVar4 + param_2);
    } while (iVar4 != 0);
    piVar1 = *(int **)(*(int *)(param_1 + 0x70) + 8);
    iVar4 = *piVar1;
    (((vtbl_entry*)(iVar4))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar4))[2].adj,0x10008,puVar2);
    if (*(char *)(param_1 + 0x44) != '\0') {
      *puVar2 = 2;
      uVar3 = 0xffffffff;
    }
  }
  return uVar3;
}
