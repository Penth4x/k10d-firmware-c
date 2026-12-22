#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "event_settings_mgr_242.h"
#include "settings_init_241.h"
#include "settings_handle_mgr.h"
#include "module_settings_mgr_243.h"
#include "settings_pair_mgr.h"
#include "exif_ifd_table.h"
#include "exif_tag_entry.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "calendar_date.h"
#include "event_ctx_subsys_mgr.h"
#include "camera_settings_store.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "camera_model_info.h"
#include "rom_product_info.h"
#include "camera_settings_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "cpucom_channel_mgr.h"
#include "exif_subifd_tag_entry.h"
#include "exif_datetime_codec.h"
#include "core_descriptor_ops.h"

/* @k10d FUN_104cfe98 @ 0x104cfe98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 242_event_settings_manager (address-natural: after invoke_virtual_slot_two_on_four_members_104cfe20 0x104cfe20)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104cfe98(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + 4 + param_2 * 4);
}

/* @k10d accumulate_two_buffer_sizes @ 0x104d009c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Adds the sizes of two buffers (IDs 0x201 and 0x202) to a running total in param_1 and
 *   updates a linked list entry.
 * summary:
 *   The function calls layout_list_items_sequentially on param_2, then retrieves a size via
 *   sum_two_values_plus_six. It adds this size to the value at param_1+0xc and writes the
 *   result to a field at offset 0x30 in a structure reached via param_1+4. It then
 *   retrieves pointers/sizes for IDs 0x201 and 0x202 using find_entry_by_ushort_key and
 *   find_entry_by_id_in_table, passing them to call_helper_if_param2_nonzero_104d0666 and
 *   conditionally call_helper_if_param2_nonzero_104d0690. The return value is the result of
 *   the second helper call or 0.
 * @end */

uint32_t accumulate_two_buffer_sizes(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)(param_2));
  iVar1 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)((void *)param_2));
  iVar1 = *(int *)(param_1 + 0xc) + iVar1;
  *(int *)(param_1 + 0xc) = iVar1;
  *(int *)(*(int *)(*(int *)(param_1 + 4) + 0x14) + 0x30) = iVar1;
  uVar2 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(param_2),0x201));
  iVar1 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(param_2),0x201);
  iVar1 = call_helper_if_param2_nonzero_104d0666(param_1,uVar2,iVar1);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(param_2),0x202));
    iVar1 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(param_2),0x202);
    uVar2 = call_helper_if_param2_nonzero_104d0690(param_1,uVar2,iVar1);
  }
  return uVar2;
}

/* @k10d call_helper_if_param2_nonzero_104d0666 @ 0x104d0666
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes write_to_dynamic_array with param_2 and a value derived from param_1 when
 *   param_2 is non-zero.
 * summary:
 *   Checks if param_2 is non-zero. If so, it dereferences a pointer chain starting at
 *   param_1+4 to fetch a 32-bit value and passes it as the third argument to
 *   write_to_dynamic_array along with param_2 and 0. Returns true if param_2 was non-zero,
 *   false otherwise. The specific role of the dereferenced value and the callee is unknown.
 * @end */

bool call_helper_if_param2_nonzero_104d0666(int param_1, int param_2, uint32_t param_x2)

{
  if (param_2 != 0) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + 0x14) + 0x30));
  }
  return param_2 != 0;
}

/* @k10d call_helper_if_param2_nonzero_104d0690 @ 0x104d0690
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes write_to_dynamic_array with param_2 and a value derived from param_1 when
 *   param_2 is non-zero.
 * summary:
 *   Checks if param_2 is non-zero. If so, it dereferences a pointer chain starting at
 *   param_1+4 to extract a 32-bit value and passes it as the third argument to
 *   write_to_dynamic_array along with param_2 and 0. Returns true if param_2 was non-zero,
 *   false otherwise. The specific role of the dereferenced value and the callee is unknown.
 * @end */

bool call_helper_if_param2_nonzero_104d0690(int param_1, int param_2, uint32_t param_x2)

{
  if (param_2 != 0) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + 0x14) + 0x18));
  }
  return param_2 != 0;
}

/* @k10d call_helper_if_param2_nonzero_104d06ba @ 0x104d06ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes write_to_dynamic_array with param_2 and a value derived from param_1 when
 *   param_2 is non-zero.
 * summary:
 *   Checks if param_2 is non-zero. If so, it dereferences a pointer chain starting at
 *   param_1+4, then +0x18, then +0x18 to get an argument, and calls write_to_dynamic_array
 *   with param_2, 0, and that value. Returns true if param_2 was non-zero, false otherwise.
 *   The specific role of the data structure or the callee is not determinable from the
 *   provided context.
 * @end */

bool call_helper_if_param2_nonzero_104d06ba(int param_1, int param_2, uint32_t param_x2)

{
  if (param_2 != 0) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x18));
  }
  return param_2 != 0;
}

