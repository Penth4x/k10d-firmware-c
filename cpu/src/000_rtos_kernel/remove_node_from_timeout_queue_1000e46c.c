/* @k10d remove_node_from_timeout_queue_1000e46c @ 0x1000e46c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t remove_node_from_timeout_queue_1000e46c(int node_index)
{
  int node_byte_offset;
  int node_addr;
  int prev_ptr;
  uint32_t result;

  if ((node_index < 1) || (DAT_10011d38/*ROM*/ < node_index)) {
    result = E_ID;
  }
  else {
    node_byte_offset = (short)node_index * 0x1c;
    node_addr = DAT_10011cf4/*ROM*/ + node_byte_offset;
    prev_ptr = *(int *)(node_addr + -0x1c);
    if (prev_ptr == 0) {
      result = E_NOEXS;
    }
    else {
      if (*(int *)(node_addr + -0x1c) != node_addr + -0x1c) {
        insert_into_timeout_queue_10011644((int *)(node_addr + -0x1c));
      }
      *(uint32_t *)(DAT_10011cf4/*ROM*/ + node_byte_offset + -0x1c) = 0;
      result = 0;
    }
  }
  return result;
}
