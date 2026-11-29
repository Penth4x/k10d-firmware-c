/* @k10d check_magic_word_pair @ 0x1052087e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_magic_word_pair(int *magic_block)

{
  uint32_t result;
  
  // magic sentinel 0xa55a5aa5 must be present at offset 0 and at offset 0x104
  result = 0;
  if ((*magic_block == -0x5aa5a55b) && (magic_block[0x41] == -0x5aa5a55b)) {
    result = 1;
  }
  return result;
}
