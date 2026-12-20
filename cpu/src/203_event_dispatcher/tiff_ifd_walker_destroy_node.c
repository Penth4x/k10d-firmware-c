/* @k10d tiff_ifd_walker_destroy_node @ 0x1049a296
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Recursively destroys an object and its child objects, then invokes a final cleanup
 *   virtual method.
 * summary:
 *   The function takes a pointer to an object pointer (param_2). It iterates through a
 *   linked list of child objects (accessed via offset 0x30), calling a virtual method at
 *   vtable offset 0x2c on each child. For each child, it recursively destroys any sub-
 *   children (offset 2) and then advances to the next sibling. After processing all
 *   children, it recursively destroys the object at offset 0x2c, calls a cleanup function
 *   (iterate_and_invoke_virtual_method), invokes a virtual method at vtable offset 0xc with
 *   argument 3, and finally nulls out the pointer in param_2. The pattern is consistent
 *   with a recursive destructor or cleanup routine for a tree-like data structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void tiff_ifd_walker_destroy_node(void *param_1,int *param_2)

{
  int iVar1;
  uint16_t *puVar2;
  uint uVar3;
  int *piVar4;
  int auStack_10[2];
  
  iVar1 = *param_2;
  if ((iVar1 != 0) && (piVar4 = *(int **)(iVar1 + 0x30), piVar4 != (int *)0x0)) {
    puVar2 = (uint16_t *)peek_queue_head(iVar1);
    if (puVar2 != (uint16_t *)0x0) {
      do {
        iVar1 = (((vtbl_entry*)(*piVar4))[5].fn)((int)((vtbl_entry*)(*piVar4))[5].adj + (int)piVar4,*puVar2)
        ;
        if ((iVar1 != 0) && (uVar3 = 0, *(int *)(puVar2 + 2) != 0)) {
          do {
            auStack_10[0] = read_array_element_by_index((int)puVar2,uVar3);
            tiff_ifd_walker_destroy_node(param_1,&auStack_10[0]);
            uVar3 = uVar3 + 1;
          } while (uVar3 < *(uint *)(puVar2 + 2));
        }
        puVar2 = (uint16_t *)pop_queue_head(*param_2);
      } while (puVar2 != (uint16_t *)0x0);
    }
    auStack_10[1] = *(int *)(*param_2 + 0x2c);
    tiff_ifd_walker_destroy_node(param_1,&auStack_10[1]);
    iterate_and_invoke_virtual_method(*param_2);
    iVar1 = *param_2;
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x34)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x34) + 8) + iVar1,3);
    }
    *param_2 = 0;
  }
  return;
}
