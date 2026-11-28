/* @k10d allocate_and_init_object_104962b8 @ 0x104962b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a new object via cls_105b8a9c_new and invokes its virtual constructor with
 *   param_2.
 * summary:
 *   Calls cls_105b8a9c_new(0) to obtain a pointer to a newly allocated object. It then
 *   performs a virtual call to slot 10 (offset 0x84) of the object's vtable, passing
 *   param_2 and 0 as arguments, which typically serves as an initialization or constructor
 *   routine. Returns the pointer to the initialized object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int allocate_and_init_object_104962b8(void *unused_ctx, uint32_t init_arg)

{
  int obj_ptr;
  vtbl_entry *vtbl;

  obj_ptr = (int)cls_105b8a9c_new((cls_105b8a9c *)0x0);
  vtbl = (vtbl_entry *)(*(int *)(obj_ptr + 0xc));
  vtbl[16].fn(vtbl[16].adj + obj_ptr, init_arg, 0);
  return obj_ptr;
}
