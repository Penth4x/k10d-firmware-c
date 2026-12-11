/* @k10d retry_apply_two_value_update @ 0x1040a868
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 092_menu_setting_io (unit names are model-proposed)
 * purpose:
 *   Repeats a two-value update until the output values stabilize or an error occurs.
 * summary:
 *   The function initializes two pairs of short integers on the stack to zero. It enters a
 *   loop where it first checks a condition via decrement_and_signal_counter. If true, it
 *   calls extract_and_check_struct_fields with the stack variables as output parameters. If
 *   that succeeds, it reads several fields from the object pointed to by param_1 and calls
 *   write_two_stage_command. The loop continues as long as the values in the first pair of
 *   shorts (auStack_10[0], auStack_10[1]) differ from the second pair (auStack_10[2], auStack_10[3]). It
 *   returns 1 if write_two_stage_command returns a value other than 0 or 2, and 0 upon
 *   successful convergence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t retry_apply_two_value_update(void *param_1,uint8_t *param_2,uint *param_3,uint32_t *param_4)

{
  bool bVar1;
  int extraout_r4;
  int extraout_r4_00;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uintptr_t sp;
  int *piVar5;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_30[8];
    uint8_t pad_0_[24];
    short auStack_10[4];
  } frame_;
  piVar5 = (int *)frame_.auStack_30;
  frame_.auStack_10[0] = 0;
  frame_.auStack_10[1] = 0;
  frame_.auStack_10[2] = 0;
  frame_.auStack_10[3] = 0;
  bVar1 = decrement_and_signal_counter((int *)((int)param_1 + 0x48),(int)param_1 + 0x6a,(int)param_1 + 0x6e);
  if (bVar1) {
    *piVar5 = (int)&frame_.auStack_10[0];
    piVar5[1] = (int)&frame_.auStack_10[1];
    bVar1 = extract_and_check_struct_fields((int)param_1,param_2,param_3,param_4,(uint16_t *)*piVar5,
                         (uint16_t *)piVar5[1]);
    if (bVar1) {
      uVar2 = *(uint32_t *)((int)param_1 + 0x58);
      uVar3 = *(uint32_t *)((int)param_1 + 0x38);
      uVar4 = *(uint32_t *)((int)param_1 + 0x30);
      *piVar5 = *(uint32_t *)((int)param_1 + 0x34);
      piVar5[1] = uVar4;
      write_two_stage_command(param_1,0,uVar2,uVar3,*piVar5,piVar5[1]);
      if ((extraout_r4 != 2) && (extraout_r4 != 0)) {
        return 1;
      }
    }
  }
  do {
    bVar1 = decrement_and_signal_counter((int *)((int)param_1 + 0x48),(int)param_1 + 0x6a,(int)param_1 + 0x6e);
    if (bVar1) {
      *piVar5 = (int)&frame_.auStack_10[2];
      piVar5[1] = (int)&frame_.auStack_10[3];
      bVar1 = extract_and_check_struct_fields((int)param_1,param_2,param_3,param_4,(uint16_t *)*piVar5,
                           (uint16_t *)piVar5[1]);
      if (bVar1) {
        uVar2 = *(uint32_t *)((int)param_1 + 0x58);
        uVar3 = *(uint32_t *)((int)param_1 + 0x38);
        uVar4 = *(uint32_t *)((int)param_1 + 0x30);
        *piVar5 = *(uint32_t *)((int)param_1 + 0x34);
        piVar5[1] = uVar4;
        write_two_stage_command(param_1,0,uVar2,uVar3,*piVar5,piVar5[1]);
        if ((extraout_r4_00 != 2) && (extraout_r4_00 != 0)) {
          return 1;
        }
      }
    }
  } while ((frame_.auStack_10[0] != frame_.auStack_10[2]) || (frame_.auStack_10[1] != frame_.auStack_10[3]));
  return 0;
}
