/* @k10d create_and_configure_object_1047c406 @ 0x1047c406
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Creates a cls_105aaebc object, configures it via virtual calls, and conditionally
 *   registers it.
 * summary:
 *   Checks a condition via allocate_and_init_buffer_1047a5b8 on a field at offset 0x54. If
 *   true, allocates a cls_105aaebc object on the stack, calls virtual slots 2, 4, 3, and 1
 *   in sequence. Conditionally calls call_helper_with_second_field_1047a6ac if
 *   call_helper_with_offset_c_10477f30 returns non-zero on field 0x50. The object is then
 *   destroyed via the virtual destructor call (slot 1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map.h"

void create_and_configure_object_1047c406(void *param_1)

{
  uint32_t stk_frame[6];   /* frame slots Ghidra left untyped (stack0xffffffe8..) */
  int iVar1;

  iVar1 = allocate_and_init_buffer_1047a5b8(*(uint32_t *)((int)param_1 + 0x54));
  if (iVar1 != 0) {
    cluster_map_new((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    cluster_map_alloc((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)), 2, (void *)0x3e8);
    cluster_map_clear((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    iVar1 = call_helper_with_offset_c_10477f30(*(int *)((int)param_1 + 0x50),(uint32_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    if (iVar1 != 0) {
      call_helper_with_second_field_1047a6ac((int)(*(uint32_t *)((int)param_1 + 0x54)),(uint32_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    }
    cluster_map_release((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)));
    cluster_map_delete((ClusterMap *)(uintptr_t)((cls_105aaebc *)((uint8_t *)stk_frame + 0x0)), 2);
  }
  return;
}
