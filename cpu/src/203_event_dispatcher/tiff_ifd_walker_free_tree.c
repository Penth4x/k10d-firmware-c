/* @k10d tiff_ifd_walker_free_tree @ 0x1049a1c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Stores param_2 on the stack and forwards both arguments to tiff_ifd_walker_destroy_node.
 * summary:
 *   The function takes a pointer and an integer, places the integer in a local stack
 *   variable, and calls tiff_ifd_walker_destroy_node with the pointer and the address of that local.
 *   It acts as a thin wrapper or thunk around tiff_ifd_walker_destroy_node. No other side effects or
 *   globals are touched.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void tiff_ifd_walker_free_tree(void *param_1,int param_2)

{
  int iStack_4;
  
  iStack_4 = param_2;
  tiff_ifd_walker_destroy_node(param_1,&iStack_4);
  return;
}
