/* @k10d write_zero_to_object_offset_bc @ 0x103702e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 028_sr_settings_init (unit names are model-proposed)
 * purpose:
 *   Writes a zero value to the field at offset 0xbc of the object passed in param_1.
 * summary:
 *   The function sets a local variable to 0 and calls eventflag_wai_flg with a pointer to
 *   param_1 + 0xbc, the value 2, the address of the local zero, and the global
 *   _DAT_105a2af0. It appears to be a small setter or initializer for a specific field
 *   within a larger structure. The role of the callee eventflag_wai_flg is unknown, but the
 *   pattern suggests a standard field update operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void write_zero_to_object_offset_bc(cls_10557f3c *obj)
{
  uint32_t wait_result = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(&obj->field_0xbc), 2, (uint32_t *)(void *)(&wait_result), _DAT_105a2af0);
}
