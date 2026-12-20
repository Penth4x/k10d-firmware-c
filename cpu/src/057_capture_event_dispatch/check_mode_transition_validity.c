/* @k10d check_mode_transition_validity @ 0x103c7356
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 057_capture_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Validates a requested state change by checking current mode, flags, and transition
 *   rules.
 * summary:
 *   The function first calls ui_screen_upsert_key_value twelve times with specific
 *   integer constants (0x29, 0, 3, 0x18, 0xc, 0x19, 9, 10, 0x11, 0x2c, 7, 0x1e, 0x1f) to
 *   likely reset or configure internal state bits. It then queries the current state via
 *   ui_screen_query_sem_state and compares it against the requested state in
 *   param_2. If they differ, it calls ui_screen_request_sync_pair_a to check
 *   transition validity, masking the result with flags from call_predicate_with_two_args
 *   and ui_screen_request_sync_pair_b. Finally, it checks a condition via
 *   ui_screen_set_active_byte and returns a boolean indicating if the transition is
 *   permitted.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

bool check_mode_transition_validity(uint32_t *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  void *pvVar4;
  
  ui_screen_upsert_key_value((void *)*param_1,0x29,1);
  ui_screen_upsert_key_value((void *)*param_1,0,1);
  ui_screen_upsert_key_value((void *)*param_1,3,1);
  ui_screen_upsert_key_value((void *)*param_1,0x18,1);
  ui_screen_upsert_key_value((void *)*param_1,0xc,1);
  ui_screen_upsert_key_value((void *)*param_1,0x19,1);
  ui_screen_upsert_key_value((void *)*param_1,9,1);
  ui_screen_upsert_key_value((void *)*param_1,10,1);
  ui_screen_upsert_key_value((void *)*param_1,0x11,1);
  ui_screen_upsert_key_value((void *)*param_1,0x2c,1);
  ui_screen_upsert_key_value((void *)*param_1,7,1);
  ui_screen_upsert_key_value((void *)*param_1,0x1e,1);
  ui_screen_upsert_key_value((void *)*param_1,0x1f,1);
  iVar1 = get_or_create_singleton_object_103b9478();
  uVar2 = call_predicate_with_two_args(*(uint32_t *)(iVar1 + 4),(int *)(*param_1));
  iVar1 = ui_screen_init_sram_block();
  if (iVar1 == 0) {
    uVar3 = ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)(void *)*param_1,1);
    uVar3 = uVar3 & uVar2;
    uVar2 = 1;
    if (uVar3 == 0) {
      uVar2 = 0;
    }
  }
  iVar1 = ui_screen_query_sem_state((UiScreenBase *)(uintptr_t)*param_1);
  pvVar4 = (void *)*param_1;
  if (param_2 != iVar1) {
    uVar3 = ui_screen_request_sync_pair_a((UiScreenBase *)(uintptr_t)pvVar4,param_2);
    uVar2 = (uint)((uVar3 & uVar2) != 0);
    pvVar4 = (void *)*param_1;
  }
  uVar3 = ui_screen_set_active_byte((UiScreenBase *)(uintptr_t)(int)pvVar4,1);
  return (uVar3 & uVar2) != 0;
}
