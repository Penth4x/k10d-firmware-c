/* @k10d tiff_ifd_tag_parser_on_main_ifd_tag @ 0x10499682
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Selects and calls one of three helper functions based on the value of param_3,
 *   returning the helper's result or 1 for unknown values.
 * summary:
 *   The function branches on param_3: 0 calls tiff_ifd_tag_parser_on_ifd0_tag, 1 calls
 *   tiff_ifd_tag_parser_on_ifd1_tag, 2 calls tiff_ifd_tag_parser_on_ifd2_tag, and any
 *   other value returns 1. param_1 and param_2 are received but not used in the visible
 *   logic. It is invoked as virtual method slot 3 of class cls_105b5668.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t tiff_ifd_tag_parser_on_main_ifd_tag(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = tiff_ifd_tag_parser_on_ifd0_tag((uint32_t)param_1,(ushort *)(uint32_t)param_2);
  }
  else if (param_3 == 1) {
    uVar1 = tiff_ifd_tag_parser_on_ifd1_tag((uint32_t)param_1,(short *)(uint32_t)param_2);
  }
  else if (param_3 == 2) {
    uVar1 = tiff_ifd_tag_parser_on_ifd2_tag((uint32_t)param_1,(short *)(uint32_t)param_2);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
