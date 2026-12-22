/*
 * #221 CoreDescriptorOps (66 core descriptor/exposure table helpers from 108_): clean Phase-A consolidation
 * Consolidated from 108_menu_descriptor_builder (66 functions).
 * VA range: 0x10429930..0x1042c170.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "core_descriptor_ops.h"
#include "mode_state_ctrl_107.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "cpucom_channel_mgr.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_camera_channel.h"
#include "cpucom_strobe_info.h"
#include "cpucom_pkt_z.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"
#include "ae_exposure_table_helper.h"
#include "nv_settings_subsystem.h"
#include "mode_event_mgr.h"
#include "event_ctx_subsys_mgr.h"
#include "nv_settings_mgr.h"
#include "cpucom_strobe_pre_bch.h"
#include "cpucom_strobe_pre_ach.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_pkt_t.h"
#include "cpucom_pkt_m.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_ae_info.h"
#include "cpucom_body_status.h"
#include "ev_display_mapping.h"
#include "cpucom_af_info.h"
#include "mode_ctrl_subsys_mgr.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "settings_ctx_mgr_109.h"
#include "capture_param_mgr.h"
#include "cpucom_cam_ctrl.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_batt_channel.h"
#include "cpucom_svc_channel.h"
#include "cpucom_dispatch_139.h"
#include "service_ctrl_mgr.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_pkt_n.h"
#include "cpucom_ram_dump_pkt.h"
#include "service_ctrl.h"
#include "console_uart.h"

/* @k10d settings_load_from_flash @ 0x10429930
 * name: verified (structural evidence: decomp)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Copies the 0x344-byte settings block from flash 0x10004000 to the master copy at
 *   0x8001dedc (boot).
 * summary:
 *   VERIFIED: decomp
 * @end */

__attribute__((noinline, noipa)) void settings_load_from_flash(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x344;
  do {
    iVar1 = iVar2 + -4;
    /* B-9: DAT_8001ded8 is uint32_t*, so `+ iVar2` would scale the byte offset by 4 and write
     * at 0x8001ded8+4*iVar2 — 3x past the 0x344 block, smearing settings data across the adjacent
     * EC objects (corrupted cls_1059f284.field_0x3c -> ec_configure call 0 -> reboot loop). The
     * source side already casts to (char*) for byte arithmetic; the dest must match. */
    *(uint32_t *)((int)(char *)DAT_8001ded8/*SDRAM*/ + iVar2) = *(uint32_t *)((int)(char*)&PTR_LAB_10003ffc + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1042994a @ 0x1042994a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after settings_load_from_flash 0x10429930)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1042994a(void)

{
  return 0x8001dedc/*SDRAM*/;
}

/* @k10d FUN_10429952 @ 0x10429952
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after settings_load_from_flash 0x10429930)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10429952(void)

{
  return 0x10004000/*ROM*/;
}

/* @k10d return_0x1a2_stub_1042995a @ 0x1042995a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after settings_load_from_flash 0x10429930)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x1a2_stub_1042995a(void)

{
  return 0x1a2;
}

/* @k10d get_sram_address_0x8001dedc @ 0x10429960
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

uint32_t get_sram_address_0x8001dedc(void)

{
  return 0x8001dedc/*SDRAM*/;
}

/* @k10d return_static_data_pointer @ 0x10429968
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

void * return_static_data_pointer(uint32_t param_x0)

{
  return &DAT_1000bfcc/*ROM*/;
}

/* @k10d allocate_buffer_from_descriptor_10429978 @ 0x10429978
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Allocates a 680-byte buffer in SDRAM using a size derived from a descriptor.
 * summary:
 *   Calls add_offset_to_pointer_10428d5c with a pointer to a ROM descriptor (0x1000bfcc) to
 *   obtain a size or handle. Passes that result, along with a fixed SDRAM address
 *   (0x8001dedc) and a size of 0x2a8 (680 bytes), to copy_bytes_to_offset_0x98. The
 *   function appears to initialize or allocate a specific data structure in memory.
 * @end */

void allocate_buffer_from_descriptor_10429978(void)

{
  int iVar1;
  
  iVar1 = add_offset_to_pointer_10428d5c(&DAT_1000bfcc/*ROM*/);
  copy_bytes_to_offset_0x98(0x8001dedc/*SDRAM*/,iVar1,0x2a8);
  return;
}

/* @k10d write_four_values_to_sram @ 0x104299a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Reads four 32-bit values from a ROM table and writes them sequentially to a fixed SDRAM
 *   location.
 * summary:
 *   The function calls add_offset_to_pointer_10428d5c with a pointer to DAT_1000bfcc, then
 *   passes the result to copy_bytes_to_offset_0x98 with a SDRAM address (0x8001dedc) and a
 *   constant 0xa3. It then loops through indices 0 to 2, calling
 *   compute_struct_field_offset_1042853e to fetch values from the DAT_1000bfcc table and
 *   writing them to consecutive 4-byte offsets in SDRAM via
 *   copy_words_to_struct_offset_10428474. The specific camera subsystem role is not
 *   determinable from the provided pseudocode and unnamed callees.
 * @end */

void write_four_values_to_sram(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = add_offset_to_pointer_10428d5c(&DAT_1000bfcc/*ROM*/);
  copy_bytes_to_offset_0x98(0x8001dedc/*SDRAM*/,iVar1,0xa3);
  iVar1 = compute_struct_field_offset_1042853e(&DAT_1000bfcc/*ROM*/,0);
  copy_words_to_struct_offset_10428474(0x8001dedc/*SDRAM*/,0,iVar1,4);
  iVar1 = compute_struct_field_offset_1042853e(&DAT_1000bfcc/*ROM*/,1);
  copy_words_to_struct_offset_10428474(0x8001dedc/*SDRAM*/,1,iVar1,4);
  iVar1 = compute_struct_field_offset_1042853e(&DAT_1000bfcc/*ROM*/,2);
  copy_words_to_struct_offset_10428474(0x8001dedc/*SDRAM*/,2,iVar1,4);
  return;
}

/* @k10d initialize_sram_block_10429a28 @ 0x10429a28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x28-byte block in SDRAM by copying a template and setting a header
 *   field.
 * summary:
 *   The function calls copy_channel_bytes_from_struct to copy 0x28 bytes from a ROM
 *   template (DAT_1000bfcc) to a local stack buffer. It then calls
 *   read_byte_from_three_buffers with a SDRAM address (0x8001dedc) and size 0xb0, storing
 *   the result in the first word of the buffer. Finally, it calls
 *   copy_bytes_to_struct_offset_10428a0e to write the buffer contents to a fixed SDRAM
 *   location (0x8001dedc). The specific role of the initialized data is not determinable
 *   from the pseudocode.
 * @end */

void initialize_sram_block_10429a28(uint32_t param_1,int param_2)

{
  uint8_t auStack_30 [40];
  
  copy_channel_bytes_from_struct(&DAT_1000bfcc/*ROM*/,auStack_30,0x28,param_2);
  auStack_30[0] = read_byte_from_three_buffers(0x8001dedc/*SDRAM*/,0xb0,param_2);
  copy_bytes_to_struct_offset_10428a0e(-0x7ffe2124,(int)auStack_30,0x28,param_2);
  return;
}

