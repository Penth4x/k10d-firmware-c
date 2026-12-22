#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "capture_state_mgr_276.h"
#include "sr_calibration.h"
#include "usb_config_desc.h"
#include "usb_dev_qual_desc.h"
#include "usb_device_desc.h"
#include "usb_endpoint_desc.h"
#include "usb_interface_desc.h"
#include "usb_desc_util.h"
#include "usb_desc_mgr.h"
#include "usb_desc_helpers.h"

/* @k10d read_first_byte_104b0a4e @ 0x104b0a4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint8_t usb_desc_cfg_get_type(const uint8_t *cfg)
{
  return *cfg;
}

/* @k10d get_field_at_offset_8_104b0a58 @ 0x104b0a58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_desc_cfg_get_id(const void *cfg)
{
  return *(const uint32_t *)((const uint8_t *)cfg + 8);
}

/* @k10d get_or_init_sram_block_104b0a5e @ 0x104b0a5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
UsbDescMgr *usb_desc_mgr_get_instance(void)
{
  if (iRam80049230 == 0) {
    iRam80049230 = 1;
    usb_desc_mgr_new((UsbDescMgr *)0x8004920c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800106c4/*SDRAM*/);
  }
  return (UsbDescMgr *)0x8004920c/*SDRAM*/;
}

/* @k10d init_pipeline_object_array @ 0x104b0a96
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a pipeline object by allocating and populating multiple internal arrays via
 *   helper functions.
 * summary:
 *   The function allocates several heap blocks and populates them by calling a series of
 *   helper functions (build_object_array_from_table, build_class_array_from_ram_table,
 *   build_event_list_from_arrays_104b125a, build_event_list_from_arrays_104b12f2,
 *   create_object_with_five_params, create_object_with_helper) with parameters derived from
 *   param_1 and param_2. It stores the results of these calls into an array of pointers
 *   within the object pointed to by param_1. The loop count is determined by a flag in
 *   memory (cRam105f9c00) which sets the iteration count to either 2 or 4.
 * @end */
uint32_t usb_desc_mgr_init(UsbDescMgr *self, int param_2)

