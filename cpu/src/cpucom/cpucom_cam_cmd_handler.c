#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_cmd_handler.h"
#include "cpucom_channel_mgr.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"

/* @k10d cpucom_cam_cmd_handler_new @ 0x10497208
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b5524; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5524 (vtable 0x105b5524, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b5524; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x10497222) overlaps instruction at (ram,0x10497220)
    */
#include "cpucom_d1_packet.h"
#include "cpucom_be16_req.h"
#include "cpucom_camera_channel.h"
#include "core_descriptor_ops.h"
CpucomCamCmdHandler * cpucom_cam_cmd_handler_new(CpucomCamCmdHandler *self)

{
  if ((self != (CpucomCamCmdHandler *)0x0) ||
     (self = (CpucomCamCmdHandler *)heap_alloc((void *)0x10), self != (CpucomCamCmdHandler *)0x0)) {
    cls_1059e87c_new((uint32_t *)self,0xff,0x1d);
    self->vtable = 0x105b5524/*ROM*/;
    self->cam_ch = 0;
    self->ctrl_ch = 0;
  }
  return self;
}

/* @k10d cpucom_cam_cmd_handler_delete @ 0x1049724a
 * name: verified (structural evidence: stores vtable 0x105b5524 to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5524 (vtable 0x105b5524): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5524 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cpucom_cam_cmd_handler_delete(CpucomCamCmdHandler *self, uint param_2)

{
  if (self != (CpucomCamCmdHandler *)0x0) {
    self->vtable = 0x105b5524/*ROM*/;
    cls_1059e87c_delete((cls_1059e87c *)self,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d cpucom_cam_cmd_handler_init @ 0x10497280
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

uint32_t cpucom_cam_cmd_handler_init(CpucomCamCmdHandler *self, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  self->cam_ch = (void *)(uintptr_t)*(uint32_t *)(iVar1 + 0x28);
  self->ctrl_ch = (void *)(uintptr_t)*(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d cpucom_cam_cmd_handler_start @ 0x104972a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 200_menu_event_router (address-natural: after cpucom_cam_cmd_handler_init 0x10497280)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_cam_cmd_handler_start(CpucomCamCmdHandler *self, uint32_t param_x1)

{
  return 1;
}

/* @k10d cpucom_cam_cmd_handler_stop @ 0x104972a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 200_menu_event_router (address-natural: after cpucom_cam_cmd_handler_start 0x104972a4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_cam_cmd_handler_stop(CpucomCamCmdHandler *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}

/* @k10d cpucom_cam_cmd_handler_dispatch @ 0x104972aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10497d18) overlaps instruction at (ram,0x10497d16)
    */

uint32_t cpucom_cam_cmd_handler_dispatch(CpucomCamCmdHandler *self,uint32_t param_2,int param_3)

{
  struct {
    uint8_t uStack_74;
    uint8_t uStack_73;
    uint8_t uStack_72;
    uint8_t uStack_71;
    uint8_t uStack_70;
    uint8_t uStack_6f;
    uint8_t uStack_6e;
    uint8_t uStack_6d;
    uint8_t uStack_6c;
    byte bStack_6b;
    byte bStack_6a;
    byte bStack_69;
    uint8_t uStack_68;
    byte bStack_67;
    byte bStack_66;
    byte bStack_65;
    byte bStack_64;
    byte bStack_63;
    byte bStack_62;
    byte bStack_61;
    uint8_t _pad_14[2];  /* +0x14 */
    uint8_t auStack_5e[70];  /* +0x16 */
    uint8_t auStack_18[16];  /* +0x5c */
  } _cfg_74;
  struct {
    uint8_t uStack_b2;
    byte bStack_b1;
    byte bStack_b0;
    byte bStack_af;
    uint8_t uStack_ae;
    byte bStack_ad;
    byte bStack_ac;
    byte bStack_ab;
  
  uint8_t tail_[4];
} _cfg_b2;
  uint8_t uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  uint32_t uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  int *piVar16;
  int iVar17;
  uint8_t *puVar18;
  uint8_t auStack_140 [4];
  int iStack_12c;
  int iStack_128;
  int iStack_124;
  int iStack_120;
  int iStack_11c;
  int iStack_118;
  int iStack_114;
  int iStack_110;
  int iStack_10c;
  int iStack_108;
  int iStack_104;
  int iStack_100;
  uint32_t uStack_f8;
  int iStack_ec;
  int iStack_e0;
  byte abStack_dc [10];
  struct {   /* stock frame layout: the callee reads past auStack_d2 */
    uint8_t pad_lead[2];
    uint8_t auStack_d2[4];
    uint8_t auStack_ce[4];
    uint8_t auStack_ca[16];
    uint8_t uStack_ba;
    uint8_t uStack_b9;
    uint8_t uStack_b8;
    uint8_t uStack_b7;
    uint8_t uStack_b6;
    uint8_t uStack_b5;
    uint8_t uStack_b4;
    uint8_t uStack_b3;
  
  uint8_t tail_[1];
} _cfg_d2;
  struct {   /* stock frame layout: the callee reads past auStack_aa */
    uint8_t pad_lead[2];
    uint8_t auStack_aa[4];
    uint8_t auStack_a6[4];
    uint8_t auStack_a2[16];
    uint8_t uStack_92;
    uint8_t uStack_91;
  
  uint8_t tail_[28];
} _cfg_aa;
  byte abStack_90 [28];
  
  puVar18 = auStack_140;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar7 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(self->ctrl_ch)), (int)(1));
  bVar5 = false;
  if ((iVar7 == 2) || (iVar7 == 3)) {
    bVar5 = true;
  }
  if (!bVar5) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb0((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar13 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    iVar7 = cpucom_cam_cmd_0xb1((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (uint32_t)(uVar14 & 0xffff),(uint32_t)(uVar12 & 0xffff),(uint32_t)(uVar13 & 0xffff));
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    break;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb2((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 5);
    iVar7 = 0;
    iVar17 = 1;
    do {
      abStack_dc[iVar7] = 0;
      abStack_dc[iVar7 + 1] = 0;
      abStack_dc[iVar7 + 2] = 0;
      abStack_dc[iVar7 + 3] = 0;
      abStack_dc[iVar7 + 4] = 0;
      iVar17 = iVar17 + -1;
      iVar7 = iVar7 + 5;
    } while (-1 < iVar17);
    iVar7 = cpucom_cam_cmd_0xd0((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (int)abStack_dc);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)abStack_dc[1],(int)((uint)abStack_dc[0]),(int)(0),(byte)(puVar18[3]));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, 0);
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)abStack_dc[3],(int)((uint)abStack_dc[2]),(int)(0),(byte)(puVar18[3]));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, 1);
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)abStack_dc[5],(int)((uint)abStack_dc[4]),(int)(0),(byte)(puVar18[3]));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, 2);
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)abStack_dc[7],(int)((uint)abStack_dc[6]),(int)(0),(byte)(puVar18[3]));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, 3);
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)abStack_dc[9],(int)((uint)abStack_dc[8]),(int)(0),(byte)(puVar18[3]));
    iStack_104 = 4;
    goto LAB_104980cc;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar9 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar10 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    piVar16 = (int *)((uintptr_t)(self->cam_ch));
    puVar18[3] = (char)uVar10;
    if (cpucom_cam_cmd_0xb3((CpucomCameraChannel *)(uintptr_t)(piVar16), (char)uVar11,(char)uVar8,(char)uVar9,puVar18[3]) == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb4((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb5((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 9:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb6((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb7((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    cpucom_d1_packet_new((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e));
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_d1_packet_set_u16_0((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_d1_packet_set_u16_1((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    cpucom_d1_packet_set_u16_2((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    cpucom_d1_packet_set_u16_3((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    cpucom_d1_packet_set_u16_4((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
    cpucom_d1_packet_set_u16_5((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    cpucom_d1_packet_set_u16_6((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    cpucom_d1_packet_set_u16_7((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 8);
    cpucom_d1_packet_set_u16_8((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 9);
    cpucom_d1_packet_set_u16_9((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 10);
    cpucom_d1_packet_set_u16_10((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0xb);
    cpucom_d1_packet_set_u16_11((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0xc);
    cpucom_d1_packet_set_u16_12((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0xd);
    cpucom_d1_packet_set_u16_13((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0xe);
    cpucom_d1_packet_set_u16_14((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar14 & 0xffff);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0xf);
    cpucom_d1_packet_set_u32_0((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar11);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
    cpucom_d1_packet_set_u32_1((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar11);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0x11);
    cpucom_d1_packet_set_u32_2((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar11);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0x12);
    cpucom_d1_packet_set_u32_3((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), uVar11);
    iVar7 = cpucom_cam_cmd_0xd1((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (void *)(_cfg_74.auStack_5e));
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    uVar11 = cpucom_d1_packet_get_rx_u32_0((CpucomD1Packet *)(uintptr_t)((int)_cfg_74.auStack_5e));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    uVar11 = cpucom_d1_packet_get_rx_u32_1((CpucomD1Packet *)(uintptr_t)((int)_cfg_74.auStack_5e));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 1);
    uVar11 = cpucom_d1_packet_get_rx_u32_2((CpucomD1Packet *)(uintptr_t)((int)_cfg_74.auStack_5e));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 2);
    uVar11 = cpucom_d1_packet_get_rx_u32_3((CpucomD1Packet *)(uintptr_t)((int)_cfg_74.auStack_5e));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 3);
    uVar11 = cpucom_d1_packet_get_rx_u32_4((CpucomD1Packet *)(uintptr_t)((int)_cfg_74.auStack_5e));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 4);
    uVar11 = cpucom_d1_packet_get_rx_u32_5((CpucomD1Packet *)(uintptr_t)((int)_cfg_74.auStack_5e));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 5);
    cpucom_d1_packet_delete((CpucomD1Packet *)(uintptr_t)(_cfg_74.auStack_5e), 2);
    break;
  case 0xc:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    iVar7 = 0;
    iStack_e0 = 1;
    iStack_120 = 0;
    iStack_11c = 1;
    iStack_118 = 2;
    iVar17 = 3;
    do {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_d2.auStack_d2[iStack_120] = (char)((uint)uVar11 >> 0x18);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_d2.auStack_d2[iStack_11c] = (char)((uint)uVar11 >> 0x10);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_d2.auStack_d2[iStack_118] = (char)((uint)uVar11 >> 8);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_d2.auStack_d2[iVar17] = (char)uVar11;
      iVar15 = iVar7 + 1;
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ce[iStack_120] = (char)((uint)uVar11 >> 0x18);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ce[iStack_11c] = (char)((uint)uVar11 >> 0x10);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ce[iStack_118] = (char)((uint)uVar11 >> 8);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ce[iVar17] = (char)uVar11;
      iVar15 = iVar7 + 2;
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ca[iStack_120] = (char)((uint)uVar11 >> 0x18);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ca[iStack_11c] = (char)((uint)uVar11 >> 0x10);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ca[iStack_118] = (char)((uint)uVar11 >> 8);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_d2.auStack_ca[iVar17] = (char)uVar11;
      iVar7 = iVar7 + 3;
      iStack_120 = iStack_120 + 0xc;
      iVar17 = iVar17 + 0xc;
      iStack_118 = iStack_118 + 0xc;
      iStack_11c = iStack_11c + 0xc;
      iStack_e0 = iStack_e0 + -1;
    } while (-1 < iStack_e0);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    _cfg_d2.uStack_ba = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    _cfg_d2.uStack_b9 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    _cfg_d2.uStack_b8 = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    _cfg_d2.uStack_b7 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 8);
    _cfg_d2.uStack_b6 = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 8);
    _cfg_d2.uStack_b5 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 9);
    _cfg_d2.uStack_b4 = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 9);
    _cfg_d2.uStack_b3 = (char)uVar11;
    iVar7 = cpucom_cam_cmd_0xd2((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (void *)(_cfg_d2.auStack_d2),(int)&_cfg_b2.uStack_b2);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    puVar18[3] = _cfg_b2.uStack_b2;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)_cfg_b2.bStack_af,(int)((uint)_cfg_b2.bStack_b0),(int)((uint)_cfg_b2.bStack_b1),(byte)(puVar18[3]));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, 0);
    puVar18[3] = _cfg_b2.uStack_ae;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)_cfg_b2.bStack_ab,(int)((uint)_cfg_b2.bStack_ac),(int)((uint)_cfg_b2.bStack_ad),(byte)(puVar18[3]));
    iStack_104 = 1;
    goto LAB_104980cc;
  case 0xd:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    iVar7 = 0;
    iStack_ec = 1;
    iStack_12c = 0;
    iStack_128 = 1;
    iVar17 = 2;
    iStack_124 = 3;
    do {
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_aa.auStack_aa[iStack_12c] = (char)((uint)uVar11 >> 0x18);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_aa.auStack_aa[iStack_128] = (char)((uint)uVar11 >> 0x10);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_aa.auStack_aa[iVar17] = (char)((uint)uVar11 >> 8);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar7);
      _cfg_aa.auStack_aa[iStack_124] = (char)uVar11;
      iVar15 = iVar7 + 1;
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a6[iStack_12c] = (char)((uint)uVar11 >> 0x18);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a6[iStack_128] = (char)((uint)uVar11 >> 0x10);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a6[iVar17] = (char)((uint)uVar11 >> 8);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a6[iStack_124] = (char)uVar11;
      iVar15 = iVar7 + 2;
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a2[iStack_12c] = (char)((uint)uVar11 >> 0x18);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a2[iStack_128] = (char)((uint)uVar11 >> 0x10);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a2[iVar17] = (char)((uint)uVar11 >> 8);
      uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar15);
      _cfg_aa.auStack_a2[iStack_124] = (char)uVar11;
      iVar7 = iVar7 + 3;
      iStack_12c = iStack_12c + 0xc;
      iVar17 = iVar17 + 0xc;
      iStack_124 = iStack_124 + 0xc;
      iStack_128 = iStack_128 + 0xc;
      iStack_ec = iStack_ec + -1;
    } while (-1 < iStack_ec);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    _cfg_aa.uStack_92 = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    _cfg_aa.uStack_91 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    abStack_90[0] = (byte)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    abStack_90[1] = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 8);
    abStack_90[2] = (byte)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 8);
    abStack_90[3] = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 9);
    abStack_90[4 + (0)] = (byte)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 9);
    abStack_90[4 + (1)] = (char)uVar11;
    iVar7 = cpucom_cam_cmd_0xd3((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (void *)(_cfg_aa.auStack_aa),(int)abStack_90);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    iStack_104 = 0;
    iStack_100 = 1;
    iStack_114 = 0;
    iStack_110 = 3;
    iStack_10c = 2;
    iStack_108 = 1;
    iVar7 = iStack_114;
    iVar17 = iStack_110;
    iVar15 = iStack_10c;
    iVar6 = iStack_108;
    do {
      iStack_108 = iVar6;
      iStack_10c = iVar15;
      iStack_110 = iVar17;
      iStack_114 = iVar7;
      bVar2 = abStack_90[iStack_110];
      bVar3 = abStack_90[iStack_10c];
      bVar4 = abStack_90[iStack_108];
      puVar18[3] = abStack_90[iStack_114];
      uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)bVar2,(int)((uint)bVar3),(int)((uint)bVar4),(byte)(puVar18[3]));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, iStack_104);
      bVar2 = abStack_90[4 + (iStack_110)];
      bVar3 = abStack_90[4 + (iStack_10c)];
      bVar4 = abStack_90[4 + (iStack_108)];
      puVar18[3] = abStack_90[4 + (iStack_114)];
      uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)bVar2,(int)((uint)bVar3),(int)((uint)bVar4),(byte)(puVar18[3]));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, iStack_104 + 1);
      bVar2 = abStack_90[8 + (iStack_110)];
      bVar3 = abStack_90[8 + (iStack_10c)];
      bVar4 = abStack_90[8 + (iStack_108)];
      puVar18[3] = abStack_90[8 + (iStack_114)];
      uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)bVar2,(int)((uint)bVar3),(int)((uint)bVar4),(byte)(puVar18[3]));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, iStack_104 + 2);
      iStack_104 = iStack_104 + 3;
      iStack_100 = iStack_100 + -1;
      iVar7 = iStack_114 + 0xc;
      iVar17 = iStack_110 + 0xc;
      iVar15 = iStack_10c + 0xc;
      iVar6 = iStack_108 + 0xc;
    } while (-1 < iStack_100);
    bVar2 = abStack_90[12 + (iStack_110)];
    bVar3 = abStack_90[12 + (iStack_10c)];
    bVar4 = abStack_90[12 + (iStack_108)];
    puVar18[3] = abStack_90[12 + (iStack_114)];
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)bVar2,(int)((uint)bVar3),(int)((uint)bVar4),(byte)(puVar18[3]));
    goto LAB_104980cc;
  case 0xe:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    _cfg_74.uStack_74 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    _cfg_74.uStack_73 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    _cfg_74.uStack_72 = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    _cfg_74.uStack_71 = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    _cfg_74.uStack_70 = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    _cfg_74.uStack_6f = (char)uVar11;
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    _cfg_74.uStack_6e = (uint8_t)((uint)uVar11 >> 8);
    uVar11 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    _cfg_74.uStack_6d = (char)uVar11;
    iVar7 = cpucom_cam_cmd_0xd4((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (void *)(&_cfg_74.uStack_74),(int)&_cfg_74.uStack_6c);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    puVar18[3] = _cfg_74.uStack_6c;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)_cfg_74.bStack_69,(int)((uint)_cfg_74.bStack_6a),(int)((uint)_cfg_74.bStack_6b),(byte)(puVar18[3]));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, 0);
    puVar18[3] = _cfg_74.uStack_68;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)_cfg_74.bStack_65,(int)((uint)_cfg_74.bStack_66),(int)((uint)_cfg_74.bStack_67),(byte)(puVar18[3]));
    iStack_104 = 1;
    goto LAB_104980cc;
  case 0xf:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    piVar16 = (int *)((uintptr_t)(self->cam_ch));
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xd5((CpucomCameraChannel *)(uintptr_t)(piVar16), uVar14 & 0xff,(int)&_cfg_74.bStack_64);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)_cfg_74.bStack_63,(int)((uint)_cfg_74.bStack_64),(int)(0),(byte)(puVar18[3]));
    iStack_104 = 0;
    goto LAB_104980cc;
  case 0x10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    piVar16 = (int *)((uintptr_t)(self->cam_ch));
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xd6((CpucomCameraChannel *)(uintptr_t)(piVar16), uVar14 & 0xff,(int)&_cfg_74.bStack_62);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    puVar18[3] = 0;
    uVar14 = pack_four_bytes_big_endian_1042b9ee((uint32_t)(uintptr_t)self,(uint)_cfg_74.bStack_61,(int)((uint)_cfg_74.bStack_62),(int)(0),(byte)(puVar18[3]));
    iStack_104 = 0;
