/* @k10d dispatch_command_by_id_1042c170 @ 0x1042c170
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "cpucom_dispatch_139.h"
#include "rtos_event_flag.h"
#include "event_ctx_subsys_mgr.h"
#include "service_ctrl_mgr.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_camera_channel.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_ram_dump_pkt.h"
#include "cpucom_status_channel.h"
#include "service_ctrl.h"
#include "cpucom_svc_channel.h"
#include "console_uart.h"

/* WARNING: Instruction at (ram,0x1042d1a6) overlaps instruction at (ram,0x1042d1a4)
    */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int dispatch_command_by_id_1042c170(int param_1,uint32_t param_2,int param_3)

{
  struct {
    byte bStack_8e;
    byte bStack_8d;
    byte bStack_8c;
    byte bStack_8b;
    byte bStack_8a;
    byte bStack_89;
  
  uint8_t tail_[12];
} _cfg_8e;
  struct {
    byte bStack_b;
    byte bStack_a;
    byte bStack_9;
  } _cfg_b;
  uint8_t uVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  int *piVar5;
  cls_105a6f84 *p_f84;
  int iVar6;
  uint uVar7;
  cls_105a6eac *puVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  int iVar14;
  uint32_t uVar15;
  uint8_t *puVar16;
  uint8_t auStack_138 [4];
  int iStack_10c;
  int iStack_108;
  int iStack_104;
  int iStack_100;
  uint8_t auStack_f2 [16];
  byte abStack_e2 [16];
  byte abStack_d2 [34];
  byte abStack_b0 [34];
  cls_105a6f84 aiStack_88;
  cls_105a6f84 aiStack_7c;
  union { cls_105a6c6c obj; uint8_t raw[36]; } auStack_70;
  cls_105a6f3c auStack_4c;
  cls_105a6eac auStack_44;
  cls_105a6eac auStack_3c;
  cls_105a6eac auStack_34;
  cls_105a6eac auStack_2c;
  cls_105a6eac auStack_24;
  cls_105a6eac auStack_1c;
  union { cls_105a6eac obj; uint8_t raw[9]; } auStack_14;
  puVar16 = auStack_138;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar6 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), (int)(1));
  bVar4 = false;
  if ((iVar6 == 2) || (iVar6 == 3)) {
    bVar4 = true;
  }
  if (!bVar4) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    p_f84 = &aiStack_88;
    cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(p_f84));
    cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),p_f84);
    uVar12 = cpucom_pkt_n_get_word2((CpucomPktN *)(uintptr_t)(p_f84));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, 0);
    uVar12 = cpucom_pkt_n_get_byte6((CpucomPktN *)(uintptr_t)(p_f84));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, 1);
    uVar12 = cpucom_pkt_n_get_byte7((CpucomPktN *)(uintptr_t)(p_f84));
    iVar6 = 2;
    goto LAB_1042c27a;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    p_f84 = &aiStack_7c;
    cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(p_f84));
    cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),p_f84);
    uVar12 = cpucom_pkt_n_get_u32_0((CpucomPktN *)(uintptr_t)(p_f84));
    iVar6 = 0;
