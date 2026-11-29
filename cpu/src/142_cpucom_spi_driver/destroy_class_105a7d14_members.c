/* @k10d destroy_class_105a7d14_members @ 0x10465728
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Destroys the member objects of a class_105a7d14 instance by calling their cleanup and
 *   virtual methods.
 * summary:
 *   The function takes a pointer to a class_105a7d14 object (param_1) and systematically
 *   destroys its members. It calls call_kernel_with_short_id on the member at offset 0x24,
 *   then a series of functions on the member at offset 0xc. It also calls functions on
 *   members at offsets 0x10 and 0x14, including several virtual method calls on the object
 *   at offset 0x14 and a virtual call on the object at offset 0x18. Finally, it calls
 *   check_kernel_call_success_10459d88 on the member at offset 0x24. This pattern is
 *   consistent with a member-destruction routine for a complex object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void destroy_class_105a7d14_members(void *obj)

{
  int vtbl_ptr;

  call_kernel_with_short_id(*(uint32_t **)((int)obj + 0x24));
  write_three_words_to_param(*(void **)((int)obj + 0xc));
  invoke_object_method_at_offset_0x14(*(void **)((int)obj + 0xc));
  call_subobject_method_at_offset_0x14_10440724(*(void **)((int)obj + 0xc));
  call_helper_on_field_0x18_1044080e(*(void **)((int)obj + 0xc));
  invoke_object_method_at_offset_0x18_1044087a(*(void **)((int)obj + 0xc));
  call_subroutine_on_field_0x18_104407d8(*(void **)((int)obj + 0xc));
  call_helper_on_offset_0x10(*(void **)((int)obj + 0xc));
  call_subroutine_on_field_0x10(*(void **)((int)obj + 0xc));
  clear_low_bit_at_offset_0x20(*(void **)((int)obj + 0xc));
  clear_flag_with_notify(*(void **)((int)obj + 0x10));
  set_flag2_with_notify(*(void **)((int)obj + 0x10));

  /* Virtual call: vtable entry [12] on sub-object at offset 0x14 */
  vtbl_ptr = *(int *)(*(int *)((int)obj + 0x14) + 4);
  ((vtbl_entry *)vtbl_ptr)[12].fn(*(int *)((int)obj + 0x14) + (int)((vtbl_entry *)vtbl_ptr)[12].adj);

  clear_flag_if_active(*(void **)((int)obj + 0x14));

  /* Virtual call: vtable entry [9] on sub-object at offset 0x14 */
  vtbl_ptr = *(int *)(*(int *)((int)obj + 0x14) + 4);
  ((vtbl_entry *)vtbl_ptr)[9].fn(*(int *)((int)obj + 0x14) + (int)((vtbl_entry *)vtbl_ptr)[9].adj);

  /* Virtual call: vtable entry [16] on sub-object at offset 0x14 */
  vtbl_ptr = *(int *)(*(int *)((int)obj + 0x14) + 4);
  ((vtbl_entry *)vtbl_ptr)[16].fn(*(int *)((int)obj + 0x14) + (int)((vtbl_entry *)vtbl_ptr)[16].adj);

  /* Virtual call: vtable entry [5] on sub-object at offset 0x18 */
  vtbl_ptr = *(int *)(*(int *)((int)obj + 0x18) + 4);
  ((vtbl_entry *)vtbl_ptr)[5].fn(*(int *)((int)obj + 0x18) + (int)((vtbl_entry *)vtbl_ptr)[5].adj);

  check_kernel_call_success_10459d88(*(uint32_t **)((int)obj + 0x24));
}
