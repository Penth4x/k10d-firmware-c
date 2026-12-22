/* @k10d update_object_state_and_data @ 0x1036fcc4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Reads two 16-bit values from a buffer and updates an object's state and data via
 *   virtual calls.
 * summary:
 *   The function initializes a local buffer using copy_two_words_from_param2 and reads two
 *   16-bit values via return_first_word_1045c514 and read_struct_field_at_offset_4. It then
 *   performs virtual calls on an object pointer stored at param_1+0x2c, invoking slots at
 *   offsets 0x7c and 0x74 to update state (0 or 1) and data. The state update to 1 is
 *   conditional on a flag at param_1+0xb8.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_object_state_and_data(int param_1)

{
  struct {
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
  } cfg_buf;
  uint32_t word_val;
  int vtbl_ptr;
  uint32_t scratch_buf[2];

  cfg_buf.uStack_20 = _DAT_80015d24/*SDRAM*/;
  cfg_buf.uStack_1c = _DAT_80015d28/*SDRAM*/;
  cfg_buf.uStack_18 = _DAT_80015d2c/*SDRAM*/;
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
  word_val = gui_size_get_width((const GuiSize *)(const void *)scratch_buf);
  cfg_buf.uStack_14 = (short)word_val;
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  copy_two_words_from_param2((int)scratch_buf, -0x7ffea2fc);
  word_val = gui_size_get_height((const GuiSize *)(const void *)scratch_buf);
  cfg_buf.uStack_12 = (uint16_t)word_val;
  gui_size_delete((GuiSize *)(void *)scratch_buf, 2);
  vtbl_ptr = **(int **)(param_1 + 0x2c);
  ((vtbl_entry *)vtbl_ptr)[15].fn((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry *)vtbl_ptr)[15].adj, 0);
  vtbl_ptr = **(int **)(param_1 + 0x2c);
  ((vtbl_entry *)vtbl_ptr)[14].fn(
      (int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry *)vtbl_ptr)[14].adj,
      DAT_80015f14/*SDRAM*/,
      &cfg_buf.uStack_20);
  if (*(char *)(param_1 + 0xb8) != '\0') {
    vtbl_ptr = **(int **)(param_1 + 0x2c);
    ((vtbl_entry *)vtbl_ptr)[15].fn((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry *)vtbl_ptr)[15].adj, 1);
  }
  return;
}