/* @k10d call_helper_if_param_nonzero_104d04a6 @ 0x104d04a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_word_to_dynamic_array with (param_2,0,1) when param_2 is non-zero and
 *   returns that boolean.
 * summary:
 *   The function checks whether param_2 is non-zero. If so, it invokes
 *   write_word_to_dynamic_array passing param_2, 0, and 1 as arguments. It then returns the
 *   result of the non-zero test. The role of write_word_to_dynamic_array is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

bool call_helper_if_param_nonzero_104d04a6(uint32_t param_1, int param_2, uint32_t param_x2)

{
  if (param_2 != 0) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  }
  return param_2 != 0;
}

/* @k10d cls_105b9afc_delete @ 0x104cfeee
 * name: verified (structural evidence: stores vtable 0x105b9afc to *this; heap_free(this) under (param_2 & 1))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9afc (vtable 0x105b9afc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9afc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9afc_delete(cls_105b9afc *param_1,uint param_2)

{
  if (param_1 != (cls_105b9afc *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105b9afc/*ROM*/;
    object_base_delete((ObjectBase *)(void *)(&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9afc_new @ 0x104cfea2
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b9afc; returns param_1)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9afc (vtable 0x105b9afc, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b9afc; returns param_1
 * @end */

cls_1059e380 * cls_105b9afc_new(cls_105b9afc *param_1)

{
  if ((param_1 != (cls_105b9afc *)0x0) ||
     (param_1 = (cls_105b9afc *)heap_alloc((void *)0x18), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105b9afc/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field5_0x14 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105b9b2c_delete @ 0x104cff66
 * name: verified (structural evidence: stores vtable 0x105b9b2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9b2c (vtable 0x105b9b2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9b2c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9b2c_delete(cls_105b9b2c *param_1,uint param_2)

{
  if (param_1 != (cls_105b9b2c *)0x0) {
    param_1->field_0x0 = 0x105b9b2c/*ROM*/;
    cls_105b9a3c_delete((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9b2c_new @ 0x104cff24
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b9b2c; returns param_1)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9b2c (vtable 0x105b9b2c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b9b2c; returns param_1
 * @end */

cls_105b9a3c * cls_105b9b2c_new(cls_105b9b2c *param_1)

{
  if ((param_1 != (cls_105b9b2c *)0x0) ||
     (param_1 = (cls_105b9b2c *)heap_alloc((void *)0x10), (cls_105b9a3c *)param_1 != (cls_105b9a3c *)0x0)) {
    cls_105b9a3c_new((cls_105b9a3c *)param_1);
    ((cls_105b9a3c *)param_1)->field_0x0 = 0x105b9b2c/*ROM*/;
    ((cls_105b9a3c *)param_1)->field1_0x4 = 0;
    ((cls_105b9a3c *)param_1)->field2_0x8 = 0;
    ((cls_105b9a3c *)param_1)->field3_0xc = 0;
  }
  return (cls_105b9a3c *)param_1;
}

/* @k10d cls_105b9bd0_delete @ 0x104d07c6
 * name: verified (structural evidence: stores vtable 0x105b9bd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9bd0 (vtable 0x105b9bd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9bd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9bd0_delete(cls_105b9bd0 *param_1, uint param_2)

{
  if (param_1 != (cls_105b9bd0 *)0x0) {
    param_1->field_0x0 = 0x105b9bd0/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x10)), 2);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9bd0_new @ 0x104d0770
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b9bd0; returns param_1)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9bd0 (vtable 0x105b9bd0, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b9bd0; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x104d078a) overlaps instruction at (ram,0x104d0788)
    */

uint32_t * cls_105b9bd0_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0x20,0x21);
    *param_1 = 0x105b9bd0/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 4))));
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return param_1;
}

/* @k10d dispatch_event_by_type_104d0518 @ 0x104d0518
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_event_by_type_104d0518(int param_1, int param_2, uint32_t param_x2)

{
  uint32_t uVar1;
  
  if (param_2 != 0) {
    uVar1 = *(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + 0x1c) + 4);
    if (*(short *)(param_2 + 2) == 3) {
      exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)uVar1);
      return 1;
    }
    if (*(short *)(param_2 + 2) == 4) {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
      return 1;
    }
  }
  return 0;
}

/* @k10d dispatch_param_by_type_code @ 0x104d04c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a 2-byte type field in param_2 and calls one of two handlers based on whether it
 *   is 3 or 4.
 * summary:
 *   The function dereferences a pointer chain from param_1 to obtain a value. It then
 *   inspects the short at offset 2 of param_2. If the value is 3, it calls
 *   write_word_to_dynamic_array with the dereferenced value cast to short. If the value is
 *   4, it calls write_to_dynamic_array with the full dereferenced value. It returns 1 if a
 *   handler was called, 0 otherwise.
 * @end */

uint32_t dispatch_param_by_type_code(int param_1, int param_2, uint32_t param_x2)

{
  uint32_t uVar1;
  
  if (param_2 != 0) {
    uVar1 = **(uint32_t **)(*(int *)(param_1 + 4) + 0x1c);
    if (*(short *)(param_2 + 2) == 3) {
      exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)uVar1);
      return 1;
    }
    if (*(short *)(param_2 + 2) == 4) {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
      return 1;
    }
  }
  return 0;
}

/* @k10d dispatch_settings_ui_command @ 0x104d0870
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_settings_ui_command(cls_105b9bd0 *param_1,uint32_t param_2,uint32_t *param_3)

{
  uint8_t uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  byte bVar13;
  uint16_t *puVar7;
  bool bVar14;
  uint uVar8;
  uint32_t uVar9;
  void *pvVar10;
  int iVar11;
  uint32_t uVar12;
  uint32_t *puVar15;
  int iVar16;
  uint8_t *puVar17;
  /* stock frame offsets 0x60..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_60[16];
    uint8_t pad_0_[20];
    int iStack_3c;
    uint8_t pad_1_[16];
    uint32_t uStack_28;
    uint16_t auStack_24[3];
    uint8_t pad_2_[1];
    uint8_t uStack_1d;
    uint16_t auStack_1c[4];
    uint16_t auStack_14[4];
    uint32_t uStack_c;
  } frame_;
  puVar17 = frame_.auStack_60;
  uVar1 = *(uint8_t *)((int)param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
  iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x18)), (int)(1));
  bVar14 = false;
  if ((iVar2 == 2) || (iVar2 == 3)) {
    bVar14 = true;
  }
  if (!bVar14) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    iVar2 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar2 = *(int *)(iVar2 + 4);
    puVar15 = &param_1->field_0x10;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
    iVar2 = set_mode_flag_and_update_ctrl(iVar2,(int)puVar15,1,4);
    if (iVar2 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      return 0;
    }
    break;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      if (iVar2 == 0) {
        pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
        iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
        first_run_set_flag_a((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
        return 0;
      }
      if (iVar2 == 1) {
        pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
        iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
        camera_settings_store_set_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
        return 0;
      }
      if (iVar2 == 2) {
        pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
        iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
        first_run_set_flag_b((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
        return 0;
      }
      if (iVar2 != 3) {
        return 0x83;
      }
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
      camera_settings_store_set_init_magic_14((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
      return 0;
    }
    break;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    bVar14 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar14) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    uVar9 = 0;
    if (iVar2 == 0) {
      iVar2 = first_run_flag_a_done((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else if (iVar2 == 1) {
      iVar2 = camera_settings_store_is_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else if (iVar2 == 2) {
      iVar2 = first_run_flag_b_done((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else if (iVar2 == 3) {
      iVar2 = camera_settings_store_is_init_magic_14((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
      uVar12 = 1;
      if (iVar2 == 0) {
        uVar12 = 0;
      }
    }
    else {
      uVar12 = 0;
      uVar9 = 0x83;
    }
    goto LAB_104d0eca;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      camera_settings_store_set_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)(pvVar10)),(int)(iVar2 != 0));
      return 0;
    }
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    bVar14 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    if (bVar14) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
    }
    iVar2 = camera_settings_store_is_init_magic_08((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)(iVar2 != 0), 0);
    return 0;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      frame_.uStack_28 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      frame_.uStack_28 = frame_.uStack_28 & 0xffff;
      uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
      uVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 2);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 3);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 4);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 5);
      puVar17[3] = 0;
      puVar17[7] = 0;
      puVar17[0xb] = 0;
      puVar7 = frame_.auStack_24;
      puVar17[0xf] = 0;
      calendar_date_new(puVar7,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar17[3],puVar17[7],puVar17[0xb],puVar17[0xf]);
      calendar_date_set_year(puVar7,frame_.uStack_28);
      calendar_date_set_month(puVar7,uVar8 & 0xff);
      calendar_date_set_day(puVar7,uVar3 & 0xff,0);
      calendar_date_set_hour(puVar7,uVar4 & 0xff);
      calendar_date_set_minute(puVar7,uVar5 & 0xff);
      calendar_date_set_second(puVar7,uVar6 & 0xff);
      iVar2 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
      iVar16 = *(int *)(iVar2 + 4);
      rtc_clock_set_local_time((RtcClock *)(uintptr_t)(iVar16), puVar7);
      iVar2 = 8;
      do {
        iVar11 = iVar2 + -1;
        *(uint8_t *)((int)frame_.auStack_24 + iVar2 + 7) = *(uint8_t *)((int)frame_.auStack_24 + iVar2 + -1)
        ;
        iVar2 = iVar11;
      } while (iVar11 != 0);
      rtc_clock_hw_read_time((RtcClock *)(uintptr_t)(iVar16), frame_.auStack_24 + 4);
      calendar_date_delete(frame_.auStack_24 + 4,2);
      goto LAB_104d0da6;
    }
    break;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 6);
    iVar2 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    uVar12 = *(uint32_t *)(iVar2 + 4);
    puVar17[3] = 0;
    puVar17[7] = 0;
    puVar17[0xb] = 0;
    puVar7 = frame_.auStack_14;
    puVar17[0xf] = 0;
    calendar_date_new(puVar7,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar17[3],puVar17[7],puVar17[0xb],puVar17[0xf]);
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(uVar12), puVar7);
    uVar12 = read_first_word_1045c66c(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, 0);
    bVar13 = read_byte_at_offset_two(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 1);
    bVar13 = read_byte_at_offset_three(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 2);
    bVar13 = read_byte_at_offset_5(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 3);
    bVar13 = read_byte_at_offset_six(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 4);
    bVar13 = read_byte_at_offset_seven(puVar7);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), (uint)bVar13, 5);
LAB_104d0da6:
    calendar_date_delete(puVar7,2);
    return 0;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    bVar14 = check_field_at_offset_0x18((int)param_1);
    if (bVar14) {
      iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
      if (iVar2 == 0) {
        camera_settings_store_reset_defaults_all((CameraSettingsStore *)(uintptr_t)((void *)(param_1->field_0x8)));
        return 0;
      }
      if (iVar2 != 1) {
        if (iVar2 == 2) {
          pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
          camera_settings_store_reset_defaults_user_mode((CameraSettingsStore *)(uintptr_t)(pvVar10),uVar12);
          return 0;
        }
        return 0x83;
      }
      pvVar10 = (void *)((uintptr_t)(param_1->field_0x8));
      uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
      camera_settings_store_reset_defaults_bank((CameraSettingsStore *)(uintptr_t)(pvVar10),uVar12);
      return 0;
    }
    break;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    uVar8 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    uVar12 = validate_and_set_setting((int)param_1,iVar2,uVar8);
    return uVar12;
  case 9:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 1);
    iVar2 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    frame_.uStack_c = 0;
    uVar9 = read_setting_from_object((int)param_1,iVar2,&frame_.uStack_c);
    uVar12 = frame_.uStack_c;
LAB_104d0eca:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, 0);
    return uVar9;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0);
    pvVar10 = (void *)settings_snap_get_header_a((SettingsSnapshot *)(uintptr_t)(param_3));
    if ((int)pvVar10 < 1) {
      return 0x83;
    }
    if ((int)pvVar10 < 0x29) {
      iVar11 = heap_alloc_2((int)pvVar10);
      iVar16 = 0;
      iVar2 = (int)pvVar10 + -3;
      if (2 < iVar2) {
        do {
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16);
          *(char *)(iVar11 + iVar16) = (char)uVar12;
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16 + 1);
          *(char *)(iVar11 + iVar16 + 1) = (char)uVar12;
          uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16 + 2);
          *(char *)(iVar11 + iVar16 + 2) = (char)uVar12;
          iVar2 = iVar2 + -3;
          iVar16 = iVar16 + 3;
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        uVar12 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)((int)param_3), iVar16);
        *(char *)(iVar11 + iVar16) = (char)uVar12;
        iVar16 = iVar16 + 1;
      }
      camera_settings_store_copy_bank_bytes_a((CameraSettingsStore *)(uintptr_t)((int)param_1->field_0x8),iVar11,pvVar10,0);
      heap_free_2((cls_105c0074 *)iVar11);
      return 0;
    }
    return 0x83;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)((int)param_3), 0x28);
    iVar16 = 0;
    frame_.iStack_3c = 7;
    iVar2 = 0xb0;
    do {
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 1,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 1);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 2,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 2);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 3,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 3);
      uVar12 = camera_settings_store_get_setting_by_bank((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),iVar2 + 4,0);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)((int)param_3), uVar12, iVar16 + 4);
      iVar16 = iVar16 + 5;
      iVar2 = iVar2 + 5;
      frame_.iStack_3c = frame_.iStack_3c + -1;
    } while (-1 < frame_.iStack_3c);
    return 0;
  default:
    return 0x81;
  }
  return 0x82;
}

/* @k10d dispatch_virtual_method_sequence_104d056e @ 0x104d056e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a chain of virtual methods on an object, passing results to helper functions.
 * summary:
 *   Retrieves an object pointer from param_1 and calls virtual slot 3 (offset 0x1c). If
 *   successful, it calls virtual slot 4 (offset 0x24) and stores the result in a global
 *   structure. It then sequentially calls helper functions
 *   call_helper_if_param2_nonzero_104d06ba, invoke_callback_if_param2_set,
 *   set_flag_bit_2_on_param, and increment_counter_if_nonzero with parameters derived from
 *   find_entry_by_ushort_key and find_entry_by_id_in_table.
 * @end */

uint32_t dispatch_virtual_method_sequence_104d056e(int param_1, int param_2, uint32_t param_x2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar4 = *(int **)(*(int *)(param_1 + 8) + 0xc);
  uVar1 = 1;
  if ((param_2 != 0) && (piVar4 != (int *)0x0)) {
    (((vtbl_entry*)(*piVar4))[3].fn)
              ((int)((vtbl_entry*)(*piVar4))[3].adj + (int)piVar4,*(uint32_t *)(param_2 + 8),param_x2);
    iVar3 = piVar4[1];
    uVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar3),3));
    iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(iVar3),3);
    iVar2 = call_helper_if_param2_nonzero_104d06ba(param_1,uVar1,iVar2);
    uVar1 = 0;
    if (iVar2 != 0) {
      iVar5 = *(int *)(param_2 + 8);
      iVar2 = (((vtbl_entry*)(*piVar4))[4].fn)((int)((vtbl_entry*)(*piVar4))[4].adj + (int)piVar4);
      *(int *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x30) = iVar5 + iVar2;
      uVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar3),4));
      iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(iVar3),4);
      iVar2 = invoke_callback_if_param2_set(param_1,uVar1,iVar2);
      uVar1 = 0;
      if (iVar2 != 0) {
        uVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar3),0x32));
        iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(iVar3),0x32);
        iVar2 = set_flag_bit_2_on_param(param_1,uVar1,iVar2);
        uVar1 = 0;
        if (iVar2 != 0) {
          uVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar3),0x41));
          iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(iVar3),0x41);
          uVar1 = increment_counter_if_nonzero(param_1,uVar1,iVar2);
        }
      }
    }
  }
  return uVar1;
}