{
  uint32_t *puVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  uint32_t uVar7;
  uint8_t *puVar8;
  uint32_t *puVar9;
  uint8_t uVar12;
  uint32_t uVar10;
  int iVar11;
  int iVar13;
  uint uVar14;
  uint uVar15;
  int *piVar16;
  /* stock frame offsets 0xdc..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_dc[5];
    uint8_t pad_0_[16];
    int iStack_b8;
    int iStack_b4;
    uint8_t pad_1_[4];
    int uStack_ac;
    uint8_t pad_2_[52];
    uint32_t auStack_74[4];
    uint32_t auStack_64[4];
    uint32_t auStack_54[4];
    uint32_t auStack_44[4];
    uint32_t auStack_34[8];
    ushort auStack_14[4];
    uint8_t auStack_c[4];
  } frame_;
  piVar16 = (int *)frame_.auStack_dc;
  uVar7 = get_or_init_sram_block_1052b652();
  puVar8 = (uint8_t *)heap_alloc_2(2);
  puVar9 = (uint32_t *)heap_alloc_2(8);
  uVar12 = usb_desc_cfg_get_type((uint8_t *)(**(uint32_t **)(param_2 + 4)));
  *puVar8 = uVar12;
  uVar10 = usb_desc_cfg_get_id((const void *)(uintptr_t)(**(uint32_t **)(param_2 + 4)));
  *puVar9 = uVar10;
  uVar12 = usb_desc_cfg_get_type((uint8_t *)(*(uint32_t *)(*(int *)(param_2 + 4) + 8)));
  puVar8[1] = uVar12;
  uVar10 = usb_desc_cfg_get_id((const void *)(uintptr_t)(*(uint32_t *)(*(int *)(param_2 + 4) + 8)));
  puVar9[1] = uVar10;
  *piVar16 = (int)puVar8;
  piVar16[1] = (int)puVar9;
  uVar10 = usb_desc_mgr_build_strings(self,1,2,(uint16_t *)0x105b7e44/*ROM*/,(uint8_t *)*piVar16,
                        (uint32_t *)piVar16[1]);
  self->str_descs = (void *)(uintptr_t)uVar10;
  heap_free_2((void *)puVar9);
  heap_free_2((void *)puVar8);
  uVar10 = usb_desc_mgr_build_endpoints(self,uVar7,0);
  self->ep_descs_0 = (void *)(uintptr_t)uVar10;
  uVar10 = usb_desc_mgr_build_endpoints(self,uVar7,1);
  self->ep_descs_1 = (void *)(uintptr_t)uVar10;
  puVar9 = (uint32_t *)heap_alloc_2(8);
  self->iface_descs = (void **)puVar9;
  uVar10 = usb_desc_mgr_build_interfaces(self,uVar7,0);
  *puVar9 = uVar10;
  iVar13 = (int)(uintptr_t)self->iface_descs;
  uVar10 = usb_desc_mgr_build_interfaces(self,uVar7,1);
  *(uint32_t *)(iVar13 + 4) = uVar10;
  frame_.auStack_74[0] = *(uint32_t *)self->iface_descs;
  frame_.auStack_74[1] = ((uint32_t *)self->iface_descs)[1];
  frame_.auStack_64[0] = (uint32_t)(uintptr_t)self->ep_descs_0;
  frame_.auStack_64[2] = (uint32_t)(uintptr_t)self->ep_descs_1;
  frame_.auStack_54[0] = 0;
  frame_.auStack_54[1] = 1;
  frame_.auStack_54[2] = 0;
  frame_.auStack_54[3] = 1;
  frame_.auStack_c[0] = 0;
  frame_.auStack_c[1] = 0;
  frame_.auStack_c[2] = 0;
  frame_.auStack_c[3] = 0;
  frame_.uStack_ac = 4;
  frame_.auStack_74[2] = frame_.auStack_74[0];
  frame_.auStack_74[3] = frame_.auStack_74[1];
  frame_.auStack_64[1] = frame_.auStack_64[0];
  frame_.auStack_64[3] = frame_.auStack_64[2];
  iVar13 = heap_alloc_2(0x10);
  iVar11 = heap_alloc_2(0x10);
  uVar14 = 0;
  do {
    iVar6 = uVar14 * 4;
    *(uint32_t *)(iVar6 + iVar13) = frame_.auStack_74[uVar14];
    puVar9 = frame_.auStack_64 + uVar14;
    uVar14 = uVar14 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar11) = *puVar9;
  } while (uVar14 < 4);
  if (cRam105f9c00 != '\0') {
    frame_.uStack_ac = 2;
    self->speed_mode = 2;
  }
  uVar15 = 0;
  iVar6 = frame_.uStack_ac << 2;
  uVar10 = heap_alloc_2(iVar6);
  puVar9 = &frame_.auStack_54[0];
  puVar8 = &frame_.auStack_c[0];
  self->cfg_descs = (void **)(uintptr_t)uVar10;
  uVar14 = (uint)self->speed_mode;
  frame_.iStack_b8 = iVar11;
  frame_.iStack_b4 = iVar13;
  do {
    iVar3 = uVar15 * 4;
    iVar4 = (int)(uintptr_t)self->cfg_descs;
    *piVar16 = uVar7;
    piVar16[1] = frame_.iStack_b4;
    uVar15 = uVar15 + 1 & 0xff;
    piVar16[2] = frame_.iStack_b8;
    uVar10 = usb_desc_mgr_build_configs(self,uVar14,(int)puVar9,(int)puVar8,*piVar16,piVar16[1],piVar16[2]);
    *(uint32_t *)(iVar3 + iVar4) = uVar10;
    uVar14 = (uint)self->speed_mode;
    frame_.iStack_b4 = frame_.iStack_b4 + uVar14 * 4;
    puVar9 = puVar9 + uVar14;
    frame_.iStack_b8 = uVar14 * 4 + frame_.iStack_b8;
    puVar8 = puVar8 + uVar14;
  } while ((int)uVar15 < frame_.uStack_ac);
  puVar8 = &frame_.auStack_c[0];
  frame_.auStack_44[0] = (uint32_t)(uintptr_t)self->ep_descs_1;
  frame_.auStack_44[1] = (uint32_t)(uintptr_t)self->ep_descs_1;
  puVar9 = &frame_.auStack_54[0];
  frame_.auStack_44[2] = (uint32_t)(uintptr_t)self->ep_descs_0;
  frame_.auStack_44[3] = (uint32_t)(uintptr_t)self->ep_descs_0;
  uVar14 = 0;
  do {
    iVar3 = uVar14 * 4;
    puVar1 = frame_.auStack_44 + uVar14;
    uVar14 = uVar14 + 1 & 0xff;
    *(uint32_t *)(iVar3 + iVar11) = *puVar1;
  } while (uVar14 < 4);
  uVar10 = heap_alloc_2(iVar6);
  self->other_speed_descs = (void **)(uintptr_t)uVar10;
  uVar15 = 0;
  uVar14 = (uint)self->speed_mode;
  frame_.iStack_b8 = iVar11;
  frame_.iStack_b4 = iVar13;
  do {
    iVar3 = uVar15 * 4;
    iVar4 = (int)(uintptr_t)self->other_speed_descs;
    *piVar16 = uVar7;
    piVar16[1] = frame_.iStack_b4;
    uVar15 = uVar15 + 1 & 0xff;
    piVar16[2] = frame_.iStack_b8;
    uVar10 = usb_desc_mgr_build_other_speed(self,uVar14,(int)puVar9,(int)puVar8,*piVar16,piVar16[1],piVar16[2]);
    *(uint32_t *)(iVar3 + iVar4) = uVar10;
    uVar14 = (uint)self->speed_mode;
    frame_.iStack_b4 = frame_.iStack_b4 + uVar14 * 4;
    puVar9 = puVar9 + uVar14;
    frame_.iStack_b8 = uVar14 * 4 + frame_.iStack_b8;
    puVar8 = puVar8 + uVar14;
  } while ((int)uVar15 < frame_.uStack_ac);
  heap_free_2((cls_105c0074 *)iVar11);
  heap_free_2((cls_105c0074 *)iVar13);
  frame_.auStack_14[0] = *(ushort *)(param_2 + 10);
  frame_.auStack_14[1] = *(uint16_t *)(param_2 + 0xc);
  frame_.auStack_34[0] = 0;
  frame_.auStack_34[1] = 0;
  frame_.auStack_34[2] = 1;
  frame_.auStack_34[3] = 1;
  frame_.auStack_14[2] = frame_.auStack_14[0];
  frame_.auStack_14[3] = frame_.auStack_14[1];
  uVar10 = heap_alloc_2(iVar6);
  self->dev_descs = (void **)(uintptr_t)uVar10;
  uVar14 = 0;
  do {
    iVar13 = (int)(uintptr_t)self->dev_descs;
    uVar2 = frame_.auStack_14[uVar14];
    uVar5 = frame_.auStack_34[uVar14];
    uVar10 = (uint32_t)(uintptr_t)self->cfg_descs[uVar14];
    *(uint8_t *)((int)piVar16 + 3) = 0;
    *(uint32_t *)((int)piVar16 + 4) = uVar5;
    *(int *)((int)piVar16 + 8) = param_2;
    *(uint32_t *)((int)piVar16 + 0x10) = uVar10;
    *(uint32_t *)((int)piVar16 + 0xc) = uVar7;
    uVar10 = usb_desc_mgr_build_device_desc(self,(uint)uVar2,1,2,*(uint8_t *)((int)piVar16 + 3),
                          *(uint32_t *)((int)piVar16 + 4),*(uint32_t *)((int)piVar16 + 8),
                          *(uint32_t *)((int)piVar16 + 0xc),*(uint32_t *)((int)piVar16 + 0x10));
    *(uint32_t *)(iVar13 + uVar14 * 4) = uVar10;
    uVar14 = uVar14 + 1 & 0xff;
  } while ((int)uVar14 < frame_.uStack_ac);
  frame_.auStack_34[4] = 1;
  frame_.auStack_34[5] = 1;
  frame_.auStack_34[6] = 0;
  frame_.auStack_34[7] = 0;
  uVar10 = heap_alloc_2(iVar6);
  self->dev_qual_descs = (void **)(uintptr_t)uVar10;
  uVar14 = 0;
  do {
    iVar13 = (int)(uintptr_t)self->dev_qual_descs;
    uVar10 = usb_desc_mgr_build_dev_qual(self,frame_.auStack_34[uVar14 + 4],uVar7,
                          (uint32_t)(uintptr_t)self->other_speed_descs[uVar14]);
    *(uint32_t *)(iVar13 + uVar14 * 4) = uVar10;
    uVar14 = uVar14 + 1 & 0xff;
  } while ((int)uVar14 < frame_.uStack_ac);
  return 1;
}

