/* @k10d exif_tag_parser_on_ifd0_ifd1_tag @ 0x10498c7e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Selects and calls one of two helper functions based on a 0/1 mode index, returning 1
 *   for other values.
 * summary:
 *   The function branches on param_3: if 0 it calls exif_tag_parser_on_ifd0_tag, if 1 it
 *   calls exif_tag_parser_on_ifd1_tag, otherwise it returns the constant 1. The
 *   return value of the selected helper is passed back to the caller. It is invoked as
 *   virtual method slot 3 of class cls_105b55fc.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_tag_parser_on_ifd0_ifd1_tag(uint32_t param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = exif_tag_parser_on_ifd0_tag((uint32_t)param_1,(short *)(uint32_t)param_2);
  }
  else if (param_3 == 1) {
    uVar1 = exif_tag_parser_on_ifd1_tag((uint32_t)param_1,(short *)(uint32_t)param_2);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