/* @k10d write_three_word_buffer @ 0x10429a78
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Copies a 0x80-byte buffer and three 4-byte words from a source structure to a
 *   destination address.
 * summary:
 *   The function calls copy_rgb_triplets_from_struct and
 *   copy_bytes_to_struct_offset_10428b80 to process a 0x80-byte stack buffer. It then
 *   iterates three times, calling compute_struct_field_offset_104288de with indices 0, 1,
 *   and 2 to retrieve 4-byte values, and writes each to the destination address -0x7ffe2124
 *   using copy_words_to_struct_offset_10428576. The destination address is a fixed MMIO or
 *   memory location, and the source is &DAT_1000bfcc.
 * @end */

void write_three_word_buffer(uint32_t param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  uint8_t local_9c [4];
  uint8_t auStack_88 [128];
  
  piVar2 = (int *)local_9c;
  copy_rgb_triplets_from_struct(&DAT_1000bfcc/*ROM*/,auStack_88,0x80,param_2);
  copy_bytes_to_struct_offset_10428b80(-0x7ffe2124,auStack_88,0x80,param_2);
  iVar1 = compute_struct_field_offset_104288de(&DAT_1000bfcc/*ROM*/,0,param_2);
  *piVar2 = param_2;
  copy_words_to_struct_offset_10428576(-0x7ffe2124,0,iVar1,4,*piVar2);
  iVar1 = compute_struct_field_offset_104288de(&DAT_1000bfcc/*ROM*/,1,param_2);
  *piVar2 = param_2;
  copy_words_to_struct_offset_10428576(-0x7ffe2124,1,iVar1,4,*piVar2);
  iVar1 = compute_struct_field_offset_104288de(&DAT_1000bfcc/*ROM*/,2,param_2);
  *piVar2 = param_2;
  copy_words_to_struct_offset_10428576(-0x7ffe2124,2,iVar1,4,*piVar2);
  return;
}

/* @k10d call_helper_with_constant_and_param @ 0x10429b1e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with a fixed negative constant and the second argument.
 * summary:
 *   The function is a one-line wrapper that invokes copy_structured_data_to_buffer, passing
 *   the constant -0x7ffe2124 as the first argument and param_2 as the second. No other
 *   operations, side effects, or state changes are visible in this function itself. The
 *   role of the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_constant_and_param(uint32_t param_1,int *param_2)

{
  copy_structured_data_to_buffer(-0x7ffe2124,param_2);
  return;
}

/* @k10d call_helper_with_fixed_arg @ 0x10429b32
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed first argument and a passed pointer.
 * summary:
 *   The function is a thin wrapper that invokes copy_structured_data_blocks with the
 *   constant -0x7ffe2124 as the first argument and param_2 as the second argument. It
 *   performs no other operations and returns immediately after the call. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_arg(uint32_t param_1,int *param_2)

{
  copy_structured_data_blocks(-0x7ffe2124,param_2);
  return;
}

/* @k10d call_two_helpers_with_param_10429b46 @ 0x10429b46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Calls settings_getter with a fixed address and param_2, then passes the result to
 *   field_setter.
 * summary:
 *   The function takes two parameters. It calls settings_getter with the constant
 *   0x1000bfcc and param_2, capturing the return value. It then calls field_setter with the
 *   constant -0x7ffe2124 (0x8001de3c), param_2, and the result from the first call. The
 *   callees are not named, so the specific subsystem is unknown.
 * @end */

void call_two_helpers_with_param_10429b46(uint32_t param_1,int param_2)

{
  uint8_t uVar1;
  
  uVar1 = settings_getter(0x1000bfcc/*ROM*/,param_2);
  field_setter(-0x7ffe2124,param_2,uVar1);
  return;
}

/* @k10d cls_1059e5b8_new @ 0x10429b74
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x1059e5b8; returns param_1)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e5b8 (vtable 0x1059e5b8, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x1059e5b8; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x10429b8e) overlaps instruction at (ram,0x10429b8c)
    */

uint32_t * cls_1059e5b8_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0x1a,0x1b);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 2));
    *param_1 = 0x1059e5b8/*ROM*/;
    param_1[2] = 0x1059e5f0/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 6))));
  }
  return param_1;
}

/* @k10d cls_1059e5b8_delete @ 0x10429bdc
 * name: verified (structural evidence: stores vtable 0x1059e5b8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e5b8 (vtable 0x1059e5b8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e5b8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e5b8_delete(cls_1059e5b8 *param_1, uint param_2)

{
  if (param_1 != (cls_1059e5b8 *)0x0) {
    param_1->field_0x0 = 0x1059e5b8/*ROM*/;
    param_1->field_0x8 = 0x1059e5f0/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x18)), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_state_fields_from_source @ 0x10429c38
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Copies three 32-bit fields from a source struct into param_1 and zeroes a trailing
 *   field.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a source pointer, then copies
 *   words at offsets 0x1c, 0x28, and 8 into param_1 at offsets 0xc, 0x10, and 0x14
 *   respectively. Calls wait_flg_obj with param_1+0x18 and 0, likely initializing or
 *   clearing a sub-structure. Returns 1 unconditionally. The specific meaning of the copied
 *   fields is not determinable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_state_fields_from_source(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 0x28);
  *(uint32_t *)(param_1 + 0x14) = *(uint32_t *)(iVar1 + 8);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(param_1 + 0x18)), 0);
  return 1;
}

/* @k10d return_1_stub_10429c74 @ 0x10429c74
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after copy_state_fields_from_source 0x10429c38)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_10429c74(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_10429c78 @ 0x10429c78
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after return_1_stub_10429c74 0x10429c74)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10429c78(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_if_param2_is_0xa0017 @ 0x10429c7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

uint32_t set_flag_if_param2_is_0xa0017(int param_1,int param_2)

{
  if (param_2 == 0xa0017) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x18)), 0x1);
  }
  return 0;
}

/* @k10d dispatch_mode_transition_10429c9a @ 0x10429c9a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Checks a state value and dispatches to one of two handlers based on a flag byte,
 *   returning status codes.
 * summary:
 *   Reads a flag byte at offset 0x859 of param_3 and calls settings_snap_set_header_b to
 *   reset it. Calls cpucom_status_ctx_get_field with a pointer from param_1+0x14 to get a
 *   state value. If the state is 2 or 3, it branches on the flag: if 0, calls
 *   populate_eight_entry_array; if 1, calls extract_three_values_from_object. Both branches
 *   pass the result of settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3)) to the handler and write the result back
 *   via settings_snap_set_header_b. Returns 0 on success, 0x83 if flag is invalid, or
 *   0x84 if state is not 2/3.
 * @end */

