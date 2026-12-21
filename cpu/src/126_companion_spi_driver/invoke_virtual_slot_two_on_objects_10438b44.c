/* @k10d invoke_virtual_slot_two_on_objects_10438b44 @ 0x10438b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "core_periph_subsys_mgr.h"
#include "spi_reg_subsys_mgr.h"
#include "nor_flash_subsys_mgr.h"
#include "eeprom_subsys_mgr.h"
#include "display_engine_subsys_mgr.h"
#include "camera_hw_subsystem_mgr.h"
#include "usb_hdc_subsystem.h"

void invoke_virtual_slot_two_on_objects_10438b44(uint32_t caller_obj_ptr, uint32_t unused_flag)

{
  int *singleton_obj;
  vtbl_entry *vtable;

  singleton_obj = (int *)core_periph_subsys_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)get_or_init_singleton_object_104468ae();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)camera_hw_subsystem_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)display_engine_subsys_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)nor_flash_subsys_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)spi_reg_subsys_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)eeprom_subsys_mgr_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);

  singleton_obj = (int *)usb_hdc_subsystem_get_instance();
  vtable = (vtbl_entry *)(*singleton_obj);
  vtable[2].fn((int)singleton_obj + vtable[2].adj, 0);
}
