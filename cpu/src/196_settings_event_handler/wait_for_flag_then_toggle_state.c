/* @k10d wait_for_flag_then_toggle_state @ 0x10492f28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Polls a flag at offset 4 until it clears, then calls setup and teardown routines on
 *   offset 0x24.
 * summary:
 *   The function first calls call_kernel_with_short_id on the pointer at param_1 + 0x24. It
 *   then enters a loop calling call_kernel_with_offset_arg on param_1 + 4 until the return
 *   value is zero. Finally, it calls check_kernel_call_success_10459d88 on the pointer at
 *   param_1 + 0x24. The specific roles of the callees and the data structure are unknown,
 *   but the pattern suggests a wait-for-completion or synchronization sequence bracketed by
 *   initialization and finalization calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Removing unreachable block (ram,0x10492faa) */
/* WARNING: Removing unreachable block (ram,0x10492fb4) */

void wait_for_flag_then_toggle_state(int param_1)

{
  uint32_t stk_frame[2];   /* frame slots Ghidra left untyped (stack0xfffffff8..) */
  int iVar1;
  bool bVar2;
  uint8_t *puVar3;
  uintptr_t sp;
  int aiStack_20 [5];
  int iStack_c;
  
  puVar3 = ((uint8_t *)aiStack_20 + 0x18);
  iStack_c = 0;
  call_kernel_with_short_id((uint32_t *)(param_1 + 0x24));
  iVar1 = call_kernel_with_offset_arg(param_1 + 4,&iStack_c);
  if (iVar1 != 0) {
    do {
      if (iStack_c != 0) {
        bVar2 = test_flag_bits_in_struct(iStack_c,1);
        if (bVar2) {
          destroy_virtual_object((int *)(iStack_c),3);
        }
        else {
          *(int *)(puVar3 + -0x18) = iStack_c;
          puVar3 = puVar3 + 4;
        }
      }
      iVar1 = call_kernel_with_offset_arg(param_1 + 4,&iStack_c);
    } while (iVar1 != 0);
  }
  check_kernel_call_success_10459d88((uint32_t *)(param_1 + 0x24));
  return;
}
