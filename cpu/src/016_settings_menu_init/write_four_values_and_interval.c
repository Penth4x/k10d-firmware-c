/* @k10d write_four_values_and_interval @ 0x1036ae02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Computes four 16-bit values and an interval, then writes them to an object at offset
 *   0x3c.
 * summary:
 *   The function initializes a local structure via copy_two_words_from_param2. It
 *   determines an interval value (either 5 or a computed value from
 *   read_struct_field_at_index_104c2890) based on the state of DAT_800043a0. It retrieves
 *   two pairs of 16-bit values from memory addresses 0x80018058 and the local structure
 *   using return_first_word_1045c514 and read_struct_field_at_offset_4. These values, along
 *   with a fixed value of 100, are written to an object at offset 0x3c via
 *   playback_viewport_init, and the computed interval is written via
 *   playback_viewport_set_exif_orientation. Finally, it calls free_heap_if_flagged_1045c402 to finalize
 *   or release the local structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void write_four_values_and_interval(cls_10557ba8 *obj)

{
  uint val_a;
  uint val_b;
  uint val_c;
  uint32_t uVar4;
  uint16_t *puVar5_h;
  /* stock frame offsets 0x38..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_38[2];
    uint8_t pad_0_[20];
    uint32_t uStack_1c;
    uint8_t tail_[16];
  } frame_;
  uint32_t pair_ptr [4];
  
  
  puVar5_h = (uint16_t *)frame_.auStack_38;
  copy_two_words_from_param2((int)pair_ptr,-0x7ffea510);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    frame_.uStack_1c = 5;
  }
  else {
    frame_.uStack_1c = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/,0);
  }
  val_a = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  val_b = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
  val_c = gui_size_get_width((const GuiSize *)(const void *)pair_ptr);
  uVar4 = gui_size_get_height((const GuiSize *)(const void *)pair_ptr);
  ((int16_t *)puVar5_h)[1] = (short)uVar4;
  puVar5_h[3] = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)((void *)((int)obj + 0x3c)),val_a & 0xffff,val_b & 0xffff,val_c & 0xffff,
               puVar5_h[1],puVar5_h[3]);
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)((void *)((int)obj + 0x3c)),frame_.uStack_1c);
  gui_size_delete((GuiSize *)(void *)pair_ptr, 2);
  return;
}
