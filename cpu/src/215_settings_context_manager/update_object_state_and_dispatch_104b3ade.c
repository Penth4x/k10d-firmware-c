/* @k10d update_object_state_and_dispatch_104b3ade @ 0x104b3ade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep0_pipe.h"

void update_object_state_and_dispatch_104b3ade(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != *(int *)(param_1 + 0x40)) {
    *(int *)(param_1 + 0x40) = param_2;
    check_entry_condition_in_table(*(byte **)(param_1 + 0x34),(ushort)(*(uint *)(param_1 + 0x38)),(short)(param_2));
  }
  usb_ep0_pipe_send_status((UsbEp0Pipe *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x28))));
  iVar1 = **(int **)(param_1 + 0x2c);
  (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = **(int **)(param_1 + 0x30);
  (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[2].adj);
  return;
}
