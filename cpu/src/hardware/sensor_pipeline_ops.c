/* SensorPipelineOps (24 flat C three-channel AE/readout metrics, sensor buffer state machine,
 * polling/dispatch helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "param_event_handler_101.h"
#include "state_struct_utils_229.h"
#include "ae_settings_calc_driver.h"
#include "sensor_pipeline_ops.h"
#include "config_mgr_ops.h"
#include "ae_metering_ops.h"
#include "runtime_lib_ops.h"

/* @k10d check_and_set_flag_0x214_104cb468 @ 0x104cb468
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with fields at offsets 0x48 and 0x84, stores the boolean result at
 *   offset 0x214, and sets offset 0x210 to 0xc0002.
 * summary:
 *   The function reads two 32-bit values from the object pointed to by param_1 (at offsets
 *   0x48 and 0x84) and passes them, along with the constant 1, to
 *   playback_catalog_scan_media_entries. The non-zero result of that call is stored as a boolean
 *   at offset 0x214 of the object. Finally, the constant 0xc0002 is written to offset
 *   0x210. The specific role of the object and the helper function is not determinable from
 *   the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"
#include "sensor_pipe_cmd_ops.h"
#include "sensor_pipe_buf_ops.h"
#include "imaging_ctx_ops.h"

void sp_check_and_set_flag_0x214_104cb468(int param_1)

{
  int iVar1;
  
  iVar1 = playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),1,*(uint32_t *)(param_1 + 0x84));
  *(uint *)(param_1 + 0x214) = (uint)(iVar1 != 0);
  *(uint32_t *)(param_1 + 0x210) = 0xc0002;
  return;
}

/* @k10d check_and_set_flag_0x214_104cb49e @ 0x104cb49e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_check_and_set_flag_0x214_104cb49e(int param_1)

{
  int iVar1;
  
  iVar1 = playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),2,*(uint32_t *)(param_1 + 0x84));
  *(uint *)(param_1 + 0x214) = (uint)(iVar1 != 0);
  *(uint32_t *)(param_1 + 0x210) = 0xc0003;
  return;
}

/* @k10d check_and_set_flag_0x214_104cb55e @ 0x104cb55e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_check_and_set_flag_0x214_104cb55e(int param_1)

{
  int iVar1;
  
  iVar1 = playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),0,*(uint32_t *)(param_1 + 0x84));
  *(uint *)(param_1 + 0x214) = (uint)(iVar1 != 0);
  *(uint32_t *)(param_1 + 0x210) = 0xc0007;
  return;
}

/* @k10d check_flag_and_call_helper_104cb608 @ 0x104cb608
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit flag at offset 0x9e and calls one of two helpers based on its value,
 *   storing the result at offset 0x214.
 * summary:
 *   The function branches on the 16-bit value at param_1+0x9e. If zero, it calls
 *   playback_catalog_sync_and_notify with arguments from offsets 0x48 and 0x98;
 *   otherwise it calls playback_catalog_sync_and_query_info with the flag value and the
 *   same arguments. The non-zero result is stored as a 1/0 flag at param_1+0x214, and
 *   0xc000a is written to param_1+0x210. The specific subsystem role is not determinable
 *   from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_check_flag_and_call_helper_104cb608(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  if (*(ushort *)(param_1 + 0x9e) == 0) {
    iVar2 = playback_catalog_sync_and_notify((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x98));
    uVar1 = 1;
    if (iVar2 == 0) {
      uVar1 = 0;
    }
  }
  else {
    iVar2 = playback_catalog_sync_and_query_info((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)),(uint)*(ushort *)(param_1 + 0x9e),
                         *(uint32_t *)(param_1 + 0x98));
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc000a;
  return;
}

/* @k10d compute_three_channel_metric @ 0x104caf6a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a derived value from three input pointers and a context object, storing
 *   intermediate results in a local struct.
 * summary:
 *   The function initializes a local 32-byte structure and calls copy_two_words_from_param2
 *   to populate it based on param_2. It retrieves two values from this structure via
 *   return_first_word_1045c514 and read_struct_field_at_offset_4, multiplies them, and uses
 *   the product to call aligned_pool_buf_alloc on three input pointers (param_3,
 *   param_4, param_5). If any of these calls return zero, it sets a flag at param_1+0x219
 *   and returns 0. Otherwise, it gathers additional data from the input pointers via
 *   aligned_pool_buf_get_ptr, packs them into the local structure, and calls
 *   build_and_send_command_packet_104c33c2 with these values along with data from param_1
 *   and param_2. Finally, it calls free_heap_if_flagged_1045c402 to clean up the local
 *   structure and returns the result of build_and_send_command_packet_104c33c2.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "aligned_pool_buf.h"

uint32_t sp_compute_three_channel_metric(int param_1,int param_2,int *param_3,int *param_4,int *param_5)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  uint *puVar14;
  /* stock frame offsets 0x70..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_70[8];
    uint8_t pad_0_[56];
    uint32_t auStack_18[4];
  } frame_;
  puVar14 = (uint *)frame_.auStack_70;
  *(uint8_t *)(param_1 + 0x219) = 0;
  copy_two_words_from_param2((int)frame_.auStack_18,param_2);
  iVar4 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_18);
  iVar5 = gui_size_get_height((const GuiSize *)(const void *)frame_.auStack_18);
  iVar4 = iVar4 * iVar5;
  iVar5 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)(param_3),iVar4);
  iVar6 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)(param_4),iVar4);
  iVar7 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)(param_5),iVar4);
  *(uint8_t *)(param_1 + 0x219) = 0;
  if (((iVar5 == 0) || (iVar6 == 0)) || (iVar7 == 0)) {
    if (iVar4 != 0) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    gui_size_delete((GuiSize *)(void *)frame_.auStack_18, 2);
    uVar8 = 0;
  }
  else {
    uVar8 = *(uint32_t *)(param_1 + 0x4c);
    uVar1 = *(uint32_t *)(param_2 + 0x20);
    uVar2 = *(uint32_t *)(param_2 + 0x24);
    uVar3 = *(uint32_t *)(param_2 + 0x28);
    uVar9 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_3));
    uVar10 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_4));
    uVar11 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_5));
    uVar12 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_18);
    uVar13 = gui_size_get_height((const GuiSize *)(const void *)frame_.auStack_18);
    *puVar14 = uVar9;
    puVar14[1] = uVar10;
    puVar14[2] = uVar11;
    *(short *)((int)puVar14 + 0xe) = (short)uVar12;
    *(short *)((int)puVar14 + 0x12) = (short)uVar13;
    puVar14[5] = 0;
    puVar14[6] = 0;
    puVar14[7] = 0;
    uVar8 = build_and_send_command_packet_104c33c2(uVar8,uVar1,uVar2,uVar3,*puVar14,puVar14[1],puVar14[2],
                         *(ushort *)((int)puVar14 + 0xe),*(uint16_t *)((int)puVar14 + 0x12),
                         puVar14[5],puVar14[6],puVar14[7]);
    gui_size_delete((GuiSize *)(void *)frame_.auStack_18, 2);
  }
  return uVar8;
}

/* @k10d dispatch_mode_transition_handler_104cbb46 @ 0x104cbb46
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to specific handler routines based on a mode index stored at offset 0x90 of
 *   the context object.
 * summary:
 *   The function switches on the value at param_1+0x90 to execute one of nine distinct code
 *   paths. Each path sets a flag at param_1+0x214 and calls various helper functions
 *   (FUN_1051e8xx through FUN_1051ecxx) that appear to manage state or communication with a
 *   peripheral (likely the PRIME DSP or OSDC) via the pointer at param_1+0x94. It concludes
 *   by writing the constant 0xc000c to param_1+0x210.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

/* WARNING: Instruction at (ram,0x104cbeea) overlaps instruction at (ram,0x104cbee8)
    */

void sp_dispatch_mode_transition_handler_104cbb46(int param_1)

