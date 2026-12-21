/* @k10d dispatch_display_mode_command @ 0x1042ecc0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_activity_led_driver.h"
#include "battery_monitor.h"
#include "top_lcd_subsystem.h"
#include "osd_display_driver.h"
#include "settings_snapshot.h"
#include "cpucom_fwinfo_channel.h"
#include "cpucom_status_ctx.h"
#include "osd_blitter.h"
#include "service_registry.h"
#include "spi_reg_driver.h"

uint32_t dispatch_display_mode_command(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  void *pvVar5;
  int iVar6;
  uint32_t uVar7;
  
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = cpucom_fwinfo_get_hi3_byte4((CpucomFwInfoChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x70))));
    uVar4 = cpucom_fwinfo_get_lo5_byte4((CpucomFwInfoChannel *)(uintptr_t)(*(int **)(param_1 + 0x70)));
    uVar4 = (iVar3 << 5 | uVar4) & 0xff;
    goto LAB_1042ed4c;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar4 = cpucom_fwinfo_get_u32_0((CpucomFwInfoChannel *)(uintptr_t)(*(int **)(param_1 + 0x70)));
    goto LAB_1042ed4c;
  case 2:
  case 6:
  case 7:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
    return 0x81;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = osd_blitter_get_sensor();
    osd_display_driver_init_lcd_panel((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)));
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = osd_blitter_get_sensor();
    iVar6 = *(int *)(iVar3 + 4);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 0) {
      osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)(iVar6));
    }
    else {
      osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)((uint32_t)iVar6));
    }
    break;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    pvVar5 = (void *)service_registry_get_instance();
    uVar7 = service_registry_lookup(pvVar5,0xa9);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 0) {
      spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)uVar7);
    }
    else {
      spi_reg_driver_reset_pin_high((SpiRegDriver *)(uintptr_t)uVar7);
    }
    break;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    pvVar5 = (void *)service_registry_get_instance();
    pvVar5 = (void *)service_registry_lookup(pvVar5,0xcd);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 0) {
      sd_activity_led_driver_off((SdActivityLedDriver *)(void *)(pvVar5));
    }
    else {
      sd_activity_led_driver_on((SdActivityLedDriver *)(void *)(pvVar5));
    }
    break;
  case 0xe:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
    uVar7 = *(uint32_t *)(iVar3 + 8);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    battery_monitor_set_muted((BatteryMonitor *)(uintptr_t)(uVar7),iVar3 != 0);
    break;
  case 0xf:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
    iVar3 = battery_monitor_is_muted((BatteryMonitor *)(uintptr_t)(*(uint32_t *)(iVar3 + 8)));
    uVar4 = (uint)(iVar3 != 0);
LAB_1042ed4c:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4, 0);
    break;
  default:
    return 0x81;
  }
  return 0;
}
