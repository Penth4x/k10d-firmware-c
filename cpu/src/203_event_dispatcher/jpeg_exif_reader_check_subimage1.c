/* @k10d jpeg_exif_reader_check_subimage1 @ 0x104991f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

uint8_t jpeg_exif_reader_check_subimage1(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)*(int *)(param_1 + 4),1);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[6] != 0)) && (piVar1[0xc] != 0)) {
    piVar1[0xc] = piVar1[0xc] + 0xc;
    piVar1[7] = 1;
    piVar1[8] = -1;
    piVar1[10] = 1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}
