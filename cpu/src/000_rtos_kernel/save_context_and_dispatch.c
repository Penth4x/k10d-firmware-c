/* @k10d save_context_and_dispatch @ 0x1000cfa8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Control flow encountered unimplemented instructions */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void save_context_and_dispatch(void)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  uint32_t uVar4;
  uintptr_t sp;
  uint8_t *puVar5;
  code *in_stack_00000000;
  uint in_stack_00000004;
  uint in_stack_0000000c;
  
  uVar1 = in_stack_00000004;
  if (DAT_6a003aa8 == '\0') {
                    /* WARNING: Unimplemented instruction - Truncating control flow here */
    halt_unimplemented();
  }
  puVar5 = &stack0x00000008;
  if ((*(char *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c0a) == '\0') &&
     (puVar5 = &stack0x00000008, *(int *)((uint)_DAT_6a003758 * 0x44 + 0x6a001c24) != 0)) {
    in_stack_00000004 = in_stack_0000000c & 0xffffffef;
    in_stack_00000000 = rtos_context_switch;
    puVar5 = (uint8_t *)sp;
  }
  *DAT_10011c5c/*ROM*/ = 0;
  uVar4 = *(uint32_t *)(puVar5 + 0x14);
  *(uint32_t *)(puVar5 + 0x14) = *(uint32_t *)(puVar5 + 0x10);
  *(uint32_t *)(puVar5 + 0x10) = *(uint32_t *)(puVar5 + 0xc);
  *(uint32_t *)(puVar5 + 0xc) = *(uint32_t *)(puVar5 + 8);
  *(uint32_t *)(puVar5 + 8) = *(uint32_t *)(puVar5 + 4);
  piVar3 = (int *)((uint)_DAT_6a003758 * 4 + 0x6a003778);
  iVar2 = *piVar3;
  if (((iVar2 == -0x33) || (iVar2 == -0x31)) || (iVar2 == -0x32)) {
    *piVar3 = 0;
  }
  *(uint *)(puVar5 + 0x14) = uVar1;
  *(uint32_t *)(puVar5 + 0x10) = uVar4;
  lens_fw_update_stub_1053708a();
  return;
}
