/*
 * EventNodeOpsB (51 event/node state helpers from 253_, VA 0x104e687a..0x104e80f0)
 * Consolidated from 253_factory_screen_manager (51 functions).
 * VA range: 0x104e687a..0x104e80f0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_node_ops_b.h"
#include "sdfs_node_pool.h"
#include "sdfs_driver.h"
#include "fatfs_node_ops.h"
#include "exif_builder_base.h"
#include "exif_subifd_tag_entry.h"
#include "exif_ifd_table.h"
#include "rtos_mutex.h"
#include "shooting_mode_ctx_ops.h"
#include "mode_ctrl_subsys_mgr.h"
#include "usb_subsystem.h"
#include "service_menu_mgr.h"
#include "imaging_ctx_ops.h"
#include "settings_ctx_mgr_109.h"
#include "script_runner_mgr.h"
#include "event_flag_sync_ops.h"
#include "gui_size.h"
#include "gui_rect.h"
#include "gui_point.h"
#include "settings_init_241.h"
#include "gui_filled_rect.h"
#include "gui_rect_frame.h"
#include "gui_leaf.h"
#include "ae_metering_sensor_ops.h"
#include "rtos_event_flag.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "fatfs_sector_ops.h"
#include "settings_core_ops_b.h"
#include "fatfs_dir_ops.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"

/* @k10d copy_nine_words_to_object_104e687a @ 0x104e687a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_nine_words_to_object_104e687a(cls_105c1218 *param_1,uint32_t *param_2)

{
  param_1->field_0x8 = *param_2;
  param_1->field_0xc = param_2[1];
  param_1->field_0x10 = param_2[2];
  param_1->field_0x14 = param_2[3];
  param_1->field_0x18 = param_2[4];
  param_1->field_0x1c = param_2[5];
  param_1->field_0x20 = param_2[6];
  param_1->field_0x24 = param_2[7];
  param_1->field_0x28 = param_2[8];
  return 1;
}

/* @k10d return_1_stub_104e68c4 @ 0x104e68c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e687a 0x104e687a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104e68c4(void)

{
  return 1;
}

/* @k10d empty_stub_104e68c8 @ 0x104e68c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e687a 0x104e687a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e68c8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_104e68ca @ 0x104e68ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e687a 0x104e687a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e68ca(int param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  **(uint16_t **)(param_1 + 0xc) = 0;
  **(uint16_t **)(param_1 + 8) = 0x823;
  **(uint16_t **)(param_1 + 0x10) = 0x142;
  **(uint32_t **)(param_1 + 0x14) = param_2;
  **(uint32_t **)(param_1 + 0x18) = param_3;
  **(uint32_t **)(param_1 + 0x1c) = 0;
  **(uint32_t **)(param_1 + 0x20) = 0;
  **(int **)(param_1 + 0x24) = param_4 << 9;
  **(uint32_t **)(param_1 + 0x28) = 0;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x8000;
  return 1;
}

/* @k10d sd_dma_start @ 0x104e6920
 * name: verified (structural evidence: emulator: modelled as an immediate copy; required for card block reads)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Starts the SD block DMA channel at 0xd60: control +2 = 0x813, +0x14 source, +0x18 dest,
 *   +0x24 count = blocks<<9, start bit 0x8000; moves card buffer-port data to memory.
 * summary:
 *   VERIFIED: emulator: modelled as an immediate copy; required for card block reads
 * @end */

uint32_t sd_dma_start(cls_105c1218 *param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  *(uint16_t *)param_1->field_0xc = 0;
  *(uint16_t *)param_1->field_0x8 = 0x813;
  *(uint16_t *)param_1->field_0x10 = 0x4a;
  *(uint32_t *)param_1->field_0x14 = param_2;
  *(uint32_t *)param_1->field_0x18 = param_3;
  *(uint32_t *)param_1->field_0x1c = 0;
  *(uint32_t *)param_1->field_0x20 = 0;
  *(int *)param_1->field_0x24 = param_4 << 9;
  *(uint32_t *)param_1->field_0x28 = 0;
  *(ushort *)param_1->field_0x10 = *(ushort *)param_1->field_0x10 | 0x8000;
  return 1;
}

/* @k10d check_object_state_flags_104e6974 @ 0x104e6974
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit state word from an object and returns 1 if bit 8 is set, otherwise
 *   dispatches a virtual call or sets bit 11.
 * summary:
 *   The function dereferences a pointer at offset 0xc of the input object to get a 16-bit
 *   status word. It checks bits 11, 12, 8, and 9. If bits 11 or 12 are set, it sets bit 11
 *   in a word at offset 0x10. If bit 8 is set, it returns 1. If bit 9 is set (and 8, 11, 12
 *   are clear), it invokes a virtual method (slot 8) on the object. Otherwise it returns 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t check_object_state_flags_104e6974(cls_105c1218 *param_1)

{
  ushort *puVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  puVar1 = (ushort *)param_1->field_0xc;
  if (((*puVar1 & 0x800) == 0) && ((*puVar1 & 0x1000) == 0)) {
    if ((*puVar1 & 0x100) == 0) {
      if ((*puVar1 & 0x200) != 0) {
        (((vtbl_entry*)(param_1->field_0x4))[8].fn)
                  ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[8].adj);
      }
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    *(ushort *)param_1->field_0x10 = *(ushort *)param_1->field_0x10 | 0x800;
  }
  return uVar2;
}

/* @k10d FUN_104e69d2 @ 0x104e69d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_object_state_flags_104e6974 0x104e6974)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e69d2(int param_1)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0x7fff;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x800;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xf7ff;
  **(uint16_t **)(param_1 + 0xc) = 0;
  return 1;
}

/* @k10d FUN_104e6a08 @ 0x104e6a08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_object_state_flags_104e6974 0x104e6974)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104e6a08(int param_1)

{
  return (**(ushort **)(param_1 + 0xc) & 0x8000) != 0;
}

/* @k10d process_sensor_readout_request_104e6a1c @ 0x104e6a1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 358 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_object_state_flags_104e6974 0x104e6974)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x104e6b80) overlaps instruction at (ram,0x104e6b7e)
    */

