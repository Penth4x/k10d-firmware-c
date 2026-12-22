/* Target #110 Phase A: ImgpClient (cls_105d47d4) verbatim consolidation (17 -> 1).
 * 0x104fcc6a..0x104fe10d (Milbeaut M-4 2D IMGP client & 4-pass pipeline submitter)
 * consolidated from cpu/src/263_keypad_gpio_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"

/* @k10d cls_105d47d4_new @ 0x104fcc6a
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d47d4; returns param_1)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d47d4 (vtable 0x105d47d4, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d47d4; returns param_1
 * @end */

uint32_t * cls_105d47d4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d47d4/*ROM*/;
    param_1[1] = 0x105d480c/*ROM*/;
    param_1[6] = 0x105d4824/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
  }
  return param_1;
}

/* @k10d cls_105d47d4_delete @ 0x104fcce0
 * name: verified (structural evidence: stores vtable 0x105d47d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d47d4 (vtable 0x105d47d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d47d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d47d4_delete(cls_105d47d4 *param_1,uint param_2)

{
  if (param_1 != (cls_105d47d4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d47d4/*ROM*/);
    param_1->field_0x4 = 0x105d480c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d4824/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x2c), 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x8,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_image_processor_client @ 0x104fcd54
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an image processor client object by setting a flag and configuring a buffer
 *   descriptor.
 * summary:
 *   This function is virtual slot 2 of class cls_105d47d4, which resides in the
 *   image_processor_driver module. It calls wait_flg_obj with the object's member at offset
 *   0x2c and a zero argument, likely initializing a state or flag. It then calls
 *   rtos_task_alloc_and_create with the member at offset 8, passing parameters 0xf, 0x1000,
 *   and 4, which suggests setting up a buffer or queue configuration. The function returns
 *   1, indicating success.
 * @end */

uint32_t init_image_processor_client(cls_105d47d4 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)&param_1->field_0x8,0xf,0x1000,4);
  return 1;
}

/* @k10d imgp_client_start @ 0x104fcd84
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Starts an image-processor client operation by obtaining a client handle and issuing a
 *   start command.
 * summary:
 *   Calls get_or_init_singleton_object_1051d40e to obtain a client object pointer, then
 *   passes it to update_camera_state_flags with arguments 0x11 and 0. Returns 1 to indicate
 *   success. As virtual slot 3 of cls_105d47d4 in the image_processor_driver module, this
 *   likely initiates a processing job on the Milbeaut image-processor block.
 * @end */

uint32_t imgp_client_start(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x11,0);
  return 1;
}

/* @k10d empty_stub_104fcda0 @ 0x104fcda0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 263_keypad_gpio_driver (address-natural: after imgp_client_start 0x104fcd84)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104fcda0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d imgp_client_on_done @ 0x104fcda2
 * name: verified (structural evidence: d313: decompile; task 14 waits on this flag and resumes after each modelled completion)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Wake the requesting task (flag obj+0x2c bit 1) on completion events 0x400001, 0x400003
 *   or 0x300002.
 * summary:
 *   VERIFIED: d313: decompile; task 14 waits on this flag and resumes after each modelled
 *   completion
 * @end */

uint32_t imgp_client_on_done(cls_105d47d4 *param_1,int param_2)

{
  if (((param_2 == 0x400001) || (param_2 == 0x400003)) || (param_2 == 0x300002)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x2c), 0x1);
  }
  return 0;
}

/* @k10d dispatch_image_processor_event @ 0x104fcde8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104fcdfa) overlaps instruction at (ram,0x104fcdf8)
    */

void dispatch_image_processor_event(cls_105d47d4 *param_1,int *param_2)

{
  void *pvVar1;
  int iVar2;
  
  if (param_2 != (int *)0x0) {
    if (param_2[2] == 0xa0000a) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,4);
      forward_two_optional_strings((uint32_t)(param_1),(uint32_t *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa0000a,param_2[3]);
    }
    else if (param_2[2] == 0xa00001) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,1);
      submit_image_processor_job_104fd45a((int)(param_1),(uint32_t *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00001,param_2[3]);
    }
    else if (param_2[2] == 0xa00002) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,2);
      submit_image_processor_job_104fd2c8((int)(param_1),(int *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00002,param_2[3]);
    }
    else if (param_2[2] == 0xa00003) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,3);
      submit_image_processor_job_104fd514((int)(param_1),(uint32_t *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00003,param_2[3]);
    }
    else if (param_2[2] == 0xa00005) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,4);
      program_image_processor_engine((int)(param_1),(uint32_t *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00005,param_2[3]);
    }
    else if (param_2[2] == 0xa00006) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,5);
      submit_image_processor_job_104fd968((int)(param_1),(uint32_t *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00006,param_2[3]);
    }
    else if (param_2[2] == 0xa00004) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,6);
      submit_three_imgp_commands((int)(param_1),(int *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00004,param_2[3]);
    }
    else if (param_2[2] == 0xa00007) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,7);
      copy_image_processor_status((int)(param_1),(uint32_t *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00007,param_2[3]);
    }
    else if (param_2[2] == 0xa00008) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x11,4);
      run_two_image_processor_passes((int)(param_1),(int)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00008,param_2[3]);
    }
    else if (param_2[2] == 0xa00009) {
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0xa00009,param_2[3]);
    }
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar1,0x11,0);
  }
  return;
}

