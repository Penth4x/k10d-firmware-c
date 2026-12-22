/* @k10d map_mode_state_pair @ 0x1036e124
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "playback_viewport.h"

uint32_t map_mode_state_pair(cls_10557ecc *obj)

{
  uint32_t mapped;

  mapped = playback_viewport_exif_orient_to_rot((int)read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0));

  if (mapped == 0) {
    mapped = obj->field_0x2b0;
    if (mapped == 0) {
      return 0;
    }
    if (mapped == 1) {
      return 1;
    }
    if (mapped != 2) {
      if (mapped != 3) {
        return 0;
      }
      return 3;
    }
  }
  else if (mapped == 1) {
    mapped = obj->field_0x2b0;
    if (mapped == 0) {
      return 1;
    }
    if (mapped != 1) {
      if (mapped == 2) {
        return 3;
      }
      if (mapped != 3) {
        return 0;
      }
      return 0;
    }
  }
  else if (mapped == 2) {
    mapped = obj->field_0x2b0;
    if (mapped != 0) {
      if (mapped == 1) {
        return 3;
      }
      if (mapped != 2) {
        if (mapped == 3) {
          return 1;
        }
        return 0;
      }
      return 0;
    }
  }
  else {
    if (mapped != 3) {
      return 0;
    }
    mapped = obj->field_0x2b0;
    if (mapped == 0) {
      return 3;
    }
    if (mapped == 1) {
      return 0;
    }
    if (mapped == 2) {
      return 1;
    }
    if (mapped != 3) {
      return 0;
    }
  }
  return 2;
}
