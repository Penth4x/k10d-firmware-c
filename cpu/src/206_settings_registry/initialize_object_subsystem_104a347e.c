/* @k10d initialize_object_subsystem_104a347e @ 0x104a347e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates and links three new objects into a parent structure, returning success if
 *   initialization completes.
 * summary:
 *   The function calls three `cls_*_new` constructors to create objects. It performs
 *   virtual calls on the first two objects, likely for initialization or configuration,
 *   passing parameters from `param_1` and stack variables. On success, it stores the
 *   pointers to these new objects in specific offsets of `param_1` (0xc, 0x20, 0x34) and
 *   returns 1; otherwise, it returns 0. The specific subsystem is not identifiable from the
 *   provided pseudocode and lack of named callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "print_im_adobergb_block.h"
#include "exif_jpeg_adobergb_builder.h"
#include "exif_jpeg_packer.h"

uint32_t initialize_object_subsystem_104a347e(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t uVar5;
  uint32_t auStack_10[2];
  
  iVar1 = (uint32_t)(exif_jpeg_packer_new((ExifJpegPacker *)0x0));
  iVar2 = (int)(uintptr_t)exif_jpeg_adobergb_builder_new((ExifJpegAdobeRgbBuilder *)0x0);
  uVar3 = (uint32_t)(print_im_adobergb_block_new((PrintImAdobeRgbBlock *)0x0));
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
  *(int *)(param_1 + 0xc) = iVar1;
  *(int *)(param_1 + 0x20) = iVar2;
  *(uint32_t *)(param_1 + 0x34) = uVar3;
  return uVar5;
}
