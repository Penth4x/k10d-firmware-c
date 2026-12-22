/* @k10d check_and_send_status_message @ 0x10365f38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 006_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status pointer and global flags, then sends a message if conditions are met.
 * summary:
 *   The function calls dispatch_event_and_return_offset to retrieve a pointer into a local
 *   variable. It verifies that the pointer is non-null, that specific short values at
 *   offsets 4 and 6 match global constants, and that two other global variables have
 *   specific values. If all conditions are met, it initializes a local buffer via
 *   copy_two_words_from_param2, sends it via compare_two_int_pairs, and cleans up with
 *   free_heap_if_flagged_1045c402. It returns 1 if the check fails, 0 if the send succeeds,
 *   or 2 if the send fails.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_and_send_status_message(cls_105576e0 *ctx)

{
  int cmp_result;
  uint32_t status;
  uint8_t local_buf[16];
  int status_ptr;

  status_ptr = 0;
  dispatch_event_and_return_offset(&ctx->base_10557c88, &status_ptr, 0xffffffff);
  status = 1;
  if ((((status_ptr != 0) && (*(short *)(status_ptr + 4) == _DAT_80015d3c/*SDRAM*/)) &&
      (*(short *)(status_ptr + 6) == _DAT_80015d3e/*SDRAM*/)) &&
     ((_DAT_80015d1c/*SDRAM*/ == 2 && (DAT_80015f14/*SDRAM*/ != '\0')))) {
    copy_two_words_from_param2((int)local_buf, -0x7ffea2fc);
    cmp_result = gui_size_equals((const GuiSize *)(const void *)(0x80018058/*SDRAM*/), (const GuiSize *)(const void *)local_buf);
    gui_size_delete((GuiSize *)(void *)local_buf, 2);
    status = 0;
    if (cmp_result == 0) {
      status = 2;
    }
  }
  return status;
}