/* @k10d submit_three_imgp_commands @ 0x104fd118
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Submits three sequential command structures to the image processor via a client object.
 * summary:
 *   The function constructs three local command structures from the input parameters,
 *   halving certain fields based on a mode flag in the first parameter. For each command,
 *   it locks a mutex at offset 0x2c of the client object, calls
 *   imgp_b_program_and_start_104fe680 to submit the command, calls eventflag_wai_flg to
 *   wait for a response, and finally unlocks the mutex and calls imgp_a_stop_and_reset.
 *   This pattern suggests a synchronous request-response cycle with the image processor
 *   hardware.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void submit_three_imgp_commands(int param_1,int *param_2)

{
  struct {
    int iStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_1c;
  int iVar1;
  int *piVar2;
  uint32_t *puVar3;
  piVar2 = (int *)*param_2;
  _cfg_1c.iStack_1c = piVar2[1];
  _cfg_1c.uStack_18 = *(uint16_t *)(piVar2 + 4);
  _cfg_1c.uStack_16 = *(uint16_t *)((int)piVar2 + 0x12);
  _cfg_1c.uStack_14 = *(uint16_t *)(piVar2 + 5);
  _cfg_1c.uStack_12 = *(uint16_t *)((int)piVar2 + 0x16);
  _cfg_1c.uStack_10 = *(uint16_t *)(piVar2 + 6);
  _cfg_1c.uStack_e = *(uint16_t *)(param_2 + 1);
  puVar3 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
  iVar1 = param_1 + 4;
  imgp_b_program_and_start_104fe680((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar1),(uint32_t *)(&_cfg_1c.iStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  _cfg_1c.iStack_1c = piVar2[2];
  _cfg_1c.uStack_18 = (uint16_t)((int)(uint)*(ushort *)(piVar2 + 4) >> 1);
  if (*piVar2 == 1) {
    _cfg_1c.uStack_16 = *(uint16_t *)((int)piVar2 + 0x12);
  }
  else {
    _cfg_1c.uStack_16 = (uint16_t)((int)(uint)*(ushort *)((int)piVar2 + 0x12) >> 1);
  }
  _cfg_1c.uStack_14 = (uint16_t)((int)(uint)*(ushort *)(piVar2 + 5) >> 1);
  _cfg_1c.uStack_12 = (uint16_t)((int)(uint)*(ushort *)((int)piVar2 + 0x16) >> 1);
  if (*piVar2 == 1) {
    _cfg_1c.uStack_10 = *(uint16_t *)(piVar2 + 6);
  }
  else {
    _cfg_1c.uStack_10 = (uint16_t)((int)(uint)*(ushort *)(piVar2 + 6) >> 1);
  }
  _cfg_1c.uStack_e = *(uint16_t *)((int)param_2 + 6);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
  imgp_b_program_and_start_104fe680((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar1),(uint32_t *)(&_cfg_1c.iStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  _cfg_1c.iStack_1c = piVar2[3];
  _cfg_1c.uStack_e = *(uint16_t *)(param_2 + 2);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
  imgp_b_program_and_start_104fe680((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar1),(uint32_t *)(&_cfg_1c.iStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d submit_image_processor_job_104fd2c8 @ 0x104fd2c8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Configures and submits an image processing job to the Milbeaut block via the driver
 *   object.
 * summary:
 *   The function prepares a job descriptor on the stack by copying parameters from param_2
 *   and setting a mode field based on *param_2. It calls imgp_a_program_and_start_104fe526
 *   to configure the job using the object at param_1+0x24 and the stack descriptor. If the
 *   mode is 2 or 3, it retrieves a source pointer via get_field_at_offset_c_104fe514 and
 *   copies 256 bytes (64 uint32s) to the destination pointer in param_2. Finally, it calls
 *   imgp_a_stop_and_reset to trigger the processing.
 * @end */