/* @k10d empty_stub_104cfe96 @ 0x104cfe96
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 242_event_settings_manager (address-natural: after invoke_virtual_slot_two_on_four_members_104cfe20 0x104cfe20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104cfe96(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104cffa4 @ 0x104cffa4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 242_event_settings_manager (address-natural: after cls_105b9b2c_delete 0x104cff66)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104cffa4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d format_version_string_104d0298 @ 0x104d0298
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Formats a version string with major/minor digits and copies it into a destination
 *   buffer.
 * summary:
 *   If param_2 is non-zero, it initializes a local object, seeds a buffer with 'Ver . ',
 *   and fills the major/minor digits from the 16-bit value returned by
 *   return_global_word_104592ce. It then appends additional strings from fill_byte_array
 *   and the local object, concatenating them into the buffer. Finally, it copies the result
 *   into param_2 via copy_bytes_to_struct_field and cleans up the local object, returning 1
 *   on success.
 * @end */

/* WARNING: Instruction at (ram,0x104d02ac) overlaps instruction at (ram,0x104d02aa)
    */

uint32_t format_version_string_104d0298(uint32_t param_1, int param_2, uint32_t param_x2)

{
  char cVar1;
  ushort uVar6;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint32_t uVar5;
  /* stock frame offsets 0x2e..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    char acStack_2e[33];
    uint8_t uStack_d;
    uint8_t pad_1_[3];
    uint8_t uStack_9;
  } frame_;
  if (param_2 == 0) {
    uVar5 = 0;
  }
  else {
    camera_model_info_new((int)&frame_.uStack_9);
    builtin_strncpy(frame_.acStack_2e + 1,"Ver  .  ",9);
    uVar6 = camera_model_info_get_fw_major();
    frame_.acStack_2e[5] = (char)(uVar6 >> 8) + '0';
    cVar1 = (char)((uVar6 & 0xff) / 10);
    frame_.acStack_2e[7] = cVar1 + '0';
    frame_.acStack_2e[8] = (char)uVar6 + cVar1 * -10 + '0';
    fill_byte_array(frame_.acStack_2e + 10,0x20,0x18);
    iVar2 = rom_info_get_model_name(&frame_.uStack_9);
    pcVar3 = (char *)rom_info_get_model_name(&frame_.uStack_9);
    iVar4 = count_string_bytes(pcVar3);
    while (iVar4 != 0) {
      frame_.acStack_2e[iVar4 + 9] = *(char *)(iVar4 + -1 + iVar2);
      iVar4 = iVar4 + -1;
    }
    pcVar3 = (char *)rom_info_get_model_name(&frame_.uStack_9);
    iVar2 = count_string_bytes(pcVar3);
    iVar4 = count_string_bytes(frame_.acStack_2e + 1);
    while (iVar4 != 0) {
      frame_.acStack_2e[iVar4 + -1 + iVar2 + 0xb] = frame_.acStack_2e[iVar4];
      iVar4 = iVar4 + -1;
    }
    frame_.uStack_d = 0;
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.acStack_2e + 10,0x18);
    camera_model_info_delete(&frame_.uStack_9,2);
    uVar5 = 1;
  }
  return uVar5;
}

/* @k10d get_or_create_singleton_object_104cfcea @ 0x104cfcea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_object_104cfcea(void)

{
  if (iRam80059cbc == 0) {
    iRam80059cbc = 1;
    cls_105b9afc_new((cls_105b9afc *)0x80059ca4/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800107f0/*SDRAM*/);
  }
  return 0x80059ca4/*SDRAM*/;
}

