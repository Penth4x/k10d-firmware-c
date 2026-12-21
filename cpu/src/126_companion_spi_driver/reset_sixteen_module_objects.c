/* @k10d reset_sixteen_module_objects @ 0x10438f90
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates through 16 singleton getters and invokes virtual slot 2 on each returned
 *   object with argument 0.
 * summary:
 *   The function calls 16 distinct accessor functions
 *   (ui_screen_mgr_get_instance through get_or_init_singleton_object_10516bf2)
 *   to obtain object pointers. For each pointer, it performs a Cfront-style virtual call to
 *   slot 2 (offset 0x1c in the vtable) with the object as 'this' and 0 as the first
 *   argument. This pattern typically indicates a reset, clear, or initialization operation
 *   applied to a collection of subsystem modules.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "top_lcd_subsystem.h"
#include "camera_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "media_root_mgr.h"
#include "factory_test_host_mgr.h"
#include "service_ctrl_mgr.h"
#include "rtc_clock_mgr.h"
#include "settings_dispatcher_mgr.h"
#include "cpucom_mgr.h"
#include "cpucom_channel_mgr.h"
#include "osd_blitter.h"
#include "screen_manager_holder.h"
#include "ui_screen_mgr.h"

void reset_sixteen_module_objects(uint32_t param_x0, uint32_t param_x1)

{
  int *piVar1;
  
  piVar1 = (int *)ui_screen_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)nv_settings_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)camera_settings_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)rtc_clock_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)osd_blitter_get_sensor();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)cpucom_channel_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)media_root_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)cpucom_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)cpucom_cam_ctrl_mgr_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_104fb12e();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)get_or_init_singleton_object_10516bf2();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)screen_mgr_holder_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)settings_disp_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)top_lcd_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)service_ctrl_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)factory_test_host_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  return;
}
