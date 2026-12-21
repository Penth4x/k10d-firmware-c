/* @k10d release_object_and_signal_semaphore @ 0x104300bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_semaphore.h"

void release_object_and_signal_semaphore(cls_1059efac *param_1,int param_2)

{
  process_mode_transition_event_1042f7f0((int)(param_1)/* B-3: stock r4 = param_1 */,(int *)(uint32_t)param_2);
  if (param_2 != 0) {
    *(uint32_t *)(param_2 + 0x24) = 0x1059ef9c/*ROM*/;
    if (param_2 != 0) {
      *(uint32_t *)(param_2 + 0x10) = 0x1059ef9c/*ROM*/;
    }
    heap_free((void *)(param_2));
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((void *)&param_1->field_0x20));
  return;
}
