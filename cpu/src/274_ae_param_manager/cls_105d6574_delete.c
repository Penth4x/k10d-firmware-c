/* @k10d cls_105d6574_delete @ 0x10517e94
 * name: verified (structural evidence: stores vtable 0x105d6574 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6574 (vtable 0x105d6574): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6574 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_mem_stream.h"
#include "exif_packer_base.h"

void cls_105d6574_delete(cls_105d6574 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6574 *)0x0) {
    param_1->field_0x1c = 0x105d6574/*ROM*/;
    lens_fw_update_teardown(0x38 + (uint32_t)param_1,0x3,0xc,(void *)free_heap_if_flag_set_10517e1e,0);
    exif_mem_stream_delete((ExifMemStream *)&param_1->field_0x24,2);
    exif_packer_base_delete((ExifPackerBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