{
  bool bVar2;
  char cVar3;
  int iVar1;
  uint uVar4;
  uint32_t uVar5;
  
  switch(*(uint32_t *)(param_1 + 0x90)) {
  case 0:
    store_byte_to_pointer_1051e8c6((uint8_t *)(*(uint32_t *)(param_1 + 0x94)),(uint8_t)(*(uint8_t *)(*(int *)(param_1 + 0x48) + 0x88c)));
    set_second_byte_of_struct(*(int *)(param_1 + 0x94),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb98));
    set_byte_at_offset_four(*(uint32_t *)(param_1 + 0x94),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb9e))
    ;
    write_two_bytes_at_offset_six(*(uint32_t *)(param_1 + 0x94),*(short *)(*(int *)(param_1 + 0x48) + 0xeb9a) + 1);
    uVar4 = 0;
    write_two_bytes_at_offset_eight_1051e8ec(*(uint32_t *)(param_1 + 0x94),*(short *)(*(int *)(param_1 + 0x48) + 0xeb9c) + 1);
    set_byte_at_offset_10(*(uint32_t *)(param_1 + 0x94),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeba0))
    ;
    do {
      write_array_element_1051e8f8(*(uint32_t *)(param_1 + 0x94),uVar4,
                   *(int *)(param_1 + 0x48) + 0xdf8c + uVar4 * 0xc);
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0x10);
    *(uint32_t *)(param_1 + 0x214) = 1;
    goto LAB_104cbf30;
  case 1:
    playback_catalog_clear_index_table((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    *(uint32_t *)(param_1 + 0x214) = 1;
    goto LAB_104cbf30;
  case 2:
    write_params_and_table_to_device(param_1);
    goto LAB_104cbf30;
  case 3:
    *(uint32_t *)(param_1 + 0x214) = 1;
    uVar5 = 0;
    bVar2 = compare_bytes_at_offsets_1051e968(*(int *)(param_1 + 0x94));
    if (bVar2) {
      iVar1 = read_byte_at_offset_10_1051e936(*(uint32_t *)(param_1 + 0x94));
      if (iVar1 == 0) {
        cVar3 = read_byte_at_offset_four_1051e91e(*(int *)(param_1 + 0x94));
        if (cVar3 != '\x01') {
          increment_modulo_counter_1051eac6(*(uint32_t *)(param_1 + 0x94));
        }
      }
      else {
        *(uint32_t *)(param_1 + 0x80) = 2;
        write_params_and_table_to_device(param_1);
        if (*(int *)(param_1 + 0x214) == 1) {
          increment_modulo_counter_1051eac6(*(uint32_t *)(param_1 + 0x94));
          uVar5 = 1;
        }
      }
    }
    else {
      subtract_byte_from_byte_1051ea72(*(uint32_t *)(param_1 + 0x94));
    }
    break;
  case 4:
    *(uint32_t *)(param_1 + 0x214) = 1;
    uVar5 = 0;
    bVar2 = check_byte_range_condition_1051e97a(*(int *)(param_1 + 0x94));
    if (bVar2) {
      iVar1 = read_byte_at_offset_10_1051e936(*(uint32_t *)(param_1 + 0x94));
      if (iVar1 == 0) {
        cVar3 = read_byte_at_offset_four_1051e91e(*(int *)(param_1 + 0x94));
        if (cVar3 != '\x01') {
          decrement_cyclic_index_1051eb92(*(uint32_t *)(param_1 + 0x94));
        }
      }
      else {
        *(uint32_t *)(param_1 + 0x80) = 1;
        write_params_and_table_to_device(param_1);
        if (*(int *)(param_1 + 0x214) == 1) {
          decrement_cyclic_index_1051eb92(*(uint32_t *)(param_1 + 0x94));
          uVar5 = 1;
        }
      }
    }
    else {
      adjust_byte_field_by_offset(*(uint32_t *)(param_1 + 0x94));
    }
    break;
  case 5:
    *(uint32_t *)(param_1 + 0x214) = 1;
    uVar5 = 0;
    bVar2 = check_byte_at_offset_five_1051ea50(*(int *)(param_1 + 0x94));
    if (bVar2) {
      iVar1 = read_byte_at_offset_10_1051e936(*(uint32_t *)(param_1 + 0x94));
      if (iVar1 == 0) {
        cVar3 = read_byte_at_offset_four_1051e91e(*(int *)(param_1 + 0x94));
        if (cVar3 != '\x01') {
          decrement_char_at_offset(*(uint32_t *)(param_1 + 0x94));
        }
      }
      else {
        *(uint32_t *)(param_1 + 0x80) = 2;
        write_params_and_table_to_device(param_1);
        if (*(int *)(param_1 + 0x214) == 1) {
          decrement_char_at_offset(*(uint32_t *)(param_1 + 0x94));
          uVar5 = 1;
        }
      }
    }
    else {
      decrement_byte_at_offset_5_1051ea9e(*(uint32_t *)(param_1 + 0x94));
    }
    break;
  case 6:
    *(uint32_t *)(param_1 + 0x214) = 1;
    uVar5 = 0;
    bVar2 = check_byte_increment_1051ea5e(*(int *)(param_1 + 0x94));
    if (bVar2) {
      iVar1 = read_byte_at_offset_10_1051e936(*(uint32_t *)(param_1 + 0x94));
      if (iVar1 == 0) {
        cVar3 = read_byte_at_offset_four_1051e91e(*(int *)(param_1 + 0x94));
        if (cVar3 != '\x01') {
          clear_byte_at_offset_five_1051ec12(*(uint32_t *)(param_1 + 0x94));
        }
      }
      else {
        *(uint32_t *)(param_1 + 0x80) = 1;
        write_params_and_table_to_device(param_1);
        if (*(int *)(param_1 + 0x214) == 1) {
          clear_byte_at_offset_five_1051ec12(*(uint32_t *)(param_1 + 0x94));
          uVar5 = 1;
        }
      }
    }
    else {
      increment_byte_if_below_limit_1051eaae(*(uint32_t *)(param_1 + 0x94));
    }
    break;
  case 7:
    *(uint32_t *)(param_1 + 0x214) = 1;
    iVar1 = read_byte_at_offset_10_1051e936(*(uint32_t *)(param_1 + 0x94));
    uVar5 = 0;
    if (iVar1 != 0) {
      *(uint32_t *)(param_1 + 0x80) = 2;
      write_params_and_table_to_device(param_1);
      if (*(int *)(param_1 + 0x214) == 1) {
        write_byte_at_offset_five(*(uint32_t *)(param_1 + 0x94),0);
        uVar5 = 1;
      }
    }
    break;
  case 8:
    *(uint32_t *)(param_1 + 0x214) = 1;
    iVar1 = read_byte_at_offset_10_1051e936(*(uint32_t *)(param_1 + 0x94));
    if (iVar1 == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = 0;
      *(uint32_t *)(param_1 + 0x80) = 1;
      write_params_and_table_to_device(param_1);
      if (*(int *)(param_1 + 0x214) == 1) {
        write_byte_at_offset_five(*(uint32_t *)(param_1 + 0x94),0);
        uVar5 = 1;
      }
    }
    break;
  default:
    goto LAB_104cbf30;
  }
  write_byte_to_offset_0x4c(*(uint32_t *)(param_1 + 0x94),uVar5);
LAB_104cbf30:
  *(uint32_t *)(param_1 + 0x210) = 0xc000c;
  return;
}

/* @k10d dispatch_state_machine_on_param @ 0x104cb65a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

/* WARNING: Instruction at (ram,0x104cbaf6) overlaps instruction at (ram,0x104cbaf4)
    */

void sp_dispatch_state_machine_on_param(int param_1)

