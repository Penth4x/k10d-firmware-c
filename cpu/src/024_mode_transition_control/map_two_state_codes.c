/* @k10d map_two_state_codes @ 0x1036e49e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Maps a state at param_1+0x2b0 and a code from read_struct_field_at_index_104c2890 into
 *   a 0-3 result.
 * summary:
 *   Reads an integer at offset 0x2b0 of param_1 and calls
 *   read_struct_field_at_index_104c2890 with a fixed SDRAM pointer (0x80015d38) and 0. Uses
 *   a nested switch on the two values to return 0, 1, 2, or 3. The caller is
 *   handle_startup_status_check. The specific camera subsystem is not identifiable from the
 *   code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"

uint32_t map_two_state_codes(cls_10557ecc *obj)

{
  int field_val;
  int state_code;
  uint32_t result;

  state_code = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0);
  field_val = obj->field_0x2b0;
  if (field_val == 0) {
    if (state_code != 1) {
      if (state_code == 8) {
        return 2;
      }
      if (state_code == 3) goto LAB_1036e524;
      if (state_code == 6) {
        return 1;
      }
    }
LAB_1036e51c:
    result = 0;
  }
  else {
    if (field_val == 1) {
      if (state_code == 1) {
        return 2;
      }
      if (state_code != 8) {
        if (state_code == 3) {
          return 1;
        }
        if (state_code != 6) {
          return 1;
        }
        goto LAB_1036e51c;
      }
    }
    else if (field_val == 2) {
      if (state_code != 1) {
        if (state_code == 8) {
          return 1;
        }
        if (state_code == 3) goto LAB_1036e51c;
        if (state_code == 6) {
          return 2;
        }
      }
    }
    else {
      if (field_val != 3) {
        return 0;
      }
      if (state_code == 1) {
        return 1;
      }
      if (state_code == 8) goto LAB_1036e51c;
      if (state_code == 3) {
        return 2;
      }
      if (state_code != 6) {
        return 1;
      }
    }
LAB_1036e524:
    result = 3;
  }
  return result;
}
