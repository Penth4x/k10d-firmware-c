#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_dispatch_139.h"
#include "ae_exposure_table_helper.h"
#include "settings_pair_mgr.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "cpucom_cmd03_param.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_svc_channel.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_status_ctx.h"
#include "cpucom_cmd03_channel.h"
#include "cpucom_disp_channel.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"
#include "cpucom_ae_info.h"
#include "camera_settings_store.h"
#include "key_record.h"
#include "screen_manager_holder.h"
#include "screen_manager.h"
#include "cpucom_cam_ctrl.h"
#include "async_listener_slot.h"
#include "ev_display_mapping.h"

/* @k10d cls_105b9274_new @ 0x104b785a
 * name: verified (structural evidence: heap_alloc(0x50) when NULL; stores vtable 0x105b9274; returns param_1)
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9274 (vtable 0x105b9274, 0x50 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x50) when NULL; stores vtable 0x105b9274; returns param_1
 * @end */
CpucomCamCtrl *cpucom_cam_ctrl_new(CpucomCamCtrl *self)
{
  if ((self != (CpucomCamCtrl *)0x0) ||
     (self = (CpucomCamCtrl *)heap_alloc((void *)0x50), self != (CpucomCamCtrl *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(&self->vtable_04));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)&self->vtable_08));
    self->vtable_00 = 0x105b9274/*ROM*/;
    self->vtable_04 = 0x105b92b4/*ROM*/;
    self->vtable_08 = 0x105b92cc/*ROM*/;
    self->ctrl_ch = (CpucomCtrlChannel *)0x0;
    self->cmd02_ch = (CpucomCmd02Channel *)0x0;
    self->cmd03_ch = (CpucomCmd03Channel *)0x0;
    self->disp_ch = (CpucomDispChannel *)0x0;
    self->status_ch = (CpucomStatusChannel *)0x0;
    self->status_ctx = (CpucomStatusCtx *)0x0;
    rtos_event_flag_new((RtosEventFlag *)(void *)(&self->evt_flag));
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)&self->lock);
    self->tx_buf = (void *)0x0;
    self->rx_buf = (void *)0x0;
    self->mode_pairs[0][0] = 0;
    self->mode_pairs[0][1] = 0xff;
    self->mode_pairs[1][0] = 0;
    self->mode_pairs[1][1] = 0xff;
  }
  return self;
}

/* @k10d cls_105b9274_delete @ 0x104b790a
 * name: verified (structural evidence: stores vtable 0x105b9274 to *this; heap_free(this) under (param_2 & 1))
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9274 (vtable 0x105b9274): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9274 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_cam_ctrl_delete(CpucomCamCtrl *self, uint param_2)
{
  if (self != (CpucomCamCtrl *)0x0) {
    self->vtable_00 = (uintptr_t)((void *)0x105b9274/*ROM*/);
    self->vtable_04 = 0x105b92b4/*ROM*/;
    self->vtable_08 = 0x105b92cc/*ROM*/;
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&self->lock, 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 2);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)&self->vtable_08), 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)&self->vtable_04), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d init_object_from_source_struct @ 0x104b798c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 221_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_cam_ctrl_init(CpucomCamCtrl *self)
{
  CpucomChannelMgr *mgr;

  mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
  self->ctrl_ch = mgr->ctrl_ch;
  self->cmd02_ch = mgr->cmd02_ch;
  self->cmd03_ch = mgr->cmd03_ch;
  self->disp_ch = mgr->disp_ch;
  self->status_ch = mgr->status_ch;
  self->status_ctx = mgr->status_ctx;
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 0);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->lock.base_105a2bf8), 1, 1);
  self->tx_buf = (void *)(uintptr_t)heap_alloc_2(_DAT_80048310/*SDRAM*/ << 1);
  self->rx_buf = (void *)(uintptr_t)heap_alloc_2(_DAT_80048310/*SDRAM*/);
  return 1;
}

/* @k10d return_constant_one_104b7a12 @ 0x104b7a12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 221_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_cam_ctrl_stub_one_a(void)

{
  return 1;
}

/* @k10d release_two_pointers_at_offsets_0x44_0x48 @ 0x104b7a16
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases the pointers stored at offsets 0x44 and 0x48 of the object via heap_free_2 and
 *   nulls them.
 * summary:
 *   Checks the 32-bit values at param_1+0x44 and param_1+0x48. If non-zero, calls
 *   heap_free_2 on each and then writes zero to the corresponding field. This is a typical
 *   cleanup/destructor pattern for two owned resources. The callee heap_free_2 is not yet
 *   named, so the specific resource type is unknown.
 * @end */
void cpucom_cam_ctrl_teardown(CpucomCamCtrl *self)
{
  if (self->tx_buf != (void *)0x0) {
    heap_free_2(self->tx_buf);
    self->tx_buf = (void *)0x0;
  }
  if (self->rx_buf != (void *)0x0) {
    heap_free_2(self->rx_buf);
    self->rx_buf = (void *)0x0;
  }
  return;
}

/* @k10d dispatch_event_and_set_flag @ 0x104b7a4c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event code against a whitelist and either sets a flag or calls a helper on
 *   the object.
 * summary:
 *   The function checks param_2 against a set of specific hex values (0x1040003-0x1040013,
 *   0x1070001-0x10a0001). If the code matches a subset (0x104000e, 0x1040011-0x1040013), it
 *   calls invoke_listener_slot_two on the object at offset 0x2c. For other valid codes, it
 *   calls set_flg_obj on the object at offset 0x24. It returns 0 in all cases.
 * @end */
uint32_t cpucom_cam_ctrl_on_event(CpucomCamCtrl *self,int param_2)

{
  if (param_2 != 0x104000d) {
    if (param_2 < 0x104000e) {
      if (param_2 != 0x1040008) {
        if (param_2 < 0x1040009) {
          if (((param_2 != 0x1040003) && (param_2 != 0x1040005)) && (param_2 != 0x1040006)) {
            return 0;
          }
        }
        else if (((param_2 != 0x1040009) && (param_2 != 0x104000a)) && (param_2 != 0x104000b)) {
          return 0;
        }
      }
    }
    else {
      if (param_2 == 0x1040013) {
        async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)(int *)&self->lock,0x01140002,0);
        return 0;
      }
      if (param_2 < 0x1040014) {
        if (param_2 != 0x104000e) {
          if ((param_2 != 0x1040011) && (param_2 != 0x1040012)) {
            return 0;
          }
          async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(int *)&self->lock,0x01140001,0);
          return 0;
        }
      }
      else if ((((param_2 != 0x1070001) && (param_2 != 0x1080001)) && (param_2 != 0x1090001)) &&
              (param_2 != 0x10a0001)) {
        return 0;
      }
    }
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 0x1);
  return 0;
}

/* @k10d return_1_stub_104b7b48 @ 0x104b7b48
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 221_settings_manager (address-natural: after dispatch_event_and_set_flag 0x104b7a4c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_cam_ctrl_stub_one_b(void)

{
  return 1;
}

/* @k10d return_1_stub_104b7b4c @ 0x104b7b4c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 221_settings_manager (address-natural: after dispatch_event_and_set_flag 0x104b7a4c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_cam_ctrl_stub_one_c(void)

{
  return 1;
}

/* @k10d process_event_with_lock_104b7b50 @ 0x104b7b50
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, processes an event via a handler selected by a flag, and releases the
 *   lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock on the object at
 *   param_1+0x2c. If successful, it sets a flag at param_1+0x24, then calls either
 *   cpucom_ctrl_cmd_0x77 or cpucom_ctrl_cmd_0x72 based on
 *   param_2, passing a pointer from param_1+0xc and param_1+4. If the handler returns non-
 *   zero, it calls twai_flg_obj. Finally, it releases the lock via delete_signal_semaphore.
 *   The specific subsystem is not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_send_ctrl_72_77(CpucomCamCtrl *self,int param_2)

{
  bool bVar1;
  void *pvVar2;
  int iVar3;
  
  pvVar2 = (void *)&self->vtable_04;
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(int *)&self->lock,pvVar2);
  iVar3 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    if (param_2 == 0) {
      iVar3 = cpucom_ctrl_cmd_0x77(self->ctrl_ch, pvVar2);
    }
    else {
      iVar3 = cpucom_ctrl_cmd_0x72(self->ctrl_ch, pvVar2);
    }
    if (iVar3 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar3;
}

/* @k10d dispatch_sr_command @ 0x104b7bd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_dispatch_sr_cmd(CpucomCamCtrl *self,int param_2,int param_3)

{
  bool bVar3;
  int iVar1;
  int iVar2;
  void *pvVar4;
  uint32_t *puVar5;
  
  pvVar4 = (void *)&self->vtable_04;
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,pvVar4);
  if (!bVar3) {
    return 0;
  }
  puVar5 = (uint32_t *)&self->evt_flag;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
  if (param_2 == 0) {
    write_byte_to_virtual_object((int *)self->cmd02_ch,(int)(0),(uint)(0));
    iVar2 = cpucom_cmd02_channel_send(self->cmd02_ch, pvVar4);
    iVar1 = 0;
    if (iVar2 == 0) goto LAB_104b7cbc;
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    iVar1 = cpucom_ctrl_cmd_0x75(self->ctrl_ch, (void *)(pvVar4));
  }
  else if (param_3 == 0) {
    iVar1 = cpucom_ctrl_cmd_0x74(self->ctrl_ch, (void *)(pvVar4));
  }
  else {
    write_byte_to_virtual_object((int *)self->cmd02_ch,(int)(0),(uint)(1));
    iVar1 = cpucom_cmd02_channel_send(self->cmd02_ch, pvVar4);
  }
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
LAB_104b7cbc:
  async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  return iVar1;
}

/* @k10d dispatch_mode_transition_104b7cd0 @ 0x104b7cd0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Validates a state transition and dispatches to one of three mode-specific handlers
 *   based on param_3.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to check a condition at offset 0x2c
 *   of the object. If valid, it sets a flag via eventflag_clr_flg and then branches on
 *   param_3 (0, 1, or 2) to call one of three distinct handlers
  *   (cpucom_ctrl_cmd_0x79_set_flag, cpucom_ctrl_cmd_0x78_set_busy, or
  *   cpucom_ctrl_cmd_0x7a_set_flag). Depending on the result, it either cleans up via
 *   delete_signal_semaphore or signals completion via twai_flg_obj.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_send_ctrl_78_7a(CpucomCamCtrl *self,void *param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,param_2);
  iVar2 = 0;
  if (!bVar1) {
    return 0;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
  if (param_3 == 0) {
    iVar2 = cpucom_ctrl_cmd_0x79_set_flag(self->ctrl_ch, (char *)&self->vtable_04);
  }
  else if (param_3 == 1) {
    iVar2 = cpucom_ctrl_cmd_0x78_set_busy(self->ctrl_ch, (char *)&self->vtable_04);
  }
  else {
    if (param_3 != 2) {
      bVar1 = true;
      goto LAB_104b7d4a;
    }
    iVar2 = cpucom_ctrl_cmd_0x7a_set_flag(self->ctrl_ch, (char *)&self->vtable_04);
  }
  bVar1 = iVar2 == 0;
LAB_104b7d4a:
  if (bVar1) {
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  else {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  return iVar2;
}

/* @k10d dispatch_mode_transition_104b7d7a @ 0x104b7d7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_send_ctrl_7c_7d(CpucomCamCtrl *self,int param_2)

{
  int iVar1;
  uint32_t *puVar2;
  
  puVar2 = (uint32_t *)&self->evt_flag;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  if (param_2 == 1) {
    iVar1 = cpucom_ctrl_cmd_0x7c(self->ctrl_ch, (char *)&self->vtable_04,1);
  }
  else {
    if (param_2 == 2) {
      iVar1 = 1;
    }
    else {
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
      iVar1 = cpucom_ctrl_cmd_0x7c(self->ctrl_ch, (char *)&self->vtable_04,0);
      if (iVar1 == 0) {
        return 0;
      }
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
      iVar1 = 0;
    }
    iVar1 = cpucom_ctrl_cmd_0x7d(self->ctrl_ch, (char *)&self->vtable_04,iVar1);
  }
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  return iVar1;
}

/* @k10d dispatch_context_request @ 0x104b7e34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Dispatches a request on a context object based on a type selector, optionally
 *   resubmitting the transaction.
 * summary:
 *   The function first checks a condition via set_pointer_and_clear_flag and sets a flag
 *   via eventflag_clr_flg. It then branches on param_2 to call different dispatch functions
 *   (write_byte_to_virtual_object, cpucom_status_ctx_set_field) with specific codes (5, 10, 2,
 *   0xe) and a boolean derived from param_3. If param_4 is non-zero, it calls a resubmit
 *   function (cpucom_cmd02_channel_send or cpucom_ctx_resubmit) on the context pointer. Finally,
 *   it updates a flag object and calls delete_signal_semaphore before returning the result
 *   of the resubmit operation.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_dispatch_ctx_req(CpucomCamCtrl *self,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (!bVar1) {
    return 0;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
  if (param_2 == 0) {
    write_byte_to_virtual_object((int *)self->cmd02_ch,(int)(5),(uint)(param_3 != 0));
joined_r0x104b7ea4:
    if (param_4 != 0) {
LAB_104b7ea8:
      iVar2 = cpucom_cmd02_channel_send(self->cmd02_ch, (char *)&self->vtable_04);
    }
  }
  else {
    if (param_2 == 1) {
      write_byte_to_virtual_object((int *)self->cmd02_ch,(int)(10),(uint)(param_3 != 0));
      goto joined_r0x104b7ea4;
    }
    if (param_2 != 2) {
      if (param_2 != 3) {
        bVar1 = true;
        goto LAB_104b7f28;
      }
      write_byte_to_virtual_object((int *)self->cmd02_ch,(int)(2),(uint)(param_3 != 0));
      if (param_4 == 0) goto LAB_104b7f26;
      goto LAB_104b7ea8;
    }
    cpucom_status_ctx_set_field(self->status_ctx, (int)(0xe),(uint)(param_3 != 0));
    if (param_4 != 0) {
      iVar2 = cpucom_ctx_resubmit(self->status_ctx,(char *)&self->vtable_04);
    }
  }
LAB_104b7f26:
  bVar1 = iVar2 == 0;
LAB_104b7f28:
  if (!bVar1) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  return iVar2;
}

/* @k10d read_and_dispatch_status_bits @ 0x104b7f54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Reads status fields from a struct and dispatches them to a series of callback
 *   functions.
 * summary:
 *   The function first checks a condition via set_pointer_and_clear_flag. If true, it reads
 *   values from a pointer at offset 0x14 of param_1 using cpucom_cmd03_channel_get_field
 *   with indices 0-4. It then calls a sequence of functions at 0x104bb1da through
 *   0x104bb1fc, passing param_3 or param_4 and specific bit fields extracted from the read
 *   values. Finally, it writes a value to param_2 and calls delete_signal_semaphore.
 * @end */
