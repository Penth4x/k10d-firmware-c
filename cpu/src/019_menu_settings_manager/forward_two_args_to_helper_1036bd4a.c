/* @k10d forward_two_args_to_helper_1036bd4a @ 0x1036bd4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_buf_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void forward_two_args_to_helper_1036bd4a(void *ignored_ctx, uint32_t value)
{
  /* ignored_ctx is not forwarded; the SDRAM word at 0x8000439c is loaded into
     the first-arg slot and passed to the helper along with value */
  call_helper_with_struct_field_104c4800(_DAT_8000439c/*SDRAM*/, value);
  return;
}
