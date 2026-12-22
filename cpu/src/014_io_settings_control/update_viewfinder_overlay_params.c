/* @k10d update_viewfinder_overlay_params @ 0x10369b8c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Updates viewfinder overlay parameters based on a status code and current camera state.
 * summary:
 *   The function reads a status code from 0x800158d4 and maps it to a value (1, 5, 10, 13,
 *   or 16) stored at param_1+0x2b0. It then initializes a local structure and, depending on
 *   flags at 0x80015b08 and 0x80015d00, either calculates and writes overlay coordinates
 *   and a type via playback_viewport_init/playback_viewport_set_exif_orientation, or updates
 *   fields at param_1+0x74 and param_1+0x78. The use of a lookup table at 0x10557b14 and
 *   the specific parameter offsets suggest this is related to OSD (On-Screen Display) or
 *   viewfinder information rendering.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "gui_size.h"
#include "playback_viewport.h"
#include "sensor_pipe_cmd_ops.h"

void update_viewfinder_overlay_params(cls_10557b38 *obj)

{
  uint16_t lookup_half;
  uint8_t overlay_code;
  int iVar3;
  uint coord_a;
  uint coord_b;
  uint pair_word0;
  uint32_t pair_word1;
  uint32_t *pair_ptr;
  uint16_t *scratch_buf_h;
  uint32_t auStack_44[2];
  uint32_t pair_buf [3];
  uint8_t copy_dst [16];
  
  
  scratch_buf_h = (uint16_t *)auStack_44;
  iVar3 = get_setting_0xce_with_refresh((int *)0x800158d4/*SDRAM*/);
  if (iVar3 == 1) {
    overlay_code = 5;
  }
  else if (iVar3 == 2) {
    overlay_code = 10;
  }
  else if (iVar3 == 3) {
    overlay_code = 0xd;
  }
  else if (iVar3 == 4) {
    overlay_code = 0x10;
  }
  else {
    overlay_code = 1;
  }
  *(uint8_t *)((int)obj + 0x2b0) = overlay_code;
  pair_ptr = pair_buf + 1;
  gui_size_new((GuiSize *)(void *)pair_ptr, 0, 0);
  if ((iRam80015b08 == 2) && (cRam80015d00 != '\0')) {
    copy_two_words_from_param2((int)copy_dst,-0x7ffea510);
    pair_ptr[1] = *(uint32_t *)(copy_dst + 4);
    pair_ptr[0] = *(uint32_t *)copy_dst;
    gui_size_delete((GuiSize *)(void *)copy_dst, 2);
    if (DAT_800043a0/*SDRAM*/ == '\0') {
      pair_buf[0] = 5;
    }
    else {
      pair_buf[0] = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
    }
    coord_a = gui_size_get_width((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
    coord_b = gui_size_get_height((const GuiSize *)(const void *)(0x80018058/*SDRAM*/));
    pair_word0 = gui_size_get_width((const GuiSize *)(const void *)pair_ptr);
    pair_word1 = gui_size_get_height((const GuiSize *)(const void *)pair_ptr);
    lookup_half = *(uint16_t *)((uint)*(uint8_t *)((int)obj + 0x2b0) * 2 + 0x10557b14/*ROM*/);
    scratch_buf_h[1] = (uint16_t)pair_word1;
    scratch_buf_h[3] = lookup_half;
    playback_viewport_init((PlaybackViewport *)(uintptr_t)((void *)((int)obj + 0x3c)),coord_a & 0xffff,coord_b & 0xffff,pair_word0 & 0xffff,
                 scratch_buf_h[1],scratch_buf_h[3]);
    playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)((void *)((int)obj + 0x3c)),pair_buf[0]);
  }
  else {
    pair_ptr[1] = *(uint32_t *)0x8001805c/*SDRAM*/;
    pair_ptr[0] = *(uint32_t *)0x80018058/*SDRAM*/;
    coord_a = gui_size_get_width((const GuiSize *)(const void *)pair_ptr);
    *(uint32_t *)((int)obj + 0x74) = coord_a >> 1;
    coord_a = gui_size_get_height((const GuiSize *)(const void *)pair_ptr);
    *(uint32_t *)((int)obj + 0x78) = coord_a >> 1;
  }
  gui_size_delete((GuiSize *)(void *)pair_ptr, 2);
  return;
}