/* WARNING: Instruction at (ram,0x104b7f90) overlaps instruction at (ram,0x104b7f8e)
    */

uint32_t cpucom_cam_ctrl_read_cmd03_status(CpucomCamCtrl *self,uint8_t *param_2,int param_3,int param_4)

{
  bool bVar3;
  uint16_t uVar2;
  uint uVar1;
  uint8_t uVar4;
  
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  if (bVar3) {
    if (param_4 == 0) {
      uVar2 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(2));
      cpucom_cmd03_param_set_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(param_3)), (uint16_t)(uVar2));
      uVar1 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(3));
      cpucom_cmd03_param_set_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)(uVar1 & 3));
      cpucom_cmd03_param_set_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 4) >> 2));
      cpucom_cmd03_param_set_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 0x18) >> 3));
      cpucom_cmd03_param_set_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 0x20) >> 5));
    }
    else {
      uVar2 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(0));
      cpucom_cmd03_param_set_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(param_3)), (uint16_t)(uVar2));
      uVar1 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(1));
      cpucom_cmd03_param_set_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)(uVar1 & 3));
      cpucom_cmd03_param_set_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 4) >> 2));
      cpucom_cmd03_param_set_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 0x18) >> 3));
      cpucom_cmd03_param_set_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 0x20) >> 5));
      cpucom_cmd03_param_set_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 0xc0) >> 6));
      uVar2 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(2));
      cpucom_cmd03_param_set_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(param_4)), (uint16_t)(uVar2));
      uVar1 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(3));
      cpucom_cmd03_param_set_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(param_4)), (uint8_t)(uVar1 & 3));
      cpucom_cmd03_param_set_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(param_4)), (uint8_t)((int)(uVar1 & 4) >> 2));
      cpucom_cmd03_param_set_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(param_4)), (uint8_t)((int)(uVar1 & 0x18) >> 3));
      cpucom_cmd03_param_set_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(param_4)), (uint8_t)((int)(uVar1 & 0x20) >> 5));
      param_3 = param_4;
    }
    cpucom_cmd03_param_set_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(param_3)), (uint8_t)((int)(uVar1 & 0xc0) >> 6));
    uVar4 = cpucom_cmd03_channel_get_field(self->cmd03_ch, (int)(4));
    *param_2 = uVar4;
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return 1;
}

/* @k10d configure_sensor_readout_params_104b814e @ 0x104b814e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a set of computed timing and control parameters to a hardware block and
 *   initiates a readout operation.
 * summary:
 *   The function validates a state flag via set_pointer_and_clear_flag. It then extracts
 *   multiple fields from one or two parameter structures (param_3 and param_4) using
 *   function pointers at 0x104bb202-0x104bb224, packs them into bitfields, and writes them
 *   to indices 0-4 of a block pointed to by *(param_1 + 0x14) using
 *   cpucom_cmd03_channel_set_field. It subsequently calls cpucom_cmd03_channel_send to
 *   trigger an operation and checks the result. The specific hardware block and the exact
 *   nature of the parameters (likely sensor/AFE readout timing given the bit-packing of
 *   multiple small fields) are not explicitly identified in the provided context.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_config_cmd03(CpucomCamCtrl *self,uint32_t param_2,void *param_3,int param_4)

{
  bool bVar7;
  uint32_t uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iStack_30;
  
  iStack_30 = 0;
  bVar7 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  if (bVar7) {
    if (param_4 == 0) {
      cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(0),(uint)(0));
      cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(1),(uint)(0));
      uVar1 = cpucom_cmd03_param_get_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(param_3)));
      uVar2 = cpucom_cmd03_param_get_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar3 = cpucom_cmd03_param_get_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar4 = cpucom_cmd03_param_get_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar5 = cpucom_cmd03_param_get_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar2 = uVar2 & 3 | (uVar3 & 1) << 2 | (uVar4 & 3) << 3 | (uVar5 & 1) << 5;
      uVar3 = cpucom_cmd03_param_get_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
    }
    else {
      uVar1 = cpucom_cmd03_param_get_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(param_3)));
      uVar2 = cpucom_cmd03_param_get_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar3 = cpucom_cmd03_param_get_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar4 = cpucom_cmd03_param_get_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar5 = cpucom_cmd03_param_get_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      uVar6 = cpucom_cmd03_param_get_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(param_3)));
      cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(0),(uint)(uVar1));
      cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(1), (uint)(uVar2 & 3 | (uVar3 & 1) << 2 | (uVar4 & 3) << 3 | (uVar5 & 1) << 5 | (uVar6 & 3) << 6));
      uVar1 = cpucom_cmd03_param_get_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(param_4)));
      uVar2 = cpucom_cmd03_param_get_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(param_4)));
      uVar3 = cpucom_cmd03_param_get_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(param_4)));
      uVar4 = cpucom_cmd03_param_get_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(param_4)));
      uVar5 = cpucom_cmd03_param_get_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(param_4)));
      uVar2 = uVar2 & 3 | (uVar3 & 1) << 2 | (uVar4 & 3) << 3 | (uVar5 & 1) << 5;
      uVar3 = cpucom_cmd03_param_get_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(param_4)));
    }
    cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(2),(uint)(uVar1));
    cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(3),(uint)(uVar2 | (uVar3 & 3) << 6));
    cpucom_cmd03_channel_set_field(self->cmd03_ch, (int)(4),(uint)(param_2));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iStack_30 = cpucom_cmd03_channel_send(self->cmd03_ch, (char *)&self->vtable_04);
    if (iStack_30 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iStack_30;
}

/* @k10d dispatch_event_with_lock_104b8390 @ 0x104b8390
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler with a flag, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock or check a condition on
 *   the object at param_1. If successful, it calls eventflag_clr_flg, then invokes
 *   forward_with_mode_three with a pointer from the object and a stack variable. If the
 *   handler returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore to release the lock or finalize the state. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_01_a(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    uStack_9 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,1,&uStack_9);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d process_event_with_lock_104b840a @ 0x104b840a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler with a 31-byte payload, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a resource (likely a mutex or
 *   semaphore) associated with param_1+0x2c. If successful, it calls eventflag_clr_flg,
 *   then invokes send_two_byte_payload with a pointer from param_1+0x18, a 31-byte length,
 *   and param_2. If the handler returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore to release the resource. The pattern suggests a protected
 *   operation on a data buffer or event.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_1f(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x1f,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d guarded_call_with_lock_104b8484 @ 0x104b8484
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with a flag, and releases the lock, returning the
 *   helper's result.
 * summary:
 *   The function calls set_pointer_and_clear_flag to check a condition or acquire a
 *   resource. If successful, it calls eventflag_clr_flg, then invokes
 *   forward_with_mode_three with parameters derived from the input structure. If
 *   forward_with_mode_three returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore, likely to release the lock or resource acquired initially.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_01_b(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    uStack_9 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,1,&uStack_9);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d process_event_with_timeout @ 0x104b84fe
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Processes an event object by acquiring a lock, preparing data, and dispatching it with
 *   a timeout.
 * summary:
 *   The function first checks a condition on the object (param_1) using
 *   set_pointer_and_clear_flag. If true, it acquires a resource (get_or_init_heap_block),
 *   prepares a payload (ev_map_mode_index_to_code_1045b3aa), sets a flag (eventflag_clr_flg),
 *   and dispatches the event via send_two_byte_payload. If the dispatch fails, it signals a
 *   timeout object (twai_flg_obj). Finally, it releases the resource
 *   (delete_signal_semaphore).
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_03(CpucomCamCtrl *self,uint8_t param_2,uint8_t param_3)

{
  bool bVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar2) {
    get_or_init_heap_block();
    uVar1 = get_or_init_heap_block();
    uVar3 = ev_map_mode_index_to_code_1045b3aa(uVar1,param_2,param_3);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,3,uVar3);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d send_two_byte_command @ 0x104b8598
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Sends a 2-byte command via a communication channel after acquiring a lock.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a lock or check a
 *   condition on the object at param_1. If successful, it prepares a 2-byte payload from
 *   param_2 on the stack, calls eventflag_clr_flg (likely a state setter), and then invokes
 *   forward_with_mode_three to transmit the data. If the transmission returns non-zero, it
 *   calls twai_flg_obj to set a flag. Finally, it releases the lock via
 *   delete_signal_semaphore. The specific subsystem (e.g., lens, flash, or body control) is
 *   not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_0e(CpucomCamCtrl *self,uint32_t param_2)

{
  bool bVar1;
  int iVar2;
  uint8_t auStack_a[2];
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    auStack_a[0] = (uint8_t)((uint)param_2 >> 8);
    auStack_a[1] = (uint8_t)param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,0xe,&auStack_a[0]);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d dispatch_parameterized_request @ 0x104b861c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Validates a request, maps a mode index to two parameters, and invokes a handler with
 *   those parameters.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to check a condition based on
 *   fields at offsets 0x2c and 4 of the input structure. If valid, it uses a switch
 *   statement on param_2 to set two local variables (uStack_9 and uVar2) to specific
 *   values. It then calls eventflag_clr_flg, followed by forward_with_mode_three which
 *   passes the mapped parameters. If forward_with_mode_three returns non-zero, it calls
 *   twai_flg_obj. Finally, it calls delete_signal_semaphore and returns the result of
 *   forward_with_mode_three.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_param(CpucomCamCtrl *self,uint32_t param_2)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar3 = 0;
  if (bVar1) {
    uStack_9 = 0;
    uVar2 = 9;
    switch(param_2) {
    case 0:
      uStack_9 = 0;
      uVar2 = 9;
      break;
    case 1:
      uStack_9 = 1;
      uVar2 = 9;
      break;
    case 2:
      uStack_9 = 1;
      uVar2 = 10;
      break;
    case 3:
      uStack_9 = 2;
      uVar2 = 10;
      break;
    case 4:
      uStack_9 = 2;
      uVar2 = 0xb;
      break;
    case 5:
      uStack_9 = 1;
      uVar2 = 0xb;
    default:
      break;
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar3 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,uVar2,&uStack_9);
    if (iVar3 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar3;
}

/* @k10d compute_three_values_from_object @ 0x104b86d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Conditionally extracts three values from a class instance and passes them to a helper
 *   function.
 * summary:
 *   Checks a condition on param_1. If true, instantiates a cls_105a6d8c object, initializes
 *   it with a value from param_1, and retrieves three values via virtual method slot 2
 *   (indices 0xc, 0xd, 0xe). These values are passed to map_mode_params_to_index along with
 *   param_1. The result of map_mode_params_to_index is returned. The temporary object is
 *   deleted after use.
 * @end */
