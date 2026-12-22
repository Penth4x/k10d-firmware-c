/* @k10d check_and_process_event_1036f41a @ 0x1036f41a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Checks specific state flags and calls a handler if conditions are met, returning a
 *   status code.
 * summary:
 *   The function verifies that two short values at an offset in a sub-object match specific
 *   constants and that a global flag is 2. If these conditions hold and another global is
 *   non-zero, it initializes a local buffer, calls a handler function with a parameter from
 *   the object, and cleans up the buffer. It returns 1 by default, 0 if the handler
 *   succeeds, or 2 if the handler fails.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_and_process_event_1036f41a(cls_10557f3c *obj)

{
  uint32_t result;
  int cmp_result;
  uint8_t local_pair_buf[16];

  result = 1;
  if ((((*(short *)(*(int *)((int)obj + 0x28) + 4) == _DAT_80015d3c/*SDRAM*/) &&
       (*(short *)(*(int *)((int)obj + 0x28) + 6) == _DAT_80015d3e/*SDRAM*/)) &&
      (_DAT_80015d1c/*SDRAM*/ == 2)) &&
      (DAT_80015f14/*SDRAM*/ != '\0')) {
    copy_two_words_from_param2((int)local_pair_buf, -0x7ffea2fc);
    cmp_result = gui_size_equals((const GuiSize *)(const void *)((int)obj + 0xa8), (const GuiSize *)(const void *)local_pair_buf);
    gui_size_delete((GuiSize *)(void *)local_pair_buf, 2);
    result = 0;
    if (cmp_result == 0) {
      result = 2;
    }
  }
  return result;
}
