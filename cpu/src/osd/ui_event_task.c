/* ──────────────────────────────────────────────────────────────────────
 * ui_event_task.c — UiEventTask (cls_105b432c)
 * Unit 195: 4 functions consolidated from individual .c files.
 * Sorted by @k10d VA. Verbatim headers preserved.
 * ────────────────────────────────────────────────────────────────────── */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "structs.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_semaphore.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "ui_event_task.h"
#include "ui_screen_base.h"
#include "osd_event_mgr.h"
#include "console_uart.h"

/* @k10d ui_event_task_get_instance @ 0x10492ade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

uint32_t ui_event_task_get_instance(void)

{
  if (iRam80048f78 == 0) {
    iRam80048f78 = 1;
    ui_event_task_new((void *)0x80048f38/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800104dc/*SDRAM*/);
  }
  return 0x80048f38/*SDRAM*/;
}

/* @k10d ui_event_task_init_fields @ 0x10492b10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Initializes specific fields of a 0x40-byte object by calling helper functions to set
 *   values at offsets 4, 0x24, 0x2c, and 0x34.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls four helper functions to
 *   initialize or set values at specific offsets within the object. It calls
 *   rtos_task_alloc_and_create with offset 4, size 0x10, and other parameters, then calls
 *   forward_three_args_to_helper_10459d64 with offset 0x24, and
 *   forward_three_args_to_helper_10459edc twice with offsets 0x2c and 0x34. It returns 1
 *   upon completion. The specific roles of the helper functions are unknown, but the
 *   pattern suggests field initialization or configuration.
 * @end */

uint32_t ui_event_task_init_fields(UiEventTask *self)

{
  rtos_task_alloc_and_create((RtosTask *)self->task_base,0x10,0x1000,4);
  rtos_mutex_create_auto((RtosMutex *)(void *)self->evflag, 1, 0x1f);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)self->sem_a, 1, 1);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)self->sem_b, 1, 1);
  return 1;
}

/* @k10d ui_event_task_stub_true @ 0x10492b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

uint32_t ui_event_task_stub_true(void)

{
  return 1;
}

/* @k10d ui_event_task_stub_ret @ 0x10492b64
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 195_capture_event_handler (address-natural: after ui_event_task_stub_true 0x10492b60)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t ui_event_task_stub_ret(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d ui_event_task_set_active_byte @ 0x10492b66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * @end */

void ui_event_task_set_active_byte(UiEventTask *self)

{
  self->active_byte = 1;
  return;
}

/* @k10d ui_event_task_set_state_byte @ 0x10492b6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * @end */

void ui_event_task_set_state_byte(UiEventTask *self, uint8_t val)

{
  self->state_byte = val;
}

/* @k10d ui_event_task_read_state_byte @ 0x10492b76
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * @end */

uint8_t ui_event_task_read_state_byte(UiEventTask *self)

{
  return self->state_byte;
}

/* @k10d ui_event_task_clear_active_byte @ 0x10492b7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * @end */

void ui_event_task_clear_active_byte(UiEventTask *self)

{
  self->active_byte = 0;
  return;
}

/* @k10d ui_event_task_send_request @ 0x10492b84
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Reads a value from an object field at offset 4, guarded by a lock/unlock pair on offset
 *   0x24.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at param_1+0x24, likely
 *   acquiring a lock or preparing a state. It then checks if param_3 is 0, 1, or 2; if so,
 *   it calls rtos_msg_task_send on param_1+4 to retrieve a value. Finally, it calls
 *   check_kernel_call_success_10459d88 on param_1+0x24, likely releasing the lock, and
 *   returns the retrieved value (or 0 if the condition failed). The callers are UI-related
 *   functions (ui_post_input, ui_request_sync), suggesting this accesses UI state or
 *   configuration.
 * @end */

int ui_event_task_send_request(UiEventTask *self, int target, int mode)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->evflag));
  iVar1 = 0;
  /* stock: param_3 0/1/2 selects mode 2/1/3 (set in the branch delay slots) */
  if (((mode == 0) || (mode == 1)) || (mode == 2)) {
    iVar1 = rtos_msg_task_send((RtosMsgTask *)(int)(uintptr_t)((char *)self + 4), (void *)(uintptr_t)target,
                                mode == 0 ? 0x2 : mode == 1 ? 0x1 : 0x3);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->evflag));
  return iVar1;
}

/* @k10d ui_event_task_signal_or_wait @ 0x10492bdc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ui_event_task_signal_or_wait(UiEventTask *self, int wait)

{
  if (wait == 0) {
    rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_b));
  }
  else {
    rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_b), _DAT_105a2bf0/*ROM*/);
  }
  return;
}