uint32_t cpucom_cam_ctrl_query_body_status(CpucomCamCtrl *self)

{
  bool bVar4;
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar5;
  cls_105a6d8c acStack_24 [7];
  
  bVar4 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  uVar5 = 0;
  if (bVar4) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
    cpucom_status_get_pkt_b(self->status_ch,acStack_24);
    iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xc);
    iVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xd);
    iVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xe);
    uVar5 = cpucom_cam_ctrl_mode_params_to_idx(self,iVar1,iVar2,iVar3);
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  }
  return uVar5;
}

/* @k10d dispatch_event_with_lock_104b876e @ 0x104b876e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler with a flag, and releases the lock.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a lock or check a
 *   condition on the object at param_1+0x2c. If successful, it calls eventflag_clr_flg,
 *   then invokes forward_with_mode_three with a pointer from param_1+0x18 and a local flag.
 *   If the handler returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore to release the lock. The pattern suggests a synchronized event
 *   dispatch or state update.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_0c(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    uStack_9 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,0xc,&uStack_9);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d send_command_with_timeout_104b87e8 @ 0x104b87e8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Sends a command byte to a peripheral via a communication handler, waiting for a
 *   response with a timeout.
 * summary:
 *   The function acquires a lock (set_pointer_and_clear_flag), retrieves a context handle
 *   (get_or_init_heap_block), and prepares a command byte (clamp_byte_plus_one). It then
 *   calls forward_with_mode_three to transmit the command and wait for a response, using a
 *   timeout value of 0xd. If the operation fails, it triggers a timeout flag
 *   (twai_flg_obj). Finally, it releases the lock (delete_signal_semaphore).
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_0d(CpucomCamCtrl *self,uint param_2)

{
  bool bVar3;
  uint32_t uVar1;
  uint uVar2;
  int iVar4;
  uint8_t uStack_9;
  
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar3) {
    uVar1 = get_or_init_heap_block();
    uVar2 = clamp_byte_plus_one(uVar1,param_2 & 0xff);
    uStack_9 = (char)uVar2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,0xd,&uStack_9);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d dispatch_event_with_lock_104b8876 @ 0x104b8876
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls an event handler, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock (likely a mutex or
 *   semaphore) on an object at param_1+0x2c. If successful, it calls eventflag_clr_flg,
 *   then invokes send_two_byte_payload with parameters from the object structure. Finally,
 *   it calls delete_signal_semaphore to release the lock. The pattern suggests a critical
 *   section protecting an event dispatch or state update.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_2d(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x2d,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d dispatch_event_with_timeout_104b88f0 @ 0x104b88f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition, constructs a temporary object, and dispatches a message with a
 *   timeout flag.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to check a state at offset 0x2c of
 *   the input object. If true, it allocates a temporary object (cls_105a6d8c), initializes
 *   it via cpucom_status_get_pkt_b, and retrieves a value via
 *   cpucom_body_status_get_field (virtual slot 2). It then calls
 *   ev_quantize_exposure_value to prepare a payload, sets a flag at offset 0x24, and calls
 *   forward_with_mode_three to dispatch the event. If the dispatch fails (non-zero return),
 *   it calls twai_flg_obj to set a timeout flag. Finally, it cleans up the temporary object
 *   and the state at 0x2c.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_07(CpucomCamCtrl *self,uint32_t param_2,uint32_t param_3)

{
  bool bVar3;
  uint32_t uVar1;
  uint uVar2;
  int iVar4;
  cls_105a6d8c acStack_28 [7];
  uint8_t uStack_9;
  
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar3) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_28));
    cpucom_status_get_pkt_b(self->status_ch,acStack_28);
    uVar1 = get_or_init_heap_block();
    uVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 3);
    uStack_9 = ev_quantize_exposure_value(uVar1,param_2,param_3,uVar2 & 0xff);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,7,&uStack_9);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_28), 2);
  }
  return iVar4;
}

/* @k10d dispatch_event_with_lock_104b89c2 @ 0x104b89c2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, dispatches an event to a handler, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock (likely a semaphore or
 *   mutex) associated with the object at param_1. If successful, it calls
 *   eventflag_clr_flg, then invokes send_two_byte_payload with parameters from the object
 *   structure (offsets 0x18 and 0x4) and the input arguments. If send_two_byte_payload
 *   returns non-zero, it calls twai_flg_obj. Finally, it calls delete_signal_semaphore to
 *   release the lock. The pattern suggests a standard locked event dispatch or state
 *   transition.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_2f(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x2f,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d send_message_with_timeout_104b8a3c @ 0x104b8a3c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Sends a message to a task or channel with a timeout, managing a semaphore and setting a
 *   wait flag on failure.
 * summary:
 *   The function acquires a lock or semaphore (set_pointer_and_clear_flag) on an object at
 *   param_1+0x2c. If successful, it signals a semaphore (eventflag_clr_flg), calls a core
 *   send function (send_two_byte_payload) with a timeout value of 5, and sets a wait flag
 *   (twai_flg_obj) if the send fails. It finally releases the lock
 *   (delete_signal_semaphore). The use of 'twai_flg_obj' and the structure strongly suggest
 *   a µITRON/REALOS message sending primitive with timeout handling.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_05(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,5,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d process_event_with_7x7_check @ 0x104b8ab6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition on an object, validates a 7x7 parameter pair, and dispatches a
 *   handler with a flag.
 * summary:
 *   The function calls set_pointer_and_clear_flag to check a state at offset 0x2c. If true,
 *   it sets a flag based on whether param_2 and param_3 are both 7. It then calls
 *   eventflag_clr_flg and send_two_byte_payload, passing the negated flag. If
 *   send_two_byte_payload returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore to clean up or reset the state at offset 0x2c.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_29(CpucomCamCtrl *self,int param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    bVar1 = false;
    if ((param_2 == 7) && (param_3 == 7)) {
      bVar1 = true;
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x29,!bVar1);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d dispatch_event_with_timeout_104b8b48 @ 0x104b8b48
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition, then calls a handler with a timeout value and a flag byte,
 *   returning the handler's result.
 * summary:
 *   The function first calls set_pointer_and_clear_flag with pointers to offsets 0x2c and 4
 *   of param_1. If true, it selects a timeout value (0x13 or 0x14) based on param_3, calls
 *   eventflag_clr_flg, and then invokes forward_with_mode_three with a pointer from offset
 *   0x18, the offset 4 pointer, the timeout, and a stack variable containing param_2. If
 *   forward_with_mode_three returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore and returns the result of forward_with_mode_three.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_var_a(CpucomCamCtrl *self,uint8_t param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    if (param_3 == 1) {
      uVar3 = 0x13;
    }
    else {
      uVar3 = 0x14;
    }
    uStack_9 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,uVar3,&uStack_9);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d dispatch_event_with_timeout_104b8bd0 @ 0x104b8bd0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, prepares a payload, dispatches an event via a handler, and signals
 *   completion.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a resource or lock
 *   associated with param_1. If successful, it calls map_mode_flags_to_code to prepare a
 *   stack variable, sets a timeout value (0xf or 0x10) based on param_4, and calls
 *   eventflag_clr_flg. It then invokes forward_with_mode_three to perform the main
 *   operation, passing the prepared data and timeout. If the operation returns non-zero, it
 *   calls twai_flg_obj to signal a flag. Finally, it releases the lock via
 *   delete_signal_semaphore.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_var_b(CpucomCamCtrl *self,uint32_t param_2,uint32_t param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    uStack_9 = cpucom_cam_ctrl_mode_flags_to_code(self,param_2,param_3);
    uVar3 = 0xf;
    if (param_4 != 1) {
      uVar3 = 0x10;
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,uVar3,&uStack_9);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d dispatch_event_with_timeout_104b8c66 @ 0x104b8c66
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition, then dispatches an event with a timeout value based on a mode
 *   parameter.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to check a condition on the object
 *   at param_1. If true, it selects a timeout value (0x11 or 0x12) based on param_3,
 *   prepares a stack variable with param_2, and calls forward_with_mode_three to perform
 *   the main operation. If the operation succeeds (returns non-zero), it calls twai_flg_obj
 *   to set a flag. Finally, it calls delete_signal_semaphore to clean up or release the
 *   condition state.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_var_c(CpucomCamCtrl *self,uint8_t param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint8_t uStack_9;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    if (param_3 == 1) {
      uVar3 = 0x11;
    }
    else {
      uVar3 = 0x12;
    }
    uStack_9 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,uVar3,&uStack_9);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d send_command_with_payload @ 0x104b8cee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, computes a payload byte from parameters, and dispatches a command via
 *   a helper function.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a resource or lock. If
 *   successful, it retrieves a context pointer from get_or_init_heap_block and determines a
 *   single-byte value (uVar3) based on param_2 and param_3. It then calls
 *   send_two_byte_payload with this byte as an argument. If the dispatch fails (non-zero
 *   return), it calls twai_flg_obj to set a flag. Finally, it releases the lock via
 *   delete_signal_semaphore and returns the result of the dispatch.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_02_payload(CpucomCamCtrl *self,uint param_2,int param_3)

{
  bool bVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar2) {
    uVar1 = get_or_init_heap_block();
    if (param_3 == 0) {
      if (param_2 == 0) {
        uVar3 = 0xff;
      }
      else {
        uVar3 = ev_map_keycode_to_index(uVar1,param_2 & 0xffff);
      }
    }
    else {
      uVar3 = ev_read_byte_from_rodata_table(uVar1,param_2 & 0xff);
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,2,uVar3);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d send_two_mmio_commands @ 0x104b8d9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Sends two 16-bit command values to an MMIO block via a helper, guarded by a lock.
 * summary:
 *   Acquires a lock on a field at offset 0x2c of param_1. If successful, it prepares two
 *   command payloads (either raw or masked to 8-bit) based on param_4. It then calls
 *   send_two_byte_payload twice with command IDs 0x10 and 0x11, passing the prepared
 *   payloads. If either call fails, it triggers a wait flag via twai_flg_obj. Finally, it
 *   releases the lock.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_10_11(CpucomCamCtrl *self,ushort param_2,ushort param_3,int param_4)

{
  bool bVar2;
  uint32_t uVar1;
  uint32_t *puVar3;
  int iVar4;
  void *pvVar5;
  uint8_t uStack_a;
  uint8_t uStack_9;
  
  pvVar5 = (void *)&self->vtable_04;
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,pvVar5);
  iVar4 = 0;
  if (bVar2) {
    uVar1 = get_or_init_heap_block();
    if (param_4 == 0) {
      uStack_a = ev_map_keycode_to_index(uVar1,param_2);
      uStack_9 = ev_map_keycode_to_index(uVar1,param_3);
    }
    else {
      uStack_a = ev_read_byte_from_rodata_table(uVar1,param_2 & 0xff);
      uStack_9 = ev_read_byte_from_rodata_table(uVar1,param_3 & 0xff);
    }
    puVar3 = (uint32_t *)&self->evt_flag;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,pvVar5,0x10,uStack_a);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,pvVar5,0x11,uStack_9);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d write_mmio_block_with_lock @ 0x104b8ea0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, computes a value based on a flag, and writes it to a memory-mapped I/O
 *   block.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a lock or check a
 *   condition on the object at param_1. If successful, it retrieves a value from
 *   get_or_init_heap_block and processes it via ev_map_keycode_to_index or
 *   ev_read_byte_from_rodata_table depending on param_3. It then updates a field at
 *   param_1+0x24 and calls send_two_byte_payload to perform the actual write operation
 *   using data from param_1+0x18. Finally, it releases the lock via delete_signal_semaphore
 *   and returns the result of the write operation.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_10(CpucomCamCtrl *self,ushort param_2,int param_3)

{
  bool bVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar2) {
    uVar1 = get_or_init_heap_block();
    if (param_3 == 0) {
      uVar3 = ev_map_keycode_to_index(uVar1,param_2);
    }
    else {
      uVar3 = ev_read_byte_from_rodata_table(uVar1,param_2 & 0xff);
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x10,uVar3);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d send_command_with_timeout_104b8f44 @ 0x104b8f44
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, prepares a command byte, sends it via a helper, and waits for a
 *   response with a timeout.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a resource or lock
 *   associated with param_1. If successful, it retrieves a context from
 *   get_or_init_heap_block and prepares a command byte using either ev_map_keycode_to_index or
 *   ev_read_byte_from_rodata_table based on param_3. It then calls send_two_byte_payload to
 *   transmit the command and waits for a response using twai_flg_obj with a timeout defined
 *   by _DAT_105a2af0. Finally, it releases the lock via delete_signal_semaphore and returns
 *   the result of the transmission.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_11(CpucomCamCtrl *self,ushort param_2,int param_3)

{
  bool bVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar2) {
    uVar1 = get_or_init_heap_block();
    if (param_3 == 0) {
      uVar3 = ev_map_keycode_to_index(uVar1,param_2);
    }
    else {
      uVar3 = ev_read_byte_from_rodata_table(uVar1,param_2 & 0xff);
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x11,uVar3);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d dispatch_param_via_helper @ 0x104b8fe8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with a masked parameter, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a resource (likely a mutex)
 *   associated with param_1. If successful and param_2 is non-zero, it retrieves a value
 *   from get_or_init_heap_block, masks param_2 (16-bit or 8-bit based on param_3), and
 *   passes it to either ev_map_keycode_to_index or ev_read_byte_from_rodata_table. It then
 *   updates a field at param_1+0x24 and calls send_two_byte_payload with the result.
 *   Finally, it releases the resource via delete_signal_semaphore. The specific camera
 *   subsystem is not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_38_param(CpucomCamCtrl *self,uint param_2,int param_3)

{
  bool bVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar2) {
    if (param_2 != 0) {
      uVar1 = get_or_init_heap_block();
      if (param_3 == 0) {
        uVar3 = ev_map_keycode_to_index(uVar1,param_2 & 0xffff);
      }
      else {
        uVar3 = ev_read_byte_from_rodata_table(uVar1,param_2 & 0xff);
      }
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
      iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x38,uVar3);
      if (iVar4 != 0) {
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      }
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d process_event_with_two_params @ 0x104b9092
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition, constructs two temporary objects, computes a result via a helper,
 *   and dispatches it if non-zero.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to check a state. If true, it
 *   instantiates two objects (cls_105a6d8c and cls_105a6abc), retrieves values from them
 *   via virtual calls, and passes them along with param_2 and param_3 to
 *   ev_lookup_or_compute_index. The result is stored in a local variable. If the subsequent
 *   call to forward_with_mode_three returns non-zero, it calls twai_flg_obj. Finally, it
 *   cleans up the temporary objects and calls delete_signal_semaphore.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_02_ae(CpucomCamCtrl *self,uint param_2,uint param_3)

{
  bool bVar3;
  uint32_t uVar1;
  uint uVar2;
  int iVar4;
  uint8_t *puVar5;
  uint8_t auStack_68 [4];
  cls_105a6d8c acStack_3c [7];
  cls_105a6abc acStack_20 [5];
  uint8_t uStack_9;
  
  puVar5 = auStack_68;
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar3) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_3c));
    cpucom_status_get_pkt_b(self->status_ch,acStack_3c);
    cpucom_ae_info_new((CpucomAeInfo *)(acStack_20));
    cpucom_status_get_pkt_c(self->status_ch,acStack_20);
    uVar1 = get_or_init_heap_block();
    uVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_3c), 3);
    iVar4 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_20),5);
    puVar5[3] = (char)iVar4;
    uVar2 = ev_lookup_or_compute_index(uVar1,param_2,param_3,uVar2 & 0xff,puVar5[3]);
    uStack_9 = (char)uVar2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,2,&uStack_9);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
    cpucom_ae_info_delete((CpucomAeInfo *)(acStack_20),2);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_3c), 2);
  }
  return iVar4;
}

/* @k10d process_event_with_two_objects @ 0x104b91a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructs two temporary objects, computes a result via helper calls, and dispatches an
 *   event if the result is non-zero.
 * summary:
 *   The function first checks a condition using set_pointer_and_clear_flag. If true, it
 *   instantiates two objects (cls_105a6abc and cls_105a6d8c), calls virtual methods on
 *   them, and passes the results to ev_lookup_aperture_value_index. It then calls
 *   forward_with_mode_three with the computed result; if that returns non-zero, it calls
 *   twai_flg_obj. Finally, it cleans up the temporary objects and calls
 *   delete_signal_semaphore.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_03_ae(CpucomCamCtrl *self,int param_2,uint param_3,int param_4)

{
  bool bVar3;
  uint uVar1;
  uint32_t uVar2;
  int iVar4;
  uint8_t *puVar5;
  uint8_t auStack_70 [8];
  uint8_t auStack_3a[2];
  cls_105a6abc acStack_38 [5];
  cls_105a6d8c acStack_24 [7];
  
  puVar5 = auStack_70;
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar3) {
    cpucom_ae_info_new((CpucomAeInfo *)(acStack_38));
    cpucom_status_get_pkt_c(self->status_ch,acStack_38);
    iVar4 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_38),0x13);
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
    cpucom_status_get_pkt_b(self->status_ch,acStack_24);
    uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
    uVar2 = get_or_init_heap_block();
    puVar5[3] = param_2 != 0;
    puVar5[7] = (char)iVar4;
    uVar1 = ev_lookup_aperture_value_index(uVar2,param_3,param_4,uVar1 & 0xff,puVar5[3],puVar5[7]);
    auStack_3a[0] = (char)uVar1;
    auStack_3a[1] = param_2 != 0;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,3,&auStack_3a[0]);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
    cpucom_ae_info_delete((CpucomAeInfo *)(acStack_38),2);
  }
  return iVar4;
}

/* @k10d send_two_byte_command_via_object @ 0x104b92d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructs a 2-byte payload from parameters and transmits it through a helper object if
 *   a precondition check passes.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to check a condition based on
 *   fields at offsets 0x2c and 4 of param_1. If true, it instantiates a temporary object
 *   (cls_105a6d8c), initializes it with data from offset 0x1c, and calls virtual slot 2
 *   (cpucom_body_status_get_field) with argument 3. It then calls
 *   ev_find_exposure_value_index to process param_2 and param_3, storing the result in a local
 *   byte. Finally, it calls forward_with_mode_three to send this byte along with data from
 *   offset 0x18 and 4, and cleans up the temporary object. The specific camera subsystem is
 *   not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_04_body(CpucomCamCtrl *self,short param_2,short param_3)

{
  bool bVar3;
  uint32_t uVar1;
  uint uVar2;
  int iVar4;
  cls_105a6d8c acStack_28 [7];
  uint8_t uStack_9;
  
  bVar3 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar3) {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_28));
    cpucom_status_get_pkt_b(self->status_ch,acStack_28);
    uVar1 = get_or_init_heap_block();
    uVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_28), 3);
    uVar2 = ev_find_exposure_value_index(uVar1,param_2,(int)param_3,uVar2 & 0xff);
    uStack_9 = (char)uVar2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar4 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,4,&uStack_9);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_28), 2);
  }
  return iVar4;
}

/* @k10d acquire_lock_and_dispatch_event @ 0x104b93ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls an event handler with a 0x27 code, and signals a completion
 *   flag.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock on the object at
 *   param_1+0x2c. If successful, it initializes a field at param_1+0x24, invokes
 *   send_two_byte_payload with a parameter of 0x27, and if that returns non-zero, calls
 *   twai_flg_obj to set a flag. Finally, it releases the lock via delete_signal_semaphore.
 *   The specific subsystem (e.g., AE, AF) is not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_27(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x27,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d process_event_with_lock_104b9428 @ 0x104b9428
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, processes an event via a helper chain, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock (likely a mutex or
 *   semaphore) on a field at offset 0x2c. If successful, it calls eventflag_clr_flg, then
 *   get_or_init_heap_block and ev_map_index_to_code_value to prepare data, and finally calls
 *   send_two_byte_payload to perform the main operation. It releases the lock via
 *   delete_signal_semaphore and returns the result of the main operation.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_04(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar4 = 0;
  if (bVar2) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    uVar1 = get_or_init_heap_block();
    uVar3 = ev_map_index_to_code_value(uVar1,param_2);
    iVar4 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,4,uVar3);
    if (iVar4 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar4;
}

/* @k10d query_object_property_if_valid @ 0x104b94b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition on an object, and if true, queries a property via a virtual call and
 *   returns the result.
 * summary:
 *   The function first calls set_pointer_and_clear_flag with pointers to offsets 0x2c and 4
 *   of the input object. If this check passes, it instantiates a temporary object
 *   (cls_105a6abc), passes it to cpucom_status_get_pkt_c along with a value from
 *   offset 0x1c of the input object. It then retrieves a value from get_or_init_heap_block,
 *   calls virtual slot 2 of the temporary object (cpucom_ae_info_get_field) with
 *   argument 0x17, and combines the results via a function pointer at 0x1045b0aa. Finally,
 *   it calls delete_signal_semaphore and deletes the temporary object. The return value is
 *   either 8 (if the initial check fails) or the result of the property query.
 * @end */