/* @k10d free_struct_member_pointers @ 0x104b0e12
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a struct's pointer fields, calls a release helper on each, then nulls the
 *   field.
 * summary:
 *   The function walks through a fixed set of pointer fields in the object pointed to by
 *   param_1 (indices 7, 5, 6, 4, 3, 2, 1, 0). For each field, it calls
 *   destroy_object_members_10520720 with the pointer value and argument 3, then sets the
 *   field to 0. For the first five fields, it also calls heap_free_2 on the pointer before
 *   nulling it. This pattern is consistent with a destructor or cleanup routine that
 *   releases resources held by the object's members.
 * @end */
void usb_desc_mgr_teardown(UsbDescMgr *self)
{
  uint uVar1;

  uVar1 = 4;
  do {
    destroy_object_members_10520720((int *)self->dev_qual_descs[uVar1 - 1], (uint)3);
    self->dev_qual_descs[uVar1 - 1] = (void *)0x0;
    uVar1 = uVar1 - 1 & 0xff;
  } while (uVar1 != 0);
  heap_free_2((void *)self->dev_qual_descs);
  self->dev_qual_descs = (void **)0x0;
  uVar1 = 4;
  do {
    destroy_object_members_10520720((int *)self->dev_descs[uVar1 - 1], (uint)3);
    self->dev_descs[uVar1 - 1] = (void *)0x0;
    uVar1 = uVar1 - 1 & 0xff;
  } while (uVar1 != 0);
  heap_free_2((void *)self->dev_descs);
  self->dev_descs = (void **)0x0;
  uVar1 = 4;
  do {
    destroy_object_members_10520720((int *)self->other_speed_descs[uVar1 - 1], (uint)3);
    self->other_speed_descs[uVar1 - 1] = (void *)0x0;
    uVar1 = uVar1 - 1 & 0xff;
  } while (uVar1 != 0);
  heap_free_2((void *)self->other_speed_descs);
  self->other_speed_descs = (void **)0x0;
  uVar1 = 4;
  do {
    destroy_object_members_10520720((int *)self->cfg_descs[uVar1 - 1], (uint)3);
    self->cfg_descs[uVar1 - 1] = (void *)0x0;
    uVar1 = uVar1 - 1 & 0xff;
  } while (uVar1 != 0);
  heap_free_2((void *)self->cfg_descs);
  self->cfg_descs = (void **)0x0;
  uVar1 = 2;
  do {
    destroy_object_members_10520720((int *)self->iface_descs[uVar1 - 1], (uint)3);
    self->iface_descs[uVar1 - 1] = (void *)0x0;
    uVar1 = uVar1 - 1 & 0xff;
  } while (uVar1 != 0);
  heap_free_2((void *)self->iface_descs);
  self->iface_descs = (void **)0x0;
  destroy_object_members_10520720((int *)self->ep_descs_1, (uint)3);
  self->ep_descs_1 = (void *)0x0;
  destroy_object_members_10520720((int *)self->ep_descs_0, (uint)3);
  self->ep_descs_0 = (void *)0x0;
  destroy_object_members_10520720((int *)self->str_descs, (uint)3);
  self->str_descs = (void *)0x0;
  return;
}

