/* @k10d enqueue_timeout_event_1000d42e @ 0x1000d42e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Writes a timeout event descriptor (data, type, handler) into the next slot of a kernel
 *   timeout queue.
 * summary:
 *   Computes a pointer into a queue array using a global index counter (DAT_6a003758) and
 *   base (DAT_6a0018c0). Stores param_1 as the first field, 0x1f0030 as a type/flag, and
 *   task_exit_stub as a handler function pointer. This matches the µITRON/REALOS timeout
 *   queue insertion pattern described in the module context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void enqueue_timeout_event_1000d42e(uint32_t event_data)

{
  uint32_t *slot;

  // B-9: original is base + index*4 (byte offset, 16-bit index); the decompiled
  // pointer arithmetic &DAT_6a0018c0 + index*4 strides by 4 and lands at base + index*16.
  slot = *(uint32_t **)(&DAT_6a0018c0 + (uint)_DAT_6a003758 * 4);
  *slot = event_data;
  slot[1] = 0x1f0030;
  slot[2] = (uint32_t)task_exit_stub;
  return;
}
