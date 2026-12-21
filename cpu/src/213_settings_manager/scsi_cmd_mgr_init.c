/* @k10d init_object_with_thirteen_members @ 0x104ae43e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_inquiry_cmd.h"
#include "scsi_mode_sense_cmd.h"
#include "scsi_prevent_allow_cmd.h"
#include "scsi_read10_cmd.h"
#include "scsi_read_capacity_cmd.h"
#include "scsi_request_sense_cmd.h"
#include "scsi_unsupported_fail_cmd.h"
#include "scsi_unsupported_ok_cmd.h"

void scsi_cmd_mgr_init(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  cls_105b7588 *pcVar6;
  uint32_t uVar7;
  int *piVar8;
  uint32_t auStack_30[1];
  
  piVar8 = (int *)auStack_30;
  uVar5 = heap_alloc_2(0xd);
  *(uint32_t *)(param_1 + 4) = uVar5;
  uVar5 = heap_alloc_2(0x34);
  *(uint32_t *)(param_1 + 8) = uVar5;
  uVar1 = 0;
  do {
    iVar4 = uVar1 * 4;
    uVar1 = uVar1 + 1 & 0xff;
    *(uint32_t *)(*(int *)(param_1 + 8) + iVar4) = 0;
  } while (uVar1 < 0xd);
  iVar4 = (uintptr_t)(scsi_request_sense_cmd_new((ScsiRequestSenseCmd *)(uintptr_t)((cls_105b76e8 *)0x0)));
  if (iVar4 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = iVar4 + 0x20;
  }
  *piVar8 = iVar2;
  scsi_cmd_mgr_register_cmd(param_1,0,3,iVar4,*piVar8);
  **(int **)(param_1 + 8) = iVar4;
  iVar2 = (uintptr_t)(scsi_unsupported_ok_cmd_new((ScsiUnsupportedOkCmd *)(uintptr_t)((cls_105b7698 *)0x0)));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *(int *)(iVar2 + 0x1c) = iVar3;
  *(int *)(param_1 + 0xc) = iVar2;
  iVar2 = (uintptr_t)(scsi_unsupported_fail_cmd_new((ScsiUnsupportedFailCmd *)(uintptr_t)((cls_105b76c0 *)0x0)));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *(int *)(iVar2 + 0x1c) = iVar3;
  *(int *)(param_1 + 0x10) = iVar2;
  iVar2 = (uintptr_t)(cls_105b7798_new((cls_105b7798 *)0x0));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,1,0,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 4) = iVar2;
  iVar2 = (uintptr_t)(scsi_read10_cmd_new((ScsiRead10Cmd *)(uintptr_t)((cls_105b7670 *)0x0)));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,2,0x28,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 8) = iVar2;
  iVar2 = (uintptr_t)(cls_105b77e8_new((cls_105b77e8 *)0x0));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,3,0x2a,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0xc) = iVar2;
  pcVar6 = (cls_105b7588 *)heap_alloc((void *)0x24);
  if (pcVar6 == (cls_105b7588 *)0x0) {
    pcVar6 = (cls_105b7588 *)0x0;
  }
  else {
    scsi_inquiry_cmd_new((ScsiInquiryCmd *)(uintptr_t)(pcVar6));
  }
  if (iVar4 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = iVar4 + 0x20;
  }
  *piVar8 = iVar2;
  scsi_cmd_mgr_register_cmd(param_1,4,0x12,(int)pcVar6,*piVar8);
  scsi_inquiry_cmd_set_dev_type((ScsiInquiryCmd *)(uintptr_t)((int)(pcVar6)),(char)(0),(byte)(0));
  scsi_inquiry_cmd_set_removable((ScsiInquiryCmd *)(uintptr_t)((int)(pcVar6)));
  uVar5 = scsi_str_desc_get_data(*(uint32_t *)(*(int *)(param_2 + 4) + 4));
  uVar7 = scsi_str_desc_get_len((uint8_t *)(*(uint32_t *)(*(int *)(param_2 + 4) + 4)));
  scsi_inquiry_cmd_set_vendor((ScsiInquiryCmd *)(uintptr_t)((int)(pcVar6)),(uint32_t)(uVar5),(int)(uVar7));
  uVar5 = scsi_str_desc_get_data(*(uint32_t *)(*(int *)(param_2 + 4) + 0xc));
  uVar7 = scsi_str_desc_get_len((uint8_t *)(*(uint32_t *)(*(int *)(param_2 + 4) + 0xc)));
  scsi_inquiry_cmd_set_product((ScsiInquiryCmd *)(uintptr_t)((int)(pcVar6)),(uint32_t)(uVar5),(int)(uVar7));
  scsi_inquiry_cmd_set_revision((ScsiInquiryCmd *)(uintptr_t)((int)(pcVar6)),(uint)(*(uint16_t *)(param_2 + 2)));
  *(cls_105b7588 **)(*(int *)(param_1 + 8) + 0x10) = pcVar6;
  iVar2 = (uintptr_t)(scsi_read_capacity_cmd_new((ScsiReadCapacityCmd *)(uintptr_t)((cls_105b7648 *)0x0)));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,5,0x23,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x14) = iVar2;
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,6,0x25,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x18) = iVar2;
  iVar2 = (uintptr_t)(scsi_mode_sense_cmd_new((ScsiModeSenseCmd *)(uintptr_t)((cls_105b75f8 *)0x0),0));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,7,0x1a,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x1c) = iVar2;
  iVar2 = (uintptr_t)(scsi_mode_sense_cmd_new((ScsiModeSenseCmd *)(uintptr_t)((cls_105b75f8 *)0x0),1));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,8,0x5a,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x20) = iVar2;
  iVar2 = (uintptr_t)(scsi_prevent_allow_cmd_new((ScsiPreventAllowCmd *)(uintptr_t)((cls_105b7620 *)0x0)));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,9,0x1e,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x24) = iVar2;
  iVar2 = (uintptr_t)(cls_105b7770_new((cls_105b7770 *)0x0));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,10,0x1b,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x28) = iVar2;
  iVar2 = (uintptr_t)(cls_105b77c0_new((cls_105b77c0 *)0x0));
  if (iVar4 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar4 + 0x20;
  }
  *piVar8 = iVar3;
  scsi_cmd_mgr_register_cmd(param_1,0xb,0x2f,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x2c) = iVar2;
  iVar2 = (uintptr_t)(cls_105d8bc8_new((cls_105d8bc8 *)0x0,(uint32_t *)0x7d0));
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = iVar4 + 0x20;
  }
  *piVar8 = iVar4;
  scsi_cmd_mgr_register_cmd(param_1,0xc,0xf0,iVar2,*piVar8);
  *(int *)(*(int *)(param_1 + 8) + 0x30) = iVar2;
  return;
}