LAB_1042c27a:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, iVar6);
    cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(p_f84), 2);
    iStack_100 = 0;
    break;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    _cfg_b.bStack_b = 0;
    iVar6 = cpucom_cam_cmd_0xcf((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar11 & 0xff,(int)&_cfg_b.bStack_b);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    uVar11 = (uint)_cfg_b.bStack_b;
    goto LAB_1042c2de;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), (int)(2));
    if (iVar6 == 0) {
      iVar6 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
      uVar12 = *(uint32_t *)(iVar6 + 4);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      iVar6 = dispatch_mode_event_locked((void *)(uVar12),(uint32_t)(uVar11 & 0xff),(uint32_t)(uVar9 & 0xff),(uint32_t)(uVar7 & 0xff));
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042c36a;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_ctrl_cmd_0x71((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (char *)(param_1 + 8));
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    goto joined_r0x1042c538;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
    cpucom_ram_dump_pkt_new((CpucomRamDumpPkt *)(&auStack_70.obj));
    cpucom_status_get_pkt_q((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),&auStack_70.obj);
    uVar11 = 0;
    iStack_108 = 7;
    do {
      uVar12 = cpucom_ram_dump_pkt_mask_byte((CpucomRamDumpPkt *)(auStack_70.raw), (int)(uVar11 & 0xff), (byte)(0xff));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, uVar11);
      uVar12 = cpucom_ram_dump_pkt_mask_byte((CpucomRamDumpPkt *)(auStack_70.raw), (int)(uVar11 + 1 & 0xff), (byte)(0xff));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, uVar11 + 1);
      uVar12 = cpucom_ram_dump_pkt_mask_byte((CpucomRamDumpPkt *)(auStack_70.raw), (int)(uVar11 + 2 & 0xff), (byte)(0xff));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, uVar11 + 2);
      uVar12 = cpucom_ram_dump_pkt_mask_byte((CpucomRamDumpPkt *)(auStack_70.raw), (int)(uVar11 + 3 & 0xff), (byte)(0xff));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar12, uVar11 + 3);
      uVar11 = uVar11 + 4;
      iStack_108 = iStack_108 + -1;
    } while (-1 < iStack_108);
    cpucom_ram_dump_pkt_delete((CpucomRamDumpPkt *)(&auStack_70.obj),2);
    iStack_100 = 0;
    break;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_temp_pkt_new((CpucomTempPkt *)(uintptr_t)(&auStack_4c));
    cpucom_status_get_pkt_s((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),&auStack_4c);
    iVar6 = cpucom_temp_pkt_get_field((CpucomTempPkt *)(uintptr_t)(&auStack_4c), 0);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6, 0);
    cpucom_temp_pkt_delete((CpucomTempPkt *)(uintptr_t)(&auStack_4c), 2);
    iStack_100 = 0;
    break;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_ctrl_cmd_0x7b((CpucomCtrlChannel *)(uintptr_t)((CpucomSvcChannel *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14))), (char *)(param_1 + 8));
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
joined_r0x1042c538:
    if (iStack_100 == 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    break;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar12 = *(uint32_t *)(param_1 + 0x10);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    invoke_virtual_two_byte_write((int *)(uVar12),(uint)(uVar11 & 0xffff));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 9:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar11 = read_two_virtual_values_and_combine(*(int **)(param_1 + 0x10));
    goto LAB_1042ccc6;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(1),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_44;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = 0x15;
    goto LAB_1042c67e;
  case 0xc:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(2),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0xd:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_3c;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = 0x11;
    goto LAB_1042c67e;
  case 0xe:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(3),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0xf:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_34;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = 0x17;
    goto LAB_1042c67e;
  case 0x10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(7),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x11:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = read_field_from_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(7));
    uVar11 = (uint)(iVar6 == 1);
    goto LAB_1042ccc6;
  case 0x12:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(8),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x13:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = read_field_from_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(8));
    if (iVar6 == 1) {
      uVar11 = 1;
    }
    else {
      uVar11 = 0;
    }
    goto LAB_1042ccc6;
  case 0x14:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(9),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x15:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = read_field_from_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(9));
    if (iVar6 == 1) {
      uVar11 = 1;
    }
    else {
      uVar11 = 0;
    }
    goto LAB_1042ccc6;
  case 0x16:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(10),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x17:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = read_field_from_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(10));
    if (iVar6 == 1) {
      uVar11 = 1;
    }
    else {
      uVar11 = 0;
    }
    goto LAB_1042ccc6;
  case 0x18:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(4),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x19:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_2c;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = 0x18;
    goto LAB_1042c67e;
  case 0x1a:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(5),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x1b:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_24;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = 0x19;
    goto LAB_1042c67e;
  case 0x1c:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(6),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
    goto joined_r0x1042c78e;
  case 0x1d:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_1c;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = 0x1a;
LAB_1042c67e:
    iVar6 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(puVar8), iVar6);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6, 0);
