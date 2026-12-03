/* @k10d rtos_sched_start_gate @ 0x1000d208
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed rtos_ext_tsk_entry)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Kernel extension task entry that gates on a dispatch condition and either reschedules
 *   or loops calling a registered callback.
 * summary:
 *   Calls rtos_can_dispatch as a gate; if it returns 1, saves registers to the stack and
 *   iterates over a table of function pointers (PTR_DAT_10011cb8) calling each with a fixed
 *   argument, then enters an infinite loop. If the gate fails, it calls mask_26bit, sets a
 *   flag in bRam6a003aa6, writes 0x8000 to _DAT_6a003aa4, and calls reschedule_raise_dicr
 *   to reschedule. The prior notes identify this as the ext_tsk routine in the RTOS kernel
 *   module.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rtos_sched_start_gate(void)

{
  int dispatch_result;
  uint32_t saved_r8;
  int table_offset;
  uint32_t saved_r9;
  uint32_t saved_r10;
  uint32_t saved_r11;
  uintptr_t sp_base;
  uint8_t *sp_ptr;
  uint32_t saved_pc;
  short pending_count;

  sp_ptr = &stack0xfffffff8;
  saved_pc = 0x1000d214/*ROM*/;
  dispatch_result = rtos_can_dispatch();
  if (dispatch_result != 1) {
    mask_26bit((uint)_DAT_6a003758);
    if (pending_count != 0) {
      bRam6a003aa6 = bRam6a003aa6 | 0x80;
    }
    _DAT_6a003aa4 = 0x8000;
    reschedule_raise_dicr();
    return;
  }
  *(uint32_t *)(sp_ptr + -4) = saved_pc;
  *(uint32_t *)(sp_ptr + -8) = saved_r11;
  *(uint32_t *)(sp_ptr + -0xc) = saved_r10;
  *(uint32_t *)(sp_ptr + -0x10) = saved_r9;
  *(uint32_t *)(sp_ptr + -0x14) = saved_r8;
  dispatch_result = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    table_offset = 0;
    do {
      (((vtbl_entry*)((char*)PTR_DAT_10011cb8 + table_offset))[1].fn)(1,0,0,*(uint32_t *)((char*)PTR_DAT_10011cb8 + 4));
      dispatch_result = dispatch_result + 1;
      table_offset = table_offset + 0xc;
    } while (dispatch_result < DAT_10011d18/*ROM*/);
  }
  __halt();
}