/* @k10d increment_counter_if_nonzero @ 0x104d0740
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   If param_2 is non-zero, reads a value via read_u16_from_struct_array and writes value+1
 *   back via write_word_to_dynamic_array, then returns 1.
 * summary:
 *   The function guards on param_2 != 0. When true it calls
 *   read_u16_from_struct_array(param_2, 0) to obtain a short value, then calls
 *   write_word_to_dynamic_array(param_2, 0, value + 1) to store the incremented value. It
 *   unconditionally returns 1. The callees are unnamed, so the specific subsystem (counter,
 *   index, or state field) is not determinable from the pseudocode alone.
 * @end */

uint32_t increment_counter_if_nonzero(uint32_t param_1, int param_2, uint32_t param_x2)

{
  short sVar1;
  
  if (param_2 != 0) {
    sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,sVar1 + 1);
  }
  return 1;
}

/* @k10d init_four_member_objects @ 0x104cfd1c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates four member objects and calls their virtual slot 2 with argument 0.
 * summary:
 *   The function initializes a struct by creating four instances of classes cls_105b9a7c,
 *   cls_105b9b2c, and cls_105b9a3c (twice). It stores the pointers at offsets 0x08, 0x0c,
 *   0x10, and 0x14 of the object. It then invokes virtual slot 2 (offset 0x14 in vtable) on
 *   each of the four members, passing 0 as the argument. This appears to be a constructor
 *   or initialization routine for a composite object.
 * @end */