uint32_t cpucom_cam_ctrl_query_ae_info(CpucomCamCtrl *self)

{
  bool bVar2;
  uint uVar1;
  uint32_t uVar3;
  cls_105a6abc acStack_1c [5];
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  uVar3 = 8;
  if (bVar2) {
    cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
    cpucom_status_get_pkt_c(self->status_ch,acStack_1c);
    uVar3 = get_or_init_heap_block();
    uVar1 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),0x17);
    uVar3 = ev_FUN_1045b0aa((uint32_t)(uVar3), (uint32_t)(uVar1 & 0xff));
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
    cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  }
  return uVar3;
}

/* @k10d call_handler_with_timeout @ 0x104b9536
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes a handler via a pointer in the object if a condition check passes, using a
 *   timeout mechanism.
 * summary:
 *   The function first calls set_pointer_and_clear_flag with pointers to offsets 0x2c and 4
 *   of the input object. If this returns true, it calls eventflag_clr_flg, then invokes the
 *   function pointer stored at offset 0x18 of the object, passing the object, the constant
 *   6, and the second parameter. If the result is non-zero, it calls twai_flg_obj. Finally,
 *   it calls delete_signal_semaphore and returns the result of the handler call.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_06(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,6,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d process_event_with_lock_104b95b0 @ 0x104b95b0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, processes an event via a handler, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock (likely a mutex or
 *   semaphore) associated with the object at param_1. If successful, it calls
 *   eventflag_clr_flg, then invokes send_two_byte_payload to process the event, passing a
 *   pointer from the object and the event data. Finally, it calls delete_signal_semaphore
 *   to release the lock. The pattern of lock-acquire-process-release suggests a thread-safe
 *   event handling routine.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_28(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x28,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d request_and_wait_for_event @ 0x104b962a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, requests an event with parameters, and waits for completion or
 *   timeout.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock on the object at
 *   param_1+0x2c. If successful, it calls eventflag_clr_flg to set a flag, then calls
 *   forward_with_mode_three to perform an operation with a timeout (param_2) and mode
 *   (param_3). If the operation fails (non-zero return), it calls twai_flg_obj to wait for
 *   a flag. Finally, it releases the lock via delete_signal_semaphore. The specific
 *   subsystem (e.g., lens, sensor) is not identifiable from the generic lock/wait/request
 *   pattern.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_03(CpucomCamCtrl *self,int param_2,uint8_t param_3)

{
  bool bVar1;
  int iVar2;
  uint8_t auStack_a[2];
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    auStack_a[1] = param_2 != 0;
    auStack_a[0] = param_3;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,3,&auStack_a[0]);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d request_and_wait_for_data @ 0x104b96b2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, requests a data transfer, and waits for completion before releasing
 *   the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a resource (likely a mutex or
 *   semaphore) associated with param_1. If successful, it calls eventflag_clr_flg to signal
 *   a state change, then invokes forward_with_mode_three to perform the actual data
 *   operation. If the operation returns non-zero, it calls twai_flg_obj to set a flag.
 *   Finally, it releases the resource via delete_signal_semaphore and returns the status
 *   from forward_with_mode_three.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp2f_02(CpucomCamCtrl *self,uint32_t param_2)

{
  bool bVar1;
  int iVar2;
  uint32_t uStack_4;
  
  uStack_4 = param_2;
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x2f(self->disp_ch,(char *)&self->vtable_04,2,
                         (char *)((int)&uStack_4 + 3));
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d process_event_with_lock_104b972c @ 0x104b972c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, processes an event via a handler, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a lock on the object at
 *   param_1+0x2c. If successful, it calls eventflag_clr_flg, then invokes
 *   send_two_byte_payload with a pointer from param_1+0x18 and other parameters. If
 *   send_two_byte_payload returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore to release the lock. The specific subsystem (e.g., AE, AF) is
 *   not identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_02(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,2,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d guarded_call_with_lock_104b97a4 @ 0x104b97a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with object fields, and releases the lock, returning
 *   the helper's result.
 * summary:
 *   The function calls set_pointer_and_clear_flag with pointers to offsets 0x2c and 4 of
 *   param_1. If the result is true, it calls eventflag_clr_flg, then invokes
 *   send_two_byte_payload with a pointer from offset 0x18, offset 4, constant 0x38, and
 *   param_2. If send_two_byte_payload returns non-zero, it calls twai_flg_obj. Finally, it
 *   calls delete_signal_semaphore and returns the result of send_two_byte_payload. The
 *   pattern suggests a critical section or guarded operation.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_38(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x38,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d send_message_with_timeout_104b981c @ 0x104b981c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Sends a message to a task or channel, waiting for a response with a timeout.
 * summary:
 *   The function acquires a lock (set_pointer_and_clear_flag), sets a flag
 *   (eventflag_clr_flg), and calls send_two_byte_payload to perform the actual send
 *   operation with a timeout value of 0x39. If the send fails (non-zero return), it calls
 *   twai_flg_obj to set a flag. Finally, it releases the lock (delete_signal_semaphore).
 *   The use of twai_flg_obj and the lock/unlock pattern strongly suggests a µITRON-style
 *   message send with timeout.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_39(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x39,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d acquire_lock_and_call_handler @ 0x104b9894
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock on an object, calls a handler with a timeout, and releases the lock.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a lock on the object at
 *   param_1+0x2c. If successful, it calls eventflag_clr_flg, then invokes
 *   send_two_byte_payload with a pointer from param_1+0x18 and a timeout of 0x2e. If
 *   send_two_byte_payload returns non-zero, it calls twai_flg_obj. Finally, it releases the
 *   lock via delete_signal_semaphore. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_2e(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0x2e,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d acquire_lock_and_process_event @ 0x104b990c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls an unprocessed event handler, and signals a completion flag if
 *   the handler succeeds.
 * summary:
 *   The function first calls set_pointer_and_clear_flag, likely to acquire a mutex or
 *   semaphore associated with the object at param_1. If successful, it calls
 *   eventflag_clr_flg, invokes send_two_byte_payload with parameters from the object, and
 *   if that returns non-zero, calls twai_flg_obj to set a flag. Finally, it calls
 *   delete_signal_semaphore, likely to release the lock. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp1f_0e(CpucomCamCtrl *self,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar2 = 0;
  if (bVar1) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar2 = cpucom_disp_send_cmd_0x1f(self->disp_ch,(char *)&self->vtable_04,0xe,param_2);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar2;
}

/* @k10d call_helper_with_two_offsets_104b9984 @ 0x104b9984
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a helper twice with the same first two args, using index 0 and 1 plus a pointer
 *   offset by a global.
 * summary:
 *   The function invokes build_mode_settings_snapshot_104b99b0 twice. The first call passes
 *   param_1, param_2, 0, and the value at param_1+0x44. The second call passes param_1,
 *   param_2, 1, and a pointer computed by adding the global _DAT_80048310 to the integer at
 *   param_1+0x44. No other side effects are visible.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cpucom_cam_ctrl_build_snapshot(CpucomCamCtrl *self,void *param_2)

{
  cpucom_cam_ctrl_pack_mode_snapshot(self,param_2,0,(uint8_t *)self->tx_buf);
  cpucom_cam_ctrl_pack_mode_snapshot(self,param_2,1,(uint8_t *)((int)(uintptr_t)self->tx_buf + _DAT_80048310/*SDRAM*/));
  return;
}

