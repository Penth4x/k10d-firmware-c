/* @k10d exif_tag_parser_on_tag @ 0x10498c3c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 202_ae_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of three helper functions based on the value of param_3, returning 1
 *   for unknown values.
 * summary:
 *   This function acts as a simple switch dispatcher. It checks the integer parameter
 *   param_3: if 0, it calls exif_tag_parser_on_ifd0_ifd1_tag with the other arguments; if 1,
 *   it calls exif_tag_parser_on_exif_ifd_tag; if 2, it calls
 *   exif_tag_parser_on_interop_tag; otherwise it returns 1. It is virtual method slot
 *   3 of class cls_105b55fc.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_tag_parser_on_tag(cls_105b55fc *param_1,uint32_t param_2,int param_3,uint32_t param_4)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = exif_tag_parser_on_ifd0_ifd1_tag((uint32_t)(param_1),(uint32_t)(param_2),(int)(param_4));
  }
  else if (param_3 == 1) {
    uVar1 = exif_tag_parser_on_exif_ifd_tag((uint32_t)param_1,(ushort *)(uint32_t)param_2,(uint32_t)param_4);   /* stock: mov r7,r6 in the beq:d delay slot, every arm */
  }
  else if (param_3 == 2) {
    uVar1 = exif_tag_parser_on_interop_tag((uint32_t)param_1,(short *)(uint32_t)param_2,(uint32_t)param_4);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
