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
#include "osd_event_mgr.h"
#include "ui_screen_base.h"

void wait_for_flag_then_toggle_state(int param_1)

{
  int iVar1;
  bool bVar2;
  int aiStack_20 [5];
  int iStack_c;
  int i;
  int iVar3;

  iStack_c = 0;
  aiStack_20[0] = 0;
  aiStack_20[1] = 0;
  aiStack_20[2] = 0;
  aiStack_20[3] = 0;
  aiStack_20[4] = 0;
  i = 0;
  call_kernel_with_short_id((uint32_t *)(param_1 + 0x24));
  iVar1 = call_kernel_with_offset_arg(param_1 + 4,&iStack_c);
  if (iVar1 != 0) {
    do {
      if (iStack_c != 0) {
        bVar2 = ui_screen_test_flag((UiRequestMsg *)(uintptr_t)iStack_c,1);
        if (bVar2) {
          osd_event_entry_destroy((int *)(iStack_c),3);
        }
        else {
          aiStack_20[i] = iStack_c;
          i = i + 1;
        }
      }
      iVar1 = call_kernel_with_offset_arg(param_1 + 4,&iStack_c);
    } while (iVar1 != 0);
  }
  i = 0;
  while (1) {
    iVar3 = aiStack_20[i];
    if (iVar3 == 0) break;
    reg_framework_send(param_1 + 4,(void *)(uint32_t)aiStack_20[i],2);
    i = i + 1;
  }
  check_kernel_call_success_10459d88((uint32_t *)(param_1 + 0x24));
  return;
}