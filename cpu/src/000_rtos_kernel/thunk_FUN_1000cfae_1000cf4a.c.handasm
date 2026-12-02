/* @k10d thunk_FUN_1000cfae_1000cf4a @ 0x1000cf4a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed prepare_task_context_switch)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Constructs the task context frame on the stack and updates task state flags before
 *   invoking the kernel dispatcher.
 * summary:
 *   The function checks a global flag and task state, then manipulates the stack pointer
 *   (in_r15) to shift context frame values and set up a return address. It clears specific
 *   task state bits (0x31, 0x32, 0x33) if present and calls lens_fw_update_stub_1053708a,
 *   which is likely a dispatcher or no-op stub in this context. The behavior matches the
 *   standard µITRON/REALOS context switch preparation pattern seen in neighboring
 *   functions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_1000cfae_1000cf4a(void)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  uintptr_t sp;
  uint32_t caller_retaddr;
  uint in_stack_00000004;
  code *pcStack_8;
  uint uStack_4;
  
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') &&
     (*(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    uStack_4 = in_stack_00000004 & 0xffffffef;
    sp = (void *)&pcStack_8;
    pcStack_8 = rtos_context_switch;
  }
  *DAT_10011c5c/*ROM*/ = 0;
  uVar3 = *(uint32_t *)((int)sp + 0x14);
  *(uint32_t *)((int)sp + 0x14) = *(uint32_t *)((int)sp + 0x10);
  *(uint32_t *)((int)sp + 0x10) = *(uint32_t *)((int)sp + 0xc);
  *(uint32_t *)((int)sp + 0xc) = *(uint32_t *)((int)sp + 8);
  *(uint32_t *)((int)sp + 8) = *(uint32_t *)((int)sp + 4);
  piVar2 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar1 = *piVar2;
  if (((iVar1 == -0x33) || (iVar1 == -0x31)) || (iVar1 == -0x32)) {
    *piVar2 = 0;
  }
  *(uint32_t *)((int)sp + 0x14) = caller_retaddr;
  *(uint32_t *)((int)sp + 0x10) = uVar3;
  lens_fw_update_stub_1053708a();
  return;
}