/* @k10d build_mode_settings_snapshot_104b99b0 @ 0x104b99b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Populates a per-mode settings descriptor buffer from the working settings copy,
 *   selecting fields by mode index and exposure mode.
 * summary:
 *   Reads many setting_get values from param_2 (the settings working copy) and writes them
 *   into the byte buffer param_4 at fixed offsets. It branches on param_3 (mode index) to
 *   choose between a base block and a per-mode sub-block (offset (param_3-1)*0x80), and on
 *   settings 0xb2/0xb3 to select which exposure-mode fields (Tv/Av/Sv) to include. It calls
 *   helper functions (ev_read_byte_from_rodata_table, ev_map_mode_index_to_code_1045b3aa,
 *   ev_map_index_to_code_value, ev_read_byte_from_table_1045b3a0, clamp_byte_plus_one,
 *   decode_mode_index_to_flags, map_mode_flags_to_code, check_mode_setting_conflict) to
 *   derive or transform specific fields. Finally, it sets a flag at param_1+0x4c+param_3*2
 *   and copies the first derived field to param_1+0x4c+param_3*2+1.
 * @end */
/* WARNING: Instruction at (ram,0x104b99de) overlaps instruction at (ram,0x104b99dc)
    */

void cpucom_cam_ctrl_pack_mode_snapshot(CpucomCamCtrl *self,void *param_2,int param_3,uint8_t *param_4)