/* @k10d ui_event_task_destroy_sem @ 0x10492c0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Destroys a TWAI semaphore object and then a signal semaphore object located at offset
 *   0x2c of a given structure.
 * summary:
 *   The function takes a pointer to a structure and calls twai_sem_obj on the member at
 *   offset 0x2c, passing a global DAT_105a2bf0 as a second argument. It then calls
 *   sig_sem_obj on the same member. This pattern is consistent with µITRON/REALOS kernel
 *   primitive cleanup or deletion routines.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ui_event_task_destroy_sem(UiEventTask *self)

{
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_a), _DAT_105a2bf0/*ROM*/);
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_a));
  return;
}

/* @k10d ui_event_task_process_event @ 0x10492c36
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Acquires semaphores, dispatches virtual calls on an object, and signals completion
 *   based on state flags.
 * summary:
 *   The function locks two semaphores at offsets 0x2c and 0x34 of the first parameter. It
 *   checks a flag at offset 0x21 and calls a helper (ui_event_task_poll_queue). If
 *   successful, it retrieves an object pointer from param_2, invokes virtual slots 2 and 3,
 *   and conditionally calls console_printf with specific constants. It updates a pointer at
 *   offset 0x3c and finally signals the semaphores.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ui_event_task_process_event(UiEventTask *self, int evt, int param_3, int param_4)

{
  int iVar1;
  int *piVar2;
  bool bVar3;
  void *pvVar4;
  int iVar5;
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_a), _DAT_105a2bf0/*ROM*/);
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_b), _DAT_105a2bf0/*ROM*/);
  if (self->active_byte != 0) {
    ui_event_task_poll_queue(self);
    if (1) {
    piVar2 = (int *)ui_screen_get_msg_code((UiRequestMsg *)(uintptr_t)evt);
    iVar1 = (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj);
    if (iVar1 != 0) {
      pvVar4 = (void *)0x2;
      bVar3 = ui_screen_test_flag((UiRequestMsg *)(uintptr_t)evt,2);
      if (bVar3) {
        if (self->field_0x3c != 0) {
          console_printf((void *)0x105b437c/*ROM*/,pvVar4,(void *)param_3,(void *)param_4);
        }
        iVar1 = ui_screen_get_msg_code((UiRequestMsg *)(uintptr_t)evt);
        self->field_0x3c = iVar1;
      }
      else {
        iVar1 = self->field_0x3c;
        /* B-10 cleanup: stock `cmp r4,r10` on the plain r4 return of 0x10491edc */
        iVar5 = ui_screen_get_msg_code((UiRequestMsg *)(uintptr_t)evt);
        if (iVar1 != iVar5) {
          console_printf((void *)0x105b439c/*ROM*/,(void *)iVar5,(void *)param_3,(void *)param_4);
        }
        bVar3 = ui_screen_test_flag((UiRequestMsg *)(uintptr_t)evt,0x10);
        if (bVar3) {
          self->field_0x3c = 0;
        }
      }
      piVar2 = (int *)ui_screen_get_msg_code((UiRequestMsg *)(uintptr_t)evt);
      (((vtbl_entry*)(*piVar2))[3].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[3].adj,0x60001,evt);
    }
  }
    }
  osd_event_entry_destroy((int *)evt,3);
  if (self->state_byte == 0) {
    ui_event_task_flush_pending(self);
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_b));
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_a));
  return;
}

/* @k10d ui_event_task_new @ 0x10492d58
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105b432c; returns param_1)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b432c (vtable 0x105b432c, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105b432c; returns param_1
 * @end */

uint32_t * ui_event_task_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x40), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 1)));
    *param_1 = 0x105b432c/*ROM*/;
    param_1[5] = 0x105b435c/*ROM*/;
    *(uint8_t *)(param_1 + 8) = 0;
    *(uint8_t *)((int)param_1 + 0x21) = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)((param_1 + 9))));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)((param_1 + 0xb))));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)((param_1 + 0xd))));
    param_1[0xf] = 0;
  }
  return param_1;
}

/* @k10d ui_event_task_delete @ 0x10492dd6
 * name: verified (structural evidence: stores vtable 0x105b432c to *this; heap_free(this) under (param_2 & 1))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b432c (vtable 0x105b432c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b432c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void ui_event_task_delete(cls_105b432c *param_1, uint param_2)

{
  if (param_1 != (cls_105b432c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b432c/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[4] = (uint32_t)((void *)0x105b435c/*ROM*/);
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->field_0x34, 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->field_0x2c, 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x24, 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d ui_event_task_poll_queue @ 0x10492e4e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Iterates through a linked list of items, checks each with a helper, and cleans up the
 *   list.
 * summary:
 *   The function initializes a local stack array, calls call_kernel_with_short_id on a sub-
 *   structure, then loops through items retrieved by rtos_msg_task_recv_poll. For each
 *   non-zero item, it calls ui_screen_test_flag with a size parameter (0x10) and sets
 *   a flag if the check passes. It then iterates through the local array calling
 *   rtos_msg_task_send to remove items, and finally calls
 *   check_kernel_call_success_10459d88. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */

