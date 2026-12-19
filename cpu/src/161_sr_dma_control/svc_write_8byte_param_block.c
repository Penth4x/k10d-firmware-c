/* @k10d svc_write_8byte_param_block @ 0x10470334
 * ServiceCtrl: copies 8 bytes from source buffer to stack, passes to handler if flag set.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_write_8byte_param_block(uint32_t param_1,int param_2,int param_3)

{
  int singleton;
  int handler;
  uint8_t buf[8];
  int i;

  singleton = get_or_create_singleton_object_1046d20c();
  handler = *(int *)(singleton + 4);
  if (param_3 != 0) {
    for (i = 0; i < 8; i++) {
      buf[i] = *(uint8_t *)(param_2 + i);
    }
    forward_param_to_helper_1046c8e8(handler, buf);
    free_heap_if_flag_set_1045c56c(buf, 2);
  }
  call_helper_with_second_arg_1046c8d6(handler, (uint16_t *)(param_2));
}