uint32_t dispatch_mode_transition_10429c9a(int param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    if (cVar1 == '\0') {
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = populate_eight_entry_array((int)(param_1),(int *)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
      uVar4 = 0;
    }
    else if (cVar1 == '\x01') {
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = extract_three_values_from_object((int)(param_1),(int *)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
      uVar4 = 0;
    }
    else {
      uVar4 = 0x83;
    }
  }
  else {
    uVar4 = 0x84;
  }
  return uVar4;
}

/* @k10d dispatch_sensor_readout_mode @ 0x10429d28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Dispatches sensor data readout based on a mode byte, copying pixel data to a
 *   destination buffer.
 * summary:
 *   Reads a mode selector from param_3+0x859 and validates a status code from
 *   cpucom_status_ctx_get_field. Depending on the mode (0-7), it initializes a temporary
 *   buffer object, calls a mode-specific data retrieval function, and copies the resulting
 *   bytes into param_3 via settings_snap_set_word. Modes 0-3 handle bulk pixel data (48
 *   or 24 bytes), while modes 4-7 handle single-byte or specific status reads.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_sensor_readout_mode(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  cls_105a6cfc *puVar4;
  byte bVar8;
  cls_105a6ef4 *puVar5;
  uint uVar6;
  uint32_t uVar7;
  /* stock frame offsets 0xf0..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    cls_105a6cfc obj_f0;
    uint8_t pad_f0_[72];
    cls_105a6cfc obj_a4;
    uint8_t pad_a4_[72];
    cls_105a6ef4 obj_58;
    uint8_t pad_58_[28];
    cls_105a6ef4 obj_38;
    uint8_t pad_38_[28];
    cls_105a70ec obj_18;
    uint8_t pad_18_[2];
    ushort uStack_a;
  } frame_;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x45);
    puVar4 = &frame_.obj_f0;
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(puVar4));
    cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar4);
    uVar6 = 0;
    iVar3 = 0x16;
    do {
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_f0), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_f0), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_f0), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
    goto LAB_10429ebe;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x45);
    puVar4 = &frame_.obj_a4;
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(puVar4));
    cpucom_cam_cmd_0xc5((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int *)(puVar4));
    uVar6 = 0;
    iVar3 = 0x16;
    do {
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_a4), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_a4), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_a4), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
LAB_10429ebe:
    cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(puVar4), 2);
    return 0;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x1b);
    puVar5 = &frame_.obj_58;
    cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(puVar5));
    cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar5);
    uVar6 = 0;
    iVar3 = 8;
    do {
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_58), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_58), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_58), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
    goto LAB_1042a008;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x1b);
    puVar5 = &frame_.obj_38;
    cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(puVar5));
    cpucom_cam_cmd_0xc6((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int *)(puVar5));
    uVar6 = 0;
    iVar3 = 8;
    do {
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_38), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_38), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_38), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
LAB_1042a008:
    cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(puVar5), 2);
    return 0;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    frame_.uStack_a = 0;
    uVar7 = *(uint32_t *)(param_1 + 0x10);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_cmd_0xca((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (uint32_t)(uVar6 & 0xff),(ushort *)(&frame_.uStack_a));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.uStack_a, 0);
    break;
  case 5:
    uVar7 = *(uint32_t *)(param_1 + 0x10);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_cmd_0xa7((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (uint32_t)(uVar6 & 0xff));
    break;
  case 6:
    uVar7 = *(uint32_t *)(param_1 + 0x10);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_cmd_0xa8((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (uint32_t)(uVar6 & 0xff));
    break;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x18)), 1);
    iVar3 = cpucom_status_request_pkt((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),(char *)(param_1 + 8),0x18);
    if (iVar3 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x18)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      cpucom_pkt_z_new((CpucomPktZ *)(uintptr_t)(&frame_.obj_18));
      cpucom_status_get_pkt_z((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),&frame_.obj_18);
      uVar7 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&frame_.obj_18), 2);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, 0);
      uVar7 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&frame_.obj_18), 3);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, 1);
      cpucom_pkt_z_delete((CpucomPktZ *)(uintptr_t)(&frame_.obj_18), 2);
      return 0;
    }
    return 0x82;
  default:
    return 0x83;
  }
  return 0;
}

/* @k10d populate_eight_entry_array @ 0x1042a15c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Fills an 8-element integer array with values derived from a class instance and helper
 *   calls.
 * summary:
 *   The function creates a local instance of cls_105a6cfc, initializes it using a pointer
 *   from param_1, and then populates the array pointed to by param_2. It retrieves several
 *   values via the virtual method cpucom_lens_info_get_field (slot 2) with various
 *   indices, calls helper functions compute_exposure_value_from_table,
 *   compute_exposure_compensation_value_1045a2a6, and compute_scaled_offset to compute
 *   specific entries, and sets one entry to the constant 100. It returns the constant 8,
 *   likely indicating the number of elements filled.
 * @end */

__attribute__((noinline, noipa)) uint32_t populate_eight_entry_array(int param_1,int *param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint16_t *puVar6_h;
  uint32_t auStack_70[1];
  cls_105a6cfc acStack_54 [19];
  
  
  puVar6_h = (uint16_t *)auStack_70;
  uVar1 = get_or_init_heap_block();
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),acStack_54);
  iVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0);
  *param_2 = iVar2;
  iVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 6);
  param_2[1] = iVar2;
  iVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 7);
  param_2[2] = iVar2;
  iVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 8);
  param_2[3] = iVar2;
  uVar3 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x14);
  uVar4 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x36);
  uVar5 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  iVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 8);
  ((int16_t *)puVar6_h)[1] = (short)iVar2;
  iVar2 = compute_exposure_value_from_table(uVar1,uVar3 & 0xff,uVar4 & 0xff,uVar5 & 0xff,((int16_t *)puVar6_h)[1]);
  param_2[4] = iVar2;
  param_2[5] = 100;
  uVar3 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0xc);
  iVar2 = compute_exposure_compensation_value_1045a2a6(uVar1,uVar3 & 0xff);
  param_2[6] = iVar2;
  uVar3 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0xe);
  iVar2 = compute_scaled_offset(uVar1,uVar3 & 0xff);
  param_2[7] = iVar2;
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  return 8;
}

/* @k10d extract_three_values_from_object @ 0x1042a27e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t extract_three_values_from_object(int param_1,int *param_2)

{
  int iVar1;
  cls_105a6ef4 acStack_28 [8];
  
  get_or_init_heap_block();
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_28));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),acStack_28);
  iVar1 = cpucom_strobe_info_get_field((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 0);
  *param_2 = iVar1;
  iVar1 = cpucom_strobe_info_get_field((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 5);
  param_2[1] = iVar1;
  iVar1 = cpucom_strobe_info_get_field((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 8);
  param_2[2] = iVar1;
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 2);
  return 3;
}

/* @k10d cls_1059e680_new @ 0x1042a2f2
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1059e680; returns param_1)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e680 (vtable 0x1059e680, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1059e680; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042a30c) overlaps instruction at (ram,0x1042a30a)
    */

uint32_t * cls_1059e680_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0xff,0x23);
    *param_1 = 0x1059e680/*ROM*/;
    param_1[2] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 3))));
    param_1[5] = 0;
  }
  return param_1;
}

/* @k10d cls_1059e680_delete @ 0x1042a340
 * name: verified (structural evidence: stores vtable 0x1059e680 to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e680 (vtable 0x1059e680): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e680 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e680_delete(cls_1059e680 *param_1, uint param_2)

{
  if (param_1 != (cls_1059e680 *)0x0) {
    param_1->field_0x0 = 0x1059e680/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0xc)), 2);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_globals @ 0x1042a384
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Populates fields at offsets 8, 0xc, and 0x14 of the object pointed to by param_1 using
 *   values from two global state structures.
 * summary:
 *   The function retrieves pointers to two global structures via nv_settings_subsystem_get_instance and
 *   cpucom_channel_mgr_get_instance. It copies a 4-byte value from offset 4 of the
 *   first structure to offset 8 of the target object. It then calls wait_flg_obj with the
 *   address of offset 0xc in the target object and an argument of 0, likely initializing
 *   that field. Finally, it copies a 4-byte value from offset 8 of the second structure to
 *   offset 0x14 of the target object and returns 1.
 * @end */

