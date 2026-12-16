/* @k10d task_exit_stub @ 0x1000d4be
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed task_termination_handler)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Invokes a cleanup callback for each registered item and then enters an infinite loop to
 *   terminate the task.
 * summary:
 *   Calls rtos_sched_start_gate, then iterates through a table at PTR_DAT_10011cb8 up to
 *   the count in DAT_10011d18, calling a virtual-like function pointer for each entry.
 *   Finally, it enters an infinite loop, consistent with a task termination handler in a
 *   µITRON/REALOS kernel context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"

void task_exit_stub(void)
{
  int entry_index;
  int table_offset;
  
  __trap_rtos_sched_start_gate();
  entry_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    table_offset = 0;
    do {
      uint32_t *table_base = (uint32_t *)PTR_DAT_10011cb8;
      ((vtbl_entry *)((char *)table_base + table_offset))[1].fn(1, 0, 0, table_base[1]);
      entry_index = entry_index + 1;
      table_offset = table_offset + 0xc;
    } while (entry_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}
