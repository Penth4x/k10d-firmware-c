/* @k10d dispatch_event_if_pending @ 0x1047c650
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dispatch_event_if_pending(int param_1,uint16_t *param_2)

{
  int iVar1;
  uintptr_t sp;
  /* stock frame offsets 0x70..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint16_t auStack_70[44];
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t tail_[12];
  } frame_;
  iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
  if ((*(int *)(iVar1 + 4) != 0) ||
     (iVar1 = FUN_1047a6a2((uint32_t)(*(uint32_t *)(param_1 + 0x54)), (int)(*(uint32_t *)(iVar1 + 0xc))),
     iVar1 != 0)) {
    alloc_and_init_0x68_struct(frame_.auStack_70);
    frame_.uStack_18 = *param_2;
    frame_.uStack_16 = param_2[1];
    frame_.auStack_70[0] = 0;
    call_helper_with_second_field_1047a608(*(int *)(param_1 + 0x54),(short *)frame_.auStack_70);
    free_object_if_flag_set_1047a4c0(frame_.auStack_70,2);
  }
  return 0;
}
