/* @k10d invoke_virtual_slot_two_on_objects_10438b44 @ 0x10438b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_hw_subsystem_mgr.h"
#include "usb_hdc_subsystem.h"

void invoke_virtual_slot_two_on_objects_10438b44(uint32_t caller_obj_ptr, uint32_t unused_flag)

{
  int *singleton_obj;
  vtbl_entry *vtable;

  singleton_obj = (int *)get_or_create_singleton_object_10443050();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)get_or_init_singleton_object_104468ae();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)camera_hw_subsystem_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)initialize_singleton_object_10445b64();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)get_or_init_singleton_object_10444792();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)get_or_init_sram_object_10443fc0();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)initialize_singleton_object_10444fc4();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)usb_hdc_subsystem_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);
}
