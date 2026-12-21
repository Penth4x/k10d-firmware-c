/* @k10d initialize_event_node_and_dispatch @ 0x10515d80
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an event node structure at param_2 and triggers a virtual callback on an
 *   associated object.
 * summary:
 *   The function performs a virtual method call on an object pointer stored at offset 0x8d4
 *   of param_2, passing param_2 as the 'this' pointer. It then initializes fields in the
 *   param_2 structure: sets a flag at offset 0x10 to 0x800001, stores a pointer (param_1 +
 *   4) at offset 0x8, copies a value from offset 0x804 to offset 0xc, and sets a self-
 *   reference at offset 0x14. Finally, it calls rtos_msg_task_send with a value derived
 *   from param_1 + 0x44. The role of the specific event or subsystem is not determinable
 *   from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_msg_task.h"

void initialize_event_node_and_dispatch(int param_1,void *param_2)

{
  /* Stock (0x10515da4): stb r0,@(3,r15) passes 5th stack arg param_5=0 to slot 32 (build_event_record_and_dispatch). */
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2,0,1,0,0);
  *(uint32_t *)((int)param_2 + 0x10) = 0x800001;
  *(int *)((int)param_2 + 8) = param_1 + 4;
  *(uint32_t *)((int)param_2 + 0xc) = *(uint32_t *)((int)param_2 + 0x804);
  *(void **)((int)param_2 + 0x14) = param_2;
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x44) + 8), (char *)((uintptr_t)param_2 + 8), 0x2);
  return;
}