int process_sensor_readout_request_104e6a1c(uint32_t param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  ushort uVar5;
  /* stock frame offsets 0x2cc..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_2cc;
    int iStack_2c8;
    uint8_t pad_0_[4];
    uint uStack_2c0;
    int iStack_2bc;
    uint16_t uStack_2b8;
    uint16_t uStack_2b6;
    uint8_t pad_1_[548];
    int* piStack_90;
    ushort uStack_8c;
    uint16_t uStack_8a;
    uint32_t uStack_88;
    uint16_t uStack_84;
    uint16_t uStack_82;
    int iStack_80;
    uint uStack_7c;
    uint uStack_78;
    int iStack_74;
    uint uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    void* pvStack_64;
    uint32_t uStack_60;
    int iStack_5c;
    int iStack_58;
    uint32_t uStack_54;
    uint8_t auStack_50[32];
    uint8_t* puStack_30;
    int* piStack_2c;
    uint uStack_28;
    int iStack_24;
    int* piStack_20;
    uint uStack_1c;
  } frame_;
  if ((param_2 & 0xfffffcf4) == 0) {
    if (((((param_2 & 1) == 0) && ((param_2 & 2) == 0)) && (param_2 != 0)) || ((param_2 & 0x100) != 0)) {
      iVar1 = -0x16;
    }
    else {
      iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&frame_.piStack_20));
      if (iVar1 == 0) {
        if (*(int *)(*frame_.piStack_20 + 8) == 1) {
          pvVar4 = *(void **)(*frame_.piStack_20 + 0xc);
          if (*(short *)(*(int *)((int)pvVar4 + 100) + 0xe) == 0) {
            if ((param_2 == 0) || (*(int *)((int)pvVar4 + 0x7c) != 1)) {
              uVar5 = 6;
              if (param_2 != 0) {
                uVar5 = 7;
              }
              if ((uint)frame_.piStack_20[9] < 2) {
                iVar1 = -0x334;
              }
              else {
                frame_.iStack_5c = frame_.piStack_20[8];
                frame_.iStack_58 = frame_.piStack_20[9] + -1;
                frame_.uStack_54 = 1;
                frame_.puStack_30 = frame_.auStack_50;
                iVar1 = dispatch_param2_command((int)pvVar4,&frame_.iStack_5c,frame_.puStack_30);
                if (iVar1 == 0) {
                  frame_.piStack_2c = &frame_.iStack_2cc;
                  swap_lens_info_fields(frame_.puStack_30,1,frame_.piStack_2c);
                  frame_.iStack_2cc = frame_.piStack_20[5];
                  frame_.iStack_2c8 = frame_.piStack_20[7] + -1;
                  iVar1 = check_flag_and_dispatch_104e6dd0(pvVar4,frame_.piStack_2c,param_2);
                  if ((iVar1 == 0) &&
                     (iVar1 = allocate_and_link_event_node_105382e4((int)pvVar4,uVar5,(int *)&frame_.piStack_90,frame_.piStack_2c),
                     iVar1 == 0)) {
                    frame_.uStack_28 = param_2 & 0x200;
                    if ((frame_.uStack_28 == 0) ||
                       (iVar1 = init_struct_and_dispatch((int)pvVar4,frame_.piStack_2c), iVar1 == 0)) {
                      frame_.uStack_88 = 1;
                      frame_.uStack_8a = (uint16_t)param_2;
                      frame_.uStack_84 = frame_.uStack_2b8;
                      frame_.uStack_82 = frame_.uStack_2b6;
                      frame_.iStack_80 = frame_.iStack_2bc;
                      frame_.uStack_7c = frame_.uStack_2c0;
                      frame_.uStack_78 = 0;
                      frame_.uStack_68 = 0;
                      frame_.pvStack_64 = (void *)0x0;
                      frame_.uStack_60 = 0;
                      frame_.uStack_8c = uVar5;
                      if (frame_.iStack_2bc != 0) {
                        if (param_2 == 0) {
                          iVar1 = read_data_into_buffer((int)(pvVar4), (int)(&frame_.piStack_90));
                        }
                        else {
                          uVar2 = unsigned_divide(frame_.iStack_2bc - 1,*(uint *)((int)pvVar4 + 0x10));
                          iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar4,frame_.uStack_2c0,uVar2,&frame_.uStack_78);
                        }
                        if (iVar1 != 0) {
                          if (iVar1 == -0x1f5) {
                            iVar1 = -0x390;
                          }
                          fatfs_pool_free(frame_.pvStack_64);
                          frame_.pvStack_64 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          return iVar1;
                        }
                        iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar4,frame_.uStack_78,1,&frame_.uStack_1c);
                        if (iVar1 != 0) {
                          fatfs_pool_free(frame_.pvStack_64);
                          frame_.pvStack_64 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          return iVar1;
                        }
                        if (frame_.uStack_1c <= *(uint *)((int)pvVar4 + 0x50)) {
                          fatfs_pool_free(frame_.pvStack_64);
                          frame_.pvStack_64 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          return -0x390;
                        }
                      }
                      if ((param_2 & 8) == 0) {
                        frame_.iStack_74 = 0;
                        frame_.uStack_70 = frame_.uStack_2c0;
                      }
                      else {
                        frame_.iStack_74 = frame_.iStack_2bc;
                        frame_.uStack_70 = frame_.uStack_78;
                      }
                      frame_.uStack_6c = 0;
                      iVar3 = sdfs_node_pool_alloc_and_link((int)(pvVar4), (int *)(&frame_.piStack_90), (uint *)(&frame_.iStack_24));
                      if (iVar3 == 0) {
                        if ((frame_.uStack_28 == 0) || (iVar3 = try_primary_then_fallback_loader(pvVar4), iVar3 == 0)) {
                          iVar1 = frame_.iStack_24;
                          if (iVar3 < 0) {
                            sdfs_node_pool_remove((uint32_t)(frame_.iStack_24));
                            decrement_lens_update_step(uVar5,frame_.piStack_90);
                            iVar1 = iVar3;
                          }
                        }
                        else {
                          sdfs_node_pool_remove((uint32_t)(frame_.iStack_24));
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          iVar1 = iVar3;
                        }
                      }
                      else {
                        fatfs_pool_free(frame_.pvStack_64);
                        frame_.pvStack_64 = (void *)0x0;
                        try_primary_then_fallback_loader(pvVar4);
                        decrement_lens_update_step(uVar5,frame_.piStack_90);
                        iVar1 = iVar3;
                      }
                    }
                    else {
                      decrement_lens_update_step(uVar5,frame_.piStack_90);
                    }
                  }
                }
              }
            }
            else {
              iVar1 = -0x1e;
            }
          }
          else {
            iVar1 = -6;
          }
        }
        else {
          iVar1 = -9;
        }
      }
    }
  }
  else {
    iVar1 = -0x16;
  }
  return iVar1;
}

/* @k10d check_flag_and_dispatch_104e6dd0 @ 0x104e6dd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Checks bit 4 of a flag byte in param_2 and returns an error code or calls a helper
 *   based on param_3 and bit 0.
 * summary:
 *   The function inspects the byte at offset 0x1f of the object pointed to by param_2. If
 *   bit 4 is set, it returns 0xffffffeb (-21). If param_3 is zero or bit 0 is clear, it
 *   calls validate_lens_fw_update_params with param_1 and param_2. Otherwise, it returns
 *   0xffffffe2 (-30). The caller is process_sensor_readout_request_104e6a1e.
 * @end */

__attribute__((noinline, noipa)) uint32_t check_flag_and_dispatch_104e6dd0(void *param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  if ((*(byte *)((int)param_2 + 0x1f) & 0x10) == 0x10) {
    uVar1 = 0xffffffeb;
  }
  else if ((param_3 == 0) || ((*(byte *)((int)param_2 + 0x1f) & 1) == 0)) {
    uVar1 = validate_lens_fw_update_params((int)param_1,param_2);
  }
  else {
    uVar1 = 0xffffffe2;
  }
  return uVar1;
}

/* @k10d cls_105c1268_new @ 0x104e6ea4
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105c1268; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c1268 (vtable 0x105c1268, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105c1268; returns param_1
 * @end */

int cls_105c1268_new(cls_105c1268 *param_1)

{
  if ((param_1 != (cls_105c1268 *)0x0) ||
     (param_1 = (cls_105c1268 *)heap_alloc((void *)0x10), param_1 != (cls_105c1268 *)0x0)) {
    exif_builder_base_new((ExifBuilderBase *)param_1);
    param_1->field_0x8 = 0x105c1268/*ROM*/;
    param_1->field_0xc = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105c1268_delete @ 0x104e6ee0
 * name: verified (structural evidence: stores vtable 0x105c1268 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1268 (vtable 0x105c1268): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1268 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c1268_delete(cls_105c1268 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1268 *)0x0) {
    param_1->field_0x8 = 0x105c1268/*ROM*/;
    exif_builder_base_delete((ExifBuilderBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_and_dispatch_two_stage @ 0x104e6f18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a struct from a source pointer, calls a setup function, then conditionally
 *   calls a second function if setup succeeds.
 * summary:
 *   The function copies a pointer from param_3+8 into param_1[3] and a nested value into
 *   param_1[1], then zeros param_1[0]. It calls write_two_byte_status_to_object with the
 *   initialized struct and param_2. If that call returns non-zero, it increments param_1[0]
 *   by 8 and calls process_event_sequence_with_callbacks with the struct, param_2, and a
 *   value from the pointer stored in param_1[3]. Returns 1 if the second call succeeds, 0
 *   otherwise.
 * @end */

uint32_t init_and_dispatch_two_stage(cls_105c1268 *param_1,int *param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_3 + 8);
  param_1->field_0xc = iVar2;
  param_1->field_0x4 = *(uint32_t *)(*(int *)(iVar2 + 8) + 0x28);
  param_1->field_0x0 = 0;
  iVar2 = exif_builder_base_write_tiff_header((ExifBuilderBase *)(uintptr_t)param_1,param_2);
  uVar1 = 0;
  if (iVar2 != 0) {
    param_1->field_0x0 = param_1->field_0x0 + 8;
    iVar2 = process_event_sequence_with_callbacks(param_1,param_2,*(int *)(param_1->field_0xc + 8));
    if (iVar2 != 0) {
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d process_event_sequence_with_callbacks @ 0x104e6f68
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Processes a sequence of event IDs, invoking virtual callbacks and updating state based
 *   on results.
 * summary:
 *   The function first calls accumulate_value_if_valid to initialize or check a state. It
 *   then iterates through a series of event IDs (0x8769, 0x927c, 0xa005, 0x8825) using
 *   find_entry_by_ushort_key and read_array_element_by_index. For specific events, it
 *   invokes a virtual method on an object found at param_1+0xc and calls a virtual method
 *   on param_2. Finally, it checks a virtual method on param_2 and updates a local flag if
 *   a subsequent call to accumulate_value_if_valid succeeds.
 * @end */

__attribute__((noinline, noipa)) uint32_t process_event_sequence_with_callbacks(void *param_1,int *param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar2 = accumulate_value_if_valid(param_1,param_2,param_3);
  if (((iVar2 != 0) && (iVar2 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(param_3),0x8769)), iVar2 != 0)) &&
     (iVar2 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(iVar2),0), iVar2 != 0)) {
    accumulate_value_if_valid(param_1,param_2,iVar2);
    iVar3 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar2),0x927c));
    if ((iVar3 != 0) &&
       (piVar1 = *(int **)(*(int *)((int)param_1 + 0xc) + 0xc), piVar1 != (int *)0x0)) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,0);
    }
    iVar3 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar2),0xa005));
    if (iVar3 != 0) {
      iVar3 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(iVar3),0);
      accumulate_value_if_valid(param_1,param_2,iVar3);
    }
    iVar2 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar2),0x8825));
    if (iVar2 != 0) {
      iVar2 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(iVar2),0);
      accumulate_value_if_valid(param_1,param_2,iVar2);
    }
    iVar2 = (((vtbl_entry*)(*param_2))[9].fn)((int)((vtbl_entry*)(*param_2))[9].adj + (int)param_2);
    if ((iVar2 == 0) && (iVar2 = accumulate_value_if_valid(param_1,param_2,*(int *)(param_3 + 0x2c)), iVar2 != 0)
       ) {
      uStack_c = 1;
    }
  }
  return uStack_c;
}

