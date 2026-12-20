/* @k10d exif_jpeg_packer_build_reencode @ 0x1049f86c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored at offset 0x24, then conditionally calls two
 *   helper functions if the result is non-zero.
 * summary:
 *   The function dereferences a pointer at param_1+0x24 to get an object, then calls
 *   virtual slot 6 (offset 0x34) with a this-adjusted pointer and two arguments from
 *   param_1. If the return value is non-zero, it calls exif_jpeg_packer_copy_reencode_segs and
 *   exif_jpeg_packer_write_app1_hdr, returning the latter's result; otherwise it returns 0. The
 *   specific subsystem is not identifiable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_jpeg_packer_build_reencode(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x24) + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                    (*(int *)(param_1 + 0x24) + (int)((vtbl_entry*)(iVar2))[6].adj,param_1 + 0x28,
                     *(uint32_t *)(param_1 + 8));
  uVar1 = 0;
  if (iVar2 != 0) {
    exif_jpeg_packer_copy_reencode_segs(param_1);
    uVar1 = exif_jpeg_packer_write_app1_hdr(param_1,*(uint16_t *)(param_1 + 0x3c));
  }
  return uVar1;
}
