/* @k10d FUN_000e1dda @ 0x000e1dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000e1dda(void)

{
  uint32_t frm_fffc[16];   /* stock frame slot near fp-0x4 (Ghidra: stack0xfffffffc), reached only through the pointer below */
  uintptr_t sp;
  uint8_t *puVar1;
  
  puVar1 = ((uint8_t *)frm_fffc + 32);
  set_ram_flags_and_counters();
  write_masked_field_and_call_two_routines(0x17,0xf0);
  if (DAT_0003c122 != '\0') {
    FUN_000e1798();
  }
  *(uint32_t *)(puVar1 + -4) = _DAT_0003c014;
  return;
}
