/* @k10d set_flag_from_query_result_10532232 @ 0x10532232
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void set_flag_from_query_result_10532232(int param_1,int param_2)

{
  short sVar1;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  field_setter(*(int *)(param_1 + 0x1c),0x96,sVar1 == 1);
  return;
}
