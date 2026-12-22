#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "media_drive_client.h"
#include "fat_drive_desc.h"
#include "media_root_mgr.h"
#include "imaging_ctx_ops.h"

/* @k10d media_drive_client_new @ 0x10498616
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b55bc; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b55bc (vtable 0x105b55bc, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b55bc; returns param_1
 * @end */

MediaDriveClient *media_drive_client_new(MediaDriveClient *param_1,uint32_t param_2)

{
  if ((param_1 != (MediaDriveClient *)0x0) ||
     (param_1 = (MediaDriveClient *)heap_alloc((void *)0x20), param_1 != (MediaDriveClient *)0x0)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)param_1));
    param_1->vtable = 0x105b55bc/*ROM*/;
    param_1->drive_id = param_2;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(&param_1->evt_flag)));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(&param_1->cmd_sem)));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(&param_1->io_sem)));
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->evt_flag), 0);
    rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->cmd_sem)), 1, 1);
    rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)), 1, 1);
  }
  return param_1;
}


/* @k10d media_drive_client_delete @ 0x104986a2
 * name: verified (structural evidence: stores vtable 0x105b55bc to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b55bc (vtable 0x105b55bc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b55bc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void media_drive_client_delete(MediaDriveClient *param_1,uint param_2)

{
  if (param_1 != (MediaDriveClient *)0x0) {
    param_1->vtable = (uintptr_t)((void *)0x105b55bc/*ROM*/);
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->io_sem, 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->cmd_sem, 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->evt_flag), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}


/* @k10d media_drive_client_signal_event @ 0x10498702
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 8 of the object and signals a semaphore at offset 0x10 for
 *   specific event codes.
 * summary:
 *   Dispatches on param_2 (four distinct event codes) and raises a DIFFERENT event-flag
 *   bit for each. The decompiler had MERGED 0x10032/0x10033 (and 0x10036/0x1000f) into
 *   two branches and kept only one arm's constant, so 0x10032 wrongly raised bit 0x2
 *   (should be 0x1) and 0x10036 wrongly raised 0x10 (should be 0x4). Recovered from the
 *   original disasm (0x10498702): BEQ cascade on 0x10032/0x10033/0x10036/0x1000f ->
 *   set_flg_obj patterns 0x1/0x2/0x4/(*param_3?0x10:0x8); 0x10032 & 0x10033 also sig_sem.
 *   param_3 (r6) is a dropped pointer arg, dereferenced only on 0x1000f. This is the
 *   first divergence in the boot signal cascade: the 0x34 flag waiter waits for bit 0x1,
 *   so the bit-0x2 misfire left it asleep and deadlocked the menu bring-up (black screen).
 * @end */

uint32_t media_drive_client_signal_event(MediaDriveClient *param_1,int param_2,int *param_3)

{
  if (param_2 == 0x10032) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&((uint32_t *)&(param_1->evt_flag))[0]), 0x1);
    rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->cmd_sem)));
  }
  else if (param_2 == 0x10033) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&((uint32_t *)&(param_1->evt_flag))[0]), 0x2);
    rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->cmd_sem)));
  }
  else if (param_2 == 0x10036) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&((uint32_t *)&(param_1->evt_flag))[0]), 0x4);
  }
  else if (param_2 == 0x1000f) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&((uint32_t *)&(param_1->evt_flag))[0]), (*param_3 != 0) ? 0x10 : 0x8);
  }
  return 0;
}


/* @k10d media_drive_client_send_cmd @ 0x10498776
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Routes a 6-case command to two helper functions, optionally chaining a second call
 *   based on the first result.
 * summary:
 *   The function switches on param_2 (values 1-6) and calls media_drive_client_handle_event
 *   or media_drive_client_set_twai_flag with param_1 and a 0/1 flag. For cases 3 and 4, it calls
 *   media_drive_client_handle_event first and only calls media_drive_client_set_twai_flag if the
 *   first call returns non-zero. The return value is propagated from the last helper
 *   called. The specific subsystem (e.g., shutter, mirror, SR) is not identifiable from the
 *   pseudocode or unnamed callees.
 * @end */