void init_four_member_objects(cls_105b9afc *param_1)

{
  void *puVar1;
  int iVar2;
  
  puVar1 = (void *)cls_105b9a7c_new((cls_105b9a7c *)0x0);
  param_1->field_0x8 = (uint32_t)(puVar1);
  puVar1 = (void *)cls_105b9b2c_new((cls_105b9b2c *)0x0);
  param_1->field_0xc = (uint32_t)(puVar1);
  puVar1 = (void *)cls_105b9a3c_new((cls_105b9a3c *)0x0);
  param_1->field_0x10 = (uint32_t)(puVar1);
  puVar1 = (void *)cls_105b9a3c_new((cls_105b9a3c *)0x0);
  param_1->field_0x14 = (uint32_t)(puVar1);
  iVar2 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar2))[2].fn)
            ((void *)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar2))[2].adj),0);
  iVar2 = *(int *)param_1->field_0xc;
  (((vtbl_entry*)(iVar2))[2].fn)
            ((void *)((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar2))[2].adj),0);
  iVar2 = *(int *)param_1->field_0x10;
  (((vtbl_entry*)(iVar2))[2].fn)
            ((void *)((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar2))[2].adj),0);
  iVar2 = *(int *)param_1->field_0x14;
  (((vtbl_entry*)(iVar2))[2].fn)
            ((void *)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar2))[2].adj),0);
  return;
}