/* @k10d accumulate_value_if_valid @ 0x104e7056
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t accumulate_value_if_valid(int *param_1,void *param_2,int param_3)

{
  bool bVar2;
  int iVar1;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((param_3 != 0) && (bVar2 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)(param_3),param_2,0), bVar2)) {
    iVar1 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)((void *)param_3));
    uVar3 = 1;
    *param_1 = *param_1 + iVar1;
  }
  return uVar3;
}

/* @k10d call_helper_if_param_nonzero_104e708e @ 0x104e708e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Returns zero if param_3 is zero, otherwise calls read_array_element_by_index then
 *   accumulate_value_if_valid and returns the latter's result.
 * summary:
 *   The function guards on param_3 being non-zero. When true, it invokes
 *   read_array_element_by_index with (param_3, 0) and discards the return value, then calls
 *   accumulate_value_if_valid with (param_1, param_2, result_of_first_call) and returns
 *   that value. When param_3 is zero it returns 0 without calling either callee. No camera
 *   subsystem is identifiable from the pseudocode or the unnamed callees.
 * @end */

uint32_t call_helper_if_param_nonzero_104e708e(int *param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (param_3 != 0) {
    iVar2 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(param_3),0);
    uVar1 = accumulate_value_if_valid(param_1,param_2,iVar2);
  }
  return uVar1;
}

/* @k10d cls_105c12a0_new @ 0x104e70f2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105c12a0; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c12a0 (vtable 0x105c12a0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105c12a0; returns param_1
 * @end */

void cls_105c12a0_new(cls_105c12a0 *param_1)

{
  if ((param_1 != (cls_105c12a0 *)0x0) ||
     (param_1 = (cls_105c12a0 *)heap_alloc((void *)4), param_1 != (cls_105c12a0 *)0x0)) {
    param_1->field_0x0 = 0x105c12a0/*ROM*/;
  }
  return;
}

/* @k10d destructor_cls_105c12a0 @ 0x104e7112
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deletes a cls_105c12a0 object by storing its vtable pointer and freeing the heap block
 *   if the flag bit is set.
 * summary:
 *   This is virtual method slot 1 (the deleting destructor) of class cls_105c12a0. It first
 *   checks that param_1 is non-NULL, then writes the vtable address 0x105c12a0 into the
 *   object's first word. If bit 0 of param_2 is set, it calls heap_free on the object
 *   pointer, which matches the C++ operator delete idiom of storing the vtable before
 *   freeing. The caller init_class_105aa3ec_object is a verified constructor/destructor
 *   body of another class, consistent with this being a destructor.
 * @end */