LAB_1042d008:
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(puVar8), 2);
    iStack_100 = 0;
    break;
  case 0x1e:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    write_byte_to_virtual_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(0xb),(uint)(iVar6 != 0));
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), (uint)(1));
    iVar6 = cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(*(int **)(param_1 + 0x10)), (char *)(param_1 + 8));
joined_r0x1042c78e:
    if (iVar6 == 0) {
LAB_1042c36a:
      iStack_100 = 0x82;
    }
    else {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
LAB_1042c5c2:
      iStack_100 = 0;
    }
    break;
  case 0x1f:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = read_field_from_object((int *)(*(uint32_t *)(param_1 + 0x10)),(int)(0xb));
    if (iVar6 == 1) {
      uVar11 = 1;
    }
    else {
      uVar11 = 0;
    }
LAB_1042ccc6:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    goto LAB_1042c5c2;
  case 0x20:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    iVar10 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    uVar13 = *(uint32_t *)(iVar10 + 4);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = svc_transport_pack_and_write_companion((ServiceCtrl *)(uintptr_t)(uVar13),uVar12,uVar11 & 0xffff,iVar6 + 8);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    break;
  case 0x21:
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    if (uVar11 == (uVar11 & 0xfffffffc)) {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar11 = uVar11 >> 2;
    }
    else {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar11 = (uVar11 >> 2) + 1;
    }
    console_trace_enter_noop(0);
    console_trace_exit_noop(0);
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar11);
    iVar6 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    uVar15 = *(uint32_t *)(iVar6 + 4);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar13 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    iVar6 = svc_transport_unpack_be32_words((ServiceCtrl *)(uintptr_t)(uVar15),uVar12,uVar11 & 0xffff,uVar13);
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    else {
      iStack_100 = 0;
    }
    break;
  case 0x22:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    if (uVar11 == (uVar11 & 0xfffffffe)) {
      iVar6 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      iVar10 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
      uVar12 = *(uint32_t *)(iVar10 + 4);
      uVar13 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      iVar6 = svc_eeprom_pack_and_write_body((ServiceCtrl *)(uintptr_t)(uVar12),uVar13,uVar11 & 0xffff,iVar6 + 8);
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042ce6c;
  case 0x23:
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    if (uVar11 == (uVar11 & 0xfffffffe)) {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      if (uVar11 == (uVar11 & 0xfffffffc)) {
        uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
        uVar11 = uVar11 >> 2;
      }
      else {
        uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
        uVar11 = (uVar11 >> 2) + 1;
      }
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar11);
      iVar6 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
      uVar15 = *(uint32_t *)(iVar6 + 4);
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar13 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      iVar6 = svc_eeprom_read_body_unpack((ServiceCtrl *)(uintptr_t)(uVar15),uVar12,uVar11 & 0xffff,uVar13);
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042ce6c;
  case 0x24:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    svc_eeprom_commit_reload((ServiceCtrl *)(uintptr_t)(*(uint32_t *)(iVar6 + 4)));
    goto LAB_1042c5c2;
  case 0x25:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    svc_cpu_adj_flg_clear((ServiceCtrl *)(uintptr_t)(*(uint32_t *)(iVar6 + 4)));
    goto LAB_1042c5c2;
  case 0x26:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar6 == 0) {
      cpucom_cam_cmd_0x81((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x20))));
    }
    else {
      cpucom_cam_cmd_0x80((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x20))));
    }
    goto LAB_1042c5c2;
  case 0x27:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    puVar8 = &auStack_14.obj;
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(puVar8));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar8);
    iVar6 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(puVar8), 8);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6, 0);
    goto LAB_1042d008;
  case 0x28:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    piVar5 = *(int **)(param_1 + 0x20);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = cpucom_cam_cmd_0x82((CpucomCameraChannel *)(uintptr_t)(piVar5), (uint)(iVar6 != 0));
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    else {
      iStack_100 = 0;
    }
    break;
  case 0x29:
    goto LAB_1042ce6c;
  case 0x2a:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if ((4 < uVar11) && (uVar11 < 0x10)) {
      piVar5 = *(int **)(param_1 + 0x20);
      uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      iVar6 = cpucom_cam_cmd_0x87((CpucomCameraChannel *)(uintptr_t)(piVar5), (char)uVar11,uVar9 & 0xffff);
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042ce6c;
  case 0x2b:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (5 < uVar11) goto LAB_1042ce6c;
    _cfg_b.bStack_a = 0;
    iVar6 = cpucom_cam_cmd_0xc8((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar11 & 0xff,(int)&_cfg_b.bStack_a);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    uVar11 = (uint)_cfg_b.bStack_a;
    goto LAB_1042c2de;
  case 0x2c:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    piVar5 = *(int **)(param_1 + 0x20);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = cpucom_cam_cmd_0x83((CpucomCameraChannel *)(uintptr_t)(piVar5), uVar11 & 0xff);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    break;
  case 0x2d:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if ((uVar11 < 0xb) || (uVar11 == 0xff)) {
      iVar6 = cpucom_cam_cmd_0x84((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar11 & 0xff);
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042ce6c;
  case 0x2e:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if ((uVar11 < 4) || (uVar11 == 0xff)) {
      iVar6 = cpucom_cam_cmd_0x85_buf((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar11 & 0xff);
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042ce6c;
  case 0x2f:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = 0;
    iVar10 = 3;
    do {
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6);
      auStack_f2[iVar6] = (char)uVar12;
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6 + 1);
      auStack_f2[iVar6 + 1] = (char)uVar12;
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6 + 2);
      auStack_f2[iVar6 + 2] = (char)uVar12;
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar6 + 3);
      auStack_f2[iVar6 + 3] = (char)uVar12;
      iVar10 = iVar10 + -1;
      iVar6 = iVar6 + 4;
    } while (-1 < iVar10);
    iVar6 = cpucom_cam_cmd_0x85((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), auStack_f2);
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    else {
      iStack_100 = 0;
    }
    break;
  case 0x30:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
    iVar6 = cpucom_cam_cmd_0xc0((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), (int)abStack_e2);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    iVar6 = 0;
    iVar10 = 3;
    do {
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)abStack_e2[iVar6], iVar6);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)abStack_e2[iVar6 + 1], iVar6 + 1);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)abStack_e2[iVar6 + 2], iVar6 + 2);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)abStack_e2[iVar6 + 3], iVar6 + 3);
      iVar10 = iVar10 + -1;
      iVar6 = iVar6 + 4;
    } while (-1 < iVar10);
    break;
  case 0x31:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (uVar11 < 8) {
      iVar6 = cpucom_cam_cmd_0x88((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar11 & 0xff);
      if (iVar6 != 0) {
        return 0;
      }
      return 0x82;
    }
    goto LAB_1042ce6c;
  case 0x32:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x12);
    iVar6 = cpucom_cam_cmd_0xc1((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), (int)abStack_d2);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    iVar14 = 0;
    iStack_104 = 3;
    iVar10 = 0;
    iVar6 = 1;
    do {
      bVar2 = abStack_d2[iVar6];
      bVar3 = abStack_d2[iVar10];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14);
      bVar2 = abStack_d2[iVar6 + 2];
      bVar3 = abStack_d2[iVar10 + 2];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14 + 1);
      bVar2 = abStack_d2[iVar6 + 4];
      bVar3 = abStack_d2[iVar10 + 4];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14 + 2);
      bVar2 = abStack_d2[iVar6 + 6];
      bVar3 = abStack_d2[iVar10 + 6];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14 + 3);
      iVar14 = iVar14 + 4;
      iVar10 = iVar10 + 8;
      iVar6 = iVar6 + 8;
      iStack_104 = iStack_104 + -1;
    } while (-1 < iStack_104);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)abStack_d2[0x20], 0x10);
    uVar11 = (uint)abStack_d2[0x21];
    iVar6 = 0x11;
    goto LAB_1042d71c;
  case 0x33:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x12);
    iVar6 = cpucom_cam_cmd_0xc7((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), (int)abStack_b0);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    iVar14 = 0;
    iStack_10c = 3;
    iVar10 = 0;
    iVar6 = 1;
    do {
      bVar2 = abStack_b0[iVar6];
      bVar3 = abStack_b0[iVar10];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14);
      bVar2 = abStack_b0[iVar6 + 2];
      bVar3 = abStack_b0[iVar10 + 2];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14 + 1);
      bVar2 = abStack_b0[iVar6 + 4];
      bVar3 = abStack_b0[iVar10 + 4];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14 + 2);
      bVar2 = abStack_b0[iVar6 + 6];
      bVar3 = abStack_b0[iVar10 + 6];
      puVar16[3] = 0;
      uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)bVar2,(uint)bVar3,0,puVar16[3]);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar14 + 3);
      iVar14 = iVar14 + 4;
      iVar10 = iVar10 + 8;
      iVar6 = iVar6 + 8;
      iStack_10c = iStack_10c + -1;
    } while (-1 < iStack_10c);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)abStack_b0[0x20], 0x10);
    uVar11 = (uint)abStack_b0[0x21];
    iVar6 = 0x11;
    goto LAB_1042d71c;
  case 0x34:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (7 < uVar11) goto LAB_1042ce6c;
    iVar6 = cpucom_cam_cmd_0xcc((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), (char)uVar11,(int)&_cfg_8e.bStack_8e);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    puVar16[3] = 0;
    uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)_cfg_8e.bStack_8d,(uint)_cfg_8e.bStack_8e,0,puVar16[3]);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    puVar16[3] = 0;
    uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)_cfg_8e.bStack_8b,(uint)_cfg_8e.bStack_8c,0,puVar16[3]);
    iVar6 = 1;
    goto LAB_1042d71c;
  case 0x35:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    piVar5 = *(int **)(param_1 + 0x20);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = cpucom_cam_cmd_0xc9((CpucomCameraChannel *)(uintptr_t)(piVar5), uVar11 & 0xff,(int)&_cfg_8e.bStack_8a);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    puVar16[3] = 0;
    uVar11 = pack_four_bytes_big_endian_1042b9ee(param_1,(uint)_cfg_8e.bStack_89,(uint)_cfg_8e.bStack_8a,0,puVar16[3]);
    goto LAB_1042c2de;
  case 0x36:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    _cfg_b.bStack_9 = 0;
    iVar6 = cpucom_cam_cmd_0xc2((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), (int)&_cfg_b.bStack_9);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    uVar11 = (uint)_cfg_b.bStack_9;
