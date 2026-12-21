/* @k10d write_field_at_offset_0x1cc @ 0x104c282c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"

void write_field_at_offset_0x1cc(int param_1,uint16_t *param_2)

{
  calendar_date_copy((uint16_t *)(param_1 + 0x1cc),param_2);
  return;
}