LAB_104980cc:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar14, iStack_104);
    break;
  case 0x12:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    piVar16 = (int *)((uintptr_t)(self->cam_ch));
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xb8((CpucomCameraChannel *)(uintptr_t)(piVar16), uVar14 & 0xffff);
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 0x13:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar7 = cpucom_cam_cmd_0xb9((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (uint32_t)(uVar14 & 0xffff),(uint32_t)(uVar12 & 0xffff));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 0x14:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar13 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    iVar7 = cpucom_cam_cmd_0xba((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (uint32_t)(uVar14 & 0xffff),(uint32_t)(uVar12 & 0xffff),(uint32_t)(uVar13 & 0xffff));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 0x15:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xbb((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    break;
  case 0x16:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xbc((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    else {
      uStack_f8 = 0;
    }
    break;
  case 0x17:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xbd((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)));
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    break;
  case 0x18:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_be16_req_new((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18));
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_be16_req_set_u16_0((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_be16_req_set_u16_1((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    cpucom_be16_req_set_u16_2((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 3);
    cpucom_be16_req_set_u16_3((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    cpucom_be16_req_set_u16_4((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 5);
    cpucom_be16_req_set_u16_5((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 6);
    cpucom_be16_req_set_u16_6((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 7);
    cpucom_be16_req_set_u16_7((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), uVar14 & 0xffff);
    iVar7 = cpucom_cam_cmd_0xbe((CpucomCameraChannel *)(uintptr_t)((int *)(self->cam_ch)), (uint)_cfg_74.auStack_18);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    cpucom_be16_req_delete((CpucomBe16Req *)(uintptr_t)(_cfg_74.auStack_18), 2);
    break;
  case 0x19:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    piVar16 = (int *)((uintptr_t)(self->cam_ch));
    uVar14 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar7 = cpucom_cam_cmd_0xbf((CpucomCameraChannel *)(uintptr_t)(piVar16), uVar14 & 0xff);
    uStack_f8 = 0;
    if (iVar7 == 0) {
      uStack_f8 = 0x82;
    }
    break;
  default:
  case 5:
  case 7:
  case 0x11:
    uStack_f8 = 0x81;
  }
  return uStack_f8;
}