{
  uint8_t *puVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  uint8_t uVar8;
  uint32_t uVar6;
  uint uVar7;
  int iVar9;
  int iVar10;
  uint32_t *puVar11;
  uint32_t auStack_4c[1];
  
  puVar11 = (uint32_t *)auStack_4c;
  uVar2 = get_or_init_heap_block();
  if (param_3 < 1) {
    *param_4 = (char)param_3;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb2);
    iVar4 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb3);
    param_4[0xf] = (char)iVar3;
    if (iVar4 == 0) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),4);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      param_4[2] = uVar8;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),5);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      iVar10 = 6;
    }
    else if (iVar3 == 0) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),10);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      param_4[2] = uVar8;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      iVar10 = 0xc;
    }
    else {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),7);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      param_4[2] = uVar8;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),8);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      iVar10 = 9;
    }
    param_4[0x10] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10);
    uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
    param_4[0x11] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),1);
    uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc1);
    uVar8 = ev_map_mode_index_to_code_1045b3aa(uVar2,uVar5,uVar6);
    param_4[3] = uVar8;
    if (iVar3 == 0) {
      iVar3 = 2;
    }
    else {
      iVar3 = 3;
    }
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar3);
    uVar8 = ev_map_index_to_code_value(uVar2,uVar5);
    param_4[4] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xd);
    param_4[5] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x50);
    param_4[6] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),99);
    uVar8 = ev_read_byte_from_table_1045b3a0(uVar2,uVar5);
    param_4[7] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x62);
    param_4[8] = (char)uVar5;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x90);
    if (iVar3 == 0) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x91);
      param_4[9] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x92);
      param_4[10] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x93);
      param_4[0xb] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x94);
      param_4[0xc] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x95);
      param_4[0xd] = (char)uVar5;
    }
    else {
      param_4[9] = 1;
      param_4[10] = 1;
      param_4[0xb] = 1;
      param_4[0xc] = 1;
      param_4[0xd] = 1;
    }
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x9d);
    param_4[0xe] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xcd);
    param_4[0x12] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb4);
    param_4[0x13] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb7);
    param_4[0x14] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb6);
    param_4[0x15] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbc);
    param_4[0x16] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbf);
    param_4[0x17] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xd2);
    param_4[0x18] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xcb);
    param_4[0x19] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb5);
    param_4[0x1a] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbe);
    param_4[0x1b] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x32);
    param_4[0x1c] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),200);
    param_4[0x1d] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xcc);
    param_4[0x1e] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb1);
    param_4[0x1f] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc4);
    param_4[0x20] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc5);
    param_4[0x21] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc6);
    param_4[0x22] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),199);
    param_4[0x23] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb9);
    param_4[0x24] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbd);
    param_4[0x25] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xca);
    param_4[0x26] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb8);
    param_4[0x27] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x5b);
    param_4[0x28] = (char)uVar5;
    iVar3 = cpucom_cam_ctrl_check_mode_conflict(self,param_2,param_3);
    param_4[0x29] = iVar3 != 0;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0);
    *puVar11 = (uintptr_t)(param_4 + 0x2c);
    cpucom_cam_ctrl_idx_to_mode_flags(self,uVar5,param_4 + 0x2a,param_4 + 0x2b,(uint8_t *)*puVar11);
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x51);
    uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x54);
    uVar8 = cpucom_cam_ctrl_mode_flags_to_code(self,uVar5,uVar6);
    param_4[0x32] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x51);
    uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x54);
    uVar8 = cpucom_cam_ctrl_mode_flags_to_code(self,uVar5,uVar6);
    param_4[0x33] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x52);
    param_4[0x34] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x52);
    param_4[0x35] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x53);
    param_4[0x36] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x53);
    param_4[0x37] = (char)uVar5;
    param_4[1] = 0xff;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x6a);
    param_4[0x2d] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x6b);
    param_4[0x2e] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x6c);
    param_4[0x2f] = (char)uVar5;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x60);
    param_4[0x30] = iVar3 != 0;
    uVar7 = clamp_byte_plus_one(uVar2,iVar3);
    param_4[0x31] = (char)uVar7;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x68);
    param_4[0x39] = (char)uVar2;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x69);
    param_4[0x38] = (char)uVar2;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xab);
    param_4[0x3a] = (char)uVar2;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc1);
    param_4[0x3b] = (char)uVar2;
    uVar8 = (uint8_t)iVar4;
  }
  else {
    *param_4 = (char)param_3;
    iVar10 = (param_3 + -1) * 0x80;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb2);
    iVar4 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb3);
    param_4[0xf] = (char)iVar3;
    if (iVar4 == 0) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 300);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      param_4[2] = uVar8;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x12d);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      iVar9 = 0x12e;
    }
    else if (iVar3 == 0) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x132);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      param_4[2] = uVar8;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x133);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      iVar9 = 0x134;
    }
    else {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x12f);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      param_4[2] = uVar8;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x130);
      uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
      iVar9 = 0x131;
    }
    param_4[0x10] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar9 + iVar10);
    uVar8 = ev_read_byte_from_rodata_table(uVar2,uVar5);
    param_4[0x11] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x129);
    uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc1);
    uVar8 = ev_map_mode_index_to_code_1045b3aa(uVar2,uVar5,uVar6);
    param_4[3] = uVar8;
    if (iVar3 == 0) {
      iVar3 = iVar10 + 0x12a;
    }
    else {
      iVar3 = iVar10 + 299;
    }
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar3);
    uVar8 = ev_map_index_to_code_value(uVar2,uVar5);
    param_4[4] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x135);
    param_4[5] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x160);
    param_4[6] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),99);
    uVar8 = ev_read_byte_from_table_1045b3a0(uVar2,uVar5);
    param_4[7] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x62);
    param_4[8] = (char)uVar5;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x90);
    if (iVar3 == 0) {
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x91);
      param_4[9] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x92);
      param_4[10] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x93);
      param_4[0xb] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x94);
      param_4[0xc] = (char)uVar5;
      uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x95);
      param_4[0xd] = (char)uVar5;
    }
    else {
      param_4[9] = 1;
      param_4[10] = 1;
      param_4[0xb] = 1;
      param_4[0xc] = 1;
      param_4[0xd] = 1;
    }
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x9d);
    param_4[0xe] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xcd);
    param_4[0x12] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb4);
    param_4[0x13] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb7);
    param_4[0x14] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb6);
    param_4[0x15] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbc);
    param_4[0x16] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbf);
    param_4[0x17] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xd2);
    param_4[0x18] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xcb);
    param_4[0x19] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb5);
    param_4[0x1a] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbe);
    param_4[0x1b] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x32);
    param_4[0x1c] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),200);
    param_4[0x1d] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xcc);
    param_4[0x1e] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb1);
    param_4[0x1f] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc4);
    param_4[0x20] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc5);
    param_4[0x21] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc6);
    param_4[0x22] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),199);
    param_4[0x23] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb9);
    param_4[0x24] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xbd);
    param_4[0x25] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xca);
    param_4[0x26] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xb8);
    param_4[0x27] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x16b);
    param_4[0x28] = (char)uVar5;
    iVar3 = cpucom_cam_ctrl_check_mode_conflict(self,param_2,param_3);
    param_4[0x29] = iVar3 != 0;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x128);
    *puVar11 = (uintptr_t)(param_4 + 0x2c);
    cpucom_cam_ctrl_idx_to_mode_flags(self,uVar5,param_4 + 0x2a,param_4 + 0x2b,(uint8_t *)*puVar11);
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x161);
    uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x164);
    uVar8 = cpucom_cam_ctrl_mode_flags_to_code(self,uVar5,uVar6);
    param_4[0x32] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x161);
    uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x164);
    uVar8 = cpucom_cam_ctrl_mode_flags_to_code(self,uVar5,uVar6);
    param_4[0x33] = uVar8;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x162);
    param_4[0x34] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x162);
    param_4[0x35] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x163);
    param_4[0x36] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x163);
    param_4[0x37] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x174);
    param_4[1] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x17a);
    param_4[0x2d] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x17b);
    param_4[0x2e] = (char)uVar5;
    uVar5 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x17c);
    param_4[0x2f] = (char)uVar5;
    iVar3 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0x60);
    param_4[0x30] = iVar3 != 0;
    uVar7 = clamp_byte_plus_one(uVar2,iVar3);
    param_4[0x31] = (char)uVar7;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x178);
    param_4[0x39] = (char)uVar2;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar10 + 0x179);
    param_4[0x38] = (char)uVar2;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xab);
    param_4[0x3a] = (char)uVar2;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),0xc1);
    param_4[0x3b] = (char)uVar2;
    uVar8 = (uint8_t)iVar4;
  }
  param_4[0x3c] = uVar8;
  puVar1 = &self->mode_pairs[param_3][0];
  *puVar1 = 1;
  puVar1[1] = param_4[2];
  return;
}

/* @k10d copy_buffer_with_padding @ 0x104ba484
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cpucom_cam_ctrl_copy_tx_padded(CpucomCamCtrl *self,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  param_2 = param_2 * _DAT_80048310/*SDRAM*/;
  iVar2 = (int)(uintptr_t)self->tx_buf;
  iVar1 = _DAT_80048310/*SDRAM*/;
  while (iVar1 != 0) {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_3) = *(uint8_t *)(iVar1 + iVar2 + param_2);
  }
  if (param_4 == 0) {
    *(uint8_t *)(param_3 + 0x2d) = 0xff;
    *(uint8_t *)(param_3 + 0x2e) = 0xff;
    *(uint8_t *)(param_3 + 0x2f) = 0xff;
    *(uint8_t *)(param_3 + 0x39) = 0xff;
    *(uint8_t *)(param_3 + 0x38) = 0xff;
  }
  return;
}

/* @k10d guarded_call_with_lock_104ba4c0 @ 0x104ba4c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper and a dispatcher, then releases the lock, returning the
 *   dispatcher's result.
 * summary:
 *   The function calls set_pointer_and_clear_flag on a pointer derived from param_1 (offset
 *   0x2c) and param_1+4, likely acquiring a mutex or lock. If successful, it calls
 *   copy_buffer_with_padding with param_1, param_2, a value from param_1+0x48, and param_3.
 *   It then calls forward_to_virtual_slot_2 with pointers from param_1+0x18, param_1+4, and
 *   param_1+0x48, storing the result in uVar2. Finally, it calls delete_signal_semaphore on
 *   param_1+0x2c, likely releasing the lock. The return value is the result of
 *   forward_to_virtual_slot_2 or 0 if the initial check failed.
 * @end */
uint32_t cpucom_cam_ctrl_disp05_rx(CpucomCamCtrl *self,uint32_t param_2,uint32_t param_3)

