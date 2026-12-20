/* @k10d exif_ifd_fill_interop_index @ 0x104a26b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_ifd_fill_interop_index(int param_1,int param_2)

{
  bool bVar1;
  void *puVar2;
  
  bVar1 = exif_ifd_is_adobe_rgb(param_1);
  if (bVar1) {
    puVar2 = &DAT_105b5aa4/*ROM*/;
  }
  else {
    puVar2 = &DAT_105b5aa0/*ROM*/;
  }
  copy_bytes_to_struct_field(param_2,puVar2,4);
  return;
}