LAB_1042c2de:
    iVar6 = 0;
LAB_1042d71c:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, iVar6);
    break;
  case 0x37:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    piVar5 = *(int **)(param_1 + 0x20);
    iVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = cpucom_cam_cmd_0x8e((CpucomCameraChannel *)(uintptr_t)(piVar5), (uint)(iVar6 != 0),(char)uVar12);
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    else {
      iStack_100 = 0;
    }
    break;
  case 0x38:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = cpucom_cam_cmd_0x8f((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)));
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    break;
  case 0x39:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar6 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    iVar10 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    uVar13 = *(uint32_t *)(iVar10 + 4);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar6 = svc_eeprom_pack_and_write_lens((ServiceCtrl *)(uintptr_t)(uVar13),uVar12,uVar11 & 0xffff,iVar6 + 8);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    break;
  case 0x3a:
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    if (uVar11 == (uVar11 & 0xfffffffc)) {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar11 = uVar11 >> 2;
    }
    else {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar11 = (uVar11 >> 2) + 1;
    }
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar11);
    iVar6 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
    uVar15 = *(uint32_t *)(iVar6 + 4);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar13 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    iVar6 = svc_eeprom_read_lens_unpack((ServiceCtrl *)(uintptr_t)(uVar15),uVar12,uVar11 & 0xffff,uVar13);
    iStack_100 = 0;
    if (iVar6 == 0) {
      iStack_100 = 0x82;
    }
    break;
  default:
LAB_1042ce6c:
    iStack_100 = 0x83;
  }
  return iStack_100;
}
