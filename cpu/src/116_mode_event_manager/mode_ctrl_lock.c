/* @k10d mode_ctrl_lock @ 0x104314a2
 * name: verified (structural evidence: d313: twai_sem_obj(obj+0x74, -1); startup task 0x104320bc holds it for its whole sequence, screen-manager sink update 0x1043068c blocks on it)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Take the mode controller's lock (semaphore at obj+0x74, wait forever).
 * summary:
 *   VERIFIED: d313: twai_sem_obj(obj+0x74, -1); startup task 0x104320bc holds it for its
 *   whole sequence, screen-manager sink update 0x1043068c blocks on it
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_semaphore.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t mode_ctrl_lock(cls_1059f088 *mode_ctrl, int block)
{
  uint32_t timeout;

  timeout = _DAT_105a2bf0/*ROM*/;
  if (block != 0) {
    timeout = _DAT_105a2bf4/*ROM*/;
  }
  return rtos_semaphore_wait_timed((RtosSemaphore *)(void *)&mode_ctrl->field_0x74, timeout);
}
