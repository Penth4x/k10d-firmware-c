/* @k10d initialize_timeout_queue_node_10010304 @ 0x10010304
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Populates a 13-word timeout queue node structure with default values from a static
 *   template.
 * summary:
 *   The function writes a sequence of 13 16-bit values into the memory block pointed to by
 *   param_1. It copies values from a static data region (DAT_10011d36 through DAT_10011d4c)
 *   and sets the second field to 0x7fff. Given the source module is the RTOS kernel and
 *   specifically handles timeout queues, this function likely initializes a node for the
 *   kernel's timeout management system. The 0x7fff value likely represents a maximum or
 *   invalid timeout value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t initialize_timeout_queue_node_10010304(uint16_t *node)

{
  /* Copy 12 halfwords from the ROM template (0x10011d36..0x10011d4c, high-to-low)
   * into the node, with field[1] fixed to 0x7fff (max/invalid timeout). */
  node[0]  = DAT_10011d4c/*ROM*/;
  node[1]  = 0x7fff;
  node[2]  = DAT_10011d4a/*ROM*/;
  node[3]  = DAT_10011d48/*ROM*/;
  node[4]  = DAT_10011d46/*ROM*/;
  node[5]  = DAT_10011d44/*ROM*/;
  node[6]  = DAT_10011d42/*ROM*/;
  node[7]  = DAT_10011d40/*ROM*/;
  node[8]  = DAT_10011d3e/*ROM*/;
  node[9]  = DAT_10011d3c/*ROM*/;
  node[10] = DAT_10011d3a/*ROM*/;
  node[11] = DAT_10011d38/*ROM*/;
  node[12] = DAT_10011d36/*ROM*/;
  return 0;
}