/* WARNING: Instruction at (ram,0x104fd3fa) overlaps instruction at (ram,0x104fd3f8)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void submit_image_processor_job_104fd2c8(int param_1,int *param_2)

{
  struct {
    uint32_t uStack_38;
    int iStack_34;
    int iStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    int iStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_38;
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  _cfg_38.uStack_38 = 6;
  switch(*param_2) {
  case 0:
    _cfg_38.uStack_38 = 0;
    break;
  case 1:
    _cfg_38.uStack_38 = 1;
    break;
  case 2:
    _cfg_38.uStack_38 = 2;
    break;
  case 3:
    _cfg_38.uStack_38 = 3;
    break;
  case 4:
    _cfg_38.uStack_38 = 4;
    break;
  case 5:
    _cfg_38.uStack_38 = 5;
    break;
  case 6:
    _cfg_38.uStack_38 = 6;
    break;
  case 7:
    _cfg_38.uStack_38 = 7;
  }
  _cfg_38.iStack_34 = param_2[1];
  _cfg_38.iStack_30 = param_2[2];
  _cfg_38.uStack_2c = *(uint16_t *)(param_2 + 3);
  _cfg_38.uStack_2a = *(uint16_t *)((int)param_2 + 0xe);
  _cfg_38.uStack_28 = *(uint16_t *)(param_2 + 4);
  _cfg_38.uStack_26 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_38.uStack_24 = *(uint16_t *)(param_2 + 5);
  _cfg_38.uStack_22 = *(uint16_t *)((int)param_2 + 0x16);
  _cfg_38.uStack_20 = *(uint16_t *)(param_2 + 6);
  _cfg_38.uStack_1e = *(uint16_t *)((int)param_2 + 0x1a);
  _cfg_38.uStack_1c = *(uint16_t *)(param_2 + 7);
  _cfg_38.uStack_1a = *(uint16_t *)((int)param_2 + 0x1e);
  _cfg_38.uStack_18 = *(uint16_t *)(param_2 + 8);
  _cfg_38.iStack_14 = param_2[9];
  _cfg_38.iStack_10 = param_2[10];
  puVar4 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
  imgp_a_program_and_start_104fe526((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(uint32_t *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
  if ((*param_2 == 2) || (*param_2 == 3)) {
    uVar2 = get_field_at_offset_c_104fe502(*(int *)(param_1 + 0x24));
    *(short *)(param_2 + 0xc) = (short)uVar2;
    puVar4 = (uint32_t *)param_2[0xb];
    if (puVar4 != (uint32_t *)0x0) {
      puVar3 = (uint32_t *)get_field_at_offset_c_104fe514(*(int *)(param_1 + 0x24));
      iVar1 = 0x3f;
      do {
        *puVar4 = *puVar3;
        puVar4[1] = puVar3[1];
        puVar4[2] = puVar3[2];
        puVar4[3] = puVar3[3];
        puVar4 = puVar4 + 4;
        iVar1 = iVar1 + -1;
        puVar3 = puVar3 + 4;
      } while (-1 < iVar1);
    }
  }
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d submit_image_processor_job_104fd45a @ 0x104fd45a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Copies a job descriptor to the stack and submits it to the image processor driver via
 *   helper calls.
 * summary:
 *   The function copies 10 fields from the parameter struct (param_2) into a local stack
 *   buffer. It then calls eventflag_clr_flg on the object field at offset 0x2c, passes the
 *   stack buffer to imgp_c_program_and_start_104fe5ce along with the object field at offset
 *   0x24, and finally calls eventflag_wai_flg and imgp_a_stop_and_reset. Given the module
 *   context (image_processor_driver) and the neighboring function imgp_client_on_done, this
 *   appears to be the client-side submission of an image processing task.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void submit_image_processor_job_104fd45a(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_24;
  uint32_t *puVar1;
  _cfg_24.uStack_24 = *param_2;
  _cfg_24.uStack_20 = param_2[1];
  _cfg_24.uStack_1c = *(uint16_t *)(param_2 + 2);
  _cfg_24.uStack_1a = *(uint16_t *)((int)param_2 + 10);
  _cfg_24.uStack_18 = *(uint16_t *)(param_2 + 3);
  _cfg_24.uStack_16 = *(uint16_t *)((int)param_2 + 0xe);
  _cfg_24.uStack_14 = *(uint16_t *)(param_2 + 4);
  _cfg_24.uStack_12 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_24.uStack_10 = *(uint16_t *)(param_2 + 5);
  _cfg_24.uStack_e = *(uint16_t *)((int)param_2 + 0x16);
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_c_program_and_start_104fe5ce((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(uint32_t *)(&_cfg_24.uStack_24));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_24.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d submit_image_processor_job_104fd514 @ 0x104fd514
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Copies a job descriptor to the stack and submits it to the image processor driver via
 *   helper calls.
 * summary:
 *   The function copies 8 bytes from param_2 into a local stack buffer. It then calls
 *   eventflag_clr_flg on a pointer at param_1+0x2c, followed by
 *   imgp_b_program_and_start_104fe680 which passes the stack buffer and a pointer at
 *   param_1+4. It subsequently calls eventflag_wai_flg with the same pointer at
 *   param_1+0x2c and a global constant, then repeats eventflag_clr_flg and finally calls
 *   imgp_a_stop_and_reset. The sequence suggests preparing and dispatching a task or job to
 *   the image processor block.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void submit_image_processor_job_104fd514(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.uStack_1c = *param_2;
  _cfg_1c.uStack_18 = *(uint16_t *)(param_2 + 1);
  _cfg_1c.uStack_16 = *(uint16_t *)((int)param_2 + 6);
  _cfg_1c.uStack_14 = *(uint16_t *)(param_2 + 2);
  _cfg_1c.uStack_12 = *(uint16_t *)((int)param_2 + 10);
  _cfg_1c.uStack_10 = *(uint16_t *)(param_2 + 3);
  _cfg_1c.uStack_e = *(uint16_t *)((int)param_2 + 0xe);
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_b_program_and_start_104fe680((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(uint32_t *)(&_cfg_1c.uStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d program_image_processor_engine @ 0x104fd5b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Configures and starts the image processor engine with parameters derived from a source
 *   struct.
 * summary:
 *   The function builds a configuration block on the stack by copying fields from param_2,
 *   adjusting a size field based on a threshold check (0x1001). It then calls
 *   eventflag_clr_flg to prepare the engine context, imgp_c_program_and_start to initiate
 *   the processing, and eventflag_wai_flg to finalize or wait. In the larger size case, it
 *   performs a second pass with adjusted offset calculations, suggesting a multi-stage or
 *   split processing operation.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void program_image_processor_engine(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_50;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    int iStack_40;
    int iStack_3c;
    int iStack_38;
    uint32_t uStack_34;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint8_t uStack_18;
    uint8_t uStack_17;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_50;
  uint32_t *puVar1;
  _cfg_50.uStack_50 = 1;
  switch(*param_2) {
  case 0:
    _cfg_50.uStack_50 = 0;
    break;
  case 1:
    _cfg_50.uStack_50 = 1;
    break;
  case 2:
    _cfg_50.uStack_50 = 2;
    break;
  case 3:
    _cfg_50.uStack_50 = 3;
    break;
  case 4:
    _cfg_50.uStack_50 = 4;
    break;
  case 5:
    _cfg_50.uStack_50 = 5;
    break;
  case 6:
    _cfg_50.uStack_50 = 6;
    break;
  case 7:
    _cfg_50.uStack_50 = 7;
    break;
  case 8:
    _cfg_50.uStack_50 = 8;
    break;
  case 9:
    _cfg_50.uStack_50 = 9;
  }
  _cfg_50.uStack_4c = *(uint16_t *)(param_2 + 1);
  if (*(ushort *)((int)param_2 + 6) < 0x1001) {
    _cfg_50.uStack_4a = *(uint16_t *)((int)param_2 + 6);
    _cfg_50.uStack_48 = *(uint16_t *)(param_2 + 2);
    _cfg_50.uStack_46 = *(uint16_t *)((int)param_2 + 10);
    _cfg_50.uStack_44 = *(uint16_t *)(param_2 + 3);
    _cfg_50.iStack_40 = param_2[4];
    _cfg_50.iStack_3c = param_2[5];
    _cfg_50.iStack_38 = param_2[6];
    _cfg_50.uStack_34 = param_2[7];
    _cfg_50.uStack_30 = *(uint16_t *)(param_2 + 8);
    _cfg_50.uStack_2e = *(uint16_t *)((int)param_2 + 0x22);
    _cfg_50.uStack_2c = *(uint16_t *)(param_2 + 9);
    _cfg_50.uStack_2a = *(uint16_t *)((int)param_2 + 0x26);
    _cfg_50.uStack_28 = *(uint16_t *)(param_2 + 10);
    _cfg_50.uStack_26 = *(uint16_t *)((int)param_2 + 0x2a);
    _cfg_50.uStack_24 = *(uint16_t *)(param_2 + 0xb);
    _cfg_50.uStack_22 = *(uint16_t *)((int)param_2 + 0x2e);
    _cfg_50.uStack_20 = *(uint16_t *)(param_2 + 0xc);
    _cfg_50.uStack_1e = *(uint16_t *)((int)param_2 + 0x32);
    _cfg_50.uStack_1c = *(uint16_t *)(param_2 + 0xd);
    _cfg_50.uStack_1a = *(uint16_t *)((int)param_2 + 0x36);
    _cfg_50.uStack_18 = *(uint8_t *)(param_2 + 0xe);
    _cfg_50.uStack_17 = *(uint8_t *)((int)param_2 + 0x39);
    _cfg_50.uStack_14 = param_2[0xf];
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 0x1);
    imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(int *)(&_cfg_50.uStack_50));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1, (uint32_t *)(void *)(&_cfg_50.uStack_10), _DAT_105a2af0/*ROM*/);
  }
  else {
    _cfg_50.uStack_4a = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 6) >> 1);
    _cfg_50.uStack_48 = *(uint16_t *)(param_2 + 2);
    _cfg_50.uStack_46 = *(uint16_t *)((int)param_2 + 10);
    _cfg_50.uStack_44 = *(uint16_t *)(param_2 + 3);
    _cfg_50.iStack_40 = param_2[4];
    _cfg_50.iStack_3c = param_2[5];
    _cfg_50.iStack_38 = param_2[6];
    _cfg_50.uStack_34 = param_2[7];
    _cfg_50.uStack_30 = *(uint16_t *)(param_2 + 8);
    _cfg_50.uStack_2e = *(uint16_t *)((int)param_2 + 0x22);
    _cfg_50.uStack_2c = *(uint16_t *)(param_2 + 9);
    _cfg_50.uStack_2a = *(uint16_t *)((int)param_2 + 0x26);
    _cfg_50.uStack_28 = *(uint16_t *)(param_2 + 10);
    _cfg_50.uStack_26 = *(uint16_t *)((int)param_2 + 0x2a);
    _cfg_50.uStack_24 = *(uint16_t *)(param_2 + 0xb);
    _cfg_50.uStack_22 = *(uint16_t *)((int)param_2 + 0x2e);
    _cfg_50.uStack_20 = *(uint16_t *)(param_2 + 0xc);
    _cfg_50.uStack_1e = *(uint16_t *)((int)param_2 + 0x32);
    _cfg_50.uStack_1c = *(uint16_t *)(param_2 + 0xd);
    _cfg_50.uStack_1a = *(uint16_t *)((int)param_2 + 0x36);
    _cfg_50.uStack_18 = *(uint8_t *)(param_2 + 0xe);
    _cfg_50.uStack_17 = *(uint8_t *)((int)param_2 + 0x39);
    _cfg_50.uStack_14 = param_2[0xf];
    puVar1 = (uint32_t *)(param_1 + 0x2c);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
    imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(int *)(&_cfg_50.uStack_50));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_50.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
    imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
    _cfg_50.uStack_4c = *(uint16_t *)(param_2 + 1);
    _cfg_50.uStack_4a = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 6) >> 1);
    _cfg_50.uStack_48 = *(uint16_t *)(param_2 + 2);
    _cfg_50.uStack_46 = *(uint16_t *)((int)param_2 + 10);
    _cfg_50.uStack_44 = *(uint16_t *)(param_2 + 3);
    _cfg_50.iStack_40 = param_2[4] +
                (((int)((uint)*(ushort *)(param_2 + 2) * (uint)*(ushort *)((int)param_2 + 6)) / 2) *
                3) / 2;
    _cfg_50.iStack_3c = param_2[5] +
                (((int)((uint)*(ushort *)((int)param_2 + 10) * (uint)*(ushort *)((int)param_2 + 6))
                 / 2) * 3) / 2;
    _cfg_50.iStack_38 = param_2[6] +
                (((int)((uint)*(ushort *)(param_2 + 3) * (uint)*(ushort *)((int)param_2 + 6)) / 2) *
                3) / 2;
    _cfg_50.uStack_34 = param_2[7];
    _cfg_50.uStack_30 = *(uint16_t *)(param_2 + 8);
    _cfg_50.uStack_2e = *(uint16_t *)((int)param_2 + 0x22);
    _cfg_50.uStack_2c = *(uint16_t *)(param_2 + 9);
    _cfg_50.uStack_2a = *(uint16_t *)((int)param_2 + 0x26);
    _cfg_50.uStack_28 = *(uint16_t *)(param_2 + 10);
    _cfg_50.uStack_26 = *(uint16_t *)((int)param_2 + 0x2a);
    _cfg_50.uStack_24 = *(uint16_t *)(param_2 + 0xb);
    _cfg_50.uStack_22 = *(uint16_t *)((int)param_2 + 0x2e);
    _cfg_50.uStack_20 = *(uint16_t *)(param_2 + 0xc);
    _cfg_50.uStack_1e = *(uint16_t *)((int)param_2 + 0x32);
    _cfg_50.uStack_1c = *(uint16_t *)(param_2 + 0xd);
    _cfg_50.uStack_1a = *(uint16_t *)((int)param_2 + 0x36);
    _cfg_50.uStack_18 = *(uint8_t *)(param_2 + 0xe);
    _cfg_50.uStack_17 = *(uint8_t *)((int)param_2 + 0x39);
    _cfg_50.uStack_14 = param_2[0xf];
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
    imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(int *)(&_cfg_50.uStack_50));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_50.uStack_c), _DAT_105a2af0/*ROM*/);
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d submit_image_processor_job_104fd968 @ 0x104fd968
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Copies a 0x60-byte job descriptor into a stack buffer and submits it to the image
 *   processor via a queue of helper calls.
 * summary:
 *   The function validates the first word of param_2 against a switch covering values
 *   0-0x11, storing the result in _cfg_74.uStack_74. It then copies the remaining fields of the
 *   param_2 structure into the stack buffer, interleaving 16-bit and 32-bit fields.
 *   Finally, it calls eventflag_clr_flg, build_and_send_structured_packet,
 *   eventflag_wai_flg, and configure_timer_channel_state, passing the stack buffer and
 *   object fields at param_1+0x28 and param_1+0x2c, which likely enqueues the job for the
 *   image processor block.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void submit_image_processor_job_104fd968(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_74;
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint32_t uStack_2c;
    uint8_t uStack_28;
    uint8_t uStack_27;
    uint8_t uStack_26;
    uint8_t uStack_25;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_74;
  uint32_t *puVar1;
  _cfg_74.uStack_74 = 0;
  switch(*param_2) {
  case 0:
    _cfg_74.uStack_74 = 0;
    break;
  case 1:
    _cfg_74.uStack_74 = 1;
    break;
  case 2:
    _cfg_74.uStack_74 = 2;
    break;
  case 3:
    _cfg_74.uStack_74 = 3;
    break;
  case 4:
    _cfg_74.uStack_74 = 4;
    break;
  case 5:
    _cfg_74.uStack_74 = 5;
    break;
  case 6:
    _cfg_74.uStack_74 = 6;
    break;
  case 7:
    _cfg_74.uStack_74 = 7;
    break;
  case 8:
    _cfg_74.uStack_74 = 8;
    break;
  case 9:
    _cfg_74.uStack_74 = 9;
    break;
  case 10:
    _cfg_74.uStack_74 = 10;
    break;
  case 0xb:
    _cfg_74.uStack_74 = 0xb;
    break;
  case 0xc:
    _cfg_74.uStack_74 = 0xc;
    break;
  case 0xd:
    _cfg_74.uStack_74 = 0xd;
    break;
  case 0xe:
    _cfg_74.uStack_74 = 0xe;
    break;
  case 0xf:
    _cfg_74.uStack_74 = 0xf;
    break;
  case 0x10:
    _cfg_74.uStack_74 = 0x10;
    break;
  case 0x11:
    _cfg_74.uStack_74 = 0x11;
  }
  _cfg_74.uStack_70 = param_2[1];
  _cfg_74.uStack_6c = param_2[2];
  _cfg_74.uStack_68 = param_2[3];
  _cfg_74.uStack_64 = param_2[4];
  _cfg_74.uStack_60 = param_2[5];
  _cfg_74.uStack_5c = param_2[6];
  _cfg_74.uStack_58 = param_2[7];
  _cfg_74.uStack_54 = param_2[8];
  _cfg_74.uStack_50 = *(uint16_t *)(param_2 + 9);
  _cfg_74.uStack_4e = *(uint16_t *)((int)param_2 + 0x26);
  _cfg_74.uStack_4c = *(uint16_t *)(param_2 + 10);
  _cfg_74.uStack_4a = *(uint16_t *)((int)param_2 + 0x2a);
  _cfg_74.uStack_48 = *(uint16_t *)(param_2 + 0xb);
  _cfg_74.uStack_46 = *(uint16_t *)((int)param_2 + 0x2e);
  _cfg_74.uStack_44 = *(uint16_t *)(param_2 + 0xc);
  _cfg_74.uStack_42 = *(uint16_t *)((int)param_2 + 0x32);
  _cfg_74.uStack_40 = *(uint16_t *)(param_2 + 0xd);
  _cfg_74.uStack_3e = *(uint16_t *)((int)param_2 + 0x36);
  _cfg_74.uStack_34 = *(uint16_t *)(param_2 + 0x10);
  _cfg_74.uStack_32 = *(uint16_t *)((int)param_2 + 0x42);
  _cfg_74.uStack_30 = *(uint16_t *)(param_2 + 0x11);
  _cfg_74.uStack_2e = *(uint16_t *)((int)param_2 + 0x46);
  _cfg_74.uStack_2c = param_2[0x12];
  _cfg_74.uStack_3c = *(uint16_t *)(param_2 + 0xe);
  _cfg_74.uStack_3a = *(uint16_t *)((int)param_2 + 0x3a);
  _cfg_74.uStack_38 = *(uint16_t *)(param_2 + 0xf);
  _cfg_74.uStack_36 = *(uint16_t *)((int)param_2 + 0x3e);
  _cfg_74.uStack_28 = *(uint8_t *)(param_2 + 0x13);
  _cfg_74.uStack_27 = *(uint8_t *)((int)param_2 + 0x4d);
  _cfg_74.uStack_26 = *(uint8_t *)((int)param_2 + 0x4e);
  _cfg_74.uStack_25 = *(uint8_t *)((int)param_2 + 0x4f);
  _cfg_74.uStack_24 = *(uint16_t *)(param_2 + 0x14);
  _cfg_74.uStack_22 = *(uint16_t *)((int)param_2 + 0x52);
  _cfg_74.uStack_20 = *(uint16_t *)(param_2 + 0x15);
  _cfg_74.uStack_1e = *(uint16_t *)((int)param_2 + 0x56);
  _cfg_74.uStack_1c = param_2[0x16];
  _cfg_74.uStack_18 = param_2[0x17];
  _cfg_74.uStack_14 = param_2[0x18];
  _cfg_74.uStack_10 = param_2[0x19];
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  build_and_send_structured_packet((int)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(char *)(param_1 + 4),(uint32_t *)(&_cfg_74.uStack_74));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_74.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x28),1);
  return;
}