void destructor_cls_105c12a0(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c12a0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d free_object_if_flag_set_104e7132 @ 0x104e7132
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Writes a fixed pointer into an object field and frees the object if a flag bit is set.
 * summary:
 *   Takes an object pointer and a flags word. If the pointer is non-NULL, it stores the
 *   constant 0x105c1334 at offset 0x10 of the object. If bit 0 of the flags word is set, it
 *   calls heap_free on the object. This matches the C++ operator delete pattern where the
 *   vtable is restored before freeing.
 * @end */

void free_object_if_flag_set_104e7132(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x105c1334/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c1344_new @ 0x104e7154
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105c1344; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c1344 (vtable 0x105c1344, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105c1344; returns param_1
 * @end */

uint32_t * cls_105c1344_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x40), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    *param_1 = 0x105c1344/*ROM*/;
    param_1[10] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)((param_1 + 0xb))));
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)((param_1 + 0xd))));
    *(uint8_t *)(param_1 + 0xf) = 0;
    *(uint8_t *)((int)param_1 + 0x3d) = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
  }
  return param_1;
}

/* @k10d cls_105c1344_delete @ 0x104e71d8
 * name: verified (structural evidence: stores vtable 0x105c1344 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1344 (vtable 0x105c1344): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1344 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c1344_delete(cls_105c1344 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1344 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c1344/*ROM*/);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x34, 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x2c, 2);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d set_two_word_flags_to_31 @ 0x104e722a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

uint32_t set_two_word_flags_to_31(cls_105c1344 *param_1)

{
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x2c, 1, 0x1f);
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x34, 1, 0x1f);
  return 1;
}

/* @k10d return_constant_one_104e7258 @ 0x104e7258
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_one_104e7258(void)

{
  return 1;
}

/* @k10d empty_stub_104e725c @ 0x104e725c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after return_constant_one_104e7258 0x104e7258)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e725c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d app_screen_factory_by_mode @ 0x104e725e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed lazy_create_screen_by_mode)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves or lazily creates a screen object for a given mode index, caching it in the
 *   manager struct.
 * summary:
 *   The function checks a pointer array at param_1+4 indexed by param_2. If the slot is
 *   empty, it dispatches to one of four factory functions based on the mode (0-3) to create
 *   a new object. It then initializes the object, stores the pointer in the cache, and
 *   optionally calls an activation routine if param_3 is non-zero. It uses lock/unlock
 *   primitives (call_kernel_with_short_id/88) around the operation.
 * @end */

__attribute__((noinline, noipa)) void * app_screen_factory_by_mode(int param_1,int param_2,int param_3)

{
  void *pvVar1;
  uint32_t uVar2;
  int iVar3;
  void *pvVar4;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x2c)));
  pvVar1 = *(void **)(param_1 + 4 + param_2 * 4);
  if (pvVar1 == 0) {
    if (*(char *)(param_1 + 0x3d) == '\0') {
      *(uint8_t *)(param_1 + 0x3d) = 1;
      uVar2 = imaging_ctx_get_or_create_singleton();
      invoke_three_virtual_methods((uint32_t)(param_1),(int *)(uVar2));
      uVar2 = (uint32_t)(uintptr_t)usb_subsystem_get_instance();
      invoke_three_virtual_methods((uint32_t)(param_1),(int *)(uVar2));
    }
    if (param_2 == 2) {
      iVar3 = (int)(uintptr_t)mode_ctrl_subsys_mgr_get_instance();
    }
    else if (param_2 == 0) {
      iVar3 = get_or_create_singleton_object_103b9478();
    }
    else if (param_2 == 1) {
      iVar3 = get_or_create_singleton_object_10390eea();
    }
    else {
      if (param_2 != 3) {
        pvVar1 = (void *)0x0;
        goto LAB_104e7336;
      }
      iVar3 = (int)(uintptr_t)svc_menu_mgr_get_instance();
    }
    invoke_three_virtual_methods((uint32_t)(param_1),(int *)(iVar3));
    pvVar1 = *(void **)(iVar3 + 4);
    if (pvVar1 != 0) {
      if (*(int *)(param_1 + 0x28) == 0) {
        pvVar4 = (void *)0x0;
      }
      else {
        pvVar4 = (void *)(*(int *)(param_1 + 0x28) + 4);
      }
      set_pointer_if_null(pvVar1,pvVar4);
      *(void **)(param_1 + 4 + param_2 * 4) = pvVar1;
      if (param_3 != 0) {
        release_up_to_nine_pointers(param_1,0,pvVar1);
      }
    }
  }
LAB_104e7336:
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x2c)));
  return pvVar1;
}

/* @k10d app_screen_create_all @ 0x104e734a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed create_screen_mode_if_needed)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Creates and initializes a screen mode object if it does not already exist, returning
 *   the mode handle.
 * summary:
 *   The function checks if the screen mode at index param_2 is null. If so, and if the mode
 *   is in the range 0-2, it initializes the object structure (setting flags at 0x3d and
 *   0x3c), calls app_screen_factory_by_mode for indices 0-4 to set up sub-components, and
 *   allocates/links several pointers via invoke_three_virtual_methods and
 *   set_pointer_if_null. It finally calls release_up_to_nine_pointers to activate the mode.
 *   The function returns the pointer stored at param_1 + 0x18 + param_2*4.
 * @end */

/* WARNING: Instruction at (ram,0x104e737e) overlaps instruction at (ram,0x104e737c)
    */

