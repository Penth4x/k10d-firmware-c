/* @k10d build_and_pass_three_word_struct @ 0x104ce9ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Copies three words from a sub-object into a temporary struct and passes it to a helper.
 * summary:
 *   The function allocates a temporary object via exif_image_rec_new, then copies three
 *   32-bit values from the object pointed to by *(param_1 + 0x34) (at offsets 4, 0xc, and
 *   0x10) into the temporary struct. It calls exif_file_task_post_open with
 *   four arguments: a pointer from *(param_1 + 0x2c), a pointer to param_1+4, the temporary
 *   struct, and a pointer to param_1+0x4c. Finally, it calls query_flag_with_timeout with
 *   param_1 and the constant 2, cleans up the temporary object with exif_image_rec_delete,
 *   and returns the result of query_flag_with_timeout.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"
#include "exif_file_task.h"

uint32_t build_and_pass_three_word_struct(int param_1)

{
  uint32_t uVar1;
  cls_105b572c cStack_1c0;
  
  exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&cStack_1c0));
  cStack_1c0.field_0x0 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 4);
  cStack_1c0.field_0xc = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0xc);
  cStack_1c0.field_0x10 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0x10);
  exif_file_task_post_open((ExifFileTask *)(uintptr_t)*(int *)(param_1 + 0x2c),(void *)(uintptr_t)(param_1 + 4),&cStack_1c0,(void *)(uintptr_t)(param_1 + 0x4c));
  uVar1 = query_flag_with_timeout(param_1,2);
  exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&cStack_1c0),2);
  return uVar1;
}
