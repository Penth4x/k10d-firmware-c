/* @k10d exif_jpeg_srgb_builder_build_interop_ifd @ 0x1049e9a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_jpeg_srgb_builder_build_interop_ifd(int param_1)

{
  /* stock builds this pair at fp-8 (2, 0) and copies it to param_1+0x9c: the list's mode and its partner */
  uint32_t pair[2];
  int *piVar1;
  uint32_t uVar2;
  int iVar3;

  piVar1 = (int *)get_or_init_sram_object_104a7cf2();
  pair[0] = 2;
  pair[1] = 0;
  iVar3 = 8;
  do {
    iVar3 = iVar3 + -4;
    *(uint32_t *)(iVar3 + param_1 + 0x9c) = *(uint32_t *)((uint8_t *)pair + iVar3);
  } while (iVar3 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,1);
  forward_two_params_to_helper_104a874a(param_1 + 0x7c,uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,2);
  forward_two_params_to_helper_104a874a(param_1 + 0x7c,uVar2);
  return;
}
