/* @k10d storage_subsystem_init @ 0x10481720
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
#include "sdfs_locked.h"
#include "rtc_clock_mgr.h"

uint32_t storage_subsystem_init(void *param_1)

{
  struct {
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_18;
  int *piVar1;
  void *pvVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint32_t uVar7;
  char cVar8;
  char acStack_1a [2];
  piVar1 = (int *)drive_mount_table_new(0,1);
  *(int **)((int)param_1 + 4) = piVar1;
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  if (0 < iRam105ab504) {
    cVar8 = 'C';
    iVar5 = 0;
    do {
      pvVar2 = (void *)get_or_init_sram_buffer_104277bc();
      iVar3 = read_table_entry_field(pvVar2,*(int *)(iVar5 + 0x105ab504/*ROM*/));
      acStack_1a[1] = 0;
      acStack_1a[0] = cVar8;
      drive_mount_table_register(*(void **)((int)param_1 + 4),iVar3,acStack_1a);
      if (*(int *)((int)param_1 + 4) == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)((int)param_1 + 4) + 4;
      }
      cVar8 = cVar8 + '\x01';
      (((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].fn)
                (iVar3 + 8 + (int)((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].adj,iVar6,0);
      piVar1 = (int *)(iVar5 + 0x105ab508/*ROM*/);
      iVar5 = iVar5 + 4;
    } while (0 < *piVar1);
  }
  uVar4 = (uint32_t)(sdfs_driver_new((SdFsDriver *)(uintptr_t)(0)));
  *(uint32_t *)((int)param_1 + 8) = uVar4;
  iVar5 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
  uVar7 = *(uint32_t *)(iVar5 + 4);
  pvVar2 = (void *)get_or_init_sram_buffer_104277bc();
  uVar4 = read_table_entry_field(pvVar2,0xcd);
  sdfs_drive_table_new(&_cfg_18.uStack_18);
  _cfg_18.uStack_18 = *(uint32_t *)((int)param_1 + 4);
  iVar5 = **(int **)((int)param_1 + 8);
  _cfg_18.uStack_14 = uVar7;
  _cfg_18.uStack_10 = uVar4;
  (((vtbl_entry*)(iVar5))[2].fn)
            ((int)*(int **)((int)param_1 + 8) + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_18.uStack_18);
  iVar5 = (uint32_t)(sdfs_locked_new((SdFsLocked *)(uintptr_t)(0)));
  *(int *)((int)param_1 + 0xc) = iVar5;
  *(uint32_t *)(iVar5 + 8) = *(uint32_t *)((int)param_1 + 8);
  iVar5 = **(int **)((int)param_1 + 0xc);
  (((vtbl_entry*)(iVar5))[2].fn)((int)*(int **)((int)param_1 + 0xc) + (int)((vtbl_entry*)(iVar5))[2].adj,0);
  uVar4 = (uint32_t)(format_service_new(0));
  *(uint32_t *)((int)param_1 + 0x10) = uVar4;
  _cfg_18.uStack_c = *(uint32_t *)((int)param_1 + 4);
  iVar5 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar5))[2].fn)
            ((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar5))[2].adj,&_cfg_18.uStack_c);
  piVar1 = (int *)usb_host_channel_new(0);
  *(int **)((int)param_1 + 0x14) = piVar1;
  uVar4 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  sdfs_drive_table_delete(&_cfg_18.uStack_18,2);
  return uVar4;
}
