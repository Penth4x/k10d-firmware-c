/* @k10d invoke_virtual_slot_two_on_two_objects_104392ca @ 0x104392ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_two_on_two_objects_104392ca(uint32_t unused_arg0, uint32_t unused_arg1)
{
  int *obj;
  vtbl_entry *vtbl;

  obj = (int *)get_or_create_singleton_104e7b68();
  vtbl = (vtbl_entry *)*obj;
  vtbl[2].fn((int)obj + (int)vtbl[2].adj, 0);

  obj = (int *)get_or_init_singleton_10433180();
  vtbl = (vtbl_entry *)*obj;
  vtbl[2].fn((int)obj + (int)vtbl[2].adj, 0);
}