/* @k10d FUN_104b0f6e @ 0x104b0f6e
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
void usb_desc_mgr_select_speed(UsbDescMgr *self, int dst, int mode, int speed)
{
  int idx;

  if (1 < self->speed_mode) {
    speed = 0;
  }
  idx = mode * 2 + speed;
  **(uint32_t **)(dst + 8) = (uint32_t)(uintptr_t)self->dev_descs[idx];
  *(uint32_t *)(*(int *)(dst + 8) + 4) = (uint32_t)(uintptr_t)self->cfg_descs[idx];
  *(uint32_t *)(*(int *)(dst + 8) + 8) = (uint32_t)(uintptr_t)self->str_descs;
  *(uint32_t *)(*(int *)(dst + 8) + 0x14) = (uint32_t)(uintptr_t)self->dev_qual_descs[idx];
  *(uint32_t *)(*(int *)(dst + 8) + 0x18) = (uint32_t)(uintptr_t)self->other_speed_descs[idx];
  return;
}

/* @k10d build_nested_object_array @ 0x104b0fc0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a 2D array of objects by calling a factory function for each
 *   element.
 * summary:
 *   The function allocates a flat array of size param_2 * param_3. It iterates through
 *   param_2 rows and param_3 columns, calling cls_105d6d30_new to create each object using
 *   data from param_5 and param_6. It also calls allocate_pixel_buffer_struct with the
 *   allocated memory, likely to initialize the container structure. The function returns
 *   the handle from allocate_pixel_buffer_struct.
 * @end */