uint32_t app_screen_create_all(int param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint8_t uVar3;
  void *pvVar4;
  void *pvVar5;
  uint32_t *puVar6;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x34)));
  puVar6 = (uint32_t *)(param_1 + 0x18);
  if ((puVar6[param_2] == 0) && (((param_2 == 0 || (param_2 == 1)) || (param_2 == 2)))) {
    if (*(char *)(param_1 + 0x3d) == '\0') {
      *(uint8_t *)(param_1 + 0x3d) = 1;
      uVar1 = imaging_ctx_get_or_create_singleton();
      invoke_three_virtual_methods((uint32_t)(param_1),(int *)(uVar1));
      uVar1 = (uint32_t)(uintptr_t)usb_subsystem_get_instance();
      invoke_three_virtual_methods((uint32_t)(param_1),(int *)(uVar1));
    }
    app_screen_factory_by_mode(param_1,0,0);
    app_screen_factory_by_mode(param_1,1,0);
    app_screen_factory_by_mode(param_1,2,0);
    app_screen_factory_by_mode(param_1,3,0);
    app_screen_factory_by_mode(param_1,4,0);
    iVar2 = (int)(uintptr_t)script_runner_mgr_get_instance();
    invoke_three_virtual_methods((uint32_t)(param_1),(int *)(iVar2));
    pvVar5 = *(void **)(iVar2 + 4);
    if (*(int *)(param_1 + 0x28) == 0) {
      pvVar4 = (void *)0x0;
    }
    else {
      pvVar4 = (void *)(*(int *)(param_1 + 0x28) + 4);
    }
    set_pointer_if_null(pvVar5,pvVar4);
    *(void **)(param_1 + 0x20) = pvVar5;
    uVar1 = get_or_create_singleton_object_104df02a();
    invoke_three_virtual_methods((uint32_t)(param_1),(int *)(uVar1));
    pvVar5 = (void *)read_field_at_offset_four_104df156(uVar1);
    if (*(int *)(param_1 + 0x28) == 0) {
      pvVar4 = (void *)0x0;
    }
    else {
      pvVar4 = (void *)(*(int *)(param_1 + 0x28) + 4);
    }
    set_pointer_if_null(pvVar5,pvVar4);
    *puVar6 = (uintptr_t)(pvVar5);
    *(void **)(param_1 + 0x1c) = pvVar5;
    if (*(char *)(param_1 + 0x3c) == '\0') {
      uVar1 = initialize_singleton_object_1042d920();
      uVar3 = invoke_three_virtual_methods((uint32_t)(param_1),(int *)(uVar1));
      *(uint8_t *)(param_1 + 0x3c) = uVar3;
    }
    release_up_to_nine_pointers(param_1,1,(void *)0x0);
  }
  uVar1 = puVar6[param_2];
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x34)));
  return uVar1;
}

/* @k10d write_field_at_index @ 0x104e7472
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void write_field_at_index(void *param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)((int)param_1 + param_2 * 4 + 4) = param_3;
  return;
}

/* @k10d write_field_at_offset_104e747c @ 0x104e747c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void write_field_at_offset_104e747c(void *param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)((int)param_1 + param_2 * 4 + 0x18) = param_3;
  return;
}

/* @k10d invoke_three_virtual_methods @ 0x104e7488
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_three_virtual_methods(uint32_t param_1,int *param_2)

{
  (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0);
  (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,0);
  (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2);
  return 1;
}

/* @k10d release_up_to_nine_pointers @ 0x104e74d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Releases up to nine pointers stored in a struct (or a single pointer) by calling a
 *   helper on each non-null entry.
 * summary:
 *   If param_2 is zero, it calls efs_call_helper_with_offset_and_flag_104279d4 on param_3+8 if
 *   param_3 is non-null. Otherwise, it iterates over nine pointer fields at offsets 4
 *   through 0x24 of the struct pointed to by param_1, calling
 *   efs_call_helper_with_offset_and_flag_104279d4 on each non-null field plus 8. The function
 *   acts as a cleanup or destructor routine for a container holding up to nine sub-objects.
 * @end */

__attribute__((noinline, noipa)) void release_up_to_nine_pointers(int param_1,int param_2,void *param_3)

{
  if (param_2 == 0) {
    if (param_3 != 0) {
      efs_call_helper_with_offset_and_flag_104279d4((int)param_3 + 8);
    }
  }
  else {
    if (*(int *)(param_1 + 4) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 4) + 8);
    }
    if (*(int *)(param_1 + 8) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 8) + 8);
    }
    if (*(int *)(param_1 + 0xc) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0xc) + 8);
    }
    if (*(int *)(param_1 + 0x10) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0x10) + 8);
    }
    if (*(int *)(param_1 + 0x14) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0x14) + 8);
    }
    if (*(int *)(param_1 + 0x18) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0x18) + 8);
    }
    if (*(int *)(param_1 + 0x1c) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0x1c) + 8);
    }
    if (*(int *)(param_1 + 0x20) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0x20) + 8);
    }
    if (*(int *)(param_1 + 0x24) != 0) {
      efs_call_helper_with_offset_and_flag_104279d4(*(int *)(param_1 + 0x24) + 8);
    }
  }
  return;
}

/* @k10d init_object_with_hash_and_flag @ 0x104e7598
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by computing a hash from its fields, storing a derived value, and
 *   setting a status flag.
 * summary:
 *   The function reads a value from offset 0x40 of the object, multiplies it by param_2,
 *   and passes the result to compute_lens_fw_crc32. It then calls multiply_two_floats with
 *   specific constants and normalize_fixed_point_value_105448ac to compute a value. This
 *   value is used with another field read from offset 0x40 to call
 *   alloc_two_word_pair_1045c3dc, which returns a value stored via gui_rect_set_size
 *   at offset 0x20. Finally, it sets byte offset 9 to 1.
 * @end */

void init_object_with_hash_and_flag(void *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint64_t d1, d2;
  uint32_t auStack_10 [2];
  
  iVar1 = gui_size_get_width((const GuiSize *)(const void *)((int)param_1 + 0x40));
  d1 = compute_lens_fw_crc32(iVar1 * param_2);
  d2 = (uint64_t)multiply_two_floats((uint)(d1 >> 32),(uint)d1,0x3f847ae1,0x47ae147b);
  iVar1 = normalize_fixed_point_value_105448ac((uint)(d2 >> 32),(uint)d2);
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)((int)param_1 + 0x40));
  uVar2 = (uintptr_t)((void *)gui_size_new((GuiSize *)(void *)auStack_10, iVar1, uVar2));
  gui_rect_set_size((GuiRect *)(void *)(((int)param_1 + 0x20)),(uint32_t *)(uVar2));
  gui_size_delete((GuiSize *)(void *)auStack_10, 2);
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}

/* @k10d init_struct_and_set_flag @ 0x104e7622
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-structure at offset 0x20 and sets a flag at offset 9.
 * summary:
 *   Calls gui_rect_set_color with a pointer to offset 0x20 of the object and
 *   the second parameter. Then sets the byte at offset 9 of the object to 1. The specific
 *   role of the object and the callee is unknown.
 * @end */

void init_struct_and_set_flag(int param_1,uint16_t param_2)

{
  gui_rect_set_color((GuiRect *)(void *)((param_1 + 0x20)),param_2);
  *(uint8_t *)(param_1 + 9) = 1;
  return;
}

/* @k10d set_flag_and_call_helper_104e7640 @ 0x104e7640
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a pointer offset by 0x30 and sets byte 9 of the object to 1.
 * summary:
 *   The function takes an object pointer in param_1 and a 16-bit value in param_2. It calls
 *   gui_rect_set_color with a pointer to offset 0x30 of the object and the
 *   second parameter. It then sets the byte at offset 9 of the object to 1. The specific
 *   role of the object and the helper is not determinable from the provided information.
 * @end */

void set_flag_and_call_helper_104e7640(int param_1,uint16_t param_2)

{
  gui_rect_set_color((GuiRect *)(void *)((param_1 + 0x30)),param_2);
  *(uint8_t *)(param_1 + 9) = 1;
  return;
}

