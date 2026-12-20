/* @k10d exif_image_reader_base_write_chunk @ 0x1049a4f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_image_reader_base_write_chunk(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  param_1 = (int *)*param_1;
  uVar1 = 1;
  if (param_1 != (int *)0x0) {
    iVar2 = (((vtbl_entry*)(*param_1))[2].fn)
                      ((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0x41100,param_2);
    uVar1 = 1;
    if (iVar2 != 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
