/* @k10d link_node_into_list @ 0x10011b7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void link_node_into_list(int *node_pair)

{
  int *node;
  int *next_node;

  node = (int *)*node_pair;
  next_node = (int *)node_pair[1];
  node[1] = (int)next_node;
  *next_node = (int)node;
  return;
}
