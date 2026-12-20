/* @k10d read_four_status_bytes @ 0x104a471e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_mn_tag_filler_encode_date(int param_1,uint8_t *param_2)

{
  uint8_t uVar1;

  /* the year's high byte: stock asr #8 of the 16-bit year */
  *param_2 = (uint8_t)((int)read_first_word_1045c66c((uint16_t *)(*(uint32_t *)(param_1 + 0x48))) >> 8);
  uVar1 = read_first_word_1045c66c((uint16_t *)(*(uint32_t *)(param_1 + 0x48)));
  param_2[1] = uVar1;
  uVar1 = read_byte_at_offset_two(*(void **)(param_1 + 0x48));
  param_2[2] = uVar1;
  uVar1 = read_byte_at_offset_three(*(void **)(param_1 + 0x48));
  param_2[3] = uVar1;
  return;
}