__attribute__((noinline, noipa)) uint32_t initialize_object_from_globals(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(param_1 + 0xc)), 0);
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x14) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d return_1_stub_1042a3c0 @ 0x1042a3c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after initialize_object_from_globals 0x1042a384)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042a3c0(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042a3c4 @ 0x1042a3c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after return_1_stub_1042a3c0 0x1042a3c0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042a3c4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_mode_command_1042a3c6 @ 0x1042a3c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_mode_command_1042a3c6(cls_1059e680 *param_1,uint32_t param_2,int param_3)

{
  struct {
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_18;
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x14)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar3 = *(int *)(iVar3 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0xc), 1);
    iVar3 = set_mode_flag_and_update_ctrl(iVar3,(int)&param_1->field_0xc,1,0);
    goto joined_r0x1042a51c;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar3 = *(int *)(iVar3 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0xc), 1);
    iVar3 = set_mode_flag_and_update_ctrl(iVar3,(int)&param_1->field_0xc,1,1);
    goto joined_r0x1042a51c;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar3 = *(int *)(iVar3 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0xc), 1);
    iVar3 = set_mode_flag_and_update_ctrl(iVar3,(int)&param_1->field_0xc,1,2);
    goto joined_r0x1042a51c;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar3 = *(int *)(iVar3 + 4);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0xc), 1);
    iVar3 = set_mode_flag_and_update_ctrl(iVar3,(int)&param_1->field_0xc,1,3);
joined_r0x1042a51c:
    if (iVar3 == 0) {
      uVar5 = 0x82;
    }
    else {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(&param_1->field_0xc), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      uVar5 = 0;
    }
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar5 = invoke_object_method_by_index((int)(param_1),(int)(uVar5),(uint32_t)(uVar4));
    break;
  case 5:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    _cfg_18.uStack_18 = 0;
    uVar5 = query_object_property((int)(param_1),(int)(uVar5),(uint *)(&_cfg_18.uStack_18));
    uVar4 = _cfg_18.uStack_18;
    goto LAB_1042a662;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar5 = set_property_on_object((int)(param_1),(int)(uVar5),(uint32_t)(iVar3 + 4));
    break;
  case 7:
    uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    _cfg_18.uStack_14 = 0;
    uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar5 = get_object_field_by_index((int)(param_1),(int)(uVar5),(uint32_t *)(&_cfg_18.uStack_14),(uint32_t)(uVar4));
    uVar4 = _cfg_18.uStack_14;
    goto LAB_1042a6dc;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = 0x1d;
    if (iVar3 != 0) {
      uVar5 = 0x1c;
    }
    uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar5 = invoke_object_method_by_index((int)(param_1),(int)(uVar5),(uint32_t)(uVar4));
    break;
  case 9:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = 0x1d;
    if (iVar3 != 0) {
      uVar5 = 0x1c;
    }
    _cfg_18.uStack_10 = 0;
    uVar5 = query_object_property((int)(param_1),(int)(uVar5),(uint *)(&_cfg_18.uStack_10));
    uVar4 = _cfg_18.uStack_10;
LAB_1042a662:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4, 0);
    break;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = 0x1d;
    if (iVar3 != 0) {
      uVar5 = 0x1c;
    }
    iVar3 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar5 = set_property_on_object((int)(param_1),(int)(uVar5),(uint32_t)(iVar3 + 4));
    break;
  case 0xb:
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar5 = 0x1d;
    if (iVar3 != 0) {
      uVar5 = 0x1c;
    }
    _cfg_18.uStack_c = 0;
    uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar5 = get_object_field_by_index((int)(param_1),(int)(uVar5),(uint32_t *)(&_cfg_18.uStack_c),(uint32_t)(uVar4));
    uVar4 = _cfg_18.uStack_c;
LAB_1042a6dc:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
    break;
  default:
    uVar5 = 0x81;
  }
  return uVar5;
}

/* @k10d invoke_object_method_by_index @ 0x1042a6fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object retrieved by index if a status check passes.
 * summary:
 *   Checks if param_2 is less than 0x1e and if cpucom_status_ctx_get_field returns 1. If
 *   so, it retrieves an object pointer via nv_settings_mgr_get_module using param_2 as an index
 *   and calls the virtual method at offset 0x24 (slot 4) with param_3 as an argument.
 *   Returns 0 on success, 0x82 if the status check fails, or 0x83 if the index is out of
 *   range.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_object_method_by_index(int param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  int *piVar3;
  
  uVar1 = 0x83;
  if (param_2 < 0x1e) {
    iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
    if (iVar2 == 1) {
      piVar3 = (int *)nv_settings_mgr_get_module(*(void **)(param_1 + 8),param_2);
      (((vtbl_entry*)(*piVar3))[4].fn)((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[4].adj,param_3);
      uVar1 = 0;
    }
    else {
      uVar1 = 0x82;
    }
  }
  return uVar1;
}

/* @k10d query_object_property @ 0x1042a74e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Checks a property of an object via a virtual call and returns a boolean result.
 * summary:
 *   If param_2 is less than 0x1e, it calls nv_settings_mgr_get_module with a pointer from
 *   param_1+8 and param_2 to obtain an object pointer. It then invokes virtual slot 3
 *   (offset 0x1c) on that object, passing the adjusted this pointer. The result is stored
 *   as a boolean (0 or 1) in *param_3. Returns 0 on success, 0x83 if param_2 is out of
 *   range.
 * @end */

__attribute__((noinline, noipa)) uint32_t query_object_property(int param_1,int param_2,uint *param_3)

{
  uint32_t uVar1;
  int *piVar2;
  int iVar3;
  
  uVar1 = 0x83;
  if (param_2 < 0x1e) {
    piVar2 = (int *)nv_settings_mgr_get_module(*(void **)(param_1 + 8),param_2);
    iVar3 = (((vtbl_entry*)(*piVar2))[3].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[3].adj);
    *param_3 = (uint)(iVar3 != 0);
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d set_property_on_object @ 0x1042a78e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Sets a property on an object retrieved from a container if a status check passes.
 * summary:
 *   Checks if param_2 is less than 0x1e and if cpucom_status_ctx_get_field returns 1. If
 *   so, it retrieves an object via nv_settings_mgr_get_module and calls a virtual method (slot 11)
 *   on it with param_3. Returns 0 on success, 0x82 if the status check fails, or 0x83 if
 *   the index is out of range.
 * @end */

__attribute__((noinline, noipa)) uint32_t set_property_on_object(int param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  int *piVar3;
  
  uVar1 = 0x83;
  if (param_2 < 0x1e) {
    iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
    if (iVar2 == 1) {
      piVar3 = (int *)nv_settings_mgr_get_module(*(void **)(param_1 + 8),param_2);
      (((vtbl_entry*)(*piVar3))[11].fn)((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[11].adj,param_3);
      uVar1 = 0;
    }
    else {
      uVar1 = 0x82;
    }
  }
  return uVar1;
}

/* @k10d get_object_field_by_index @ 0x1042a7e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Retrieves a field from an object at a given index, returning an error code if the index
 *   is out of range.
 * summary:
 *   Checks if param_2 is less than 0x1e (30). If valid, it calls nv_settings_mgr_get_module with a
 *   pointer from param_1+8 and param_2 to get an object pointer. It then performs a virtual
 *   call (slot 12) on that object with param_4, storing the result in *param_3 and
 *   returning 0. If the index is invalid, it returns 0x83.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_object_field_by_index(int param_1,int param_2,uint32_t *param_3,uint32_t param_4)

{
  int *piVar1;
  uint32_t uVar2;
  
  if (param_2 < 0x1e) {
    piVar1 = (int *)nv_settings_mgr_get_module(*(void **)(param_1 + 8),param_2);
    uVar2 = (((vtbl_entry*)(*piVar1))[12].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[12].adj,param_4);
    *param_3 = uVar2;
    uVar2 = 0;
  }
  else {
    uVar2 = 0x83;
  }
  return uVar2;
}

/* @k10d free_object_if_flag_set_1042a81c @ 0x1042a81c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1042a81c(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059e670/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059e728_new @ 0x1042a83e
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1059e728; returns param_1)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e728 (vtable 0x1059e728, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1059e728; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042a858) overlaps instruction at (ram,0x1042a856)
    */

uint32_t * cls_1059e728_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0x16,0x17);
    *param_1 = 0x1059e728/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
  }
  return param_1;
}

