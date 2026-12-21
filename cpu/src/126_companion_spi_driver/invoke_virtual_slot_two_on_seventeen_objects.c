/* @k10d invoke_virtual_slot_two_on_seventeen_objects @ 0x10438dca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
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
#include "fw_update_mgr.h"
#include "cpucom_mgr.h"
#include "cpucom_channel_mgr.h"
#include "osd_blitter.h"
#include "screen_manager_holder.h"
#include "ui_screen_mgr.h"

void invoke_virtual_slot_two_on_seventeen_objects(uint32_t this_ptr, uint32_t unused_arg)

{
  int *obj;
  vtbl_entry *vt;

  /* Dispatch vtable slot 2 (offset 16) on each of 17 singleton objects.
   * The "this" pointer is adjusted by the 16-bit signed adj field in the
   * vtable entry; the second argument is always 0. */

  obj = (int *)ui_screen_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)nv_settings_subsystem_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)camera_settings_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)rtc_clock_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)osd_blitter_get_sensor();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)cpucom_channel_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)media_root_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)cpucom_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)cpucom_cam_ctrl_mgr_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)get_or_create_singleton_object_104fb12e();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)get_or_init_singleton_object_10516bf2();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)fw_update_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)screen_mgr_holder_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)settings_disp_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)top_lcd_subsystem_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)service_ctrl_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  obj = (int *)factory_test_host_mgr_get_instance();
  vt = (vtbl_entry *)(*obj);
  vt[2].fn((int)obj + (int)vt[2].adj, 0);

  return;
}
