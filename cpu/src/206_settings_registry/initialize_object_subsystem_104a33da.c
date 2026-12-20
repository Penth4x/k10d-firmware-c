/* @k10d initialize_object_subsystem_104a33da @ 0x104a33da
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates and links three C++ objects into a parent structure, returning success if
 *   initialization succeeds.
 * summary:
 *   The function calls three `new` constructors (cls_105b5bd0, cls_105b5b6c, cls_105b609c)
 *   to create objects. It performs virtual calls on the first two objects, likely for
 *   initialization or configuration, passing parameters from `param_1`. On success, it
 *   stores the pointers to these objects in `param_1` at offsets 0x8, 0x1c, and 0x30, and
 *   returns 1. If initialization fails, it returns 0 but still stores the pointers. The
 *   specific subsystem is not identifiable from the provided pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "print_im_srgb_block.h"
#include "exif_jpeg_packer.h"
#include "exif_jpeg_srgb_builder.h"

uint32_t initialize_object_subsystem_104a33da(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t uVar5;
  uint32_t auStack_10[2];
  
  iVar1 = (uint32_t)(exif_jpeg_packer_new((ExifJpegPacker *)0x0));
  iVar2 = (int)(uintptr_t)exif_jpeg_srgb_builder_new((ExifJpegSrgbBuilder *)0x0);
  uVar3 = (uint32_t)(print_im_srgb_block_new((PrintImSrgbBlock *)0x0));
  auStack_10[0] = *(uint32_t *)(param_1 + 0x38);
  uVar5 = 0;
  auStack_10[1] = 0x30000;
  iVar4 = (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[2].adj + iVar1,&auStack_10[0]);
  if (iVar4 != 0) {
    *(uint32_t *)(iVar2 + 0x140) = uVar3;
    iVar4 = (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].fn)
                      (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].adj + iVar2,0);
    if (iVar4 != 0) {
      *(int *)(iVar1 + 0x20) = iVar2;
      uVar5 = 1;
      *(uint32_t *)(iVar1 + 0x24) = *(uint32_t *)(param_1 + 0x24);
    }
  }
  *(int *)(param_1 + 8) = iVar1;
  *(int *)(param_1 + 0x1c) = iVar2;
  *(uint32_t *)(param_1 + 0x30) = uVar3;
  return uVar5;
}
