/* @k10d update_sram_list_entry_1000fc94 @ 0x1000fc94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void update_sram_list_entry_1000fc94(uint32_t param_1,short param_2)

{
  int r1_in;
  int *r2_in;
  
  *(short *)(*(short *)(r1_in + 2) * 0xe + *r2_in + -10) = param_2;
  *(uint16_t *)(param_2 * 0xe + *r2_in + -8) = *(uint16_t *)(r1_in + 2);
  *(uint16_t *)(*r2_in + param_2 * 0xe + -10) = 0xffff;
  *(short *)(r1_in + 2) = param_2;
  return;
}