{
  uint32_t uVar1;
  byte bVar5;
  uint16_t uVar3;
  uint16_t uVar4;
  uint8_t uVar6;
  bool bVar7;
  char cVar8;
  int iVar2;
  uint32_t uVar9;
  
  switch(*(uint32_t *)(param_1 + 0x88)) {
  case 0:
    store_byte_to_pointer_1051e4aa((uint8_t *)(*(uint32_t *)(param_1 + 0x8c)),(uint8_t)(*(uint8_t *)(*(int *)(param_1 + 0x48) + 0x8a8)));
    write_byte_at_offset_one(*(int *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb88));
    write_byte_at_offset_four(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb8e))
    ;
    set_byte_at_offset_five(*(int *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb8f));
    bVar5 = 0;
    write_two_bytes_to_offset_six_1051e4ca(*(uint32_t *)(param_1 + 0x8c),*(short *)(*(int *)(param_1 + 0x48) + 0xeb8a) + 1);
    write_two_bytes_at_offset_eight_1051e4d0(*(uint32_t *)(param_1 + 0x8c),*(short *)(*(int *)(param_1 + 0x48) + 0xeb8c) + 1);
    store_byte_at_offset_10(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb90))
    ;
    set_byte_at_offset_11(*(uint32_t *)(param_1 + 0x8c),*(uint8_t *)(*(int *)(param_1 + 0x48) + 0xeb91))
    ;
    do {
      uVar9 = *(uint32_t *)(param_1 + 0x8c);
      uVar1 = playback_catalog_get_cache_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),bVar5);
      write_array_element_1051e4e2(uVar9,bVar5,uVar1);
      bVar5 = bVar5 + 1;
    } while (bVar5 < 0x10);
    break;
  case 1:
    playback_catalog_clear_cache_table((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    break;
  case 2:
    bVar5 = read_byte_at_offset_five_1051e50e(*(int *)(param_1 + 0x8c));
    uVar3 = read_table_entry_at_offset(*(int *)(param_1 + 0x8c),(uint)bVar5);
    uVar4 = read_second_word_from_pointer_array(*(int *)(param_1 + 0x8c),(uint)bVar5);
    iVar2 = playback_catalog_open_and_alloc((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar3,uVar4);
    if (iVar2 != 0) break;
    uVar1 = 0;
    goto LAB_104cbb30;
  case 3:
    bVar5 = read_byte_at_offset_five_1051e50e(*(int *)(param_1 + 0x8c));
    uVar3 = read_table_entry_at_offset(*(int *)(param_1 + 0x8c),(uint)bVar5);
    uVar4 = read_second_word_from_pointer_array(*(int *)(param_1 + 0x8c),(uint)bVar5);
    iVar2 = playback_catalog_bind_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar3,uVar4);
    if (iVar2 == 0) {
      *(uint32_t *)(param_1 + 0x214) = 0;
      goto LAB_104cbb36;
    }
    break;
  case 4:
    uVar1 = *(uint32_t *)(param_1 + 0x48);
    uVar6 = read_byte_at_offset_five_1051e50e(*(int *)(param_1 + 0x8c));
    playback_catalog_copy_slot_to_active((PlaybackImageCatalog *)(uintptr_t)(uVar1),uVar6);
    break;
  case 5:
    uVar6 = read_byte_at_offset_five_1051e50e(*(int *)(param_1 + 0x8c));
    playback_catalog_copy_active_to_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar6);
    uVar9 = *(uint32_t *)(param_1 + 0x8c);
    uVar1 = playback_catalog_get_cache_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar6);
    write_array_element_1051e4e2(uVar9,uVar6,uVar1);
    break;
  case 6:
    configure_sensor_readout_params_104ce0a4(param_1);
    goto LAB_104cbb36;
  case 7:
    *(uint32_t *)(param_1 + 0x214) = 1;
    bVar7 = compare_bytes_at_offsets_1051e580(*(int *)(param_1 + 0x8c));
    uVar1 = 0;
    if (bVar7) {
      *(uint32_t *)(param_1 + 0x80) = 2;
      iVar2 = configure_sensor_readout_params_104ce0a4(param_1);
      if (iVar2 == 0) {
        cVar8 = read_byte_at_offset_four_1051e508(*(int *)(param_1 + 0x8c));
        if (cVar8 != '\x01') {
          increment_modulo_counter_1051e6de(*(uint32_t *)(param_1 + 0x8c));
        }
      }
      else if (*(int *)(param_1 + 0x214) == 1) {
        increment_modulo_counter_1051e6de(*(uint32_t *)(param_1 + 0x8c));
        uVar1 = 1;
      }
    }
    else {
      subtract_byte_from_byte_1051e68a(*(uint32_t *)(param_1 + 0x8c));
    }
    goto LAB_104cbb22;
  case 8:
    *(uint32_t *)(param_1 + 0x214) = 1;
    bVar7 = check_byte_range_condition_1051e592(*(int *)(param_1 + 0x8c));
    uVar1 = 0;
    if (bVar7) {
      *(uint32_t *)(param_1 + 0x80) = 1;
      iVar2 = configure_sensor_readout_params_104ce0a4(param_1);
      if (iVar2 == 0) {
        cVar8 = read_byte_at_offset_four_1051e508(*(int *)(param_1 + 0x8c));
        if (cVar8 != '\x01') {
          decrement_cyclic_index_1051e7aa(*(uint32_t *)(param_1 + 0x8c));
        }
      }
      else if (*(int *)(param_1 + 0x214) == 1) {
        decrement_cyclic_index_1051e7aa(*(uint32_t *)(param_1 + 0x8c));
        uVar1 = 1;
      }
    }
    else {
      adjust_byte_field_with_wrap(*(uint32_t *)(param_1 + 0x8c));
    }
    goto LAB_104cbb22;
  case 9:
    *(uint32_t *)(param_1 + 0x214) = 1;
    bVar7 = check_byte_at_offset_five_1051e668(*(int *)(param_1 + 0x8c));
    uVar1 = 0;
    if (bVar7) {
      *(uint32_t *)(param_1 + 0x80) = 2;
      iVar2 = configure_sensor_readout_params_104ce0a4(param_1);
      if (iVar2 == 0) {
        cVar8 = read_byte_at_offset_four_1051e508(*(int *)(param_1 + 0x8c));
        if (cVar8 != '\x01') {
          decrement_byte_at_offset_four(*(uint32_t *)(param_1 + 0x8c));
        }
      }
      else if (*(int *)(param_1 + 0x214) == 1) {
        decrement_byte_at_offset_four(*(uint32_t *)(param_1 + 0x8c));
        uVar1 = 1;
      }
    }
    else {
      decrement_byte_at_offset_5_1051e6b6(*(uint32_t *)(param_1 + 0x8c));
    }
    goto LAB_104cbb22;
  case 10:
    *(uint32_t *)(param_1 + 0x214) = 1;
    bVar7 = check_byte_increment_1051e676(*(int *)(param_1 + 0x8c));
    uVar1 = 0;
    if (bVar7) {
      *(uint32_t *)(param_1 + 0x80) = 1;
      iVar2 = configure_sensor_readout_params_104ce0a4(param_1);
      if (iVar2 == 0) {
        cVar8 = read_byte_at_offset_four_1051e508(*(int *)(param_1 + 0x8c));
        if (cVar8 != '\x01') {
          clear_byte_at_offset_five_1051e82a(*(uint32_t *)(param_1 + 0x8c));
        }
      }
      else if (*(int *)(param_1 + 0x214) == 1) {
        clear_byte_at_offset_five_1051e82a(*(uint32_t *)(param_1 + 0x8c));
        uVar1 = 1;
      }
    }
    else {
      increment_byte_if_below_limit_1051e6c6(*(uint32_t *)(param_1 + 0x8c));
    }
    goto LAB_104cbb22;
  case 0xb:
    *(uint32_t *)(param_1 + 0x214) = 1;
    *(uint32_t *)(param_1 + 0x80) = 2;
    iVar2 = configure_sensor_readout_params_104ce0a4(param_1);
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 0;
      if (*(int *)(param_1 + 0x214) == 1) {
        set_byte_at_offset_five(*(int *)(param_1 + 0x8c),0);
        uVar1 = 1;
      }
    }
    goto LAB_104cbb22;
  case 0xc:
    *(uint32_t *)(param_1 + 0x214) = 1;
    *(uint32_t *)(param_1 + 0x80) = 1;
    iVar2 = configure_sensor_readout_params_104ce0a4(param_1);
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 0;
      if (*(int *)(param_1 + 0x214) == 1) {
        set_byte_at_offset_five(*(int *)(param_1 + 0x8c),0);
        uVar1 = 1;
      }
    }
LAB_104cbb22:
    store_byte_at_offset_0x4c(*(uint32_t *)(param_1 + 0x8c),uVar1);
    goto LAB_104cbb36;
  }
  uVar1 = 1;
LAB_104cbb30:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
LAB_104cbb36:
  *(uint32_t *)(param_1 + 0x210) = 0xc000b;
  return;
}

