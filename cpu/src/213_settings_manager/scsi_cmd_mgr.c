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
#include "scsi_cmd_mgr.h"

/* @k10d read_first_byte_104ae3fc @ 0x104ae3fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint8_t scsi_str_desc_get_len(uint8_t *param_1)

{
  return *param_1;
}

/* @k10d read_field_at_offset_four_104ae400 @ 0x104ae400
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 4 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 32-bit memory read from the address param_1 + 4 and
 *   returns it. It has no callees and no visible side effects. The caller at 0x104ae43e is
 *   not named, so the specific object type or subsystem role cannot be determined from the
 *   provided context.
 * @end */
uint32_t scsi_str_desc_get_data(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d get_or_init_sram_buffer_104ae40c @ 0x104ae40c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM buffer, initializing it once on first call.
 * summary:
 *   Checks the global flag iRam800491e0; if zero, sets it to 1 and calls two initialization
 *   routines (alloc_and_zero_struct_104ae8ea and prepend_to_singly_linked_list) with
 *   specific SDRAM addresses. Always returns the constant address 0x800491cc, which lies
 *   within the SDRAM region. The pattern indicates a lazy-initialization singleton accessor
 *   for a data structure located at 0x800491cc.
 * @end */
uint32_t scsi_cmd_mgr_get_instance(void)

{
  if (iRam800491e0 == 0) {
    iRam800491e0 = 1;
    scsi_cmd_mgr_new((void*)0x800491cc/*SDRAM*/);
    prepend_to_singly_linked_list((void*)0x80010688/*SDRAM*/);
  }
  return 0x800491cc/*SDRAM*/;
}

/* @k10d init_object_with_thirteen_members @ 0x104ae43e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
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

/* @k10d empty_stub_104ae780 @ 0x104ae780
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 213_settings_manager (address-natural: after init_object_with_thirteen_members 0x104ae43e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t scsi_cmd_mgr_start_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d destroy_object_and_free_members @ 0x104ae782
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_mgr_teardown(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0xd;
  do {
    uVar1 = uVar4 - 1 & 0xff;
    iVar3 = *(int *)(*(int *)(param_1 + 8) + uVar1 * 4);
    if (iVar3 != 0) {
      iVar2 = *(int *)(*(int *)(param_1 + 8) + uVar1 * 4);
      iVar5 = *(int *)(iVar2 + 0x18);
      (((vtbl_entry*)(iVar5))[1].fn)(iVar2 + *(short *)(iVar5 + 8),3);
    }
    *(uint32_t *)(*(int *)(param_1 + 8) + uVar1 * 4) = 0;
    for (uVar1 = uVar4; uVar1 != 0; uVar1 = uVar1 - 1 & 0xff) {
      iVar2 = (uVar1 - 1) * 4;
      if (iVar3 == *(int *)(*(int *)(param_1 + 8) + iVar2)) {
        *(uint32_t *)(*(int *)(param_1 + 8) + iVar2) = 0;
      }
    }
    uVar4 = uVar4 - 1 & 0xff;
  } while (uVar4 != 0);
  heap_free_2(*(void **)(param_1 + 8));
  *(uint32_t *)(param_1 + 8) = 0;
  iVar3 = *(int *)(param_1 + 0x10);
  if (iVar3 != 0) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0x18)))[1].fn)(*(short *)(*(int *)(iVar3 + 0x18) + 8) + iVar3,3);
  }
  *(uint32_t *)(param_1 + 0x10) = 0;
  iVar3 = *(int *)(param_1 + 0xc);
  if (iVar3 != 0) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0x18)))[1].fn)(*(short *)(*(int *)(iVar3 + 0x18) + 8) + iVar3,3);
  }
  *(uint32_t *)(param_1 + 0xc) = 0;
  heap_free_2(*(void **)(param_1 + 4));
  *(uint32_t *)(param_1 + 4) = 0;
  return;
}

/* @k10d FUN_104ae85c @ 0x104ae85c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 213_settings_manager (address-natural: after destroy_object_and_free_members 0x104ae782)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void scsi_cmd_mgr_set_transport(int param_1,uint32_t param_2)

{
  uint uVar1;
  int iVar2;
  
  **(uint32_t **)(param_1 + 0xc) = param_2;
  uVar1 = 0;
  **(uint32_t **)(param_1 + 0x10) = param_2;
  do {
    iVar2 = uVar1 * 4;
    uVar1 = uVar1 + 1 & 0xff;
    **(uint32_t **)(*(int *)(param_1 + 8) + iVar2) = param_2;
  } while (uVar1 < 0xd);
  return;
}

/* @k10d FUN_104ae880 @ 0x104ae880
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 213_settings_manager (address-natural: after destroy_object_and_free_members 0x104ae782)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void scsi_cmd_mgr_set_ext_arg(int param_1,uint32_t param_2)

{
  *(uint32_t *)(*(int *)(*(int *)(param_1 + 8) + 0x30) + 0x20) = param_2;
  return;
}

/* @k10d copy_struct_fields_and_call @ 0x104ae88e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_mgr_bind_dispatcher(int param_1,int param_2)

{
  FUN_105361fc(param_2,0xd,*(uint32_t *)(param_1 + 4),*(uint32_t *)(param_1 + 8));
  *(uint32_t *)(param_2 + 0x20) = *(uint32_t *)(param_1 + 0xc);
  *(uint32_t *)(param_2 + 0x24) = *(uint32_t *)(param_1 + 0x10);
  return;
}

/* @k10d store_value_and_byte @ 0x104ae8d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value to an offset in a buffer and a byte to a computed address.
 * summary:
 *   The function stores param_5 at offset 0x1c of the buffer pointed to by param_4. It then
 *   dereferences the pointer at offset 4 of param_1 and adds param_2 to it to store the
 *   byte param_3. No callees are invoked.
 * @end */
void scsi_cmd_mgr_register_cmd(int param_1,int param_2,uint8_t param_3,int param_4,uint32_t param_5)

{
  *(uint32_t *)(param_4 + 0x1c) = param_5;
  *(uint8_t *)(*(int *)(param_1 + 4) + param_2) = param_3;
  return;
}

/* @k10d alloc_and_zero_struct_104ae8ea @ 0x104ae8ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x14-byte heap block (or uses a provided pointer) and zeroes its five
 *   32-bit fields.
 * summary:
 *   Takes an optional pointer in r4; if NULL it calls heap_alloc(0x14). On success it
 *   writes zero to the first five words of the block. The caller at 0x104ae40c receives the
 *   pointer in r4. No camera-specific MMIO or subsystem behavior is visible in this
 *   function.
 * @end */
void scsi_cmd_mgr_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ae916 @ 0x104ae916
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_mgr_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