{
  bool bVar1;
  uint32_t uVar2;
  
  bVar1 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  uVar2 = 0;
  if (bVar1) {
    cpucom_cam_ctrl_copy_tx_padded(self,param_2,(uint32_t)(uintptr_t)self->rx_buf,param_3);
    uVar2 = cpucom_disp_send_cmd_0x05(self->disp_ch,(char *)&self->vtable_04,self->rx_buf)
    ;
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return uVar2;
}

/* @k10d build_and_send_setting_block @ 0x104ba51a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int cpucom_cam_ctrl_disp06_settings(CpucomCamCtrl *self,int param_2)

{
  int iVar1;
  bool bVar4;
  void *pvVar2;
  uint32_t uVar3;
  int iVar5;
  
  bVar4 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  iVar5 = 0;
  if (bVar4) {
    pvVar2 = (void *)heap_alloc_2(_DAT_80048314/*SDRAM*/);
    iVar5 = _DAT_80048314/*SDRAM*/;
    iVar1 = 0;
    if (0 < _DAT_80048314/*SDRAM*/) {
      do {
        *(uint8_t *)((int)pvVar2 + iVar1) = 0xff;
        iVar1 = iVar1 + 1;
      } while (iVar1 < iVar5);
    }
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x68);
    *(char *)((int)pvVar2 + 4) = (char)uVar3;
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x69);
    *(char *)((int)pvVar2 + 5) = (char)uVar3;
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x6a);
    *(char *)((int)pvVar2 + 6) = (char)uVar3;
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x6b);
    *(char *)((int)pvVar2 + 7) = (char)uVar3;
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x6c);
    *(char *)((int)pvVar2 + 8) = (char)uVar3;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1);
    iVar5 = cpucom_disp_send_cmd_0x06(self->disp_ch,(char *)&self->vtable_04,pvVar2);
    if (iVar5 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->evt_flag), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    heap_free_2((void *)pvVar2);
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return iVar5;
}

/* @k10d apply_setting_dependent_actions @ 0x104ba612
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of setting dependencies and calls an action handler for each
 *   enabled dependent setting.
 * summary:
 *   The function first checks a condition via set_pointer_and_clear_flag. If true, it loops
 *   through a table of 0x50-byte entries (up to 16 times). For each entry, it reads
 *   specific setting IDs from param_2 using setting_get. If a setting is non-zero, it calls
 *   camera_settings_store_reset_setting_default for each associated dependent setting ID that is not
 *   -1. Finally, it calls delete_signal_semaphore.
 * @end */
/* WARNING: Instruction at (ram,0x104ba7f0) overlaps instruction at (ram,0x104ba7ee)
    */

uint32_t cpucom_cam_ctrl_apply_setting_deps(CpucomCamCtrl *self,void *param_2)

{
  bool bVar2;
  int iVar1;
  int iVar3;
  int iStack_10;
  
  bVar2 = async_listener_slot_attach((AsyncListenerSlot *)(int *)&self->lock,(char *)&self->vtable_04);
  if (bVar2) {
    iStack_10 = 1;
    iVar3 = 0;
    while( true ) {
      if ((*(int *)(iVar3 + 0x105b8de4/*ROM*/) != -1) &&
         (iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8de4/*ROM*/)), iVar1 != 0)) {
        if (*(int *)(iVar3 + 0x105b8de8/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8de8));
        }
        if (*(int *)(iVar3 + 0x105b8dec/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8dec));
        }
        if (*(int *)(iVar3 + 0x105b8df0/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8df0));
        }
        if (*(int *)(iVar3 + 0x105b8df4/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8df4));
        }
      }
      if ((*(int *)(iVar3 + 0x105b8df8/*ROM*/) != -1) &&
         (iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8df8/*ROM*/)), iVar1 != 0)) {
        if (*(int *)(iVar3 + 0x105b8dfc/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8dfc));
        }
        if (*(int *)(iVar3 + 0x105b8e00/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e00));
        }
        if (*(int *)(iVar3 + 0x105b8e04/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e04));
        }
        if (*(int *)(iVar3 + 0x105b8e08/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e08));
        }
      }
      if ((*(int *)(iVar3 + 0x105b8e0c/*ROM*/) != -1) &&
         (iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e0c/*ROM*/)), iVar1 != 0)) {
        if (*(int *)(iVar3 + 0x105b8e10/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e10));
        }
        if (*(int *)(iVar3 + 0x105b8e14/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e14));
        }
        if (*(int *)(iVar3 + 0x105b8e18/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e18));
        }
        if (*(int *)(iVar3 + 0x105b8e1c/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e1c));
        }
      }
      if ((*(int *)(iVar3 + 0x105b8e20/*ROM*/) != -1) &&
         (iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e20/*ROM*/)), iVar1 != 0)) {
        if (*(int *)(iVar3 + 0x105b8e24/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e24));
        }
        if (*(int *)(iVar3 + 0x105b8e28/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e28));
        }
        if (*(int *)(iVar3 + 0x105b8e2c/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e2c));
        }
        if (*(int *)(iVar3 + 0x105b8e30/*ROM*/) != -1) {
          camera_settings_store_reset_setting_default((CameraSettingsStore *)(uintptr_t)(param_2),*(uint *)(iVar3 + 0x105b8e30));
        }
      }
      iStack_10 = iStack_10 + -1;
      if (iStack_10 < 0) break;
      iVar3 = iVar3 + 0x50;
    }
    async_listener_slot_detach((AsyncListenerSlot *)(int *)&self->lock);
  }
  return 0;
}

/* @k10d write_exposure_settings_from_object @ 0x104ba806
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 223_menu_display_context (unit names are model-proposed)
 * purpose:
 *   Extracts five byte values from a temporary object and writes them to specific offsets
 *   in the settings block.
 * summary:
 *   Creates a temporary object (cls_105a6d8c) initialized from a field in param_1. It
 *   queries this object for a count (slot 0x2b) and five specific byte values (slots 0x31,
 *   0xf, 0x11, 0x12, 0x30). It writes these values to the settings block (param_2) at
 *   offsets calculated from base pointers in 0x105b906c-0x105b908c, adjusted by the count.
 *   If the count is less than 1, it writes a value from a different source (cls_105a8a1c)
 *   to offset 0x105b9064. The pattern of writing multiple byte settings suggests updating
 *   exposure or metering parameters.
 * @end */
void cpucom_cam_ctrl_write_exposure_settings(CpucomCamCtrl *self,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uStack_68;
  cls_105a6d8c acStack_64 [7];
  cls_105a8a1c acStack_48 [16];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_64));
  cpucom_status_get_pkt_b(self->status_ch,acStack_64);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_64), 0x2b);
  if (iVar1 < 1) {
    key_record_new((KeyRecord *)(uintptr_t)(acStack_48));
    iVar2 = 0;
    iVar3 = (int)(uintptr_t)screen_mgr_holder_get_instance();
    copy_four_byte_blocks_reversed(*(ScreenManager **)(iVar3 + 4), acStack_48);
    uVar4 = extract_status_bitfield((KeyRecord *)(uintptr_t)(acStack_48), 0x2f);
    setting_set((CameraSettingsStore *)(uintptr_t)(param_2),uRam105b9064,uVar4 & 0xff);
    key_record_delete((KeyRecord *)(uintptr_t)(acStack_48), 2);
  }
  else {
    iVar2 = (iVar1 + -1) * 0x80;
  }
  uStack_68 = (uint)(iVar1 >= 1);
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_64), 0x31);
  iVar1 = uStack_68 * 4;
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b906c/*ROM*/) + iVar2,uVar4 & 0xff);
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_64), 0xf);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b9074/*ROM*/) + iVar2,uVar4 & 0xff);
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_64), 0x11);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b907c/*ROM*/) + iVar2,uVar4 & 0xff);
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_64), 0x12);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b9084/*ROM*/) + iVar2,uVar4 & 0xff);
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_64), 0x30);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b908c/*ROM*/) + iVar2,uVar4 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_64), 2);
  return;
}

/* @k10d copy_settings_per_mode @ 0x104ba964
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 223_menu_display_context (unit names are model-proposed)
 * purpose:
 *   Copies camera settings from a source mode block to destination mode blocks based on a
 *   mode-specific mapping table.
 * summary:
 *   Iterates through a single mode (loop runs once) and uses a table of setting IDs to copy
 *   values from the current mode's settings to other modes. It calls setting_get to read
 *   source values and setting_set to write them to destination IDs, which are offset by
 *   0x80 per iteration. It also conditionally calls camera_settings_store_copy_bank_table_rows
 *   and camera_settings_store_get_table38_row_ptr for specific mode values.
 * @end */
void cpucom_cam_ctrl_copy_mode_settings(CpucomCamCtrl *self,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint8_t local_48 [4];
  int iStack_34;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  int iStack_c;
  
  piVar5 = (int *)local_48;
  iStack_20 = 0;
  iStack_34 = 0;
  iStack_1c = 0x135;
  iStack_18 = 0x136;
  iStack_14 = 0x137;
  iStack_10 = 0x15a;
  iStack_c = 0x138;
  do {
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),iStack_1c);
    iStack_24 = 2;
    iVar3 = 0;
    do {
      if (*(int *)(DAT_105b9094/*ROM*/ + iVar3) != iVar1) {
        iVar4 = *(int *)(DAT_105b9188/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b9098/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b918c/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b909c/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b9190/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90a0/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
      }
      if (*(int *)(DAT_105b90a4/*ROM*/ + iVar3) != iVar1) {
        iVar4 = *(int *)(DAT_105b9198/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90a8/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b919c/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90ac/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91a0/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90b0/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
      }
      if (*(int *)(DAT_105b90b4/*ROM*/ + iVar3) != iVar1) {
        iVar4 = *(int *)(DAT_105b91a8/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90b8/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91ac/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90bc/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91b0/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90c0/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
      }
      if (*(int *)(DAT_105b90c4/*ROM*/ + iVar3) != iVar1) {
        iVar4 = *(int *)(DAT_105b91b8/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90c8/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91bc/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90cc/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91c0/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90d0/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
      }
      if (*(int *)(DAT_105b90d4/*ROM*/ + iVar3) != iVar1) {
        iVar4 = *(int *)(DAT_105b91c8/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90d8/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91cc/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90dc/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
        iVar4 = *(int *)(DAT_105b91d0/*ROM*/ + iVar3);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(DAT_105b90e0/*ROM*/ + iVar3));
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iVar4 + iStack_34,uVar2);
      }
      iVar3 = iVar3 + 0x50;
      iStack_24 = iStack_24 + -1;
    } while (-1 < iStack_24);
    if (((iVar1 != 4) && (iVar1 != 5)) && (iVar1 != 6)) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0xe);
      setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iStack_18,uVar2);
    }
    if (iVar1 != 9) {
      if ((iVar1 != 10) && (iVar1 != 0xb)) {
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0xf);
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iStack_14,uVar2);
        uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x32);
        setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iStack_10,uVar2);
      }
      uVar2 = camera_settings_store_get_table38_row_ptr((CameraSettingsStore *)(uintptr_t)(param_2),0);
      *piVar5 = iStack_20;
      camera_settings_store_copy_bank_table_rows((CameraSettingsStore *)(uintptr_t)(param_2),0,uVar2,4,*piVar5);
    }
    if (iVar1 != 10) {
      uVar2 = camera_settings_store_get_table38_row_ptr((CameraSettingsStore *)(uintptr_t)(param_2),1);
      *piVar5 = iStack_20;
      camera_settings_store_copy_bank_table_rows((CameraSettingsStore *)(uintptr_t)(param_2),1,uVar2,4,*piVar5);
    }
    if (iVar1 != 0xb) {
      uVar2 = camera_settings_store_get_table38_row_ptr((CameraSettingsStore *)(uintptr_t)(param_2),2);
      *piVar5 = iStack_20;
      camera_settings_store_copy_bank_table_rows((CameraSettingsStore *)(uintptr_t)(param_2),2,uVar2,4,*piVar5);
    }
    if (((iVar1 != 0xc) && (iVar1 != 0xd)) && (iVar1 != 0xe)) {
      uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x10);
      setting_set((CameraSettingsStore *)(uintptr_t)(param_2),iStack_c,uVar2);
    }
    iStack_20 = iStack_20 + 1;
    iStack_34 = iStack_34 + 0x80;
    iStack_c = iStack_c + 0x80;
    iStack_10 = iStack_10 + 0x80;
    iStack_14 = iStack_14 + 0x80;
    iStack_18 = iStack_18 + 0x80;
    iStack_1c = iStack_1c + 0x80;
  } while (iStack_20 < 1);
  return;
}