/* @k10d init_object_with_two_params @ 0x104cffa6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores two parameters and a constant into an object, then calls two helper functions on
 *   related pointers.
 * summary:
 *   The function writes param_2 and param_3 to offsets 4 and 8 of the object pointed to by
 *   param_1, and sets offset 0xc to 8. It dereferences the pointer at offset 8 to get a
 *   second object, sets its offset 0x28 to 8, and calls read_two_fields_and_store_sum with
 *   the first and second objects. If the second object's offset 0x2c is non-zero, it
 *   updates offset 0x28 to the value from the first object's offset 0xc and calls
 *   accumulate_two_buffer_sizes. Returns 1 if both helper calls return non-zero, else 0.
 * @end */

uint32_t init_object_with_two_params(cls_105b9b2c *param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  param_1->field_0x4 = param_2;
  param_1->field_0x8 = param_3;
  param_1->field_0xc = 8;
  iVar4 = 0;
  iVar3 = *(int *)(param_1->field_0x8 + 8);
  *(uint32_t *)(iVar3 + 0x28) = 8;
  iVar1 = read_two_fields_and_store_sum((int)(param_1),(void *)(iVar3));
  iVar3 = *(int *)(iVar3 + 0x2c);
  if (iVar3 != 0) {
    *(uint32_t *)(iVar3 + 0x28) = param_1->field_0xc;
    iVar4 = accumulate_two_buffer_sizes((int)param_1,iVar3);
  }
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar4 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d initialize_status_struct @ 0x104d080a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Populates a structure with values from four global state getters and initializes a sub-
 *   field.
 * summary:
 *   The function retrieves pointers from four unknown global state functions
 *   (camera_settings_mgr_get_instance, nv_settings_subsystem_get_instance,
 *   cpucom_channel_mgr_get_instance) and copies specific offsets into the structure
 *   pointed to by param_1. It calls an unknown function at 0x104836de, retrieves a value
 *   from 0x10520adc, and initializes a sub-structure at offset 0x10 via wait_flg_obj. The
 *   specific camera subsystem is not identifiable from the provided callees.
 * @end */

uint32_t initialize_status_struct(int param_1, uint32_t param_x1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = camera_settings_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 4);
  iVar1 = nv_settings_subsystem_get_instance();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 4);
  nv_settings_mgr_get_block1(*(NvSettingsMgr **)(param_1 + 0xc));
  uVar2 = FUN_10520adc();
  *(uint32_t *)(param_1 + 0x1c) = uVar2;
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(param_1 + 0x10)), 0);
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x18) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d invoke_callback_if_param2_set @ 0x104d06e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_to_dynamic_array with param_2 and a value from a nested pointer chain if
 *   param_2 is non-zero.
 * summary:
 *   The function checks if param_2 is non-zero. If so, it dereferences a chain of pointers
 *   starting from param_1+4, then +0x18, then +0x30 to retrieve an argument, and passes it
 *   along with param_2 and 0 to write_to_dynamic_array. It returns true if param_2 was non-
 *   zero, false otherwise. The specific role of write_to_dynamic_array and the data
 *   structure at param_1 are unknown.
 * @end */