/* @k10d copy_image_processor_status @ 0x104fdbb8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Reads image-processor state into a local struct, copies a 64-byte status block to a
 *   caller buffer, and updates a status word.
 * summary:
 *   Builds a 0x30-byte local descriptor from param_2 and a constant 3, then calls
 *   imgp_a_program_and_start_104fe526 with the object's member at +0x24 and the local
 *   struct. It queries get_field_at_offset_c_104fe502 to get a status value stored into
 *   param_2[4]. If param_2[3] is non-NULL, it fetches a pointer via
 *   get_field_at_offset_c_104fe514 and copies 16 words (64 bytes) from that source to the
 *   destination. Finally calls imgp_a_stop_and_reset on the object member. The module
 *   context indicates this drives the Milbeaut image-processor block.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_image_processor_status(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_38;
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  _cfg_38.uStack_30 = 0;
  _cfg_38.uStack_26 = 0;
  _cfg_38.uStack_24 = 0;
  _cfg_38.uStack_22 = 0;
  _cfg_38.uStack_20 = 0;
  _cfg_38.uStack_1e = 0;
  _cfg_38.uStack_1c = 0;
  _cfg_38.uStack_38 = 3;
  _cfg_38.uStack_34 = *param_2;
  _cfg_38.uStack_28 = *(uint16_t *)(param_2 + 1);
  _cfg_38.uStack_2c = *(uint16_t *)((int)param_2 + 6);
  _cfg_38.uStack_2a = *(uint16_t *)(param_2 + 2);
  _cfg_38.uStack_1a = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_38.uStack_18 = *(uint16_t *)(param_2 + 5);
  _cfg_38.uStack_14 = param_2[6];
  _cfg_38.uStack_10 = param_2[7];
  puVar4 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
  imgp_a_program_and_start_104fe526((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(uint32_t *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 1);
  uVar2 = get_field_at_offset_c_104fe502(*(int *)(param_1 + 0x24));
  *(short *)(param_2 + 4) = (short)uVar2;
  puVar4 = (uint32_t *)param_2[3];
  if (puVar4 != (uint32_t *)0x0) {
    puVar3 = (uint32_t *)get_field_at_offset_c_104fe514(*(int *)(param_1 + 0x24));
    iVar1 = 0x3f;
    do {
      *puVar4 = *puVar3;
      puVar4[1] = puVar3[1];
      puVar4[2] = puVar3[2];
      puVar4[3] = puVar3[3];
      puVar4 = puVar4 + 4;
      iVar1 = iVar1 + -1;
      puVar3 = puVar3 + 4;
    } while (-1 < iVar1);
  }
  imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d forward_two_optional_strings @ 0x104fdcc8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Forwards up to two non-empty string fields from a struct to a helper.
 * summary:
 *   Checks the byte at offset 8 and offset 9 of the struct pointed to by param_2; if each
 *   is non-zero (non-null/non-empty), calls program_image_processor_engine with param_1 and
 *   the corresponding 32-bit field (*param_2 or param_2[1]). Likely forwards two optional
 *   string or pointer members to a lower-level image-processor driver routine. No other
 *   side effects.
 * @end */

