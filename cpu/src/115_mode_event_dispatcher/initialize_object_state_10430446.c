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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "rtos_task.h"
#include "rtos_alarm.h"
#include "rtos_mailbox.h"
#include "key_record.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"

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