/* @k10d cls_1059e728_delete @ 0x1042a884
 * name: verified (structural evidence: stores vtable 0x1059e728 to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e728 (vtable 0x1059e728): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e728 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e728_delete(cls_1059e728 *param_1, uint param_2)

{
  if (param_1 != (cls_1059e728 *)0x0) {
    param_1->field_0x0 = 0x1059e728/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_three_fields_from_source_1042a8ba @ 0x1042a8ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_three_fields_from_source_1042a8ba(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 0x28);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d return_1_stub_1042a8e8 @ 0x1042a8e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after copy_three_fields_from_source_1042a8ba 0x1042a8ba)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042a8e8(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042a8ec @ 0x1042a8ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after return_1_stub_1042a8e8 0x1042a8e8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042a8ec(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_state_and_dispatch_1042a8ee @ 0x1042a8ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Checks a state value and a flag byte, then conditionally calls a helper or returns an
 *   error code.
 * summary:
 *   The function reads a byte at offset 0x859 from param_3 and calls
 *   settings_snap_set_header_b with 0. It calls cpucom_status_ctx_get_field with a value
 *   from param_1+0x10 and checks if the result is 2 or 3. If true and the flag byte is 0,
 *   it calls settings_snap_data_ptr and build_exposure_parameter_table_1042af90, then updates
 *   param_3 via settings_snap_set_header_b. It returns 0 on success, 0x83 if the flag is
 *   set, or 0x84 if the state check fails.
 * @end */

uint32_t check_state_and_dispatch_1042a8ee(cls_1059e728 *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    if (cVar1 == '\0') {
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = build_exposure_parameter_table_1042af90((int)(param_1),(uint *)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
      uVar4 = 0;
    }
    else {
      uVar4 = 0x83;
    }
  }
  else {
    uVar4 = 0x84;
  }
  return uVar4;
}

/* @k10d dispatch_mode_data_transfer @ 0x1042a958
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Selects a data transfer mode based on a status flag and copies 12 or 28 bytes from a
 *   source object to a destination buffer.
 * summary:
 *   The function reads a mode selector from param_3 and checks a status code from
 *   cpucom_status_ctx_get_field. If the status is 2 or 3, it dispatches to one of eight
 *   cases. Each case initializes a specific object, calls a helper to populate a stack
 *   buffer, and then loops to copy 12 or 28 bytes to param_3 via
 *   settings_snap_set_word. It returns 0 on success or specific error codes (0x82,
 *   0x83, 0x84) on failure or invalid mode.
 * @end */

