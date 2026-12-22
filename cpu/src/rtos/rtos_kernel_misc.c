/* Target #179A: RTOS kernel misc wrappers (0x10459fce..0x1045a0d6) verbatim consolidation (3 -> 1).
 * Consolidated from cpu/src/127_rtos_kernel_services/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "console_uart.h"

/* @k10d call_kernel_with_zero_arg @ 0x10459fce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Initializes a local short to zero, passes its address to a kernel wrapper, and returns
 *   the resulting value.
 * summary:
 *   The function sets a stack variable to 0, calls write_constant_to_param with the
 *   variable's address, and returns the value stored in that variable. Given the module
 *   context (rtos_wrappers_and_heap) and neighboring functions like twai_sem_obj and
 *   sig_sem_obj, this is likely a thin wrapper for a specific REALOS/ÂµITRON kernel
 *   primitive that takes a single pointer argument and returns a status or object ID.
 * @end */

int call_kernel_with_zero_arg(void)

{
  short sStack_6;
  
  sStack_6 = 0;
  __trap_write_constant_to_param(&sStack_6);
  return (int)sStack_6;
}

/* @k10d check_kernel_call_success_10459fea @ 0x10459fea
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Calls an unknown kernel wrapper and returns true if it reports success (zero).
 * summary:
 *   Invokes allocate_kernel_object_1000e4e0 and compares its return value to zero,
 *   returning a boolean. The callee is not identified, so the specific kernel operation is
 *   unknown. This is a thin one-call wrapper in the RTOS wrappers module.
 * @end */

/* B-3d FIX (d329): the original (0x10459fea) is a register-forwarding trap wrapper — it traps to
 * allocate_kernel_object_1000e4e0 forwarding the AMBIENT r4 (a timeout in ticks that each caller sets
 * in the call's delay slot, `ldi #k,r4; call:d`). The decompiler dropped every caller's r4 setup AND
 * emitted (uint32_t)timeout here (stub -> 0, clobbers r4-r7), so every timed wait got timeout 0.
 * Give it a real `timeout` param and forward it; each caller now passes its recovered timeout. */
bool check_kernel_call_success_10459fea(uint32_t timeout_val)

{
  return __trap_allocate_kernel_object_1000e4e0(timeout_val) == 0;
}

/* @k10d init_class_105a2c1c_fields @ 0x1045a0d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Initializes a class_105a2c1c object by setting a header and populating an array of
 *   fields based on a count.
 * summary:
 *   The function calls console_printf with a constant address (0x105a2c34) to initialize
 *   the object header. It then calls initialize_timeout_queue_node_10010304 to retrieve a
 *   structure containing a count (sStack_1e) and a pointer (piStack_28). It loops from
 *   index 2 to count-1, calling get_task_status_info for each index. If the result is zero,
 *   it calls console_printf again with either 0x105a2c94 or 0x105a2c64 depending on whether
 *   the pointer value is 0x5aa55aa5. This pattern is consistent with initializing an
 *   object's fields or slots.
 * @end */

void init_class_105a2c1c_fields(uint32_t param_1,void *param_2,void *param_3,void *param_4)

{
  int iVar1;
  void *pvVar2;
  /* stock frame offsets 0x48..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_48[2];
    short sStack_46;
    uint8_t pad_0_[28];
    int* piStack_28;
    uint8_t pad_1_[2];
    uint8_t auStack_22[4];
    short sStack_1e;
    uint8_t tail_[20];
  } frame_;
  console_printf((void *)0x105a2c34/*ROM*/,param_2,param_3,param_4);
  __trap_initialize_timeout_queue_node_10010304(frame_.auStack_22);
  pvVar2 = (void *)0x2;
  if (2 < frame_.sStack_1e) {
    do {
      iVar1 = __trap_get_task_status_info((int)(short)(intptr_t)pvVar2,frame_.auStack_48);
      if (iVar1 == 0) {
        if (*frame_.piStack_28 == 0x5aa55aa5) {
          console_printf((void *)0x105a2c94/*ROM*/,pvVar2,(void *)(int)frame_.sStack_46,param_4);
        }
        else {
          console_printf((void *)0x105a2c64/*ROM*/,pvVar2,(void *)(int)frame_.sStack_46,param_4);
        }
      }
      pvVar2 = (void *)((int)pvVar2 + 1);
    } while ((int)pvVar2 < (int)frame_.sStack_1e);
  }
  return;
}
