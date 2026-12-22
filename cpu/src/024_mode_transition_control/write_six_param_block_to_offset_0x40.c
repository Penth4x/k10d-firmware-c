/* @k10d write_six_param_block_to_offset_0x40 @ 0x1036e082
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Builds a 6-field parameter block from two helper calls and writes it to param_1+0x40,
 *   then writes a derived value.
 * summary:
 *   Calls copy_two_words_from_param2 to initialize a local buffer, then invokes
 *   return_first_word_1045c514/read_struct_field_at_offset_4 twice (once on 0x80018058,
 *   once on the local buffer) to gather four 16-bit values. Packs these plus a constant 100
 *   into a struct and passes it to playback_viewport_init at param_1+0x40. Finally
 *   calls map_mode_state_pair(param_1) and passes its result to playback_viewport_set_rotation
 *   at the same offset, then calls free_heap_if_flagged_1045c402 to clean up the local
 *   buffer. The specific subsystem is not identifiable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void write_six_param_block_to_offset_0x40(cls_10557ecc *mode_obj)

{
  uint first_word_sram;
  uint field4_sram;
  uint first_word_buf;
  uint field4_buf;
  uint8_t scratch_buf[8];
  uint8_t *scratch;

  scratch = scratch_buf;

  /* B-14: original passes (mode_obj - 16) as the buffer pointer, not a stack local. */
  copy_two_words_from_param2((int)((uint8_t *)mode_obj - 16), 0x80015af0);

  first_word_sram = gui_size_get_width((const GuiSize *)(const void *)(0x80018058));
  field4_sram     = gui_size_get_height((const GuiSize *)(const void *)(0x80018058));
  first_word_buf  = gui_size_get_width((const GuiSize *)(const void *)((uint8_t *)mode_obj - 16));
  field4_buf      = gui_size_get_height((const GuiSize *)(const void *)((uint8_t *)mode_obj - 16));

  /* Halfword stores to the arg-passing scratch; callee reads them back via lduh. */
  *(short *)(scratch + 2) = (short)field4_buf;
  *(uint16_t *)(scratch + 6) = 100;

  playback_viewport_init(
      (PlaybackViewport *)(uintptr_t)((void *)&mode_obj->field_0x40),
      first_word_sram & 0xffff,
      field4_sram     & 0xffff,
      first_word_buf  & 0xffff,
      *(uint16_t *)(scratch + 2),
      *(uint16_t *)(scratch + 6));

  field4_buf = map_mode_state_pair(mode_obj);
  playback_viewport_set_rotation((PlaybackViewport *)(uintptr_t)((void *)&mode_obj->field_0x40), field4_buf);
  gui_size_delete((GuiSize *)(void *)((uint8_t *)mode_obj - 16), 2);
}