uint32_t dispatch_mode_data_transfer(cls_1059e728 *param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  byte bVar4;
  uint uVar5;
  uint32_t uVar6;
  cls_105a6abc acStack_c4 [5];
  cls_105a6d44 acStack_b0 [5];
  cls_105a6dd4 acStack_9c [5];
  cls_105a6e1c acStack_88 [5];
  cls_105a6bdc acStack_74 [9];
  cls_105a6c24 acStack_50 [9];
  cls_105a6b94 acStack_2c [9];
  
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    switch(uVar1) {
    case 0:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_ae_info_new((CpucomAeInfo *)(acStack_c4));
      cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_c4);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_ae_info_delete((CpucomAeInfo *)(acStack_c4),2);
      uVar6 = 0;
      break;
    case 1:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)(acStack_b0));
      cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_b0);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)(acStack_b0), 2);
      uVar6 = 0;
      break;
    case 2:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_strobe_pre_ach_new((CpucomStrobePreAch *)(uintptr_t)(acStack_9c));
      cpucom_status_get_pkt_k((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_9c);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_strobe_pre_ach_delete((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), 2);
      uVar6 = 0;
      break;
    case 3:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_strobe_pre_bch_new((CpucomStrobePreBch *)(uintptr_t)(acStack_88));
      cpucom_status_get_pkt_l((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_88);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_strobe_pre_bch_delete((CpucomStrobePreBch *)(uintptr_t)(acStack_88), 2);
      uVar6 = 0;
      break;
    case 4:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
      cpucom_pkt_m_new((CpucomPktM *)(acStack_74));
      cpucom_status_get_pkt_m((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_74);
      uVar5 = 0;
      iVar3 = 7;
      do {
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_pkt_m_delete((CpucomPktM *)(acStack_74),2);
      uVar6 = 0;
      break;
    case 5:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x89((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        uVar6 = 0x82;
      }
      else {
        uVar6 = 0;
      }
      break;
    case 6:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
      cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)(acStack_50));
      cpucom_status_get_pkt_o((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_50);
      uVar5 = 0;
      iVar3 = 7;
      do {
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)(acStack_50),2);
      uVar6 = 0;
      break;
    case 7:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
      cpucom_pkt_t_new((CpucomPktT *)(acStack_2c));
      cpucom_status_get_pkt_t((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_2c);
      uVar5 = 0;
      iVar3 = 7;
      do {
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_pkt_t_delete((CpucomPktT *)(acStack_2c),2);
      uVar6 = 0;
      break;
    default:
      uVar6 = 0x83;
    }
  }
  else {
    uVar6 = 0x84;
  }
  return uVar6;
}

/* @k10d build_exposure_parameter_table_1042af90 @ 0x1042af90
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructs a 22-entry parameter array from four camera subsystem objects and a context
 *   handle.
 * summary:
 *   The function instantiates four C++ objects (cls_105a6abc, cls_105a6cfc, cls_105a6d8c,
 *   cls_105a6ef4) using a pointer from param_1. It extracts scalar values and boolean flags
 *   from these objects via virtual calls (cpucom_ae_info_get_field,
 *   cpucom_ae_info_has_field, etc.) and passes them to helper functions
 *   (validate_and_lookup_pair, dispatch_rtos_call_with_conditional_args, etc.) to compute
 *   derived values. The results are stored sequentially in the array pointed to by param_2,
 *   with specific indices (3, 5, 7, 0xf, 0x11, 0x15) hardcoded to the value 10. The
 *   function returns the constant 0x16 (22), indicating the number of entries populated.
 * @end */

__attribute__((noinline, noipa)) uint32_t build_exposure_parameter_table_1042af90(int param_1,uint *param_2)

{
  uint8_t uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint32_t uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  ushort uVar18;
  bool bVar19;
  bool bVar20;
  int *piVar21;
  uint8_t local_110 [20];
  cls_105a6abc acStack_ac [5];
  cls_105a6cfc acStack_98 [19];
  cls_105a6d8c acStack_4c [7];
  cls_105a6ef4 acStack_30 [8];
  ushort auStack_10[4];
  
  piVar21 = (int *)local_110;
  uVar8 = get_or_init_heap_block();
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_ac));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_ac);
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_98));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_98);
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_4c));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_4c);
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_30));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_30);
  uVar9 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 3);
  uVar9 = uVar9 & 0xff;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),5);
  uVar10 = uVar10 & 0xff;
  uVar11 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 0);
  if (((uVar11 & 0xff) == 0x10) || ((uVar11 & 0xff) == 0x11)) {
    *param_2 = 1;
    uVar11 = 0xb4;
  }
  else {
    auStack_10[2] = 0;
    auStack_10[3] = 0;
    uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0);
    *piVar21 = (int)&auStack_10[2];
    piVar21[1] = (int)&auStack_10[3];
    piVar21[2] = (int)acStack_30;
    validate_and_lookup_pair(uVar8,uVar11 & 0xff,uVar9,uVar10,(uint16_t *)*piVar21,(uint16_t *)piVar21[1],
                 (int *)piVar21[2]);
    *param_2 = (uint)auStack_10[2];
    uVar11 = (uint)auStack_10[3];
  }
  param_2[1] = uVar11;
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),1);
  uVar12 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x10);
  iVar13 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x12);
  uVar14 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_98), 0x29);
  iVar15 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_98), 1);
  iVar16 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_98), 8);
  iVar17 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x13);
  uVar1 = (uint8_t)iVar13;
  *(uint8_t *)((int)piVar21 + 3) = uVar1;
  *(char *)((int)piVar21 + 7) = (char)uVar14;
  *(char *)((int)piVar21 + 0xb) = (char)iVar15;
  *(short *)((int)piVar21 + 0xe) = (short)iVar16;
  *(char *)((int)piVar21 + 0x13) = (char)iVar17;
  uVar11 = dispatch_rtos_call_with_conditional_args(uVar8,uVar11 & 0xff,uVar9,uVar12 & 0xff,*(byte *)((int)piVar21 + 3),
                        *(uint8_t *)((int)piVar21 + 7),*(uint8_t *)((int)piVar21 + 0xb),
                        *(uint16_t *)((int)piVar21 + 0xe),*(byte *)((int)piVar21 + 0x13));
  param_2[2] = uVar11;
  param_2[3] = 10;
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),3);
  uVar11 = lookup_two_byte_table_entry_1045a89c(uVar8,uVar9,uVar11 & 0xff);
  param_2[4] = uVar11;
  param_2[5] = 10;
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),4);
  uVar11 = ev_map_code_to_value(uVar8,uVar11 & 0xff);
  param_2[6] = uVar11;
  param_2[7] = 10;
  auStack_10[0] = 0;
  auStack_10[1] = 0;
  *piVar21 = (int)&auStack_10[0];
  piVar21[1] = (int)&auStack_10[1];
  piVar21[2] = (int)acStack_30;
  validate_and_lookup_pair(uVar8,uVar10,uVar9,uVar10,(uint16_t *)*piVar21,(uint16_t *)piVar21[1],
               (int *)piVar21[2]);
  param_2[8] = (uint)auStack_10[0];
  param_2[9] = (uint)auStack_10[1];
  uVar10 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 0x29);
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),2);
  iVar13 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 0);
  *(char *)((int)piVar21 + 3) = (char)iVar13;
  uVar18 = lookup_two_byte_table_entry_1045a6c0(uVar8,uVar11 & 0xff,uVar10 & 0xff,uVar9,*(char *)((int)piVar21 + 3));
  param_2[10] = (uint)uVar18;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),8);
  param_2[0xb] = uVar10;
  bVar19 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),9);
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),10);
  uVar10 = 2;
  if (!bVar20) {
    uVar10 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xb);
  uVar11 = 4;
  if (!bVar20) {
    uVar11 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xc);
  uVar12 = 8;
  if (!bVar20) {
    uVar12 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xd);
  uVar2 = 0x10;
  if (!bVar20) {
    uVar2 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xe);
  uVar3 = 0x20;
  if (!bVar20) {
    uVar3 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xf);
  uVar4 = 0x40;
  if (!bVar20) {
    uVar4 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0x10);
  uVar5 = 0x80;
  if (!bVar20) {
    uVar5 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),6);
  if (bVar20) {
    uVar6 = 0x100;
  }
  else {
    uVar6 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),7);
  if (bVar20) {
    uVar7 = 0x200;
  }
  else {
    uVar7 = 0;
  }
  param_2[0xc] = bVar19 | uVar10 | uVar11 | uVar12 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x11);
  param_2[0xd] = uVar10;
  *(char *)((int)piVar21 + 3) = (char)iVar15;
  *(short *)((int)piVar21 + 6) = (short)iVar16;
  *(char *)((int)piVar21 + 0xb) = (char)iVar17;
  uVar10 = wrap_kernel_call_with_flag_override(uVar8,uVar1,uVar9,uVar14 & 0xff,*(char *)((int)piVar21 + 3),
                        *(short *)((int)piVar21 + 6),*(uint8_t *)((int)piVar21 + 0xb));
  param_2[0xe] = uVar10;
  param_2[0xf] = 10;
  cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x14);
  *(uint8_t *)((int)piVar21 + 3) = uVar1;
  uVar10 = forward_five_args_to_helper_1045a57a(uVar8,uVar10 & 0xff,uVar9,iVar17 & 0xff,(uint8_t)(uVar1));
  param_2[0x10] = uVar10;
  param_2[0x11] = 10;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x15);
  param_2[0x12] = uVar10;
  param_2[0x13] = 0;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x16);
  uVar9 = lookup_two_byte_table_entry_1045a89c(uVar8,uVar9,uVar10 & 0xff);
  param_2[0x14] = uVar9;
  param_2[0x15] = 10;
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_30), 2);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 2);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_98), 2);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_ac),2);
  return 0x16;
}

/* @k10d cls_1059e7c8_new @ 0x1042b42e
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1059e7c8; returns param_1)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e7c8 (vtable 0x1059e7c8, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1059e7c8; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042b448) overlaps instruction at (ram,0x1042b446)
    */

uint32_t * cls_1059e7c8_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0x14,0x15);
    *param_1 = 0x1059e7c8/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
  }
  return param_1;
}

/* @k10d cls_1059e7c8_delete @ 0x1042b474
 * name: verified (structural evidence: stores vtable 0x1059e7c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e7c8 (vtable 0x1059e7c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e7c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e7c8_delete(cls_1059e7c8 *param_1, uint param_2)

{
  if (param_1 != (cls_1059e7c8 *)0x0) {
    param_1->field_0x0 = 0x1059e7c8/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_three_fields_from_source_1042b4aa @ 0x1042b4aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_three_fields_from_source_1042b4aa(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 0x28);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d return_1_stub_1042b4d8 @ 0x1042b4d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after copy_three_fields_from_source_1042b4aa 0x1042b4aa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042b4d8(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042b4dc @ 0x1042b4dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after return_1_stub_1042b4d8 0x1042b4d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042b4dc(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_state_and_return_code @ 0x1042b4de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Checks a state value from a helper and returns a specific code (0x83, 0x84, or 0) based
 *   on the result and a flag.
 * summary:
 *   The function reads a byte from param_3 at offset 0x859. It calls
 *   settings_snap_set_header_b with 0, then calls cpucom_status_ctx_get_field with a
 *   value from param_1+0x10 and 1. If the result is 2 or 3, it checks the previously read
 *   byte; if it is 0, it calls settings_snap_set_header_b with 2, gets a value from
 *   settings_snap_data_ptr, passes it to read_two_values_from_object_1042b964, and returns 0.
 *   Otherwise, it returns 0x83 if the state was 2/3, or 0x84 otherwise.
 * @end */