/* @k10d init_object_with_seven_allocs @ 0x104cc8e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a large object structure by zeroing fields and allocating seven sub-
 *   objects.
 * summary:
 *   The function sets a header field to 0xc0014 and, if a condition is met, zeroes a large
 *   block of memory (offsets 0x128-0x1cc). It then allocates seven new objects (four of
 *   type cls_105b9458 and three of type cls_105b934c) and stores their pointers in the
 *   object. It calls several helper functions (am_compute_orientation_adjustment,
 *   am_query_setting_status_code, am_evaluate_exposure_conditions, playback_catalog_load_image_metadata)
 *   and finally invokes a virtual method on each of the seven allocated objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"
#include "aligned_pool_buf.h"

void sp_init_object_with_seven_allocs(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  uint8_t *puVar6;
  int *piVar7;
  uint8_t auStack_24 [16];
  
  puVar6 = auStack_24;
  *(uint32_t *)(param_1 + 0x210) = 0xc0014;
  piVar7 = (int *)auStack_24;
  if ((*(int *)(*(int *)(param_1 + 0xbc) + 4) != 0) ||
     (iVar1 = process_sensor_readout_request_104c8f5e(param_1), piVar7 = (int *)puVar6, iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x128) = 0;
    *(uint32_t *)(param_1 + 300) = 0;
    *(uint32_t *)(param_1 + 0x130) = 0;
    *(uint32_t *)(param_1 + 0x134) = 0;
    *(uint32_t *)(param_1 + 0x138) = 0;
    *(uint32_t *)(param_1 + 0x13c) = 0;
    *(uint32_t *)(param_1 + 0x140) = 0;
    *(uint32_t *)(param_1 + 0x144) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x148) = 0xffffffff;
    *(uint16_t *)(param_1 + 0x14c) = 0;
    *(uint32_t *)(param_1 + 0x150) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x154) = 0;
    *(uint32_t *)(param_1 + 0x158) = 0;
    *(uint8_t *)(param_1 + 0x15c) = 0;
    *(uint32_t *)(param_1 + 0x160) = 0;
    *(uint32_t *)(param_1 + 0x164) = 0;
    *(uint32_t *)(param_1 + 0x168) = 0;
    *(uint32_t *)(param_1 + 0x16c) = 0;
    *(uint32_t *)(param_1 + 0x170) = 0;
    *(uint32_t *)(param_1 + 0x174) = 0;
    *(uint32_t *)(param_1 + 0x178) = 0;
    *(uint32_t *)(param_1 + 0x17c) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x180) = 0xffffffff;
    *(uint16_t *)(param_1 + 0x184) = 0;
    *(uint32_t *)(param_1 + 0x188) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x18c) = 0;
    *(uint32_t *)(param_1 + 400) = 0;
    *(uint8_t *)(param_1 + 0x194) = 0;
    *(uint32_t *)(param_1 + 0x198) = 0;
    *(uint32_t *)(param_1 + 0x19c) = 0;
    *(uint32_t *)(param_1 + 0x1a0) = 0;
    *(uint32_t *)(param_1 + 0x1a4) = 0;
    *(uint32_t *)(param_1 + 0x1a8) = 0;
    *(uint32_t *)(param_1 + 0x1ac) = 0;
    *(uint32_t *)(param_1 + 0x1b0) = 0;
    *(uint32_t *)(param_1 + 0x1b4) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x1b8) = 0xffffffff;
    *(uint16_t *)(param_1 + 0x1bc) = 0;
    *(uint32_t *)(param_1 + 0x1c0) = 0xffffffff;
    *(uint32_t *)(param_1 + 0x1c4) = 0;
    *(uint32_t *)(param_1 + 0x1c8) = 0;
    *(uint8_t *)(param_1 + 0x1cc) = 0;
    uVar2 = (uintptr_t)(cls_105b9458_new((cls_105b9458 *)0x0));
    *(uint32_t *)(param_1 + 0x10c) = uVar2;
    uVar2 = (uintptr_t)(cls_105b9458_new((cls_105b9458 *)0x0));
    *(uint32_t *)(param_1 + 0x110) = uVar2;
    uVar2 = (uintptr_t)(cls_105b9458_new((cls_105b9458 *)0x0));
    *(uint32_t *)(param_1 + 0x114) = uVar2;
    uVar2 = (uintptr_t)(cls_105b9458_new((cls_105b9458 *)0x0));
    *(uint32_t *)(param_1 + 0x118) = uVar2;
    uVar2 = (uintptr_t)(aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)0x0)));
    *(uint32_t *)(param_1 + 0x11c) = uVar2;
    uVar2 = (uintptr_t)(aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)0x0)));
    *(uint32_t *)(param_1 + 0x120) = uVar2;
    uVar2 = (uintptr_t)(aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)0x0)));
    *(uint32_t *)(param_1 + 0x124) = uVar2;
    am_compute_orientation_adjustment(param_1);
    iVar1 = *(int *)(param_1 + 0xf4);
    iVar3 = *(int *)(param_1 + 0xfc);
    iVar4 = *(int *)(param_1 + 0x104);
    *piVar7 = *(uint32_t *)(param_1 + 0xd8);
    iVar1 = am_query_setting_status_code(param_1,iVar1,iVar3,iVar4,*piVar7);
    if (iVar1 != 0) {
      *(uint32_t *)(param_1 + 0x214) = 10;
      iVar1 = **(int **)(param_1 + 0x1c);
      (((vtbl_entry*)(iVar1))[2].fn)
                ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,
                 *(uint32_t *)(param_1 + 0x210),10);
      iVar1 = am_evaluate_exposure_conditions(param_1);
      if (iVar1 != 0) {
        iVar1 = *(int *)(param_1 + 0x48);
        uVar2 = *(uint32_t *)(param_1 + 0xcc);
        iVar3 = *(int *)(param_1 + 0xd0);
        uVar5 = *(uint32_t *)(param_1 + 0xd4);
        *piVar7 = *(uint32_t *)(param_1 + 0xd8);
        piVar7[1] = param_1 + 0x128;
        piVar7[2] = param_1 + 0x160;
        piVar7[3] = param_1 + 0x198;
        iVar1 = playback_catalog_load_image_metadata((PlaybackImageCatalog *)(uintptr_t)(iVar1),uVar2,iVar3,uVar5,*piVar7,piVar7[1],piVar7[2],piVar7[3]);
        if (iVar1 == 0) {
          *(uint32_t *)(param_1 + 0x214) = 0;
          iVar1 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
          if ((iVar1 == 0) &&
             (iVar1 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar1 != 0)) {
            *(uint32_t *)(param_1 + 0x214) = 3;
          }
        }
        else {
          *(uint32_t *)(param_1 + 0x214) = 1;
        }
      }
    }
    iVar1 = *(int *)(param_1 + 0x10c);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
    iVar1 = *(int *)(param_1 + 0x110);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
    iVar1 = *(int *)(param_1 + 0x114);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
    iVar1 = *(int *)(param_1 + 0x118);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
    iVar1 = *(int *)(param_1 + 0x11c);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
    iVar1 = *(int *)(param_1 + 0x120);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
    iVar1 = *(int *)(param_1 + 0x124);
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
    }
  }
  return;
}

/* @k10d poll_status_and_dispatch_event_104cbf40 @ 0x104cbf40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status word in a loop, dispatches a virtual event on specific bits, and sets a
 *   result code.
 * summary:
 *   The function branches on a flag at param_1+0x9c. If set, it enters a loop calling
 *   eventflag_wai_flg to read a status word (uStack_c) and eventflag_clr_flg to update
 *   state. It checks bits 0x1000000 and 0x8000000 of the status word; if 0x1000000 is set,
 *   it invokes a virtual method (slot 2) on an object at param_1+0x1c with arguments
 *   0xc000d and 0xb. It exits the loop when bit 0x2000000 is set. Finally, it writes a
 *   result code (0, 1, or 2) to param_1+0x214 and a constant 0xc000d to param_1+0x210.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sp_poll_status_and_dispatch_event_104cbf40(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  bool bVar3;
  uint uStack_c;
  
  bVar3 = false;
  if (*(char *)(param_1 + 0x9c) == '\0') {
    iVar2 = playback_catalog_dispatch_mode_null((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x7c));
LAB_104cc03a:
    if (iVar2 != 0) {
      if (bVar3) {
        uVar1 = 2;
      }
      else {
        uVar1 = 1;
      }
      goto LAB_104cc04c;
    }
  }
  else {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
    iVar2 = playback_catalog_dispatch_mode_param((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),(char *)(param_1 + 0x18));
    if (iVar2 != 0) {
      uStack_c = 0;
      while( true ) {
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), uStack_c);
        if ((uStack_c & 0xe000000) != 0) break;
        if ((uStack_c & 0x1000000) != 0) {
          *(uint32_t *)(param_1 + 0x214) = 0xb;
          *(uint32_t *)(param_1 + 0x210) = 0xc000d;
          iVar2 = **(int **)(param_1 + 0x1c);
          (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[2].adj,0xc000d,0xb);
        }
      }
      bVar3 = (uStack_c & 0x8000000) != 0;
      if (*(int *)(param_1 + 0x40) == 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = playback_catalog_process_entry_pair((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)));
      }
      goto LAB_104cc03a;
    }
  }
  uVar1 = 0;
LAB_104cc04c:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc000d;
  return;
}

/* @k10d poll_status_and_dispatch_event_104cc18c @ 0x104cc18c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sp_poll_status_and_dispatch_event_104cc18c(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint uStack_c;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
  iVar2 = playback_catalog_init_evt_ctx((PlaybackImageCatalog *)(uintptr_t)(*(uint *)(param_1 + 0x48)),0x18 + (uint32_t)param_1,(uint)*(ushort *)(param_1 + 0x9e),(int *)(*(uint *)(param_1 + 0x98)));
  if (iVar2 != 0) {
    uStack_c = 0;
    while( true ) {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), uStack_c);
      if ((uStack_c & 0xe000000) != 0) break;
      if ((uStack_c & 0x1000000) != 0) {
        *(uint32_t *)(param_1 + 0x214) = 0xb;
        *(uint32_t *)(param_1 + 0x210) = 0xc000f;
        iVar2 = **(int **)(param_1 + 0x1c);
        (((vtbl_entry*)(iVar2))[2].fn)
                  ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[2].adj,0xc000f,0xb);
      }
    }
    uVar3 = uStack_c & 0x8000000;
    if ((*(int *)(param_1 + 0x40) != 0) && (iVar2 = playback_catalog_reset_and_check((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48))), iVar2 != 0)) {
      if (uVar3 == 0) {
        uVar1 = 1;
      }
      else {
        uVar1 = 2;
      }
      goto LAB_104cc280;
    }
  }
  uVar1 = 0;
LAB_104cc280:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc000f;
  return;
}

/* @k10d poll_status_and_set_error_code_104cc064 @ 0x104cc064
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status source based on a flag, loops until a termination bit is set, and writes
 *   a result code to the object.
 * summary:
 *   The function branches on the byte at offset 0x9c of the object. If zero, it calls
 *   playback_catalog_dispatch_state_null with parameters from offsets 0x48 and 0xa0. Otherwise, it
 *   initializes a state at offset 0x34, calls playback_catalog_dispatch_state_param, and enters a
 *   loop calling eventflag_wai_flg and eventflag_clr_flg until a bit in the
 *   0x8000000-0xe000000 range is set. It may trigger a virtual call with code 0xc000e if
 *   bit 0x1000000 is set. Finally, it writes a status code (0, 1, or 2) to offset 0x214 and
 *   0xc000e to offset 0x210.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sp_poll_status_and_set_error_code_104cc064(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  bool bVar3;
  uint uStack_c;
  
  bVar3 = false;
  if (*(char *)(param_1 + 0x9c) == '\0') {
    iVar2 = playback_catalog_dispatch_state_null((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),(uint)*(byte *)(param_1 + 0xa0));
LAB_104cc162:
    if (iVar2 != 0) {
      if (bVar3) {
        uVar1 = 2;
      }
      else {
        uVar1 = 1;
      }
      goto LAB_104cc174;
    }
  }
  else {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
    iVar2 = playback_catalog_dispatch_state_param((PlaybackImageCatalog *)(uintptr_t)(*(uint *)(param_1 + 0x48)),(void *)(param_1 + 0x18),(uint)*(byte *)(param_1 + 0xa0));
    if (iVar2 != 0) {
      uStack_c = 0;
      while( true ) {
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), uStack_c);
        if ((uStack_c & 0xe000000) != 0) break;
        if ((uStack_c & 0x1000000) != 0) {
          *(uint32_t *)(param_1 + 0x214) = 0xb;
          *(uint32_t *)(param_1 + 0x210) = 0xc000e;
          iVar2 = **(int **)(param_1 + 0x1c);
          (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[2].adj,0xc000e,0xb);
        }
      }
      bVar3 = (uStack_c & 0x8000000) != 0;
      if (*(int *)(param_1 + 0x40) == 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = playback_catalog_update_array_flags((PlaybackImageCatalog *)(uintptr_t)(*(uint *)(param_1 + 0x48)));
      }
      goto LAB_104cc162;
    }
  }
  uVar1 = 0;
LAB_104cc174:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc000e;
  return;
}

/* @k10d poll_status_and_set_error_code_104cc298 @ 0x104cc298
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status register in a loop until a completion bit is set, then writes a result
 *   code to the object.
 * summary:
 *   The function branches on a flag at offset 0x9c. If set, it enters a loop calling
 *   eventflag_wai_flg and eventflag_clr_flg to read a status word into uStack_c, breaking
 *   when bit 29 (0x20000000) is set. It checks bit 24 (0x1000000) to potentially trigger a
 *   virtual call with arguments 0xc0010 and 0xb. Finally, it writes a status code (0, 1, or
 *   2) to offset 0x214 and a constant 0xc0010 to offset 0x210. The specific subsystem is
 *   not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sp_poll_status_and_set_error_code_104cc298(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  bool bVar4;
  struct {
    uint uStack_c;
  } frame_;
  bVar4 = false;
  if (*(char *)(param_1 + 0x9c) == '\0') {
    iVar2 = playback_catalog_dispatch_params_null((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),(uint)*(ushort *)(param_1 + 0xa2),
                         (uint)*(byte *)(param_1 + 0xa4),*(uint8_t *)(param_1 + 0xa5));
LAB_104cc3b4:
    if (iVar2 != 0) {
      if (bVar4) {
        uVar1 = 2;
      }
      else {
        uVar1 = 1;
      }
      goto LAB_104cc3c6;
    }
  }
  else {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
    iVar2 = playback_catalog_dispatch_params((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),0x18 + (uint32_t)param_1,*(uint16_t *)(param_1 + 0xa2),*(uint8_t *)(param_1 + 0xa4),*(uint8_t *)(param_1 + 0xa5));
    if (iVar2 != 0) {
      frame_.uStack_c = 0;
      while( true ) {
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), frame_.uStack_c);
        if ((frame_.uStack_c & 0xe000000) != 0) break;
        if ((frame_.uStack_c & 0x1000000) != 0) {
          *(uint32_t *)(param_1 + 0x214) = 0xb;
          *(uint32_t *)(param_1 + 0x210) = 0xc0010;
          iVar2 = **(int **)(param_1 + 0x1c);
          (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[2].adj,0xc0010,0xb);
        }
      }
      bVar4 = (frame_.uStack_c & 0x8000000) != 0;
      if (*(int *)(param_1 + 0x40) == 0) {
        playback_catalog_copy_three_byte_state((PlaybackImageCatalog *)(uintptr_t)(*(uint *)(param_1 + 0x48)));
        iVar2 = 0;
      }
      else {
        iVar2 = playback_catalog_copy_three_byte_state((PlaybackImageCatalog *)(uintptr_t)(*(uint *)(param_1 + 0x48)));
      }
      goto LAB_104cc3b4;
    }
  }
  uVar1 = 0;
LAB_104cc3c6:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc0010;
  return;
}

/* @k10d process_buffer_state_transition_104cc440 @ 0x104cc440
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates state flags and copies data between two buffer objects based on a conditional
 *   check.
 * summary:
 *   The function reads a flag at offset 0x210 of an object pointed to by param_1+0xb0. If
 *   the flag is zero, it calls copy_large_struct to copy data from the object at
 *   param_1+0xb0 to the object at param_1+0xb4, sets the flag at 0x210 of the destination
 *   to 1, and sets fields at 0x210/0x214 of param_1. If the flag is non-zero, it performs a
 *   more complex sequence involving dispatch_exposure_mode_handler and
  *   set_object_state_and_notify, potentially calling compare_two_structs_by_mode on error,
 *   before finally calling copy_large_struct and clearing the flag at 0x210 of the
 *   destination. It manages a temporary object on the stack (cls_105b9458).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void sp_process_buffer_state_transition_104cc440(int param_1)

{
  uint32_t *puVar1;
  void *pvVar2;
  uint32_t *puVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  uint32_t auStack_228[1];
  cls_105b9458 cStack_21c;
  
  piVar6 = (int *)auStack_228;
  cls_105b9458_new(&cStack_21c);
  iVar4 = *(int *)(param_1 + 0xb0);
  if (*(char *)(iVar4 + 0x210) == '\0') {
    copy_large_struct((uint32_t *)(*(int *)(param_1 + 0xb4) + 0x34),(uint32_t *)(iVar4 + 0x34));
    *(uint32_t *)(*(int *)(param_1 + 0xb4) + 0x18) =
         *(uint32_t *)(*(int *)(param_1 + 0xb0) + 0x18);
    *(uint8_t *)(*(int *)(param_1 + 0xb4) + 0x210) = 1;
    *(uint32_t *)(param_1 + 0x214) = 0;
    *(uint32_t *)(param_1 + 0x210) = 0xc0012;
    goto LAB_104cc594;
  }
  pvVar2 = *(void **)(param_1 + 0xac);
  if (*(int *)((int)pvVar2 + 0x2c) == 0) {
    iVar5 = *(int *)(param_1 + 0xb4);
    *piVar6 = *(uint32_t *)(param_1 + 0xb8);
    iVar4 = dispatch_exposure_mode_handler(param_1,pvVar2,iVar4,iVar5,*piVar6);
    iVar4 = sp_set_object_state_and_notify(param_1,iVar4,0xc0012,8);
    if (iVar4 != 0) {
LAB_104cc584:
      *(uint32_t *)(param_1 + 0x214) = 1;
      *(uint32_t *)(param_1 + 0x210) = 0xc0012;
      goto LAB_104cc594;
    }
    puVar3 = (uint32_t *)(*(int *)(param_1 + 0xb0) + 0x34);
    puVar1 = (uint32_t *)(*(int *)(param_1 + 0xb4) + 0x34);
  }
  else {
    *piVar6 = *(uint32_t *)(param_1 + 0xb8);
    iVar4 = dispatch_exposure_mode_handler(param_1,pvVar2,iVar4,(int)&cStack_21c,*piVar6);
    iVar4 = sp_set_object_state_and_notify(param_1,iVar4,0xc0012,8);
    if (iVar4 == 0) {
      puVar3 = (uint32_t *)(*(int *)(param_1 + 0xb0) + 0x34);
      puVar1 = (uint32_t *)(*(int *)(param_1 + 0xb4) + 0x34);
    }
    else {
      iVar4 = compare_two_structs_by_mode(param_1,*(int *)(*(int *)(param_1 + 0xac) + 0x2c),&cStack_21c,
                           *(void **)(param_1 + 0xb4));
      iVar4 = sp_set_object_state_and_notify(param_1,iVar4,0xc0012,9);
      if (iVar4 != 0) goto LAB_104cc584;
      puVar3 = (uint32_t *)(*(int *)(param_1 + 0xb0) + 0x34);
      puVar1 = (uint32_t *)(*(int *)(param_1 + 0xb4) + 0x34);
    }
  }
  copy_large_struct(puVar1,puVar3);
  *(uint32_t *)(*(int *)(param_1 + 0xb4) + 0x18) =
       *(uint32_t *)(*(int *)(param_1 + 0xb0) + 0x18);
  *(uint8_t *)(*(int *)(param_1 + 0xb4) + 0x210) = 0;
LAB_104cc594:
  cls_105b9458_delete(&cStack_21c,2);
  return;
}

/* @k10d process_sensor_readout_buffer_104cb0b2 @ 0x104cb0b2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes and processes a sensor data buffer, performing validation and
 *   transformation steps before finalizing the result.
 * summary:
 *   The function allocates three local objects via cls_105b9458_new and retrieves pointers
 *   from param_1 (offsets 0x60 and 0x64), falling back to the local objects if null. It
 *   calls propagate_state_to_three_objects and process_sensor_readout_request_104c50e4 to
  *   process the data, then uses set_object_state_and_notify to check status codes (0xc0001)
 *   at steps 6, 7, 8, and 9. It manipulates 16-bit values from
 *   return_first_word_1045c514/1045c51e and passes them to playback_viewport_init,
 *   suggesting a data conversion or scaling operation. On failure, it sets error flags at
 *   param_1+0x210/0x214 and calls compare_two_structs_by_mode. Finally, it cleans up the
 *   local objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"

/* WARNING: Type propagation algorithm not settling */

