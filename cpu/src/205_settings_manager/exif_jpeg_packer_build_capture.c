/* @k10d exif_jpeg_packer_build_capture @ 0x1049f766
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on a sub-object at offset 0x20 and conditionally executes
 *   follow-up handlers.
 * summary:
 *   The function first calls call_subroutine_with_object_fields, then dereferences a
 *   pointer at param_1+0x20 to access a vtable-like structure. It invokes a virtual
 *   function (slot at offset 0x2c) with the sub-object, a pointer at param_1+0x28, and a
 *   value from param_1+4. If the virtual call returns non-zero, it calls
 *   exif_jpeg_packer_copy_capture_segs and then exif_jpeg_packer_write_app1_hdr with a 16-bit
 *   value from param_1+0x3c. The return value is 0 or the result of
 *   exif_jpeg_packer_write_app1_hdr.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_jpeg_packer_build_capture(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  call_subroutine_with_object_fields((uint32_t)param_1);
  iVar2 = *(int *)(*(int *)(param_1 + 0x20) + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                    (*(int *)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar2))[5].adj,param_1 + 0x28,
                     *(uint32_t *)(param_1 + 4));
  if (iVar2 != 0) {
    exif_jpeg_packer_copy_capture_segs(param_1);
    uVar1 = exif_jpeg_packer_write_app1_hdr(param_1,*(uint16_t *)(param_1 + 0x3c));
  }
  return uVar1;
}
