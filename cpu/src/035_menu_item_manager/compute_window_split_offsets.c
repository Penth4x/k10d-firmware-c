/* @k10d compute_window_split_offsets @ 0x1038cca0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void compute_window_split_offsets(uint32_t *menu_item, uint total_width, uint split_count, uint split_index)

{
  uint split_width;
  uint split_offset;

  total_width = total_width >> 1;
  split_width = total_width / split_count;
  if (split_width < 0xc) {
    split_width = 0xc;
  }
  if (total_width < split_width) {
    split_width = total_width;
  }
  if (split_index == 1) {
    split_offset = 0;
  }
  else if (split_index == split_count) {
    split_offset = total_width - split_width;
  }
  else {
    split_offset = ((((split_index - 1) * 1000) / split_count) * total_width) / 1000;
    if (split_offset < 4) {
      split_offset = 0;
    }
    if (total_width - split_width < split_offset) {
      split_offset = total_width - split_width;
    }
  }
  menu_item[10] = split_offset << 1;
  menu_item[11] = split_width << 1;
  return;
}
