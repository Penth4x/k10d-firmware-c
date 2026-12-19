/* @k10d check_and_set_struct_flags @ 0x1051ab30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

uint8_t check_and_set_struct_flags(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)*(int *)(param_1 + 4),1);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[6] != 0)) && (piVar1[0xc] != 0)) {
    piVar1[0xc] = piVar1[0xc];
    piVar1[7] = 1;
    piVar1[8] = -1;
    piVar1[10] = 1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}