void sp_process_sensor_readout_buffer_104cb0b2(int param_1)

{
  cls_105b9458 *pcVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  cls_105b9458 *pcVar6;
  int iVar7;
  int *piVar8;
  uint32_t auStack_704[2];
  struct {   /* stock frame layout: SP-0x6c4 .. SP-0x18 (0x6ac bytes: auStack_74 is 0x5c bytes) */
    uint uStack_6c4;  /* +0x00 */
    uint32_t auStack_6c0[1];  /* +0x04 */
    uint32_t uStack_6bc;  /* +0x08 */
    uint8_t auStack_6b8[8];  /* +0x0c */
    cls_105b9458 cStack_6b0;  /* +0x14 */
    cls_105b9458 cStack_49c;  /* +0x228 */
    cls_105b9458 cStack_288;  /* +0x43c */
    uint32_t auStack_74[11];  /* +0x650 */
    int iStack_48;  /* +0x67c */
    uint8_t _pad_680[44];  /* +0x680..+0x6ab: tail of 0x5c-byte struct at auStack_74 */
  } _cfg_6c4;
  struct {   /* stock frame layout: SP-0x1c .. SP-0x8 (0x14 bytes, merged) */
    uint32_t uStack_1c;  /* +0x00 */
    uint8_t auStack_18[4];  /* +0x04 */
    uint32_t uStack_14;  /* +0x08 */
    uint8_t auStack_10[8];  /* +0x0c */
  } _cfg_1c;
  
  piVar8 = (int *)auStack_704;
  cls_105b9458_new(&_cfg_6c4.cStack_6b0);
  cls_105b9458_new(&_cfg_6c4.cStack_49c);
  cls_105b9458_new(&_cfg_6c4.cStack_288);
  pcVar1 = *(cls_105b9458 **)(param_1 + 100);
  if (pcVar1 == (cls_105b9458 *)0x0) {
    pcVar1 = &_cfg_6c4.cStack_6b0;
  }
  pcVar6 = *(cls_105b9458 **)(param_1 + 0x60);
  if (pcVar6 == (cls_105b9458 *)0x0) {
    pcVar6 = &_cfg_6c4.cStack_49c;
  }
  propagate_state_to_three_objects(param_1,pcVar1,pcVar6,*(int *)(param_1 + 0x5c));
  iVar2 = process_sensor_readout_request_104c50e4(param_1,pcVar1);
  iVar2 = sp_set_object_state_and_notify(param_1,iVar2,0xc0001,6);
  if (iVar2 == 0) goto code_r0x104cb3be;
  uVar3 = dispatch_param_based_on_flag(param_1,pcVar1,pcVar6);
  iVar2 = sp_set_object_state_and_notify(param_1,uVar3,0xc0001,7);
  if (iVar2 == 0) goto code_r0x104cb3be;
  playback_viewport_new((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74));
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)(param_1 + 0x54));
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)(param_1 + 0x54));
  copy_two_words_from_param2((int)_cfg_1c.auStack_18,(int)pcVar6);
  iVar2 = 8;
  do {
    iVar7 = iVar2 + -4;
    *(uint32_t *)((int)&_cfg_6c4.uStack_6c4 + iVar2) = *(uint32_t *)((int)&_cfg_1c.uStack_1c + iVar2);
    iVar2 = iVar7;
  } while (iVar7 != 0);
  _cfg_6c4.uStack_6c4 = gui_size_get_width((const GuiSize *)(const void *)_cfg_6c4.auStack_6c0);
  _cfg_6c4.uStack_6c4 = _cfg_6c4.uStack_6c4 & 0xffff;
  copy_two_words_from_param2((int)_cfg_1c.auStack_10,(int)pcVar6);
  iVar2 = 8;
  do {
    iVar7 = iVar2 + -4;
    *(uint32_t *)(_cfg_6c4.auStack_6b8 + iVar2 + -4) = *(uint32_t *)((int)&_cfg_1c.uStack_14 + iVar2);
    iVar2 = iVar7;
  } while (iVar7 != 0);
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)_cfg_6c4.auStack_6b8);
  *(short *)((int)piVar8 + 2) = (short)uVar3;
  *(uint16_t *)((int)piVar8 + 6) = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74),uVar4 & 0xffff,uVar5 & 0xffff,_cfg_6c4.uStack_6c4,*(uint16_t *)((int)piVar8 + 2),
               *(uint16_t *)((int)piVar8 + 6));
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6b8, 2);
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6c0, 2);
  if (*(char *)(param_1 + 0x6c) == '\0') {
    uVar3 = 5;
  }
  else {
    uVar3 = read_struct_field_at_index_104c2890(&pcVar6->field_0x34,0);
  }
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74),uVar3);
  playback_viewport_get_origin((void *)(uintptr_t)(_cfg_6c4.auStack_6b8),(PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74));
  copy_two_words_from_param2((int)_cfg_6c4.auStack_6c0,(int)pcVar6);
  iVar2 = gui_size_equals((const GuiSize *)(const void *)_cfg_6c4.auStack_6b8, (const GuiSize *)(const void *)_cfg_6c4.auStack_6c0);
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6c0, 2);
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6b8, 2);
  if (iVar2 == 0) {
    *piVar8 = *(uint32_t *)(param_1 + 0x68);
    iVar2 = dispatch_exposure_mode_handler(param_1,_cfg_6c4.auStack_74,(int)pcVar6,(int)&_cfg_6c4.cStack_288,*piVar8);
    iVar2 = sp_set_object_state_and_notify(param_1,iVar2,0xc0001,8);
    if (iVar2 != 0) {
      pcVar6 = &_cfg_6c4.cStack_288;
      goto LAB_104cb384;
    }
  }
  else {
LAB_104cb384:
    iVar2 = compare_two_structs_by_mode(param_1,_cfg_6c4.iStack_48,pcVar6,*(void **)(param_1 + 0x5c));
    iVar2 = sp_set_object_state_and_notify(param_1,iVar2,0xc0001,9);
    if (iVar2 != 0) {
      *(uint32_t *)(param_1 + 0x214) = 1;
      *(uint32_t *)(param_1 + 0x210) = 0xc0001;
    }
  }
  playback_viewport_delete((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74),2);
