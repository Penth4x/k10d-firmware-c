/* @k10d gui_text_label_set_h_layout @ 0x1048ef20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_text_label_set_h_layout(uint16_t *obj, uint16_t word_a, uint16_t word_b)

{
  obj[0x13] = word_a; /* halfword at byte offset 0x26 */
  obj[0x14] = word_b; /* halfword at byte offset 0x28 */
  return;
}