void ui_event_task_poll_queue(UiEventTask *self)

{
  struct {   /* the stock frame: SP-0x19c .. SP+0x0, every local at its stock offset */
    int aiStack_19c[100];
    int iStack_c;
    uint8_t _pad_194[8];
  } _frm;
  uint8_t *puVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  int iVar5;
  uint8_t *puVar6;
  
  puVar1 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x194)) + 0x0);
  _frm.iStack_c = 0;
  iVar3 = 0x13;
  iVar2 = 0;
  do {
    *(uint32_t *)((int)_frm.aiStack_19c + iVar2) = 0;
    *(uint32_t *)((int)_frm.aiStack_19c + iVar2 + 4) = 0;
    *(uint32_t *)((int)_frm.aiStack_19c + iVar2 + 8) = 0;
    *(uint32_t *)((int)_frm.aiStack_19c + iVar2 + 0xc) = 0;
    *(uint32_t *)((int)_frm.aiStack_19c + iVar2 + 0x10) = 0;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 0x14;
  } while (-1 < iVar3);
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->evflag));
  iVar5 = (int)(uintptr_t)((char *)self + 4);
  iVar3 = rtos_msg_task_recv_poll((RtosMsgTask *)iVar5,&_frm.iStack_c);
  puVar6 = puVar1;
  iVar2 = _frm.iStack_c;
  while (_frm.iStack_c = iVar2, iVar3 != 0) {
    if (iVar2 != 0) {
      *(int *)(puVar6 + -0x194) = iVar2;
      bVar4 = ui_screen_test_flag((UiRequestMsg *)(uintptr_t)iVar2,0x10);
      puVar6 = puVar6 + 4;
      if (bVar4) {
      }
    }
    iVar3 = rtos_msg_task_recv_poll((RtosMsgTask *)iVar5,&_frm.iStack_c);
    iVar2 = _frm.iStack_c;
  }
  while (_frm.aiStack_19c[0] != 0) {
    rtos_msg_task_send((RtosMsgTask *)iVar5, (void *)_frm.aiStack_19c[0], 0x2);
    _frm.aiStack_19c[0] = *(int *)(puVar1 + -400);
    puVar1 = puVar1 + 4;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->evflag));
  return;
}

/* @k10d ui_event_task_flush_pending @ 0x10492f28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Polls a flag at offset 4 until it clears, then calls setup and teardown routines on
 *   offset 0x24.
 * summary:
 *   The function first calls call_kernel_with_short_id on the pointer at param_1 + 0x24. It
 *   then enters a loop calling rtos_msg_task_recv_poll on param_1 + 4 until the return
 *   value is zero. Finally, it calls check_kernel_call_success_10459d88 on the pointer at
 *   param_1 + 0x24. The specific roles of the callees and the data structure are unknown,
 *   but the pattern suggests a wait-for-completion or synchronization sequence bracketed by
 *   initialization and finalization calls.
 * @end */

void ui_event_task_flush_pending(UiEventTask *self)

{
  int iVar1;
  bool bVar2;
  int aiStack_20 [5];
  int iStack_c;
  int i;
  int iVar3;

  iStack_c = 0;
  aiStack_20[0] = 0;
  aiStack_20[1] = 0;
  aiStack_20[2] = 0;
  aiStack_20[3] = 0;
  aiStack_20[4] = 0;
  i = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->evflag));
  iVar1 = rtos_msg_task_recv_poll((RtosMsgTask *)(int)(uintptr_t)((char *)self + 4),&iStack_c);
  if (iVar1 != 0) {
    do {
      if (iStack_c != 0) {
        bVar2 = ui_screen_test_flag((UiRequestMsg *)(uintptr_t)iStack_c,1);
        if (bVar2) {
          osd_event_entry_destroy((int *)(iStack_c),3);
        }
        else {
          aiStack_20[i] = iStack_c;
          i = i + 1;
        }
      }
      iVar1 = rtos_msg_task_recv_poll((RtosMsgTask *)(int)(uintptr_t)((char *)self + 4),&iStack_c);
    } while (iVar1 != 0);
  }
  i = 0;
  while (1) {
    iVar3 = aiStack_20[i];
    if (iVar3 == 0) break;
    rtos_msg_task_send((RtosMsgTask *)(int)(uintptr_t)((char *)self + 4),(void *)(uint32_t)aiStack_20[i],2);
    i = i + 1;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)&self->evflag));
  return;
}
