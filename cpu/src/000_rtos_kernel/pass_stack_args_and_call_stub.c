/* @k10d pass_stack_args_and_call_stub @ 0x1000d2fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void pass_stack_args_and_call_stub(void)

{
  uint32_t in_stack_00000004;
  uint32_t in_stack_00000008;
  uint32_t uStack0000000c;
  uint32_t uStack00000010;
  
  uStack00000010 = in_stack_00000008;
  uStack0000000c = in_stack_00000004;
  empty_lens_update_stub_10537076();
  return;
}
