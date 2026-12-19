/* @k10d fwupdater_fill_model_and_version @ 0x10467c78
 * name: verified (structural evidence: resolves model_id or uses kb_model_override at +0x25c, stores current_fw_version_hi/lo at +0x258/+0x25a, copies "PENTAX K10D" to SDRAM 0x800042d2)
 * unit: 146_firmware_update
 * purpose:
 *   Fills the FwUpdater's model and version fields: resolves model_id (or uses the
 *   kb_model_override if set), stores current firmware version words, and copies the
 *   "PENTAX K10D" string to fixed SDRAM 0x800042d2 for display.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void fwupdater_fill_model_and_version(int raw_self)
{
  FwUpdater *obj = (FwUpdater *)raw_self;

  /* Resolve model ID: use override if set, otherwise query the model_info object. */
  if (obj->kb_model_override == 0) {
    obj->model_id = get_kernel_object_id((int)&obj->model_info);
  } else {
    obj->model_id = obj->kb_model_override;
  }

  /* Store current firmware version words. */
  obj->current_fw_version_hi = return_global_word_104592ce();
  obj->current_fw_version_lo = return_global_word_104592d8((int)&obj->model_info);

  /* Copy "PENTAX K10D" to fixed SDRAM for display. */
  copy_null_terminated_string((void *)0x800042d2/*SDRAM*/,
                               (void *)return_pentax_k10d_string_104592f4((int)&obj->model_info));
}