uint32_t
usb_desc_mgr_build_strings(UsbDescMgr *self,int param_2,int param_3,uint16_t *param_4,uint8_t *param_5,
            uint32_t *param_6)

{
  uint16_t *puVar1;
  uint16_t uVar5;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  uint uVar6;
  uint32_t *puVar7;
  /* stock frame offsets 0x38..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_38[1];
    uint8_t pad_0_[16];
    uint16_t* puStack_24;
    uint8_t pad_1_[12];
    uint uStack_14;
    uint8_t tail_[8];
  } frame_;
  puVar7 = (uint32_t *)frame_.auStack_38;
  puVar1 = (uint16_t *)heap_alloc_2(param_2 << 1);
  uVar6 = 0;
  frame_.puStack_24 = puVar1;
  if (0 < param_2) {
    do {
      uVar5 = usb_bswap16(*param_4);
      param_4 = param_4 + 1;
      *frame_.puStack_24 = uVar5;
      frame_.puStack_24 = frame_.puStack_24 + 1;
      uVar6 = uVar6 + 1 & 0xff;
    } while ((int)uVar6 < param_2);
  }
  *puVar7 = (uintptr_t)(puVar1);
  uVar2 = (uintptr_t)(allocate_pixel_buffer_struct((uint32_t *)0x0,(short)param_3,1,param_2,(uint16_t *)*puVar7));
  iVar3 = heap_alloc_2(param_3 << 2);
  frame_.uStack_14 = 0;
  frame_.puStack_24 = puVar1;
  if (0 < param_2) {
    do {
      uVar6 = 0;
      if (0 < param_3) {
        do {
          iVar4 = cls_105d6d30_new((cls_105d6d30 *)0x0,(uint16_t *)*param_6,(uint)(byte)*param_5);
          *(int *)(iVar3 + uVar6 * 4) = iVar4;
          FUN_105207b2((int *)(uVar2),iVar4,uVar6,*frame_.puStack_24);
          param_6 = param_6 + 1;
          param_5 = param_5 + 1;
          uVar6 = uVar6 + 1 & 0xff;
        } while ((int)uVar6 < param_3);
      }
      frame_.puStack_24 = frame_.puStack_24 + 1;
      frame_.uStack_14 = frame_.uStack_14 + 1 & 0xff;
    } while ((int)frame_.uStack_14 < param_2);
  }
  heap_free_2((void *)puVar1);
  return uVar2;
}

/* @k10d build_object_array_from_table @ 0x104b10a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an array of object pointers and populates it by constructing objects from a
 *   fixed data table.
 * summary:
 *   Reads a count from bRam105f9bcb and allocates a heap array of that size in words. It
 *   iterates through the count, reading fields from the 0x105f9bcc table and param_3, calls
 *   cls_105b7e94_new to create each object, and stores the pointers in the array. It also
 *   calls allocate_pixel_buffer_struct and an unknown function at 0x105207b2, likely for
 *   registration or initialization, and returns the result of allocate_pixel_buffer_struct.
 * @end */
uint32_t usb_desc_mgr_build_endpoints(UsbDescMgr *self,uint32_t param_2,int param_3)

{
  uint32_t stk_frame[14];   /* frame slots Ghidra left untyped (stack0xffffffc8..) */
  byte bVar1;
  char cVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint8_t *puVar11;
  
  puVar11 = ((uint8_t *)stk_frame + 0x0);
  uVar10 = (uint)bRam105f9bcb;
  uVar4 = (uintptr_t)(allocate_pixel_buffer_struct((uint32_t *)0x0,(ushort)bRam105f9bcb,0,0,(uint16_t *)0x0));
  iVar5 = heap_alloc_2(uVar10 << 2);
  uVar8 = 0;
  if (uVar10 != 0) {
    do {
      bVar1 = *(byte *)(uVar8 + 0x105f9bcc/*ROM*/);
      iVar9 = uVar8 * 4;
      cVar2 = *(char *)(uVar8 + 0x105f9be8/*ROM*/);
      uVar7 = *(uint *)(iVar9 + 0x105f9bd0/*ROM*/);
      uVar3 = *(uint8_t *)(param_3 + 0x105f9beb/*ROM*/ + uVar8 * 2);
      *(uint16_t *)(puVar11 + 2) = *(uint16_t *)(iVar9 + param_3 * 2 + 0x105f9bdc/*ROM*/);
      puVar11[7] = uVar3;
      iVar6 = (int)(uintptr_t)usb_endpoint_desc_new((UsbEndpointDesc *)(uintptr_t)((cls_105b7e94 *)0x0),bVar1,cVar2,uVar7 & 0xff,
                               *(uint16_t *)(puVar11 + 2),puVar11[7]);
      *(int *)(iVar5 + iVar9) = iVar6;
      FUN_105207b2((int *)(uVar4),iVar6,uVar8,0);
      uVar8 = uVar8 + 1 & 0xff;
    } while (uVar8 < uVar10);
  }
  return uVar4;
}

/* @k10d build_class_array_from_ram_table @ 0x104b116e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an array of class instances and registers each with a manager object using
 *   parameters from a RAM table.
 * summary:
 *   The function reads a count from a RAM location and allocates a heap array of pointers.
 *   It iterates through the count, constructing objects via cls_105b7eac_new using byte
 *   pairs from a RAM table and registering them with the object returned by
 *   allocate_pixel_buffer_struct. It returns the manager object pointer.
 * @end */
uint32_t usb_desc_mgr_build_interfaces(UsbDescMgr *self,uint32_t param_2,int param_3)

{
  uint32_t stk_frame[16];   /* frame slots Ghidra left untyped (stack0xffffffc0..) */
  int iVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint uVar4;
  uint32_t uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint8_t *puVar10;
  
  puVar10 = ((uint8_t *)stk_frame + 0x0);
  uVar8 = (uint)*(byte *)(param_3 + 0x105f9bf1/*ROM*/);
  uVar5 = (uint32_t)(allocate_pixel_buffer_struct((uint32_t *)0x0,(ushort)*(byte *)(param_3 + 0x105f9bf1/*ROM*/),0,0, (uint16_t *)0x0));
  iVar6 = heap_alloc_2(uVar8 << 2);
  uVar4 = 0;
  uVar9 = 0;
  if (bRam105f9bcb != 0) {
    do {
      if (*(char *)(param_3 + 0x105f9bf9/*ROM*/ + uVar4 * 2) != '\0') {
        uVar9 = uVar9 + 1 & 0xff;
      }
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < bRam105f9bcb);
  }
  uVar4 = 0;
  if (uVar8 != 0) {
    iVar1 = param_3 * 3;
    do {
      uVar2 = *(uint8_t *)(iVar1 + 0x105f9bf4/*ROM*/);
      uVar3 = *(uint8_t *)(iVar1 + 0x105f9bf5/*ROM*/);
      puVar10[3] = *(uint8_t *)(iVar1 + 0x105f9bf3/*ROM*/);
      puVar10[7] = uVar2;
      puVar10[0xb] = uVar3;
      puVar10[0xf] = 0;
      iVar7 = (int)(uintptr_t)usb_interface_desc_new((UsbInterfaceDesc *)(uintptr_t)((cls_105b7eac *)0x0),uVar4,uVar4,uVar9,puVar10[3],puVar10[7], puVar10[0xb],puVar10[0xf]);
      *(int *)(iVar6 + uVar4 * 4) = iVar7;
      FUN_105207b2((int *)(uVar5),iVar7,uVar4,0);
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < uVar8);
  }
  return uVar5;
}

/* @k10d build_event_list_from_arrays_104b125a @ 0x104b125a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an array of event objects and registers each one with a list manager using
 *   parameters from input arrays.
 * summary:
 *   The function calls allocate_pixel_buffer_struct to create a list container and
 *   heap_alloc_2 to allocate an array of pointers. It iterates param_2 times, constructing
 *   an object via cls_105b7dfc_new using data from param_3, param_4, param_6, and param_7,
 *   and registers each new object with the list via a call at 0x105207b2. The function
 *   returns the list container pointer.
 * @end */
uint32_t
usb_desc_mgr_build_configs(UsbDescMgr *self,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7)

{
  uint32_t stk_frame[16];   /* frame slots Ghidra left untyped (stack0xffffffc0..) */
  byte bVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  
  piVar8 = (int *)((uint8_t *)stk_frame + 0x0);
  uVar4 = (uintptr_t)(allocate_pixel_buffer_struct((uint32_t *)0x0,(short)param_2,0,0,(uint16_t *)0x0));
  iVar5 = heap_alloc_2(param_2 << 2);
  uVar6 = 0;
  if (0 < param_2) {
    do {
      iVar7 = uVar6 * 4;
      bVar1 = *(byte *)(param_4 + uVar6);
      iVar3 = *(int *)(iVar7 + param_6);
      iVar2 = *(int *)(iVar7 + param_7);
      *piVar8 = *(uint32_t *)(iVar7 + param_3);
      piVar8[2] = iVar3;
      piVar8[1] = param_5;
      piVar8[3] = iVar2;
      iVar2 = (int)(uintptr_t)usb_config_desc_new((UsbConfigDesc *)(uintptr_t)((cls_105b7dfc *)0x0),(char)uVar6,(uint)bVar1,0,*piVar8,piVar8[1],
                               piVar8[2],piVar8[3]);
      *(int *)(iVar5 + iVar7) = iVar2;
      FUN_105207b2((int *)(uVar4),iVar2,uVar6,0);
      uVar6 = uVar6 + 1 & 0xff;
    } while ((int)uVar6 < param_2);
  }
  return uVar4;
}

/* @k10d build_event_list_from_arrays_104b12f2 @ 0x104b12f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and populates a list of event objects from parallel input arrays.
 * summary:
 *   The function allocates a container via allocate_pixel_buffer_struct and a pointer array
 *   via heap_alloc_2. It iterates param_2 times, constructing objects with cls_105b7dfc_new
 *   using data from param_3, param_4, param_6, and param_7, and registers them with the
 *   container via a call at 0x105207b2. The role of the specific event type is not
 *   determinable from the provided context.
 * @end */
uint32_t
usb_desc_mgr_build_other_speed(UsbDescMgr *self,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7)

{
  uint32_t stk_frame[16];   /* frame slots Ghidra left untyped (stack0xffffffc0..) */
  byte bVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  
  piVar8 = (int *)((uint8_t *)stk_frame + 0x0);
  uVar4 = (uintptr_t)(allocate_pixel_buffer_struct((uint32_t *)0x0,(short)param_2,0,0,(uint16_t *)0x0));
  iVar5 = heap_alloc_2(param_2 << 2);
  uVar6 = 0;
  if (0 < param_2) {
    do {
      iVar7 = uVar6 * 4;
      bVar1 = *(byte *)(param_4 + uVar6);
      iVar3 = *(int *)(iVar7 + param_6);
      iVar2 = *(int *)(iVar7 + param_7);
      *piVar8 = *(uint32_t *)(iVar7 + param_3);
      piVar8[2] = iVar3;
      piVar8[1] = param_5;
      piVar8[3] = iVar2;
      iVar2 = (int)(uintptr_t)usb_config_desc_new((UsbConfigDesc *)(uintptr_t)((cls_105b7dfc *)0x0),(char)uVar6,(uint)bVar1,1,*piVar8,piVar8[1],
                               piVar8[2],piVar8[3]);
      *(int *)(iVar5 + iVar7) = iVar2;
      FUN_105207b2((int *)(uVar4),iVar2,uVar6,0);
      uVar6 = uVar6 + 1 & 0xff;
    } while ((int)uVar6 < param_2);
  }
  return uVar4;
}

/* @k10d create_object_with_five_params @ 0x104b138a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an object, stores five parameters on the stack, and initializes it via a
 *   constructor call.
 * summary:
 *   The function calls allocate_pixel_buffer_struct to obtain a pointer (likely an
 *   allocation or handle). It then copies param_5 through param_9 into a local stack
 *   buffer. It calls cls_105b7e14_new, passing the first three arguments (param_2, param_3,
 *   param_4) and the five stack-stored values. Finally, it calls an unknown function at
 *   0x105207b2 with the result of allocate_pixel_buffer_struct and the result of the
 *   constructor, then returns the initial pointer. The specific subsystem is not
 *   identifiable from the provided code and callees.
 * @end */
uint32_t
usb_desc_mgr_build_device_desc(UsbDescMgr *self,uint32_t param_2,uint32_t param_3,uint32_t param_4,
            uint8_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,
            uint32_t param_9)

{
  uint32_t stk_frame[11];   /* frame slots Ghidra left untyped (stack0xffffffd4..) */
  uint32_t uVar1;
  int iVar2;
  uint8_t *puVar3;
  
  puVar3 = ((uint8_t *)stk_frame + 0x0);
  uVar1 = (uintptr_t)(allocate_pixel_buffer_struct((uint32_t *)0x0,1,0,0,(uint16_t *)0x0));
  puVar3[3] = param_5;
  *(uint32_t *)(puVar3 + 4) = param_6;
  *(uint32_t *)(puVar3 + 8) = param_7;
  *(uint32_t *)(puVar3 + 0xc) = param_8;
  *(uint32_t *)(puVar3 + 0x10) = param_9;
  iVar2 = (int)(uintptr_t)usb_device_desc_new((UsbDeviceDesc *)(uintptr_t)((cls_105b7e14 *)0x0),param_2,param_3,param_4,puVar3[3],
                           *(int *)(puVar3 + 4),*(int *)(puVar3 + 8),*(uint32_t *)(puVar3 + 0xc),
                           *(int *)(puVar3 + 0x10));
  FUN_105207b2((int *)(uVar1),iVar2,0,0);
  return uVar1;
}

/* @k10d create_object_with_helper @ 0x104b13f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls two initialization helpers and returns the result of the first.
 * summary:
 *   Invokes allocate_pixel_buffer_struct with fixed arguments (0, 1, 0, 0, 0) to obtain a
 *   handle. Then calls cls_105b7e7c_new with param_2, param_3, and param_4. Finally, calls
 *   an unnamed function at 0x105207b2 passing the first handle, the second handle, and two
 *   zeros. Returns the first handle in r4.
 * @end */
uint32_t usb_desc_mgr_build_dev_qual(UsbDescMgr *self,int param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = (uint32_t)allocate_pixel_buffer_struct((uint32_t *)0x0,1,0,0,(uint16_t *)0x0);
  iVar2 = (int)(uintptr_t)usb_dev_qual_desc_new((UsbDevQualDesc *)(uintptr_t)((cls_105b7e7c *)0x0),param_2,param_3,param_4);
  FUN_105207b2((int *)(uVar1),iVar2,0,0);
  return uVar1;
}

/* @k10d init_36_byte_struct @ 0x104b143c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_desc_mgr_new(UsbDescMgr *self)
{
  if ((self != (UsbDescMgr *)0x0) ||
     (self = (UsbDescMgr *)heap_alloc((void *)sizeof(UsbDescMgr)), self != (UsbDescMgr *)0x0)) {
    self->str_descs = (void *)0x0;
    self->ep_descs_0 = (void *)0x0;
    self->ep_descs_1 = (void *)0x0;
    self->iface_descs = (void **)0x0;
    self->cfg_descs = (void **)0x0;
    self->dev_descs = (void **)0x0;
    self->other_speed_descs = (void **)0x0;
    self->dev_qual_descs = (void **)0x0;
    self->num_modes = 4;
    self->speed_mode = 1;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104b1480 @ 0x104b1480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_desc_mgr_delete(UsbDescMgr *self, uint param_2)
{
  if ((self != (UsbDescMgr *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
