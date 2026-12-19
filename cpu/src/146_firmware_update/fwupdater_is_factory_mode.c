/* @k10d fwupdater_is_factory_mode @ 0x104685f4
 * name: verified (structural evidence: reads mode_flag_obj at +0x234, tests flag clear)
 * unit: 146_firmware_update
 * purpose:
 *   Returns nonzero if the FwUpdater's mode flag object indicates factory/update mode is
 *   active. The mode_flag_obj (at +0x234) is set during initialization from SRAM config
 *   table entry 0x7f; test_flag_clear returns true when the flag is in the "clear" state,
 *   which corresponds to the update-mode condition (0x4d = factory/update mode active).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint fwupdater_is_factory_mode(void *raw_self)
{
  FwUpdater *obj = (FwUpdater *)raw_self;
  return (uint)test_flag_clear(obj->mode_flag_obj);
}