void forward_two_optional_strings(uint32_t param_1,uint32_t *param_2)

{
  if (*(char *)(param_2 + 2) != '\0') {
    program_image_processor_engine(param_1,(void *)*param_2);
  }
  if (*(char *)((int)param_2 + 9) != '\0') {
    program_image_processor_engine(param_1,(void *)param_2[1]);
  }
  return;
}

/* @k10d run_two_image_processor_passes @ 0x104fdcf4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_two_image_processor_passes(int param_1,int param_2)

{
  struct {
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint8_t uStack_13;
    uint16_t * puStack_10;
    uint32_t uStack_c;
  } _cfg_4c;
  uint32_t *puVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint16_t auStack_54[4];
  uVar2 = *(uint32_t *)(param_2 + 0x10);
  uVar3 = *(uint32_t *)(param_2 + 0x14);
  uVar4 = *(uint32_t *)(param_2 + 0x18);
  _cfg_4c.uStack_14 = 0;
  _cfg_4c.uStack_38 = 0;
  _cfg_4c.uStack_2c = 0x80;
  _cfg_4c.uStack_2a = 0x80;
  _cfg_4c.uStack_28 = 0x80;
  _cfg_4c.uStack_26 = 0x80;
  _cfg_4c.uStack_24 = 0x80;
  _cfg_4c.uStack_22 = 0x80;
  _cfg_4c.uStack_20 = 0x80;
  _cfg_4c.uStack_1e = 0x80;
  _cfg_4c.uStack_1c = 0x80;
  _cfg_4c.uStack_1a = 0x80;
  _cfg_4c.uStack_13 = 1;
  _cfg_4c.uStack_4c = 8;
  _cfg_4c.uStack_48 = *(uint16_t *)(param_2 + 4);
  _cfg_4c.uStack_46 = *(uint16_t *)(param_2 + 6);
  _cfg_4c.uStack_44 = *(uint16_t *)(param_2 + 8);
  _cfg_4c.uStack_42 = *(uint16_t *)(param_2 + 10);
  _cfg_4c.uStack_40 = *(uint16_t *)(param_2 + 0xc);
  _cfg_4c.uStack_30 = *(uint32_t *)(param_2 + 0x1c);
  _cfg_4c.uStack_18 = 0x10;
  _cfg_4c.uStack_16 = 0x10;
  auStack_54[0] = 0x20;
  auStack_54[1] = 8;
  auStack_54[2] = 8;
  auStack_54[3] = 0;
  _cfg_4c.puStack_10 = &auStack_54[0];
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  _cfg_4c.uStack_3c = uVar2;
  _cfg_4c.uStack_34 = uVar3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  _cfg_4c.uStack_4c = 1;
  _cfg_4c.uStack_48 = *(uint16_t *)(param_2 + 4);
  _cfg_4c.uStack_46 = *(uint16_t *)(param_2 + 6);
  _cfg_4c.uStack_44 = *(uint16_t *)(param_2 + 8);
  _cfg_4c.uStack_42 = *(uint16_t *)(param_2 + 10);
  _cfg_4c.uStack_40 = *(uint16_t *)(param_2 + 0xc);
  _cfg_4c.uStack_30 = *(uint32_t *)(param_2 + 0x1c);
  _cfg_4c.uStack_2c = 0x80;
  _cfg_4c.uStack_2a = 0x80;
  _cfg_4c.uStack_28 = 0;
  _cfg_4c.uStack_26 = 0x80;
  _cfg_4c.uStack_24 = 0x80;
  _cfg_4c.uStack_22 = 0;
  _cfg_4c.uStack_20 = 0x80;
  _cfg_4c.uStack_1e = 0;
  _cfg_4c.uStack_1c = 0;
  _cfg_4c.uStack_1a = 0x80;
  _cfg_4c.uStack_18 = 0xfff;
  _cfg_4c.uStack_16 = 0xfff;
  _cfg_4c.uStack_3c = uVar2;
  _cfg_4c.uStack_38 = uVar3;
  _cfg_4c.uStack_34 = uVar4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  return;
}

/* @k10d imgp_run_four_pass_pipeline @ 0x104fdea6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Executes a four-stage image-processor pipeline by programming and starting the engine
 *   with varying source/destination offsets.
 * summary:
 *   The function builds a configuration struct on the stack using parameters from param_2
 *   and iterates four times. In each iteration, it calls eventflag_clr_flg,
 *   imgp_c_program_and_start, eventflag_wai_flg, and imgp_c_start_and_ack, adjusting the
 *   source and destination pointers (_cfg_4c.iStack_3c, _cfg_4c.iStack_34) to process different segments of
 *   the image data. The final iteration uses different stride/size values (0x40 vs 0x80)
 *   suggesting a final composite or scaling step.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_run_four_pass_pipeline(int param_1,int param_2)

{
  struct {
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    int iStack_3c;
    int iStack_38;
    int iStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint8_t uStack_13;
    uint16_t * puStack_10;
    uint32_t uStack_c;
  } _cfg_4c;
  uint32_t uVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t *puVar5;
  uint16_t auStack_54[4];
  uVar1 = *(uint32_t *)(param_2 + 0x10);
  iVar2 = *(int *)(param_2 + 0x14);
  uVar3 = *(uint32_t *)(param_2 + 0x18);
  _cfg_4c.iStack_38 = 0;
  _cfg_4c.uStack_2c = 0x80;
  _cfg_4c.uStack_2a = 0x80;
  _cfg_4c.uStack_28 = 0x80;
  _cfg_4c.uStack_26 = 0x80;
  _cfg_4c.uStack_24 = 0x80;
  _cfg_4c.uStack_22 = 0x80;
  _cfg_4c.uStack_20 = 0x80;
  _cfg_4c.uStack_1e = 0x80;
  _cfg_4c.uStack_1c = 0x80;
  _cfg_4c.uStack_1a = 0x80;
  _cfg_4c.uStack_14 = 0;
  _cfg_4c.uStack_13 = 1;
  _cfg_4c.uStack_4c = 8;
  _cfg_4c.uStack_48 = *(uint16_t *)(param_2 + 4);
  _cfg_4c.uStack_46 = *(uint16_t *)(param_2 + 6);
  _cfg_4c.uStack_44 = *(uint16_t *)(param_2 + 8);
  _cfg_4c.uStack_42 = *(uint16_t *)(param_2 + 10);
  _cfg_4c.uStack_40 = *(uint16_t *)(param_2 + 0xc);
  _cfg_4c.uStack_30 = *(uint32_t *)(param_2 + 0x1c);
  _cfg_4c.uStack_18 = 0xfff;
  _cfg_4c.uStack_16 = 0xfff;
  auStack_54[0] = 8;
  auStack_54[1] = 7;
  auStack_54[2] = 7;
  auStack_54[3] = 7;
  _cfg_4c.puStack_10 = &auStack_54[0];
  puVar5 = (uint32_t *)(param_1 + 0x2c);
  _cfg_4c.iStack_3c = uVar1;
  _cfg_4c.iStack_34 = iVar2 + 0x40;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  iVar4 = param_1 + 4;
  imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  _cfg_4c.iStack_38 = 0;
  _cfg_4c.iStack_3c = iVar2 + 0x40;
  _cfg_4c.iStack_34 = iVar2 + 0x20;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  _cfg_4c.iStack_38 = 0;
  _cfg_4c.iStack_3c = iVar2 + 0x20;
  _cfg_4c.iStack_34 = iVar2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  _cfg_4c.uStack_4c = 1;
  _cfg_4c.uStack_48 = *(uint16_t *)(param_2 + 4);
  _cfg_4c.uStack_46 = *(uint16_t *)(param_2 + 6);
  _cfg_4c.uStack_44 = *(uint16_t *)(param_2 + 8);
  _cfg_4c.uStack_42 = *(uint16_t *)(param_2 + 10);
  _cfg_4c.uStack_40 = *(uint16_t *)(param_2 + 0xc);
  _cfg_4c.uStack_30 = *(uint32_t *)(param_2 + 0x1c);
  _cfg_4c.uStack_2c = 0x40;
  _cfg_4c.uStack_2a = 0x40;
  _cfg_4c.uStack_28 = 0x40;
  _cfg_4c.uStack_26 = 0x40;
  _cfg_4c.uStack_24 = 0x40;
  _cfg_4c.uStack_22 = 0x40;
  _cfg_4c.uStack_20 = 0x40;
  _cfg_4c.uStack_1e = 0x40;
  _cfg_4c.uStack_1c = 0x40;
  _cfg_4c.uStack_1a = 0x40;
  _cfg_4c.uStack_18 = 0xfff;
  _cfg_4c.iStack_3c = uVar1;
  _cfg_4c.iStack_38 = iVar2;
  _cfg_4c.iStack_34 = uVar3;
  _cfg_4c.uStack_16 = _cfg_4c.uStack_18;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
  return;
}

