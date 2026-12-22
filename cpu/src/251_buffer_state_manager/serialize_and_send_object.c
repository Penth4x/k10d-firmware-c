/* @k10d serialize_and_send_object @ 0x104e17d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sys_buf_state_ops_a.h"

void serialize_and_send_object(cls_10621600 *param_1)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_34[4];
    uint8_t auStack_30[2];
    uint8_t auStack_2e[2];
    uint8_t auStack_2c[4];
    uint8_t auStack_28[20];
    uint32_t auStack_14[2];
    uint8_t pad_0_[2];
    uint16_t uStack_a;
  } frame_;
  frame_.auStack_14[0] = 0xffffffff;
  frame_.uStack_a = 4;
  param_1->field_0x10 = 0;
  param_1->field_0x14 = (uintptr_t)((void *)0x0);
  param_1->field_0x18 = 0;
  param_1->field_0x1c = 0;
  (((vtbl_entry*)(param_1->field_0x8))[4].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x8))[4].adj);
  (*(int *)&frame_.auStack_14[1]) = (int)param_1->field_0x20 * 4 + 0xc;
  copy_bytes_forward((int *)&frame_.auStack_14[1],frame_.auStack_34,4);
  copy_bytes_forward(&frame_.uStack_a,frame_.auStack_30,2);
  copy_bytes_forward(&param_1->field_0xc,frame_.auStack_2e,2);
  copy_bytes_forward(&frame_.auStack_14[0],frame_.auStack_2c,4);
  iVar2 = 0;
  if (0 < (int)param_1->field_0x20) {
    iVar1 = 0;
    do {
      copy_bytes_forward((uint8_t *)((int)&param_1->field_0x10 + iVar1),(uint8_t *)(frame_.auStack_28 + iVar1),(uint)(4));
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 4;
    } while (iVar2 < (int)param_1->field_0x20);
  }
  iVar2 = bounded_byte_copy((uint *)(param_1->field_0x0),(void *)(frame_.auStack_34),(int)param_1->field_0x20 * 4 + 0xc,(int)(0));
  if (iVar2 == 1) {
    invoke_virtual_slot_5_104e18cc(param_1,(*(int *)&frame_.auStack_14[1]));
  }
  return;
}
