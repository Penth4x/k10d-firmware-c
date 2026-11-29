/* @k10d screen_registry_enable_chk @ 0x1047fb16
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_screen_activation_gate)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Determines if a screen is enabled or can be activated on-demand, returning a boolean
 *   gate status.
 * summary:
 *   The function first checks if the screen is already enabled via
 *   screen_registry_cur_enabled. If not, it checks a condition via screen_enable_by_key; if
 *   that passes, it attempts activation via screen_activate_ondemand. If activation fails,
 *   it calls clear_entry_flags_in_table, likely to reset or disable the screen state.
 *   Returns true if the screen is active or successfully activated.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool screen_registry_enable_chk(void *screen_ctx, uint8_t *entry_key)

{
  char cur_enabled;
  int key_ok;
  bool enabled;

  /* _DAT_80010030 is the registry base word; the original re-reads it fresh as the
     1st argument of each of these three calls (an intervening call may mutate it),
     so the read is intentionally repeated rather than hoisted. */
  cur_enabled = screen_registry_cur_enabled((void *)(_DAT_80010030), entry_key);
  enabled = true;
  if (cur_enabled == '\0') {
    key_ok = screen_enable_by_key((void *)(_DAT_80010030), entry_key);
    if (key_ok == 0) {
      enabled = false;
    }
    else {
      enabled = screen_activate_ondemand(screen_ctx, entry_key);
      if (!enabled) {
        clear_entry_flags_in_table((void *)(_DAT_80010030), entry_key);
      }
    }
  }
  return enabled;
}