bool invoke_callback_if_param2_set(int param_1, int param_2, uint32_t param_x2)

{
  if (param_2 != 0) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(*(int *)(param_1 + 4) + 0x18) + 0x30));
  }
  return param_2 != 0;
}

/* @k10d invoke_virtual_slot_two_on_four_members_104cfdba @ 0x104cfdba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_two_on_four_members_104cfdba(cls_105b9afc *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0xc;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x10;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x14;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d invoke_virtual_slot_two_on_four_members_104cfe20 @ 0x104cfe20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_two_on_four_members_104cfe20(cls_105b9afc *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0xc;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x10;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x14;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d process_buffer_entry @ 0x104d0124
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes a buffer entry by calling helpers and updating an offset field based on the
 *   result.
 * summary:
 *   The function takes a structure pointer (param_1) and an ID (param_2). If the ID is non-
 *   zero, it calls write_to_dynamic_array and read_array_element_by_index to obtain a
 *   buffer pointer. It copies a value from param_1+0xc to the buffer at offset 0x28 and
 *   calls layout_list_items_sequentially. If a status field at buffer+0x20 is 1, it
 *   delegates to process_sequential_event_ids; otherwise, it calls sum_two_values_plus_six
 *   to get a size/delta and adds it to the offset stored at param_1+0xc. Returns 1 on
 *   success or the result of the delegated call.
 * @end */

uint32_t process_buffer_entry(int param_1,int param_2)

{
  uint32_t uVar1;
  void *pvVar2;
  int iVar3;
  
  uVar1 = 1;
  if (param_2 != 0) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(param_1 + 0xc));
    pvVar2 = (void *)exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(param_2),0);
    *(uint32_t *)((int)pvVar2 + 0x28) = *(uint32_t *)(param_1 + 0xc);
    exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)pvVar2));
    if (*(int *)((int)pvVar2 + 0x20) == 1) {
      uVar1 = process_sequential_event_ids(param_1,pvVar2);
    }
    else {
      iVar3 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(pvVar2));
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar3;
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d process_sequential_event_ids @ 0x104d018c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes a chain of event IDs from a source object, updating a counter in the target
 *   object.
 * summary:
 *   The function iterates through a specific sequence of IDs (0xa002, 0xa003, 0xa401,
 *   0x927c) using helper functions to retrieve data from param_2. It calls corresponding
 *   handlers (dispatch_param_by_type_code, dispatch_event_by_type_104d0518,
 *   call_helper_if_param_nonzero_104d04a6, dispatch_virtual_method_sequence_104d056e) with
 *   param_1 and the retrieved data. After the main chain, it calls
 *   layout_list_items_sequentially and sum_two_values_plus_six, adding the result to the
 *   value at param_1 + 0xc. If the last handler returned non-zero, it processes two
 *   additional IDs (0xa005, 0x8825) via process_buffer_entry.
 * @end */

uint32_t process_sequential_event_ids(int param_1,void *param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0xa002)));
  iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)((int)param_2),0xa002);
  iVar3 = dispatch_param_by_type_code(param_1,uVar1,iVar2);
  iVar2 = 0;
  if (iVar3 != 0) {
    uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0xa003)));
    iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)((int)param_2),0xa003);
    iVar3 = dispatch_event_by_type_104d0518(param_1,uVar1,iVar2);
    iVar2 = 0;
    if (iVar3 != 0) {
      uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0xa401)));
      iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)((int)param_2),0xa401);
      iVar3 = call_helper_if_param_nonzero_104d04a6(param_1,uVar1,iVar2);
      iVar2 = 0;
      if (iVar3 != 0) {
        uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0x927c)));
        iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)((int)param_2),0x927c);
        iVar2 = dispatch_virtual_method_sequence_104d056e(param_1,uVar1,iVar2);
      }
    }
  }
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)param_2));
  iVar3 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(param_2));
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar3;
  uVar1 = 0;
  if (iVar2 != 0) {
    uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0xa005)));
    iVar2 = process_buffer_entry(param_1,uVar1);
    uVar1 = 0;
    if (iVar2 != 0) {
      uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0x8825)));
      uVar1 = process_buffer_entry(param_1,uVar1);
    }
  }
  return uVar1;
}