uint32_t check_state_and_return_code(cls_1059e7c8 *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    uVar4 = 0x83;
    if (cVar1 == '\0') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      read_two_values_from_object_1042b964((int)(param_1),(int *)(uVar4));
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 0x84;
  }
  return uVar4;
}

/* @k10d dispatch_command_by_type_1042b546 @ 0x1042b546
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Dispatches a command based on a type byte, calling specific handlers and returning
 *   status codes.
 * summary:
 *   Reads a command type from param_3+0x859 and checks a state via
 *   cpucom_status_ctx_get_field. If the state is 2 or 3, it switches on the command type
 *   (0-0x11) to call one of many handler functions (cpucom_cam_cmd_0x90
 *   through cpucom_cam_cmd_0xa0) with parameters derived from param_1
 *   and param_3. Returns 0 on success, 0x82 on handler failure, 0x83 for unknown command,
 *   or 0x84 if the state check fails.
 * @end */

/* WARNING: Instruction at (ram,0x1042b648) overlaps instruction at (ram,0x1042b646)
    */

int dispatch_command_by_type_1042b546(cls_1059e7c8 *param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint uVar6;
  /* stock frame offsets 0xc..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    ushort uStack_c;
    uint8_t pad_0_[1];
    byte bStack_9;
  } frame_;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    switch(uVar1) {
    case 0:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x90((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 1:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x91((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 2:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      frame_.bStack_9 = 0;
      iVar5 = cpucom_cam_cmd_0x92((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), (int)(short)uVar4,(int)&frame_.bStack_9);
      iVar3 = 0;
      if (iVar5 == 0) {
        iVar3 = 0x82;
      }
      if (iVar3 == 0) {
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.bStack_9, 0);
      }
      break;
    case 3:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x93((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xffff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 4:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x94((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 5:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x95((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 6:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x96((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), (uint)(iVar3 != 0));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 7:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x97((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 8:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x98((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 9:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x99((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 10:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9a((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xb:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9b((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xc:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9c((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xd:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9d((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xe:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9e((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xf:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9f((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0x10:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0xa0((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xffff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0x11:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      frame_.uStack_c = 0;
      cpucom_cam_cmd_0xc3((CpucomCameraChannel *)(uintptr_t)((int *)(param_1->field_0xc)), (ushort *)(&frame_.uStack_c));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.uStack_c, 0);
      iVar3 = 0;
      break;
    default:
      iVar3 = 0x83;
    }
  }
  else {
    iVar3 = 0x84;
  }
  return iVar3;
}

/* @k10d read_two_values_from_object_1042b964 @ 0x1042b964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t read_two_values_from_object_1042b964(int param_1,int *param_2)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  get_or_init_heap_block();
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0);
  *param_2 = iVar1;
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),3);
  param_2[1] = iVar1;
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return 2;
}

/* @k10d FUN_1042b9c6 @ 0x1042b9c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after read_two_values_from_object_1042b964 0x1042b964)
 * purpose:
 *   Reached from the candidate only through 14 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_1042b9c6(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}

/* @k10d set_flag_and_call_helper_1042b9cc @ 0x1042b9cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Sets a byte at offset 4 of a struct to 0, calls a helper, then sets the same byte to 1.
 * summary:
 *   The function writes 0 to the byte at param_1+4, invokes dispatch_virtual_by_byte_match,
 *   and then writes 1 to the same location. This pattern suggests a temporary state change
 *   or a guarded operation where the flag is cleared before the helper call and restored
 *   afterward. The specific role of the flag and the helper is unknown.
 * @end */

__attribute__((noinline, noipa)) void set_flag_and_call_helper_1042b9cc(int param_1, uint32_t param_2, uint32_t param_3)
{
  *(uint8_t *)(param_1 + 4) = 0;
  dispatch_virtual_by_byte_match((int *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3);
  *(uint8_t *)(param_1 + 4) = 1;
  return;
}

/* @k10d return_0x81_stub_1042b9e6 @ 0x1042b9e6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after set_flag_and_call_helper_1042b9cc 0x1042b9cc)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x81_stub_1042b9e6(void)

{
  return 0x81;
}

/* @k10d return_0x81_stub_1042b9ea @ 0x1042b9ea
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after set_flag_and_call_helper_1042b9cc 0x1042b9cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x81_stub_1042b9ea(void)

{
  return 0x81;
}

/* @k10d pack_four_bytes_big_endian_1042b9ee @ 0x1042b9ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Packs four 8-bit values into a 32-bit big-endian word.
 * summary:
 *   The function takes four integer parameters and a byte, then combines them into a single
 *   32-bit value using bit shifts and bitwise OR. The byte is placed in the most
 *   significant byte (bits 24-31), followed by the other three parameters in descending
 *   order of significance. No memory access or external calls are made.
 * @end */

__attribute__((noinline, noipa)) uint pack_four_bytes_big_endian_1042b9ee(uint32_t param_1,uint param_2,int param_3,int param_4,byte param_5)

{
  return (uint)param_5 << 0x18 | param_4 << 0x10 | param_3 << 8 | param_2;
}

/* @k10d cls_1059e87c_new @ 0x1042ba02
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x1059e87c; returns param_1)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e87c (vtable 0x1059e87c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x1059e87c; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_1059e87c_new(uint32_t *param_1,uint8_t param_2,uint8_t param_3)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    client_handler_base_new((ClientHandlerBase *)(void *)((cls_1059e4b0 *)param_1));
    *param_1 = 0x1059e87c/*ROM*/;
    *(uint8_t *)(param_1 + 1) = 1;
    *(uint8_t *)((int)param_1 + 5) = param_2;
    *(uint8_t *)((int)param_1 + 6) = param_3;
  }
  return param_1;
}

/* @k10d cls_1059e87c_delete @ 0x1042ba48
 * name: verified (structural evidence: stores vtable 0x1059e87c to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e87c (vtable 0x1059e87c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e87c to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_1059e87c_delete(cls_1059e87c *param_1, uint param_2)

{
  if (param_1 != (cls_1059e87c *)0x0) {
    param_1->field_0x0 = 0x1059e87c/*ROM*/;
    client_handler_base_delete((ClientHandlerBase *)(void *)(&param_1->base_1059e4b0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_by_byte_match @ 0x1042ba7e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Returns the result of a virtual call selected by matching a byte at param_3+0x858
 *   against two bytes in param_1.
 * summary:
 *   Reads a signed char from param_3+0x858. If it is not -1, it compares it to the bytes at
 *   param_1+5 and param_1+6. On a match, it performs a Cfront-style virtual call using the
 *   vtable pointer at *param_1 and the this-adjustment shorts at *param_1+0x20 or
 *   *param_1+0x28. If no match or the byte is -1, it returns 0x81. No known callees are
 *   provided.
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_virtual_by_byte_match(int *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  uint32_t uVar2;
  
  cVar1 = *(char *)(param_3 + 0x858);
  uVar2 = 0x81;
  if (cVar1 != 0xff) {
    if (cVar1 == *(char *)((int)param_1 + 5)) {
      uVar2 = (((vtbl_entry*)(*param_1))[4].fn)((int)((vtbl_entry*)(*param_1))[4].adj + (int)param_1,param_2,param_3);
    }
    else if (cVar1 == *(char *)((int)param_1 + 6)) {
      uVar2 = (((vtbl_entry*)(*param_1))[5].fn)((int)((vtbl_entry*)(*param_1))[5].adj + (int)param_1,param_2,param_3);
    }
    else {
      uVar2 = 0x81;
    }
  }
  return uVar2;
}

/* @k10d cls_1059e9b4_new @ 0x1042bad6
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x1059e9b4; returns param_1)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e9b4 (vtable 0x1059e9b4, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x1059e9b4; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042baf0) overlaps instruction at (ram,0x1042baee)
    */

uint32_t * cls_1059e9b4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0x10,0x11);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 2));
    *param_1 = 0x1059e9b4/*ROM*/;
    param_1[2] = 0x1059e9ec/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
  }
  return param_1;
}