/* @k10d invoke_virtual_slot_23 @ 0x104e765e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_23(int param_1, uint32_t param_x1)

{
  (((vtbl_entry*)(*(int *)(param_1 + 0x1c)))[29].fn)
            (param_1 + 0x10 + (int)((vtbl_entry*)(*(int *)(param_1 + 0x1c)))[29].adj,param_x1);
  *(uint8_t *)(param_1 + 9) = 1;
  return;
}

/* @k10d update_three_object_fields @ 0x104e7688
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Updates three sub-object fields within a container by calling virtual slot 2 on each
 *   with prepared data.
 * summary:
 *   The function iterates over three pointers stored at offsets 0x1c, 0x3c, and 0x2c of the
 *   input object. For each, it prepares a local buffer (using alloc_two_word_pair_1045bc2e
 *   and a function at 0x1045bce8), invokes virtual slot 2 of the sub-object with a computed
 *   address and the buffer, and then calls free_heap_block_if_flagged_1045bc54 on the local
 *   buffers. It finally sets a flag at offset 9 of the input object to 1.
 * @end */

__attribute__((noinline, noipa)) void update_three_object_fields(cls_105c136c *param_1,int param_2)

{
  short sVar1;
  int *piVar2;
  void *uVar3;
  uint32_t *puVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int aiStack_2c[3];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
  } frame_;
  piVar2 = (int *)(param_1->field_0x1c);
  sVar1 = *(short *)(piVar2 + 4);
  puVar4 = frame_.auStack_1c + 1;
  uVar3 = (void *)gui_point_new((GuiPoint *)(void *)puVar4, 8, 8);
  gui_point_sub((GuiPoint *)(void *)frame_.auStack_20, (const GuiPoint *)(const void *)param_2, (const GuiPoint *)(const void *)uVar3);
  iVar8 = 8;
  do {
    iVar6 = iVar8 + -4;
    *(uint32_t *)((int)frame_.aiStack_2c + iVar8) = *(uint32_t *)((int)frame_.aiStack_2c + iVar8 + 8);
    iVar8 = iVar6;
  } while (iVar6 != 0);
  piVar5 = frame_.aiStack_2c + 1;
  (*(code *)piVar2[5])((int)&param_1->field_0x10 + (int)sVar1,piVar5);
  gui_point_delete((GuiPoint *)(void *)piVar5, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
  gui_point_delete((GuiPoint *)(void *)puVar4, 2);
  iVar6 = param_1->field_0x3c;
  frame_.aiStack_2c[0] = (int)&param_1->field_0x30 + (int)*(short *)(iVar6 + 0x10);
  uVar3 = (void *)gui_point_new((GuiPoint *)(void *)piVar5, 4, 4);
  gui_point_sub((GuiPoint *)(void *)frame_.auStack_20, (const GuiPoint *)(const void *)param_2, (const GuiPoint *)(const void *)uVar3);
  iVar8 = 8;
  do {
    iVar7 = iVar8 + -4;
    *(uint32_t *)((int)frame_.auStack_1c + iVar8) = *(uint32_t *)((int)frame_.aiStack_2c + iVar8 + 8);
    iVar8 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(frame_.aiStack_2c[0],puVar4);
  gui_point_delete((GuiPoint *)(void *)puVar4, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
  gui_point_delete((GuiPoint *)(void *)piVar5, 2);
  iVar6 = param_1->field_0x2c;
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar8 = 8;
  do {
    iVar7 = iVar8 + -4;
    *(uint32_t *)((int)frame_.auStack_1c + iVar8) = *(uint32_t *)(iVar7 + param_2);
    iVar8 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)((uint8_t *)&param_1->field_0x20 + sVar1,puVar4);
  gui_point_delete((GuiPoint *)(void *)puVar4, 2);
  param_1->field_0x9 = 1;
  return;
}

/* @k10d copy_stack_buffer_to_memory_104e77d6 @ 0x104e77d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after update_three_object_fields 0x104e7688)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void copy_stack_buffer_to_memory_104e77d6(int param_1,int param_2)

{
  int iVar1;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_18;
    uint8_t auStack_14[8];
    uint8_t tail_[4];
  } frame_;
  int iVar2;
  
  (((vtbl_entry*)(*(int *)(param_2 + 0x1c)))[3].fn)
            (frame_.auStack_14,param_2 + 0x10 + (int)((vtbl_entry*)(*(int *)(param_2 + 0x1c)))[3].adj);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)&frame_.uStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d cls_105c136c_new @ 0x104e7812
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105c136c; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c136c (vtable 0x105c136c, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x105c136c; returns param_1
 * @end */

/* WARNING: Type propagation algorithm not settling */

cls_105b49ec * cls_105c136c_new(cls_105c136c *param_1)

{
  short sVar1;
  cls_105b4bbc **ppcVar2;
  uint32_t uVar3;
  uint8_t *puVar4;
  uint32_t *puVar5;
  uint32_t *puVar6;
  cls_105b3cfc *pcVar7;
  cls_105b3d9c *pcVar8;
  int *piVar9;
  uint32_t uVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  /* stock frame offsets 0x34..0x8: contiguous 44-byte region (uVar3 = apcStack_34+7 writes 8B across auStack_18+uStack_14) */
  struct {
    cls_105b4bbc* apcStack_34[5];  /* -0x34 .. -0x20 */
    uint8_t pad_0_[8];             /* -0x20 .. -0x18 */
    uint8_t auStack_18[4];         /* -0x18 .. -0x14 */
    uint32_t uStack_14;            /* -0x14 .. -0x10 */
    uint8_t local_10[8];           /* -0x10 .. -0x08 */
  } frame_;
  
  if ((param_1 != (cls_105c136c *)0x0) || (param_1 = (cls_105c136c *)heap_alloc((void *)0x48), (cls_105b49ec *)param_1 != (cls_105b49ec *)0x0)) {
    gui_leaf_new((GuiLeaf *)(void *)(param_1));
    ((cls_105b49ec *)param_1)->field_0xc = (uintptr_t)(&DAT_105c136c/*ROM*/);
    piVar9 = &((cls_105b49ec *)param_1)->field_0x10;
    cls_105b989c_new((cls_105b989c *)piVar9);
    puVar4 = (uint8_t *)&((cls_105b49ec *)param_1)->field_0x20;
    gui_rect_new((GuiRect *)(void *)(puVar4));
    puVar5 = &((cls_105b49ec *)param_1)->field_0x30;
    gui_rect_new((GuiRect *)(void *)(puVar5));
    puVar6 = &((cls_105b49ec *)param_1)->field_0x40;
    gui_size_new((GuiSize *)(void *)puVar6, 0x1e0, 0x30);
    piVar11 = (int *)((uintptr_t)(((cls_105b49ec *)param_1)->field_0x1c));
    sVar1 = *(short *)(piVar11 + 0x20);
    pcVar7 = (cls_105b3cfc *)heap_alloc((void *)0x30);
    if (pcVar7 == (cls_105b3cfc *)0x0) {
      pcVar7 = (cls_105b3cfc *)0x0;
    }
    else {
      gui_rect_frame_new((GuiRectFrame *)(uintptr_t)(pcVar7));
    }
    (*(code *)piVar11[0x21])((int)piVar9 + (int)sVar1,pcVar7,0);
    iVar12 = *(int *)&((cls_105b49ec *)param_1)->field_0x2c;
    sVar1 = *(short *)(iVar12 + 0x80);
    pcVar8 = (cls_105b3d9c *)heap_alloc((void *)0x2c);
    if (pcVar8 == (cls_105b3d9c *)0x0) {
      pcVar8 = (cls_105b3d9c *)0x0;
    }
    else {
      gui_filled_rect_new((GuiFilledRect *)(uintptr_t)(pcVar8));
    }
    (((vtbl_entry*)(iVar12))[16].fn)(puVar4 + sVar1,pcVar8,0);
    iVar12 = ((cls_105b49ec *)param_1)->field_0x3c;
    sVar1 = *(short *)(iVar12 + 0x80);
    pcVar8 = (cls_105b3d9c *)heap_alloc((void *)0x2c);
    if (pcVar8 == (cls_105b3d9c *)0x0) {
      pcVar8 = (cls_105b3d9c *)0x0;
    }
    else {
      gui_filled_rect_new((GuiFilledRect *)(uintptr_t)(pcVar8));
    }
    (((vtbl_entry*)(iVar12))[16].fn)((int)puVar5 + (int)sVar1,pcVar8,0);
    uVar10 = (uintptr_t)(frame_.apcStack_34 + 5);
    piVar11 = (int *)gui_size_new((GuiSize *)(void *)uVar10, 0x10, 0x10);
    gui_size_add((GuiSize *)(void *)frame_.local_10, (const GuiSize *)(const void *)puVar6, (const GuiSize *)(const void *)piVar11);
    iVar12 = 8;
    do {
      iVar13 = iVar12 + -4;
      *(uint32_t *)(iVar13 + (int)(frame_.apcStack_34 + 3)) = *(uint32_t *)((int)&frame_.uStack_14 + iVar12);
      iVar12 = iVar13;
    } while (iVar13 != 0);
    ppcVar2 = frame_.apcStack_34 + 1;
    frame_.apcStack_34[1] = frame_.apcStack_34[3];
    frame_.apcStack_34[2] = frame_.apcStack_34[4];
    gui_rect_set_size((GuiRect *)(void *)(piVar9), (uint32_t *)ppcVar2);
    gui_size_delete((GuiSize *)(void *)ppcVar2, 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.apcStack_34 + 3), 2);
    gui_size_delete((GuiSize *)(void *)uVar10, 2);
    uVar3 = (uintptr_t)(frame_.apcStack_34 + 7);
    frame_.apcStack_34[0] = (cls_105b4bbc *)puVar5;
    piVar9 = (int *)gui_size_new((GuiSize *)(void *)uVar3, 8, 8);
    gui_size_add((GuiSize *)(void *)(uintptr_t)(frame_.apcStack_34 + 1), (const GuiSize *)(const void *)puVar6, (const GuiSize *)(const void *)piVar9);
    iVar12 = 8;
    do {
      iVar13 = iVar12 + -4;
      *(uint32_t *)((int)frame_.apcStack_34 + iVar12 + 0x10U) =
           *(uint32_t *)((int)frame_.apcStack_34 + iVar12);
      iVar12 = iVar13;
    } while (iVar13 != 0);
    gui_rect_set_size((GuiRect *)(void *)((frame_.apcStack_34[0])),(uint32_t *)(uVar10));
    gui_size_delete((GuiSize *)(void *)uVar10, 2);
    gui_size_delete((GuiSize *)(void *)ppcVar2, 2);
    gui_size_delete((GuiSize *)(void *)uVar3, 2);
    uVar10 = (uintptr_t)((void *)gui_size_new((GuiSize *)(void *)uVar3, 0, 0));
    gui_rect_set_size((GuiRect *)(void *)((puVar4)),(uint32_t *)(uVar10));
    gui_size_delete((GuiSize *)(void *)uVar3, 2);
  }
  return (cls_105b49ec *)param_1;
}

/* @k10d cls_105c136c_delete @ 0x104e7a4c
 * name: verified (structural evidence: stores vtable 0x105c136c to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c136c (vtable 0x105c136c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c136c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c136c_delete(cls_105c136c *param_1,uint param_2)

{
  if (param_1 != (cls_105c136c *)0x0) {
    param_1->field_0xc = (uint32_t)&DAT_105c136c/*ROM*/;
    gui_size_delete((GuiSize *)(void *)&param_1->field_0x40, 2);
    gui_rect_delete((GuiRect *)(void *)(&param_1->field_0x30),2);
    gui_rect_delete((GuiRect *)(void *)(&param_1->field_0x20),2);
    cls_105b989c_delete((cls_105b989c *)&param_1->field_0x10,2);
    gui_leaf_delete((GuiLeaf *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_on_three_members_104e7abc @ 0x104e7abc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_on_three_members_104e7abc(cls_105c136c *param_1,uint32_t param_2)

{
  (*(code *)((uint32_t *)(param_1->field_0x1c))[0x39])
            ((int)&param_1->field_0x10 + (int)*(short *)((uint32_t *)param_1->field_0x1c + 0x38));
  (((vtbl_entry*)(param_1->field_0x3c))[28].fn)
            ((int)&param_1->field_0x30 + (int)((vtbl_entry*)(param_1->field_0x3c))[28].adj,param_2);
  (((vtbl_entry*)(param_1->field_0x2c))[28].fn)
            ((uint8_t *)&param_1->field_0x20 + ((vtbl_entry*)(param_1->field_0x2c))[28].adj,param_2);
  return;
}

/* @k10d invoke_virtual_slot_on_three_members_104e7b12 @ 0x104e7b12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_on_three_members_104e7b12(cls_105c136c *param_1,uint32_t param_2)

{
  (*(code *)((uint32_t *)(param_1->field_0x1c))[0x37])
            ((int)&param_1->field_0x10 + (int)*(short *)((uint32_t *)param_1->field_0x1c + 0x36));
  (((vtbl_entry*)(param_1->field_0x2c))[27].fn)
            ((uint8_t *)&param_1->field_0x20 + ((vtbl_entry*)(param_1->field_0x2c))[27].adj,param_2);
  (((vtbl_entry*)(param_1->field_0x3c))[27].fn)
            ((int)&param_1->field_0x30 + (int)((vtbl_entry*)(param_1->field_0x3c))[27].adj,param_2);
  return;
}

/* @k10d alloc_and_zero_twelve_bytes_104e7e88 @ 0x104e7e88
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if param_1 is NULL, then zeroes the first 12 bytes of
 *   the buffer.
 * summary:
 *   Takes a pointer in param_1; if it is NULL, calls heap_alloc(0xc) to obtain a 12-byte
 *   buffer. Regardless of whether the buffer was pre-existing or newly allocated, it writes
 *   zero to the first two 32-bit words and the third byte, effectively clearing the first
 *   12 bytes. The function returns void, so the allocated pointer is not returned to the
 *   caller, implying the caller may manage the pointer separately or this is a helper that
 *   only ensures the memory is zeroed.
 * @end */

void alloc_and_zero_twelve_bytes_104e7e88(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104e7eae @ 0x104e7eae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_104e7eae(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c1610_new @ 0x104e7ec6
 * name: verified (structural evidence: heap_alloc(0x190) when NULL; stores vtable 0x105c1610; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c1610 (vtable 0x105c1610, 0x190 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x190) when NULL; stores vtable 0x105c1610; returns param_1
 * @end */

uint32_t * cls_105c1610_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)400), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(param_1 + 2)));
    client_handler_base_new((ClientHandlerBase *)(void *)((cls_1059e4b0 *)(param_1 + 3)));
    rtos_msg_task_new((RtosMsgTask *)(param_1 + 4));
    *param_1 = 0x105c1610/*ROM*/;
    param_1[1] = 0x105c1668/*ROM*/;
    param_1[2] = 0x105c1680/*ROM*/;
    param_1[3] = 0x105c16a0/*ROM*/;
    param_1[8] = 0x105c16c0/*ROM*/;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    init_0x142_byte_buffer(param_1 + 0xf);
    param_1[0x60] = 0;
    param_1[0x61] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x62)));
  }
  return param_1;
}

