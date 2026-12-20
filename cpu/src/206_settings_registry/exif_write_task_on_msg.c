/* @k10d exif_write_task_on_msg @ 0x104a2e78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_reply_buf.h"

void exif_write_task_on_msg(cls_105b63b0 *param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  dcf_reply_buf_reset((DcfReplyBuf *)&param_1->field_0x40);
  param_1->field_0x54 = (uintptr_t)((void *)param_2);
  uVar2 = 0;
  if (*(int *)(param_2 + 4) == 0) {
    uVar2 = 0x42000;
    exif_write_task_handle_capture((int)(param_1));
  }
  else if (*(int *)(param_2 + 4) == 1) {
    uVar2 = 0x42001;
    exif_write_task_handle_reencode((int)(param_1));
  }
  piVar1 = *(int **)((int)param_1->field_0x54 + 8);
  iVar3 = *piVar1;
  (((vtbl_entry*)(iVar3))[2].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,uVar2,&param_1->field_0x40);
  free_object_if_flag_set_1052107a((void *)(param_1->field_0x54),(uint)(3));
  param_1->field_0x54 = (uintptr_t)((void *)0x0);
  return;
}