/* @k10d cls_1059e9b4_delete @ 0x1042bb52
 * name: verified (structural evidence: stores vtable 0x1059e9b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e9b4 (vtable 0x1059e9b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e9b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e9b4_delete(cls_1059e9b4 *param_1, uint param_2)

{
  if (param_1 != (cls_1059e9b4 *)0x0) {
    param_1->field_0x0 = 0x1059e9b4/*ROM*/;
    param_1->field_0x8 = 0x1059e9ec/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x2c)), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d populate_struct_from_three_sources @ 0x1042bbae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t populate_struct_from_three_sources(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 0x14);
  *(uint32_t *)(param_1 + 0x14) = *(uint32_t *)(iVar1 + 0x20);
  *(uint32_t *)(param_1 + 0x18) = *(uint32_t *)(iVar1 + 8);
  *(uint32_t *)(param_1 + 0x1c) = *(uint32_t *)(iVar1 + 0x24);
  *(uint32_t *)(param_1 + 0x20) = *(uint32_t *)(iVar1 + 0x28);
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  *(uint32_t *)(param_1 + 0x24) = *(uint32_t *)(iVar1 + 4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(param_1 + 0x2c)), 0);
  iVar1 = (int)(uintptr_t)mode_ctrl_subsys_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x28) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d return_1_stub_1042bc22 @ 0x1042bc22
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after populate_struct_from_three_sources 0x1042bbae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t return_1_stub_1042bc22(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042bc26 @ 0x1042bc26
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 108_menu_descriptor_builder (address-natural: after return_1_stub_1042bc22 0x1042bc22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042bc26(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d validate_id_and_set_flag_1042bc28 @ 0x1042bc28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

uint32_t validate_id_and_set_flag_1042bc28(int param_1,int param_2)

{
  if (param_2 != 0x1040006) {
    if (param_2 < 0x1040007) {
      if (param_2 != 0x1040003) {
        if (param_2 < 0x1040004) {
          if ((param_2 != 0x1020002) && (param_2 != 0x1040002)) {
            return 0;
          }
        }
        else if ((param_2 != 0x1040004) && (param_2 != 0x1040005)) {
          return 0;
        }
      }
    }
    else if (param_2 != 0x104000d) {
      if (param_2 < 0x104000e) {
        if ((param_2 != 0x1040008) && (param_2 != 0x104000c)) {
          return 0;
        }
      }
      else if (((param_2 != 0x104000e) && (param_2 != 0x104000f)) && (param_2 != 0x1070001)) {
        return 0;
      }
    }
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 0x1);
  return 0;
}

/* @k10d dispatch_mode_command_1042bce0 @ 0x1042bce0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1042bf3e) overlaps instruction at (ram,0x1042bf3c)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int dispatch_mode_command_1042bce0(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint8_t auStack_10 [8];
  
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), 1);
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar4 = read_two_values_from_object_1042d8a4(param_1,(void*)(uVar4));
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
    iVar3 = 0;
    break;
  case 1:
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 1) {
      uVar4 = 1;
    }
    else if (iVar3 == 2) {
      uVar4 = 2;
    }
    else if (iVar3 == 3) {
      uVar4 = 3;
    }
    else {
      uVar4 = 0;
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1);
    iVar5 = cpucom_batt_send_cmd((CpucomBattChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))),(char *)(param_1 + 8),1,uVar4);
    iVar3 = 0;
    if (iVar5 == 0) {
      iVar3 = 0x82;
    }
    if (iVar3 == 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = read_two_values_from_object_1042d8a4(param_1,(void*)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
    }
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = *(uint32_t *)(param_1 + 0x24);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_dispatch_sr_cmd((CpucomCamCtrl *)(uintptr_t)(uVar4),iVar3 != 0,0);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 5:
    iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), 2);
    if ((iVar3 == 0) && (iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((void*)(*(uint32_t *)(param_1 + 0x18))), 0), iVar3 == 2)) {
      iVar3 = **(int **)(param_1 + 0x28);
      iVar3 = (((vtbl_entry*)(iVar3))[8].fn)
                        ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar3))[8].adj);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = **(int **)(param_1 + 0x28);
        iVar3 = (((vtbl_entry*)(iVar3))[9].fn)
                          ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar3))[9].adj,param_2,
                           param_3);
      }
    }
    else {
      iVar3 = 0x82;
    }
    break;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_send_ctrl_72_77((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),1);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1);
    iVar3 = cpucom_ctrl_cmd_0x73((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (char *)(param_1 + 8));
    iVar5 = 0;
    if (iVar3 == 0) {
      iVar5 = 0x82;
    }
    if (iVar5 != 0) {
      return iVar5;
    }
    uVar4 = 1;
    goto code_r0x1042c150;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_send_ctrl_72_77((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),0);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = *(uint32_t *)(param_1 + 0x24);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_dispatch_sr_cmd((CpucomCamCtrl *)(uintptr_t)(uVar4),iVar3 != 0,1);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)((void*)(auStack_10)));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),auStack_10);
    iVar3 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)((void*)(auStack_10)), 0x14);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar3, 0);
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)((void*)(auStack_10)), 2);
    iVar3 = 0;
    break;
  case 0xc:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_send_ctrl_7c_7d((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),iVar3 != 0);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0xd:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = 2;
    if (iVar3 == 0) {
      uVar4 = 0;
    }
    iVar3 = cpucom_cam_ctrl_send_ctrl_7c_7d((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),uVar4);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0x11:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_mgr_instance();
    iVar3 = init_and_start_timer_object(*(uint32_t *)(iVar3 + 8));
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0x12:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = 3;
    if (iVar3 == 0) {
      uVar4 = 0xff;
    }
    iVar3 = cpucom_cam_cmd_0x84((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar4);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0x13:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 2);
    uVar4 = *(uint32_t *)(param_1 + 0x14);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_ctrl_cmd_0x7e((CpucomCtrlChannel *)(uintptr_t)((void*)(uVar4)), (char *)(param_1 + 8),iVar3 != 0);
    iVar5 = 0;
    if (iVar3 == 0) {
      iVar5 = 0x82;
    }
    if (iVar5 != 0) {
      return iVar5;
    }
    uVar4 = 2;
code_r0x1042c150:
    iVar3 = 0;
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), uVar4, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    break;
  default:
  case 2:
  case 3:
  case 9:
  case 0xe:
  case 0xf:
  case 0x10:
    iVar3 = 0x83;
  }
  return iVar3;
}

/* @k10d dispatch_command_by_id_1042c170 @ 0x1042c170
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */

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