/* @k10d cls_105c1610_delete @ 0x104e7f8a
 * name: verified (structural evidence: stores vtable 0x105c1610 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1610 (vtable 0x105c1610): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1610 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c1610_delete(cls_105c1610 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1610 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c1610/*ROM*/);
    param_1->field_0x4 = 0x105c1668/*ROM*/;
    param_1->field_0x8 = 0x105c1680/*ROM*/;
    param_1->field_0xc = 0x105c16a0/*ROM*/;
    ((uint32_t *)&(param_1->field_0x10))[4] = (uint32_t)((void *)0x105c16c0/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x188), 2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x3c,2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    client_handler_base_delete((ClientHandlerBase *)(void *)(&param_1->base_1059e4b0), 0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_ids_104e803e @ 0x104e803e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on sub-structures and setting a
 *   field to 3.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization steps.
 *   It calls rtos_task_alloc_and_create with a pointer to offset 0x10, size 0x10, and other
 *   parameters. It then calls wait_flg_obj with a pointer to offset 0x188 and 0. Finally,
 *   it writes the value 3 to the 16-bit field at offset 0x17c and returns 1. The specific
 *   roles of the callees and the object type are not determinable from the provided
 *   information.
 * @end */

uint32_t init_object_with_two_ids_104e803e(cls_105c1610 *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0x10,0x1000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x188), 0);
  param_1->field_0x17c = 3;
  return 1;
}