/* @k10d read_two_fields_and_store_sum @ 0x104cfff6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two fields from param_2, processes them via helpers, and stores their sum in
 *   param_1.
 * summary:
 *   The function retrieves a value and an offset for field 0x131 from param_2 using
 *   find_entry_by_ushort_key and find_entry_by_id_in_table, then passes them to
 *   format_version_string_104d0298. If that call succeeds, it repeats the process for field
 *   0x132 using send_message_if_valid_id. It then reads an integer from param_2+0x28, adds
 *   the result of sum_two_values_plus_six(param_2), and stores the sum in param_1+0xc.
 *   Finally, if the second field was processed, it reads field 0x8769 and passes it to
 *   process_buffer_entry.
 * @end */

uint32_t read_two_fields_and_store_sum(int param_1,void *param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0x131)));
  iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)((int)param_2),0x131);
  iVar3 = format_version_string_104d0298(param_1,uVar1,iVar2);
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)param_2));
  iVar2 = 0;
  if (iVar3 != 0) {
    uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0x132)));
    iVar2 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)((int)param_2),0x132);
    iVar2 = send_message_if_valid_id(param_1,uVar1,iVar2);
    exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)param_2));
  }
  iVar4 = *(int *)((int)param_2 + 0x28);
  iVar3 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(param_2));
  *(int *)(param_1 + 0xc) = iVar4 + iVar3;
  uVar1 = 0;
  if (iVar2 != 0) {
    uVar1 = (uintptr_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)((int)(param_2)),(uint)(0x8769)));
    uVar1 = process_buffer_entry(param_1,uVar1);
  }
  return uVar1;
}

/* @k10d return_1_stub_104cff9c @ 0x104cff9c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 242_event_settings_manager (address-natural: after cls_105b9b2c_delete 0x104cff66)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104cff9c(void)

{
  return 1;
}

/* @k10d return_1_stub_104cffa0 @ 0x104cffa0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 242_event_settings_manager (address-natural: after cls_105b9b2c_delete 0x104cff66)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104cffa0(void)

{
  return 1;
}

/* @k10d send_message_if_valid_id @ 0x104d0412
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs and sends a message to a target if the provided ID is non-zero.
 * summary:
 *   Checks if param_2 is non-zero. If so, it initializes a local structure via
 *   alloc_and_init_small_struct_1045c524, retrieves a context pointer from
 *   rtc_clock_mgr_get_instance, and passes the structure to
 *   rtc_clock_get_local_time. It then calls exif_datetime_codec_get_instance and
 *   exif_datetime_codec_format to process the structure into a buffer, and finally calls
 *   copy_bytes_to_struct_field with param_2 and the buffer. Returns true if param_2 was
 *   non-zero.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool send_message_if_valid_id(uint32_t param_1, int param_2, uint32_t param_x2)

{
  int iVar1;
  uint32_t uVar2;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_24[20];
    uint16_t auStack_10[4];
  } frame_;
  if (param_2 != 0) {
    calendar_date_new(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
    iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), frame_.auStack_10);
    uVar2 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar2),frame_.auStack_10,frame_.acStack_24);
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.acStack_24,0x14);
    calendar_date_delete(frame_.auStack_10,2);
  }
  return param_2 != 0;
}

/* @k10d set_flag_bit_2_on_param @ 0x104d070e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * @end */

uint32_t set_flag_bit_2_on_param(uint32_t param_1, int param_2, uint32_t param_x2)

{
  byte bVar1;
  
  if (param_2 != 0) {
    bVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,bVar1 | 4);
  }
  return 1;
}

/* @k10d thunk_FUN_104d105a_104d0b1c @ 0x104d0b1c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed return_zero_thunk)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a constant zero value with no side effects.
 * summary:
 *   The function is a trivial thunk that immediately returns 0. It contains no logic,
 *   memory access, or calls to other functions. It likely serves as a placeholder or a
 *   default handler in a function pointer table.
 * @end */

uint32_t thunk_FUN_104d105a_104d0b1c(void)

{
  return 0;
}

/* @k10d thunk_FUN_104d105a_104d0b6c @ 0x104d0b6c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed return_zero_thunk)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant zero with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 0. It performs no
 *   memory access, no MMIO operations, and calls no other functions. It is a trivial stub
 *   or placeholder.
 * @end */

uint32_t thunk_FUN_104d105a_104d0b6c(void)

{
  return 0;
}
