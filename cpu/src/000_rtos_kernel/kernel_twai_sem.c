/* @k10d kernel_twai_sem @ 0x100113dc
 * name: verified (structural evidence: d313: disassembly (sem table 0x10011d14, count==0 && tmo==-1 -> TCB +0x34 = -1, wait queue); runtime TCB state 2)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   uITRON twai_sem service: E_CTX/E_ID/E_NOEXS checks, take a unit if available, else
 *   queue the task with the timeout.
 * summary:
 *   VERIFIED: d313: disassembly (sem table 0x10011d14, count==0 && tmo==-1 -> TCB +0x34 =
 *   -1, wait queue); runtime TCB state 2
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t kernel_twai_sem(int sem_id, int timeout_ticks)
{
  int sem_entry_base;
  uint32_t result;

  if (rtos_can_dispatch() != 0) {
    return E_CTX;
  }
  if (sem_id < 1 || (short)DAT_10011d48/*ROM*/ < sem_id) {
    return E_ID;
  }
  if (timeout_ticks < -1) {
    return E_PAR;
  }

  /* sem_entry_base = sem_table_base + sem_id * 10 (10-byte stride per entry) */
  sem_entry_base = DAT_10011d14/*ROM*/ + (short)sem_id * 10;

  /* field at offset -10: entry state; -2 means semaphore not yet created */
  if (*(short *)(sem_entry_base - 10) == -2) {
    return E_NOEXS;
  }

  /* field at offset -4: available-unit count */
  if (*(short *)(sem_entry_base - 4) == 0) {
    /* No units available: queue the task */
    if (timeout_ticks == -1) {
      /* Infinite wait: mark TCB wait-queue slot (offset 0x34) as blocked */
      *(uint32_t *)(_DAT_6a003758 * 0x44 + 0x6a001c1c) = 0xffffffff;
    }
    else if (timeout_ticks == 0) {
      return E_TMOUT;
    }
    else {
      subtract_timeout_from_queue(timeout_ticks);
    }
    release_twai_sem_unit((short)sem_id);
    return 0;
  }

  /* Units available: decrement count and take one */
  *(short *)(sem_entry_base - 4) = *(short *)(sem_entry_base - 4) - 1;
  return 0;
}