code_r0x104cb3be:
  cls_105b9458_delete(&_cfg_6c4.cStack_288,2);
  cls_105b9458_delete(&_cfg_6c4.cStack_49c,2);
  cls_105b9458_delete(&_cfg_6c4.cStack_6b0,2);
  return;
}

/* @k10d process_sensor_readout_request_104cc5aa @ 0x104cc5aa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates sensor state and coordinates a readout operation via helper functions,
 *   storing a status code.
 * summary:
 *   The function checks a condition at param_1+0xbc and calls
 *   process_sensor_readout_request_104c8f5e. It allocates a small heap block, queries three
 *   values via select_two_parameter_values_by_index, and compares them against values from
 *   return_first_word_1045c514/1045c51e. If valid, it constructs objects, calls either
 *   am_process_ae_metering_update or process_event_with_state_update based on a mode check,
 *   and then processes the result through playback_viewport_init and
 *   am_process_sensor_readout_request_104ca646. Finally, it stores a status code (0, 1, or 3)
 *   at param_1+0x214 and cleans up allocated resources.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"

void sp_process_sensor_readout_request_104cc5aa(int param_1)

{
  struct {
    ushort uStack_14;
    ushort uStack_12;
    ushort uStack_10;
    ushort uStack_e;
    ushort uStack_c;
    ushort uStack_a;
  } _cfg_14;
  int iVar1;
  void *pvVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint32_t uVar6;
  int iVar7;
  int iVar8;
  uint8_t *puVar9;
  int *piVar10;
  uint8_t auStack_4d4 [12];
  struct {   /* stock frame layout: SP-0x4a0 .. SP-0x14 (0x48c bytes: auStack_70 is 0x5c bytes) */
    cls_105b9458 cStack_4a0;  /* +0x00 */
    cls_105b9458 cStack_28c;  /* +0x214 */
    uint32_t auStack_78[2];  /* +0x428 */
    uint32_t auStack_70[11];  /* +0x430 */
    int iStack_44;  /* +0x45c */
    uint8_t _pad_460[44];  /* +0x460..+0x48b: tail of 0x5c-byte struct at auStack_70 */
  } _cfg_4a0;
  puVar9 = auStack_4d4;
  *(uint32_t *)(param_1 + 0x210) = 0xc0013;
  *(uint8_t *)(param_1 + 0x219) = 0;
  piVar10 = (int *)auStack_4d4;
  if ((*(int *)(*(int *)(param_1 + 0xbc) + 4) == 0) &&
     (iVar1 = process_sensor_readout_request_104c8f5e(param_1), piVar10 = (int *)puVar9, iVar1 == 0)) {
    return;
  }
  pvVar2 = (void *)heap_alloc((void *)1);
  _cfg_14.uStack_14 = 0;
  _cfg_14.uStack_12 = 0;
  _cfg_14.uStack_10 = 0;
  _cfg_14.uStack_e = 0;
  _cfg_14.uStack_c = 0;
  _cfg_14.uStack_a = 0;
  select_two_parameter_values_by_index(pvVar2,0,&_cfg_14.uStack_14,&_cfg_14.uStack_12);
  select_two_parameter_values_by_index(pvVar2,1,&_cfg_14.uStack_10,&_cfg_14.uStack_e);
  select_two_parameter_values_by_index(pvVar2,2,&_cfg_14.uStack_c,&_cfg_14.uStack_a);
  if (pvVar2 != 0) {
    heap_free((void *)pvVar2);
  }
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0xbc) + 0x2c));
  uVar3 = uVar3 & 0xffff;
  uVar4 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0xbc) + 0x2c));
  uVar4 = uVar4 & 0xffff;
  if ((((uVar3 != _cfg_14.uStack_14) || (uVar4 != _cfg_14.uStack_12)) &&
      ((uVar3 != _cfg_14.uStack_10 || (uVar4 != _cfg_14.uStack_e)))) && ((uVar3 != _cfg_14.uStack_c || (uVar4 != _cfg_14.uStack_a)))
     ) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    return;
  }
  cls_105b9458_new(&_cfg_4a0.cStack_4a0);
  cls_105b9458_new(&_cfg_4a0.cStack_28c);
  gui_size_new((GuiSize *)(void *)_cfg_4a0.auStack_78, 0x3c0, 0x280);
  iVar1 = *(int *)(param_1 + 0xbc);
  if (*(int *)(param_1 + 0xcc) == 5) {
    iVar7 = *(int *)(param_1 + 0xd4);
    *piVar10 = *(uint32_t *)(param_1 + 0xd0);
    piVar10[1] = iVar7;
    iVar1 = am_process_ae_metering_update(param_1,_cfg_4a0.auStack_78,iVar1,(int)&_cfg_4a0.cStack_4a0,*piVar10);
  }
  else {
    iVar7 = *(int *)(param_1 + 0xd0);
    iVar8 = *(int *)(param_1 + 0xd4);
    *piVar10 = *(int *)(param_1 + 0xcc);
    piVar10[1] = iVar7;
    piVar10[2] = iVar8;
    iVar1 = process_event_with_state_update(param_1,_cfg_4a0.auStack_78,iVar1,(int)&_cfg_4a0.cStack_4a0,*piVar10,piVar10[1],piVar10[2]);
  }
  if (iVar1 != 0) {
    playback_viewport_new((PlaybackViewport *)(uintptr_t)(_cfg_4a0.auStack_70));
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)(param_1 + 0xc4));
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)(param_1 + 0xc4));
    uVar5 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0xbc) + 0x2c));
    uVar6 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0xbc) + 0x2c));
    *(short *)((int)piVar10 + 2) = (short)uVar6;
    *(uint16_t *)((int)piVar10 + 6) = 100;
    playback_viewport_init((PlaybackViewport *)(uintptr_t)(_cfg_4a0.auStack_70),uVar3 & 0xffff,uVar4 & 0xffff,uVar5 & 0xffff,
                 *(uint16_t *)((int)piVar10 + 2),*(uint16_t *)((int)piVar10 + 6));
    if (*(char *)(param_1 + 0xe0) == '\0') {
      uVar6 = 5;
    }
    else {
      uVar6 = read_struct_field_at_index_104c2890(&_cfg_4a0.cStack_4a0.field_0x34,0);
    }
    playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(_cfg_4a0.auStack_70),uVar6);
    *piVar10 = *(uint32_t *)(param_1 + 0xdc);
    iVar7 = am_process_sensor_readout_request_104ca646(param_1,_cfg_4a0.auStack_70,(int)&_cfg_4a0.cStack_4a0,(int)&_cfg_4a0.cStack_28c,*piVar10);
    iVar1 = 0;
    if (iVar7 != 0) {
      iVar1 = compare_two_structs_by_mode(param_1,_cfg_4a0.iStack_44,&_cfg_4a0.cStack_28c,*(void **)(param_1 + 0xc0));
    }
    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(_cfg_4a0.auStack_70),2);
    if (iVar1 != 0) {
      uVar6 = 1;
      goto LAB_104cc8a6;
    }
  }
  uVar6 = 3;
  if (*(char *)(param_1 + 0x219) == '\0') {
    uVar6 = 0;
  }
