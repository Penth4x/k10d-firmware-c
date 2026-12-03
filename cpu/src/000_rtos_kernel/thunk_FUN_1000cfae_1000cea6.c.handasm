/* @k10d thunk_FUN_1000cfae_1000cea6 @ 0x1000cea6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_kernel_event)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Constructs a kernel event stack frame and invokes the event handler dispatcher.
 * summary:
 *   This function prepares the stack for a kernel event by shifting stack slots and setting
 *   up a return address. It checks a task state pointer at 0x6a003778 and clears it if the
 *   state is in a specific range (-0x31 to -0x33). It then calls
 *   lens_fw_update_stub_1053708a, which is a no-op or placeholder, before returning.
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
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') && (*(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    uStack_4 = in_stack_00000004 & 0xffffffef;
    sp = (uintptr_t)((void *)&pcStack_8);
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