/* @k10d clear_settings_if_flag_set @ 0x104bad7c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 223_menu_display_context (unit names are model-proposed)
 * purpose:
 *   Clears two settings (at indices 0x105b9074 and 0x105b9084) if setting 0x60 is non-zero.
 * summary:
 *   The function checks if setting 0x60 is non-zero via setting_get. If true, it reads two
 *   values from an array at param_3 and writes them to the settings block using
 *   setting_set. The specific meaning of setting 0x60 and the target settings is not
 *   determinable from the pseudocode alone.
 * @end */
void cpucom_cam_ctrl_clear_mode_settings(CpucomCamCtrl *self,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(param_2),0x60);
  if (iVar1 != 0) {
    setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(uint32_t *)(param_3 * 4 + 0x105b9074/*ROM*/),0);
    setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(uint32_t *)(param_3 * 4 + 0x105b9084/*ROM*/),0);
  }
  return;
}

/* @k10d clear_setting_flag_0x60 @ 0x104badc6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 223_menu_display_context (unit names are model-proposed)
 * purpose:
 *   Clears bit 0x60 of the settings block for the given setting index.
 * summary:
 *   Calls setting_set with param_2 as the setting index, 0x60 as the bit mask, and 0 as the
 *   value, clearing that specific bit in both the working and master settings copies. No
 *   other side effects are visible.
 * @end */
void cpucom_cam_ctrl_clear_flag_60(CpucomCamCtrl *self, int param_2, uint32_t param_x2)

{
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),0x60,0);
  return;
}

/* @k10d write_five_settings_from_object @ 0x104badda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 223_menu_display_context (unit names are model-proposed)
 * purpose:
 *   Reads five byte values from a temporary object and writes them to five distinct setting
 *   slots.
 * summary:
 *   Creates a temporary cls_105a6d8c object, initializes it with a value from param_1, and
 *   reads five specific byte fields (0x30, 0x31, 0xf, 0x11, 0x12) via virtual method slot
 *   2. It calculates an offset based on a count field (0x2b) and writes each byte to a
 *   corresponding setting slot using setting_set, with the base addresses for the slots
 *   stored in globals at 0x105b908c, 0x105b906c, 0x105b9074, 0x105b907c, and 0x105b9084.
 *   The temporary object is deleted at the end.
 * @end */
void cpucom_cam_ctrl_write_five_settings(CpucomCamCtrl *self,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b(self->status_ch,acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  if (iVar1 < 1) {
    iVar2 = 0;
  }
  else {
    iVar2 = (iVar1 + -1) * 0x80;
  }
  cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x30);
  iVar1 = (uint)(0 < iVar1) * 4;
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b908c/*ROM*/) + iVar2,uVar3 & 0xff);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x31);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b906c/*ROM*/) + iVar2,uVar3 & 0xff);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xf);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b9074/*ROM*/) + iVar2,uVar3 & 0xff);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x11);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b907c/*ROM*/) + iVar2,uVar3 & 0xff);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x12);
  setting_set((CameraSettingsStore *)(uintptr_t)(param_2),*(int *)(iVar1 + 0x105b9084/*ROM*/) + iVar2,uVar3 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return;
}

/* @k10d call_single_helper_with_two_args_104baeec @ 0x104baeec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 223_menu_display_context (unit names are model-proposed)
 * purpose:
 *   Forwards two arguments to a single callee and returns.
 * summary:
 *   The function takes two parameters and immediately calls
 *   call_helper_with_two_offsets_104b9984 with them, then returns. It performs no other
 *   operations, so it acts as a thin wrapper or trampoline around the callee. No camera-
 *   specific behavior is evident from this code alone.
 * @end */
void cpucom_cam_ctrl_apply_setting_deps_wrap(CpucomCamCtrl *self,void *param_2)

{
  cpucom_cam_ctrl_build_snapshot(self,param_2);
  return;
}

/* @k10d map_mode_params_to_index @ 0x104baefa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 223_menu_display_context (unit names are model-proposed)
 * @end */
uint32_t cpucom_cam_ctrl_mode_params_to_idx(CpucomCamCtrl *self,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  
  if (param_2 == 1) {
    uVar1 = 1;
  }
  else if (param_3 == 1) {
    uVar1 = 2;
  }
  else if (param_3 == 2) {
    uVar1 = 3;
  }
  else if (param_4 == 2) {
    uVar1 = 4;
  }
  else {
    uVar1 = 5;
    if (param_4 != 1) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d decode_mode_index_to_flags @ 0x104baf24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 223_menu_display_context (unit names are model-proposed)
 * @end */
uint32_t
cpucom_cam_ctrl_idx_to_mode_flags(CpucomCamCtrl *self,uint32_t param_2,uint8_t *param_3,uint8_t *param_4,
            uint8_t *param_5)

{
  *param_3 = 0;
  *param_4 = 0;
  *param_5 = 0;
  switch(param_2) {
  case 0:
    *param_3 = 0;
    break;
  case 1:
    *param_3 = 1;
    break;
  case 2:
    *param_4 = 1;
    break;
  case 3:
    *param_4 = 2;
    break;
  case 4:
    *param_5 = 2;
    break;
  case 5:
    *param_5 = 1;
  default:
    break;
  }
  return 1;
}

/* @k10d map_mode_flags_to_code @ 0x104baf66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 223_menu_display_context (unit names are model-proposed)
 * @end */
uint32_t cpucom_cam_ctrl_mode_flags_to_code(CpucomCamCtrl *self,int param_2,int param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = 1;
  }
  else if (param_2 == 1) {
    uVar1 = 4;
    if (param_3 != 0) {
      uVar1 = 8;
    }
  }
  else if ((param_2 == 2) && (uVar1 = 5, param_3 != 0)) {
    uVar1 = 9;
  }
  return uVar1;
}

/* @k10d check_mode_setting_conflict @ 0x104baf92
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of setting dependencies to determine if the current mode
 *   configuration is valid.
 * summary:
 *   The function reads a primary setting value (param_1) from the working copy using
 *   setting_get. It then loops through four entries in a static table (starting at
 *   0x105b8e84), comparing the primary value against expected values stored in the table.
 *   For each match, it checks secondary settings (offsets in the table) to see if they are
 *   set to specific values (1 or 7). If a conflict is found (e.g., a required setting is
 *   not 1 or 7), it sets a flag (uStack_20) to 1. The function returns 1 if any conflict is
 *   detected, otherwise 0. The logic suggests it is validating that certain camera settings
 *   are compatible with the current mode or state.
 * @end */
/* WARNING: Instruction at (ram,0x104bb170) overlaps instruction at (ram,0x104bb16e)
    */

uint32_t cpucom_cam_ctrl_check_mode_conflict(CpucomCamCtrl *self,void *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uStack_20;
  int iStack_c;
  
  if (param_3 < 1) {
    iVar4 = 0;
    iVar3 = 0xd;
  }
  else {
    iVar4 = (param_3 + -1) * 0x80;
    iVar3 = iVar4 + 0x135;
  }
  uStack_20 = 0;
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),iVar3);
  iStack_c = 4;
  iVar3 = (uint)(0 < param_3) * 0xf0;
  do {
    if (*(int *)(DAT_105b8e84/*ROM*/ + iVar3) == iVar1) {
      if (*(int *)(DAT_105b8e88/*ROM*/ + iVar3) == -1) {
        iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e8c/*ROM*/) + iVar4);
        if ((iVar2 != 7) ||
           (iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(DAT_105b8e90/*ROM*/ + iVar3) + iVar4), iVar2 != 7))
        {
          uStack_20 = 1;
        }
      }
      else {
        iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(DAT_105b8e88/*ROM*/ + iVar3) + iVar4);
        if ((iVar2 == 1) &&
           ((iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e8c/*ROM*/) + iVar4), iVar2 != 7 ||
            (iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(DAT_105b8e90/*ROM*/ + iVar3) + iVar4), iVar2 != 7)
            ))) {
          uStack_20 = 1;
        }
      }
    }
    if (*(int *)(iVar3 + 0x105b8e94/*ROM*/) == iVar1) {
      if (*(int *)(iVar3 + 0x105b8e98/*ROM*/) == -1) {
        iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e9c/*ROM*/) + iVar4);
        if ((iVar2 != 7) ||
           (iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8ea0/*ROM*/) + iVar4), iVar2 != 7)) {
          uStack_20 = 1;
        }
      }
      else {
        iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e98/*ROM*/) + iVar4);
        if ((iVar2 == 1) &&
           ((iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8e9c/*ROM*/) + iVar4), iVar2 != 7 ||
            (iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8ea0/*ROM*/) + iVar4), iVar2 != 7))))
        {
          uStack_20 = 1;
        }
      }
    }
    if (*(int *)(iVar3 + 0x105b8ea4/*ROM*/) == iVar1) {
      if (*(int *)(iVar3 + 0x105b8ea8/*ROM*/) == -1) {
        iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8eac/*ROM*/) + iVar4);
        if ((iVar2 != 7) ||
           (iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8eb0/*ROM*/) + iVar4), iVar2 != 7)) {
          uStack_20 = 1;
        }
      }
      else {
        iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8ea8/*ROM*/) + iVar4);
        if ((iVar2 == 1) &&
           ((iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8eac/*ROM*/) + iVar4), iVar2 != 7 ||
            (iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)param_2),*(int *)(iVar3 + 0x105b8eb0/*ROM*/) + iVar4), iVar2 != 7))))
        {
          uStack_20 = 1;
        }
      }
    }
    iVar3 = iVar3 + 0x30;
    iStack_c = iStack_c + -1;
  } while (-1 < iStack_c);
  return uStack_20;
}

/* @k10d read_byte_from_table_104bb17c @ 0x104bb17c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_cam_ctrl_read_mode_table(CpucomCamCtrl *self,int param_2,uint8_t *param_3)

{
  uint8_t *puVar1;
  
  puVar1 = &self->mode_pairs[param_2][0];
  *param_3 = puVar1[1];
  return *puVar1;
}