/* @k10d return_true_stub_104e807c @ 0x104e807c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105c1610, which derives from cls_1059e100. No callees are present, and no
 *   memory accesses or state modifications occur.
 * @end */

__attribute__((noinline, noipa)) uint32_t return_true_stub_104e807c(void)

{
  return 1;
}

/* @k10d empty_stub_104e8080 @ 0x104e8080
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after return_true_stub_104e807c 0x104e807c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e8080(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_id_and_set_flag @ 0x104e8082
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Validates a specific ID and optional parameter, then sets a flag at a fixed offset in
 *   the object.
 * summary:
 *   The function checks if param_2 matches one of three specific values (0xf00003,
 *   0x600001, or 0xf0000a). If param_2 is 0xf0000a, it additionally verifies that the value
 *   at param_1 + 0x180 equals param_3. If the checks pass, it calls set_flg_obj on the
 *   pointer at param_1 + 0x188. Returns 0 in all cases.
 * @end */

__attribute__((noinline, noipa)) uint32_t check_id_and_set_flag(cls_105c1610 *param_1,int param_2,int param_3)

{
  /* B-15 merged-case fix (d328): decompiler merged three codes into one set_flg_obj(...,0x40).
   * Original disasm (0x104e8082) raises a DIFFERENT bit each: 0xf00003->0x20, 0x600001->0x40,
   * 0xf0000a->0x10 (the latter only when field_0x180 == param_3). */
  if (param_2 == 0xf00003) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x188), 0x20);
  }
  else if (param_2 == 0x600001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x188), 0x40);
  }
  else if (param_2 == 0xf0000a) {
    if ((int)param_1->field_0x180 == param_3) {
      rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x188), 0x10);
    }
  }
  return 0;
}

/* @k10d return_1_stub_104e80e8 @ 0x104e80e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_id_and_set_flag 0x104e8082)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104e80e8(void)

{
  return 1;
}

/* @k10d return_1_stub_104e80ec @ 0x104e80ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_id_and_set_flag 0x104e8082)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104e80ec(void)

{
  return 1;
}

/* @k10d return_1_stub_104e80f0 @ 0x104e80f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_id_and_set_flag 0x104e8082)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104e80f0(void)

{
  return 1;
}


/* @k10d init_struct_and_dispatch @ 0x104e6e08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Initializes fields in two structures, calls a helper to populate a local buffer, and
 *   dispatches to a secondary function based on a saved flag.
 * summary:
 *   The function clears a field at offset 0x78 in param_1 and zeroes fields at 0xc and 0x10
 *   in param_2 while saving the value at 0xc. It calls fatfs_get_rtc_timestamp to fill
 *   a local stack buffer, then packs the results into 16-bit fields at 0x14, 0x16, and 0x1c
 *   in param_2. Finally, it calls process_buffered_data_block; if that returns 0 and the
 *   saved flag is non-zero, it calls dispatch_lens_fw_update_step_1053d138 with the flag
 *   and a value from param_1+0x54.
 * @end */

__attribute__((noinline, noipa)) int init_struct_and_dispatch(int param_1,void *param_2)

{
  int tm_buf[6];
  int iVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0x78) = 0;
  iVar2 = *(int *)((int)param_2 + 0xc);
  *(uint32_t *)((int)param_2 + 0x10) = 0;
  *(uint32_t *)((int)param_2 + 0xc) = 0;
  fatfs_get_rtc_timestamp((uint32_t)tm_buf);
  *(ushort *)((int)param_2 + 0x16) =
       (ushort)(tm_buf[0] / 2) | (ushort)(tm_buf[1] << 5) | (ushort)(tm_buf[2] << 0xb);
  *(ushort *)((int)param_2 + 0x14) =
       (ushort)(((short)tm_buf[4] + 1) * 0x20 | (ushort)tm_buf[3] | ((short)tm_buf[5] + -0x50) * 0x200);
  *(uint16_t *)((int)param_2 + 0x1c) = *(uint16_t *)((int)param_2 + 0x14);
  iVar1 = process_buffered_data_block((void *)(param_1),(void *)(param_2));
  if (iVar1 == 0) {
    if (iVar2 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = dispatch_lens_fw_update_step_1053d138((void *)(param_1),(uint)(iVar2),(uint)(*(uint32_t *)(param_1 + 0x54)),(uint)(0));
    }
  }
  return iVar1;
}
