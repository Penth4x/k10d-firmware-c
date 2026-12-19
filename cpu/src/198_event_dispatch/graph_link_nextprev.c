/* @k10d graph_link_nextprev @ 0x104941c2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed insert_node_into_list)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Inserts a new node containing two parameters into a doubly-linked list structure.
 * summary:
 *   The function allocates an 8-byte node on the heap and stores param_2 and param_3 into
 *   it. It then calls forward_struct_and_second_field, passing the list head pointer
 *   (param_1 + 0x30) and the new node, to perform the insertion. If param_1 equals param_2,
 *   it delegates to console_printf instead. The loop checking offsets 0x30 and 0x34 appears
 *   to be a list integrity check or traversal.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void graph_link_nextprev(int raw_self, int node_a, int node_b, void *arg4)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int *node_ptr;

  if (node_a == raw_self) {
    console_printf(&DAT_105b49c4/*ROM*/, (void *)node_a, (void *)node_b, arg4);
  }

  node_ptr = (int *)self->next_links.begin;
  if ((uint32_t)(uintptr_t)node_ptr != (uint32_t)(uintptr_t)self->next_links.end) {
    do {
      node_ptr = node_ptr + 1;
    } while ((uint32_t)(uintptr_t)node_ptr != (uint32_t)(uintptr_t)self->next_links.end);
  }

  node_ptr = (int *)heap_alloc((void *)8);
  *node_ptr = node_a;
  node_ptr[1] = node_b;
  forward_struct_and_second_field((int *)&self->next_links, &node_ptr);
}