int media_drive_client_send_cmd(MediaDriveClient *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = 0;
  switch(param_2) {
  case 1:
    iVar1 = media_drive_client_handle_event(param_1,1);
    break;
  case 2:
    iVar1 = media_drive_client_handle_event(param_1,0);
    break;
  case 3:
    iVar1 = media_drive_client_handle_event(param_1,1);
    if (iVar1 != 0) {
      media_drive_client_set_twai_flag(param_1,1);
    }
    break;
  case 4:
    iVar1 = media_drive_client_handle_event(param_1,0);
    if (iVar1 != 0) {
      media_drive_client_set_twai_flag(param_1,0);
    }
    break;
  case 5:
    iVar1 = media_drive_client_set_twai_flag(param_1,1);
    break;
  case 6:
    iVar1 = media_drive_client_set_twai_flag(param_1,0);
  default:
    break;
  }
  return iVar1;
}


/* @k10d media_drive_client_wait_dispatch @ 0x104987ea
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 201_settings_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Waits on a semaphore, retrieves an event object, invokes a virtual handler, and signals
 *   completion.
 * summary:
 *   The function blocks on a semaphore at param_1+0x18, initializes a local buffer, and
 *   fetches a pointer via media_root_mgr_get_instance. It performs a virtual call on the
 *   retrieved object, passing param_1 and the local buffer, then signals a flag and the
 *   semaphore. The return value is 1 or 2 based on the first byte of the local buffer.
 * @end */

uint32_t media_drive_client_wait_dispatch(MediaDriveClient *param_1)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  char acStack_e [6];
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)), (int)(_DAT_105a2bf0/*ROM*/));
  fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(acStack_e));
  iVar1 = media_root_mgr_get_instance();
  piVar2 = *(int **)(iVar1 + 4);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 4);
  iVar1 = *piVar2;
  (((vtbl_entry*)(iVar1))[19].fn)
            ((int)piVar2 + (int)((vtbl_entry*)(iVar1))[19].adj,param_1,param_1->drive_id,
             acStack_e);
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 4, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  uVar3 = 1;
  if (acStack_e[0] == '\0') {
    uVar3 = 2;
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)));
  fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(acStack_e), 2);
  return uVar3;
}


/* @k10d media_drive_client_dispatch_event @ 0x1049888c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 201_settings_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a semaphore, retrieves an object pointer, invokes a virtual method on it, and
 *   signals completion.
 * summary:
 *   The function synchronizes using twai_sem_obj and sig_sem_obj on a semaphore at offset
 *   0x18. It calls media_root_mgr_get_instance to get a base pointer, dereferences offset 4
 *   to get an object, and performs a virtual call to slot 0x9c/8 (slot 19) passing the
 *   object, param_1, and a value from param_1+4. It also calls eventflag_clr_flg and
 *   twai_flg_obj to manage flags.
 * @end */

uint8_t media_drive_client_dispatch_event(MediaDriveClient *param_1)

{
  int iVar1;
  int *piVar2;
  uint8_t auStack_e[2];
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)), (int)(_DAT_105a2bf0/*ROM*/));
  fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(&auStack_e[0]));
  iVar1 = media_root_mgr_get_instance();
  piVar2 = *(int **)(iVar1 + 4);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 4);
  iVar1 = *piVar2;
  (((vtbl_entry*)(iVar1))[19].fn)
            ((int)piVar2 + (int)((vtbl_entry*)(iVar1))[19].adj,param_1,param_1->drive_id,
             &auStack_e[0]);
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 4, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)));
  fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(&auStack_e[0]), 2);
  return auStack_e[1];
}


/* @k10d media_drive_client_call_locked @ 0x10498926
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 201_settings_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a semaphore, calls a virtual method on an object retrieved from a global, and
 *   releases the semaphore.
 * summary:
 *   The function locks a semaphore at param_1+0x18, initializes a local buffer via
 *   alloc_and_init_small_object, and retrieves an object pointer from a global structure
 *   (media_root_mgr_get_instance). It then invokes a virtual method (slot at offset 0xd4)
 *   on that object, passing param_1 and a local buffer. After the call, it checks a flag in
 *   the local buffer; if set, it calls combine_two_helper_results. Finally, it signals the
 *   semaphore and cleans up the local buffer via destroy_and_maybe_free_object.
 * @end */

uint32_t media_drive_client_call_locked(MediaDriveClient *param_1, uint32_t param_x1, uint32_t param_x2)

