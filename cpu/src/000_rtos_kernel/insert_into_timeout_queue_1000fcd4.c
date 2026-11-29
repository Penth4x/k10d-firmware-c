/* @k10d insert_into_timeout_queue_1000fcd4 @ 0x1000fcd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x1000fd10) overlaps instruction at (ram,0x1000fd0e)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void insert_into_timeout_queue_1000fcd4(uint32_t *new_node)

{
  uint32_t *cursor;
  uint remaining_timeout;
  uint node_timeout;

  if (_DAT_6a0036bc == (uint32_t)(uintptr_t)&DAT_6a0036bc) {
    /* Empty circular list: new node becomes both head and tail */
    new_node[0] = (uint32_t)(uintptr_t)&DAT_6a0036bc;
    new_node[1] = (uint32_t)(uintptr_t)&DAT_6a0036bc;
    _DAT_6a0036bc = (uint32_t)(uintptr_t)new_node;
    _DAT_6a0036c0 = (uint32_t)(uintptr_t)new_node;
  }
  else {
    cursor = (uint32_t *)(uintptr_t)_DAT_6a0036bc;
    if (_DAT_6a0036bc != (uint32_t)(uintptr_t)&DAT_6a0036bc) {
      remaining_timeout = new_node[2];
      do {
        node_timeout = cursor[2];
        if (remaining_timeout < node_timeout) {
          cursor[2] = node_timeout - remaining_timeout;
          break;
        }
        remaining_timeout -= node_timeout;
        new_node[2] = remaining_timeout;
        cursor = (uint32_t *)cursor[0];
      } while (cursor != (uint32_t *)(uintptr_t)&DAT_6a0036bc);
    }
    /* Splice new_node before cursor in the circular doubly-linked list */
    new_node[0] = (uint32_t)(uintptr_t)cursor;
    new_node[1] = cursor[1];
    *(uint32_t *)(uintptr_t)cursor[1] = (uint32_t)(uintptr_t)new_node;
    cursor[1] = (uint32_t)(uintptr_t)new_node;
  }
  return;
}