LAB_104cc8a6:
  *(uint32_t *)(param_1 + 0x214) = uVar6;
  gui_size_delete((GuiSize *)(void *)_cfg_4a0.auStack_78, 2);
  cls_105b9458_delete(&_cfg_4a0.cStack_28c,2);
  cls_105b9458_delete(&_cfg_4a0.cStack_4a0,2);
  return;
}

/* @k10d process_sensor_readout_status @ 0x104ca8dc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks sensor readout status and updates a state field based on readout completion or
 *   error conditions.
 * summary:
 *   The function reads a status value from a pointer at offset 0x1e0 of the input object.
 *   If the status is zero, it clears the state field at 0x214. Otherwise, it performs a
 *   series of checks and calls helper functions (playback_catalog_read_entry_exif,
 *   aligned_pool_buf_alloc) to process the readout. It updates the state field at
 *   0x214 to 0, 3, or leaves it unchanged based on the results of these operations and the
 *   value at offset 0x10 of an intermediate object. It also calls
 *   playback_catalog_queue_op_param and playback_catalog_finish_op, which appear to manage
 *   sensor or AFE state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"
#include "aligned_pool_buf.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int sp_process_sensor_readout_status(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint uVar5;
  int extraout_r4;
  uint32_t uVar6;
  uint32_t *puVar7;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_30[2];
    uint8_t pad_0_[28];
    uint uStack_c;
  } frame_;
  puVar7 = (uint32_t *)frame_.auStack_30;
  iVar1 = FUN_1052d626((int)(*(uint32_t *)(param_1 + 0x1e0)));
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    iVar1 = 0;
  }
  else {
    iVar2 = empty_stub_1052d61a((uint32_t)(*(uint32_t *)(param_1 + 0x1e0)));
    uVar6 = *(uint32_t *)(param_1 + 0x48);
    uVar3 = FUN_1052d626((int)(*(uint32_t *)(param_1 + 0x1e0)));
    iVar4 = playback_catalog_read_entry_exif((PlaybackImageCatalog *)(uintptr_t)(uVar6),uVar3,*(uint32_t *)(iVar2 + 8));
    iVar1 = 0;
    if (iVar4 != 0) {
      call_helper_with_offset_arg_1052d62e(*(uint32_t *)(param_1 + 0x1e0));
      iVar1 = FUN_1052d61c((int)(*(uint32_t *)(param_1 + 0x1e0)));
      uVar3 = cm_FUN_104c287e((int)(iVar2), (int)(3));
      iVar4 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)(iVar1)),(int)(uVar3));
      if (iVar4 == 0) {
        uVar3 = 3;
        if (*(int *)(iVar1 + 0x10) != 2) {
          uVar3 = 0;
        }
        *(uint32_t *)(param_1 + 0x214) = uVar3;
        return 0;
      }
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
      iVar4 = *(int *)(param_1 + 0x48);
      uVar5 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(iVar1));
      uVar3 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(iVar1)));
      uVar6 = *(uint32_t *)(iVar2 + 8);
      *puVar7 = uVar3;
      puVar7[1] = uVar6;
      extraout_r4 = playback_catalog_queue_op_param((PlaybackImageCatalog *)(uintptr_t)(iVar4),param_1 + 0x18,3,uVar5,*puVar7,puVar7[1]);
      iVar1 = 0;
      if (extraout_r4 != 0) {
        frame_.uStack_c = 0;
        do {
          rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
          rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), frame_.uStack_c);
        } while ((frame_.uStack_c & 0xe000000) == 0);
        playback_catalog_finish_op((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
        iVar1 = 1;
        if (*(int *)(param_1 + 0x40) == 0) {
          iVar1 = 0;
        }
      }
    }
    if (iVar1 == 0) {
      *(uint32_t *)(param_1 + 0x214) = 0;
      iVar2 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
      if ((iVar2 == 0) &&
         (iVar2 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar2 != 0)) {
        *(uint32_t *)(param_1 + 0x214) = 3;
      }
    }
  }
  return iVar1;
}

/* @k10d process_two_point_event @ 0x104caa7a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event containing two coordinate points, validating them and dispatching to
 *   a handler or fallback routine.
 * summary:
 *   The function extracts two 16-bit coordinate pairs from param_2 and param_3 using helper
 *   functions. It validates these points via test_two_mmio_writes. If valid, it dispatches
 *   the event to param_4 via compute_buffer_size_and_init. If invalid, it constructs a
 *   local event structure and dispatches it via a function pointer at 0x104c6026,
 *   potentially falling back to register_two_pointers_with_flags. It sets a status flag at
 *   param_1+0x219 based on the result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

uint32_t sp_process_two_point_event(int param_1,uint32_t *param_2,uint8_t *param_3,void *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  int iVar9;
  int iVar10;
  uint32_t *puVar11;
  void **ppuVar12;
  cls_105b9458 *pcStack_2d4;
  cls_105b9458 cStack_2ac;
  struct {   /* stock frame layout: the callee reads past auStack_98 */
    uint32_t auStack_98[4];
    uint16_t uStack_88;
    uint16_t uStack_86;
    uint16_t uStack_84;
    uint16_t uStack_82;
    uint16_t uStack_80;
    uint8_t pad_7e[2];
    uint32_t auStack_7c[4];
    uint16_t uStack_6c;
    uint16_t uStack_6a;
    uint16_t uStack_68;
    uint16_t uStack_66;
    uint16_t uStack_64;
  
  uint8_t tail_[2];
} _cfg_98;
  uint32_t auStack_60 [2];
  uint32_t auStack_58 [2];
  uint32_t auStack_50 [4];
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint8_t pad_26[2];
    uint32_t auStack_24[4];
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_40;
  
  *(uint8_t *)(param_1 + 0x219) = 0;
  cls_105b9458_new(&cStack_2ac);
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)(param_3 + 0x2c));
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(param_3 + 0x2c));
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  uVar4 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  uVar5 = rt_negate_signed_integer(uVar3 & 0xffff);
  uVar6 = rt_negate_signed_integer(uVar1 & 0xffff);
  uVar7 = compare_version_fields(uVar5,uVar6);
  uVar5 = rt_negate_signed_integer(uVar4 & 0xffff);
  uVar6 = rt_negate_signed_integer(uVar2 & 0xffff);
  uVar8 = compare_version_fields(uVar5,uVar6);
  iVar9 = test_two_mmio_writes(param_1,uVar7);
  iVar10 = test_two_mmio_writes(param_1,uVar8);
  if ((iVar9 == 0) || (pcStack_2d4 = (cls_105b9458 *)param_3, iVar10 == 0)) {
    gui_size_new((GuiSize *)(void *)auStack_60, uVar1 & 0xffff, uVar2 & 0xffff);
    gui_size_new((GuiSize *)(void *)auStack_58, uVar3 & 0xffff, uVar4 & 0xffff);
    compute_and_store_two_word_result((int)(auStack_50), (uint32_t)(param_1), (uint32_t *)(auStack_60), (uint32_t *)(auStack_58));
    iVar9 = compute_buffer_size_and_init(&cStack_2ac,auStack_50,2);
    if (iVar9 == 0) {
      if (cStack_2ac.field_0x10 == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    else {
      _cfg_40.uStack_30 = 0;
      _cfg_40.uStack_2e = 0;
      _cfg_40.uStack_2c = 0;
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.auStack_40[1] = *(uint32_t *)(param_3 + 0x20);
      _cfg_40.auStack_40[2] = *(uint32_t *)(param_3 + 0x24);
      _cfg_40.auStack_40[3] = *(uint32_t *)(param_3 + 0x28);
      _cfg_40.auStack_40[0] = *(uint32_t *)(param_3 + 0x1c);
      puVar11 = (uint32_t *)(param_3 + 0x2c);
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_40.uStack_2c = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_40.uStack_30 = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.uStack_14 = 0;
      _cfg_40.uStack_12 = 0;
      _cfg_40.uStack_10 = 0;
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.auStack_24[1] = cStack_2ac.field_0x20;
      _cfg_40.auStack_24[2] = cStack_2ac.field_0x24;
      _cfg_40.auStack_24[3] = cStack_2ac.field_0x28;
      _cfg_40.auStack_24[0] = cStack_2ac.field_0x1c;
      ppuVar12 = (void **)&cStack_2ac.field_0x2c;
      _cfg_40.uStack_2e = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_10 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_14 = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.uStack_12 = (short)uVar7;
      iVar9 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.auStack_40[0],&_cfg_40.auStack_24[0]);
      if (iVar9 != 0) {
        pcStack_2d4 = &cStack_2ac;
        gui_size_delete((GuiSize *)(void *)auStack_50, 2);
        gui_size_delete((GuiSize *)(void *)auStack_58, 2);
        gui_size_delete((GuiSize *)(void *)auStack_60, 2);
        goto code_r0x104cadf0;
      }
    }
    gui_size_delete((GuiSize *)(void *)auStack_50, 2);
    gui_size_delete((GuiSize *)(void *)auStack_58, 2);
    gui_size_delete((GuiSize *)(void *)auStack_60, 2);
  }
  else {
code_r0x104cadf0:
    iVar9 = compute_buffer_size_and_init(param_4,param_2,1);
    if (iVar9 != 0) {
      _cfg_98.uStack_88 = 0;
      _cfg_98.uStack_86 = 0;
      _cfg_98.uStack_84 = 0;
      _cfg_98.uStack_82 = 0;
      _cfg_98.uStack_80 = 0;
      _cfg_98.auStack_98[1] = pcStack_2d4->field_0x20;
      _cfg_98.auStack_98[2] = pcStack_2d4->field_0x24;
      _cfg_98.auStack_98[3] = pcStack_2d4->field_0x28;
      _cfg_98.auStack_98[0] = pcStack_2d4->field_0x1c;
      ppuVar12 = (void **)&pcStack_2d4->field_0x2c;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_98.uStack_84 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_98.uStack_88 = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
      _cfg_98.uStack_82 = 0;
      _cfg_98.uStack_80 = 0;
      _cfg_98.uStack_6c = 0;
      _cfg_98.uStack_6a = 0;
      _cfg_98.uStack_68 = 0;
      _cfg_98.uStack_66 = 0;
      _cfg_98.uStack_64 = 0;
      _cfg_98.auStack_7c[1] = *(uint32_t *)((int)param_4 + 0x20);
      _cfg_98.auStack_7c[2] = *(uint32_t *)((int)param_4 + 0x24);
      _cfg_98.auStack_7c[3] = *(uint32_t *)((int)param_4 + 0x28);
      _cfg_98.auStack_7c[0] = 1;
      puVar11 = (uint32_t *)((int)param_4 + 0x2c);
      _cfg_98.uStack_86 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_98.uStack_68 = (short)uVar7;
      uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
      _cfg_98.uStack_6c = (short)uVar7;
      uVar7 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
      _cfg_98.uStack_66 = 0;
      _cfg_98.uStack_64 = 0;
      _cfg_98.uStack_6a = (short)uVar7;
      uVar7 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_98.auStack_98[0],&_cfg_98.auStack_7c[0]);
      cls_105b9458_delete(&cStack_2ac,2);
      return uVar7;
    }
    if (*(int *)((int)param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
  }
  cls_105b9458_delete(&cStack_2ac,2);
  return 0;
}

/* @k10d set_object_flags_and_call_helper @ 0x104cb50c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with two object fields and sets two specific flag values in the object.
 * summary:
 *   The function reads two 32-bit values from offsets 0x48 and 0x74 of the object pointed
 *   to by param_1 and passes them to playback_catalog_set_cur_slot. It then writes
 *   the constant 1 to offset 0x214 and the constant 0xc0005 to offset 0x210 of the same
 *   object. The specific roles of these fields and the helper function are not determinable
 *   from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_set_object_flags_and_call_helper(int param_1)

{
  playback_catalog_set_cur_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x74));
  *(uint32_t *)(param_1 + 0x214) = 1;
  *(uint32_t *)(param_1 + 0x210) = 0xc0005;
  return;
}

/* @k10d set_object_state_and_notify @ 0x104cb3fe
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates state fields at offsets 0x210 and 0x214 of an object and conditionally invokes
 *   a virtual method.
 * summary:
 *   The function checks a flag at offset 0x218. If clear and param_2 is non-zero, it stores
 *   param_4 and param_3 into the object, calls virtual slot 2 on the vtable at offset 0x1c,
 *   and returns 1. If the flag is clear and param_2 is zero, it sets the state to 0 or 3
 *   based on offset 0x219 and returns 0. If the flag at 0x218 is set, it sets the state to
 *   2 and returns 0. No specific camera subsystem is identifiable from the generic object
 *   manipulation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t sp_set_object_state_and_notify(int param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x218) == '\0') {
    if (param_2 == 0) {
      uVar1 = 3;
      if (*(char *)(param_1 + 0x219) == '\0') {
        uVar1 = 0;
      }
      *(uint32_t *)(param_1 + 0x214) = uVar1;
      *(uint32_t *)(param_1 + 0x210) = param_3;
      uVar1 = 0;
    }
    else {
      *(uint32_t *)(param_1 + 0x214) = param_4;
      *(uint32_t *)(param_1 + 0x210) = param_3;
      iVar2 = **(int **)(param_1 + 0x1c);
      (((vtbl_entry*)(iVar2))[2].fn)
                ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[2].adj,param_3,param_4,param_4);
      uVar1 = 1;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x214) = 2;
    *(uint32_t *)(param_1 + 0x210) = param_3;
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d set_status_code_and_flag @ 0x104cc3e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_set_status_code_and_flag(int param_1)

{
  int iVar1;
  
  iVar1 = playback_catalog_read_buffered_entries((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0xa8));
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    iVar1 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    if ((iVar1 == 0) && (iVar1 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar1 != 0)
       ) {
      *(uint32_t *)(param_1 + 0x214) = 3;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x214) = 1;
  }
  *(uint32_t *)(param_1 + 0x210) = 0xc0011;
  return;
}

/* @k10d store_query_result_and_flag @ 0x104cb4d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with three fields from the object, stores a boolean result and a
 *   constant code.
 * summary:
 *   Reads a 32-bit value at offset 0x48 and two 16-bit values at offsets 0x6e and 0x70 from
 *   the object pointed to by param_1. Passes these to playback_catalog_bind_slot and stores
 *   the non-zero result as a boolean at offset 0x214. Also writes the constant 0xc0004 to
 *   offset 0x210. The specific role of the helper and the meaning of the constant are not
 *   determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_store_query_result_and_flag(int param_1)

{
  int iVar1;
  
  iVar1 = playback_catalog_bind_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint16_t *)(param_1 + 0x6e),
                       *(uint16_t *)(param_1 + 0x70));
  *(uint *)(param_1 + 0x214) = (uint)(iVar1 != 0);
  *(uint32_t *)(param_1 + 0x210) = 0xc0004;
  return;
}

/* @k10d store_value_and_constant_in_struct @ 0x104cb538
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores the result of a helper call and a fixed constant into two adjacent fields of a
 *   struct.
 * summary:
 *   The function reads a 32-bit value from offset 0x48 of the object pointed to by param_1
 *   and passes it to playback_catalog_check_media_status. The return value is written to offset
 *   0x214 of the same object. Immediately after, the constant 0xc0006 is written to offset
 *   0x210. The caller is dispatch_pending_event_flags_104c4ca8.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_store_value_and_constant_in_struct(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = playback_catalog_check_media_status((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc0006;
  return;
}

/* @k10d store_value_at_offset_0x214 @ 0x104cb5e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores the result of a helper call into a struct field and sets an adjacent field to a
 *   constant.
 * summary:
 *   The function reads a pointer from offset 0x48 of the input object, passes it to
 *   playback_catalog_has_active_entry, and stores the return value at offset 0x214. It also
 *   writes the constant 0xc0009 to offset 0x210. The specific role of the object or the
 *   helper function is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"

void sp_store_value_at_offset_0x214(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = playback_catalog_has_active_entry((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)));
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  *(uint32_t *)(param_1 + 0x210) = 0xc0009;
  return;
}

/* @k10d update_object_state_flags_104cb594 @ 0x104cb594
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a sub-object via a callee and updates status flags and pointers in the parent
 *   object.
 * summary:
 *   Calls playback_catalog_select_entry with two fields from the input object (offsets 0x48 and
 *   0x7c). If the result is non-null and specific short fields at offsets 4 and 6 are non-
 *   zero, it sets a flag at offset 0x214 to 1, otherwise 0. It stores the result pointer at
 *   offset 0x78 and writes the constant 0xc0008 to offset 0x210.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_image_catalog.h"
#include "ae_metering_ops.h"
#include "runtime_lib_ops.h"

void sp_update_object_state_flags_104cb594(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = playback_catalog_select_entry((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x7c));
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else if ((*(short *)(iVar2 + 4) != 0) || (uVar1 = 0, *(short *)(iVar2 + 6) != 0)) {
    uVar1 = 1;
  }
  *(uint32_t *)(param_1 + 0x214) = uVar1;
  **(int **)(param_1 + 0x78) = iVar2;
  *(uint32_t *)(param_1 + 0x210) = 0xc0008;
  return;
}