{
  int iVar1;
  uint32_t uVar2;
  int *piVar3;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_20[20];
    uint uStack_c;
  } frame_;
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)), (int)(_DAT_105a2bf0/*ROM*/));
  frame_.uStack_c = 0;
  alloc_and_init_small_object(frame_.auStack_20);
  iVar1 = media_root_mgr_get_instance();
  piVar3 = *(int **)(iVar1 + 4);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 0x18);
  iVar1 = *piVar3;
  (((vtbl_entry*)(iVar1))[26].fn)
            ((int)piVar3 + (int)((vtbl_entry*)(iVar1))[26].adj,param_1,param_1->drive_id,
             frame_.auStack_20);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 0x18, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
  if ((frame_.uStack_c & 8) == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = combine_two_helper_results(frame_.auStack_20,param_x1,param_x2);
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)));
  destroy_and_maybe_free_object(frame_.auStack_20,2);
  return uVar2;
}


/* @k10d media_drive_client_query_locked @ 0x104989e6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 201_settings_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Locks a semaphore, calls a virtual method on an object, and returns a status byte if a
 *   flag is set.
 * summary:
 *   The function acquires a semaphore at param_1+0x18, initializes output pointers, and
 *   retrieves an object pointer via media_root_mgr_get_instance. It then invokes a virtual
 *   method (slot at offset 0xd4) on that object, passing param_1 and a stack buffer.
 *   Finally, it releases the semaphore and returns a byte from the stack buffer if a
 *   specific flag (bit 3) is set in uStack_c.
 * @end */

char media_drive_client_query_locked(MediaDriveClient *param_1,uint32_t *param_2,uint32_t *param_3,uint32_t *param_4)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    char cStack_14;
  
  uint8_t tail_[7];
} _cfg_20;
  int iVar1;
  int *piVar2;
  char cVar3;
  uint uStack_c;
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)), (int)(_DAT_105a2bf0/*ROM*/));
  uStack_c = 0;
  *param_2 = 0;
  *param_3 = 0;
  *param_4 = 0;
  alloc_and_init_small_object(&_cfg_20.uStack_20);
  iVar1 = media_root_mgr_get_instance();
  piVar2 = *(int **)(iVar1 + 4);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 0x18);
  iVar1 = *piVar2;
  (((vtbl_entry*)(iVar1))[26].fn)
            ((int)piVar2 + (int)((vtbl_entry*)(iVar1))[26].adj,param_1,param_1->drive_id,
             &_cfg_20.uStack_20);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(&param_1->evt_flag)), 0x18, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  cVar3 = '\0';
  if (((uStack_c & 8) != 0) && (cVar3 = _cfg_20.cStack_14, _cfg_20.cStack_14 != '\0')) {
    *param_2 = _cfg_20.uStack_20;
    *param_3 = _cfg_20.uStack_1c;
    *param_4 = _cfg_20.uStack_18;
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->io_sem)));
  destroy_and_maybe_free_object(&_cfg_20.uStack_20,2);
  return cVar3;
}


/* @k10d media_drive_client_handle_event @ 0x10498ac6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 201_settings_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Signals a semaphore and invokes a virtual method on an object retrieved from a global
 *   context, branching on a mode parameter.
 * summary:
 *   The function first calls twai_sem_obj on a semaphore at offset 0x10 of param_1. It then
 *   retrieves an object pointer via media_root_mgr_get_instance and calls eventflag_clr_flg
 *   with a mode value (2 if param_2 is 0, else 1). Finally, it performs a virtual call on
 *   the retrieved object, selecting slot 10 (offset 0x8c) or slot 9 (offset 0x84) based on
 *   the same condition, passing param_1 and a value from param_1+4 as arguments. The
 *   specific subsystem role is unclear without more context on the object type.
 * @end */

uint32_t media_drive_client_handle_event(MediaDriveClient *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(&param_1->cmd_sem)), (int)(_DAT_105a2bf0/*ROM*/));
  iVar1 = media_root_mgr_get_instance();
  piVar2 = *(int **)(iVar1 + 4);
  if (param_2 == 0) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&param_1->evt_flag), (uint)(2));
    (((vtbl_entry*)(*piVar2))[17].fn)
              ((int)((vtbl_entry*)(*piVar2))[17].adj + (int)piVar2,param_1,
               param_1->drive_id);
  }
  else {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&param_1->evt_flag), (uint)(1));
    (((vtbl_entry*)(*piVar2))[16].fn)
              ((int)((vtbl_entry*)(*piVar2))[16].adj + (int)piVar2,param_1,
               param_1->drive_id);
  }
  return 1;
}


/* @k10d media_drive_client_set_twai_flag @ 0x10498b42
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * @end */

uint32_t media_drive_client_set_twai_flag(MediaDriveClient *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 2;
  }
  else {
    uVar1 = 1;
  }
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&param_1->evt_flag), uVar1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  return 1;
}

