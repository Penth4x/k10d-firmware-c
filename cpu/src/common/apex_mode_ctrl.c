#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sys_param_mgr.h"
#include "nv_settings_blocks_a.h"
#include "multi_timer_ch_driver.h"
#include "rtos_event_flag.h"
#include "irq_driver_base.h"
#include "service_registry.h"
#include "gpio_pin_driver.h"
#include "console_uart.h"
#include "reload_timer_channel.h"
#include "spi_port_driver.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "apex_mode_ctrl.h"
#include "capture_seq_ops.h"
#include "camera_mode_ops_b.h"

/* @k10d cls_1059be70_new @ 0x1040f6f6
 * name: verified (structural evidence: heap_alloc(0x288) when NULL; stores vtable 0x1059be70; returns param_1)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059be70 (vtable 0x1059be70, 0x288 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x288) when NULL; stores vtable 0x1059be70; returns param_1
 * @end */

ApexModeCtrl *apex_mode_ctrl_new(ApexModeCtrl *self)
{
  int i;

  if ((self != (ApexModeCtrl *)0) ||
     (self = (ApexModeCtrl *)heap_alloc((void *)0x288), self != (ApexModeCtrl *)0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x1059be70/*ROM*/;
    self->base.irq_slot.vtable = 0x1059bfe8/*ROM*/;
    self->field_0x10 = 1U;
    self->field_0x20 = 0U;
    self->field_0x21 = 0U;
    self->field_0x22 = 0U;
    alloc_and_zero_struct_1040f68a(self->sub_24);
    self->field_0x30 = 0U;
    self->field_0x34 = 0U;
    self->field_0x38 = 0U;
    self->field_0x3c = 0U;
    self->field_0x40 = 0U;
    self->field_0x44 = 0U;
    self->field_0x48 = 0U;
    self->field_0x4c = 0U;
    self->field_0x50 = 0U;
    self->field_0x54 = 0U;
    self->field_0x58 = 0U;
    self->field_0x5c = 0U;
    self->field_0x60 = 0U;
    self->field_0x64 = 0U;
    self->field_0x68 = 0U;
    self->field_0x6c = 0U;
    self->field_0x70 = 0U;
    rtos_event_flag_new(&self->event_flag);
    self->field_0x7c = 0U;
    self->field_0x7d = 0U;
    self->field_0x7e = 0U;
    self->field_0x80 = 0U;
    self->field_0x82 = 0U;
    self->field_0x84 = 0U;
    self->field_0x86 = 0U;
    self->field_0x88 = 0U;
    self->field_0x8a = 0U;
    self->field_0x8c = 0U;
    self->field_0x8e = 0U;
    self->field_0x90 = 0U;
    self->field_0x92 = 0U;
    self->field_0x94 = 0U;
    self->field_0x96 = 0U;
    self->field_0x98 = 0U;
    self->field_0x9a = 0x17fU;
    self->field_0x9c = 0x17fU;
    self->field_0x9e = 0U;
    self->field_0x9f = 0U;
    self->field_0xa0 = 0U;
    self->field_0xa4 = 0U;
    self->field_0xa8 = 0U;
    self->field_0xaa = 0U;
    self->field_0xac = 0U;
    self->field_0xb0 = 0U;
    self->field_0xb4 = 0U;
    self->field_0xb8 = 0U;
    self->field_0xbc = 0U;
    self->field_0xbd = 0U;
    self->field_0xbe = 0U;
    self->field_0xbf = 0U;
    self->field_0xc0 = 0U;
    self->field_0xc1 = 0U;
    self->field_0xc2 = 0U;
    self->field_0xc3 = 1U;
    self->field_0xc4 = 0U;
    self->field_0xc5 = 1U;
    self->field_0xc6 = 0U;
    self->field_0xc7 = 0U;
    self->field_0xc8 = 0x30U;
    self->field_0xca = 0x3100U;
    self->field_0xcc = 8U;
    self->field_0xce = 0U;
    self->field_0x14 = 0U;
    self->field_0x17 = 0U;
    self->field_0x15 = 0U;
    self->field_0x18 = 0U;
    self->field_0x16 = 0U;
    self->field_0x19 = 0U;
    self->field_0x1a = 0U;
    self->field_0x1b = 0U;
    self->field_0x1c = 0U;
    self->field_0x1d = 0U;
    self->field_0x1e = 0U;
    self->field_0x1f = 0U;
    for (i = 0; i < 110; i++) {
      self->table_d0[i] = 0U;
    }
    self->field_0x7e = 0xc2bU;
    self->field_0x80 = 0xa3U;
    self->field_0x82 = 0x8c2U;
    self->field_0x84 = 0x9ebU;
    self->field_0x86 = 0x77cU;
    self->field_0x88 = 0xf1dU;
    self->field_0x8a = 0x906U;
    self->field_0x8c = 0x946U;
    self->field_0x90 = 0x946U;
    self->field_0x92 = 0x9c7U;
    self->field_0x98 = 0x6a5U;
    self->field_0x96 = 0x6a5U;
  }
  return self;
}

/* @k10d cls_1059be70_delete @ 0x1040f944
 * name: verified (structural evidence: stores vtable 0x1059be70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059be70 (vtable 0x1059be70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059be70 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void apex_mode_ctrl_delete(ApexModeCtrl *self, uint32_t flags)
{
  if (self != (ApexModeCtrl *)0) {
    self->base.base.vtable = 0x1059be70/*ROM*/;
    self->base.irq_slot.vtable = 0x1059bfe8/*ROM*/;
    rtos_event_flag_delete(&self->event_flag, 2U);
    free_heap_if_flagged_1040f6ae((int)(uintptr_t)self->sub_24, 2U);
    self->base.base.vtable = 0x1059bcc8/*ROM*/;
    self->base.irq_slot.vtable = 0x1059be38/*ROM*/;
    irq_source_driver_base_delete(&self->base, 0U);
    if ((flags & 1U) != 0U) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d initialize_apex_mode_state @ 0x1040f9b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Populates an APEX mode state structure with exposure mode flags and UI element
 *   references.
 * summary:
 *   The function reads a mode identifier from get_cached_high_nibble and stores it at
 *   offset 0xbe of the object. It derives several boolean flags (0xbf-0xc2) based on this
 *   identifier, specifically checking for values corresponding to P, Tv, Av, Sv, and M
 *   modes (e.g., 'p', -0x30, -0x50). It then retrieves a UI manager object via
 *   get_or_init_sram_buffer_104277bc and populates numerous pointer fields (0x30-0x6c) by
 *   calling read_table_entry_field with various indices, likely fetching references to UI
 *   widgets or display elements. Finally, it invokes a virtual method on a sub-object and
 *   initializes a field at 0x74 via wait_flg_obj.
 * @end */

uint32_t apex_mode_ctrl_init(ApexModeCtrl *param_1)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  void *pvVar4;
  uint32_t uVar5;
  
  iVar3 = get_cached_high_nibble();
  param_1->field_0xbe = (char)iVar3;
  uVar2 = 0;
  if ((iVar3 != 0xf0) && (param_1->field_0xbe != '\x10')) {
    uVar2 = 1;
  }
  param_1->field_0xbf = uVar2;
  uVar2 = 0;
  if ((param_1->field_0xbf != '\0') && (param_1->field_0xbe != '\0')) {
    uVar2 = 1;
  }
  param_1->field_0xc0 = uVar2;
  cVar1 = param_1->field_0xbe;
  uVar2 = 0;
  if (((cVar1 == 0xd0) || (cVar1 == 0xb0)) || (cVar1 == 'p')) {
    uVar2 = 1;
  }
  param_1->field_0xc1 = uVar2;
  uVar2 = 0;
  if (((param_1->field_0xc0 != '\0') && (cVar1 = param_1->field_0xbe, cVar1 != 0xe0)) &&
     ((cVar1 != '0' && ((cVar1 != ' ' && (param_1->field_0xc1 == '\0')))))) {
    uVar2 = 1;
  }
  param_1->field_0xc2 = uVar2;
  pvVar4 = (void *)service_registry_get_instance();
  uVar5 = service_registry_lookup(pvVar4,0xb5);
  param_1->field_0x30 = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x1d);
  param_1->field_0x34 = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x73);
  param_1->field_0x38 = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x7a);
  param_1->field_0x3c = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x7d);
  param_1->field_0x40 = uVar5;
  if (param_1->field_0xc0 == '\0') {
    uVar5 = service_registry_lookup(pvVar4,0x7e);
    iVar3 = 0x44;
  }
  else {
    uVar5 = service_registry_lookup(pvVar4,0x93);
    iVar3 = 100;
  }
  *(uint32_t *)((int)&param_1->base.base.service_id + iVar3) = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x31);
  param_1->field_0x48 = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x32);
  param_1->field_0x4c = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x75);
  param_1->field_0x54 = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x76);
  param_1->field_0x50 = uVar5;
  if (param_1->field_0xbf != '\0') {
    uVar5 = service_registry_lookup(pvVar4,0x1e);
    param_1->field_0x58 = uVar5;
  }
  uVar5 = service_registry_lookup(pvVar4,0x1f);
  param_1->field_0x60 = uVar5;
  uVar5 = service_registry_lookup(pvVar4,0x7c);
  param_1->field_0x68 = uVar5;
  pvVar4 = (void *)service_registry_get_instance();
  iVar3 = service_registry_lookup(pvVar4,0x8e);
  param_1->field_0x6c = iVar3;
  (((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].fn)
            (iVar3 + 8 + (int)((vtbl_entry*)(*(int *)(iVar3 + 8)))[3].adj,&param_1->base.irq_slot.vtable,0x2e);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->event_flag), 0);
  return 1;
}

/* @k10d call_two_helpers_and_return_one_1040fb82 @ 0x1040fb82
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes two unnamed helper functions with the given object pointer and returns 1.
 * summary:
 *   The function takes a single pointer argument (param_1) and passes it to
 *   release_subobject_triplets and invoke_fourteen_helpers_on_subobject in sequence. It
 *   then returns the constant value 1. As a virtual method slot 3 of cls_1059be70, it
 *   likely performs a specific operation on the object, but the exact behavior is obscured
 *   by the unnamed callees.
 * @end */

uint32_t apex_call_two_helpers_and_return_one_1040fb82(ApexModeCtrl *param_1)

{
  apex_release_subobject_triplets(param_1);
  apex_invoke_fourteen_helpers_on_subobject(param_1);
  return 1;
}

/* @k10d invoke_virtual_slot_4_on_nested_object_1040fba2 @ 0x1040fba2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_invoke_virtual_slot_4_on_nested_object_1040fba2(ApexModeCtrl *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x6c + 8);
  (((vtbl_entry*)(iVar1))[4].fn)
            (param_1->field_0x6c + 8 + (int)((vtbl_entry*)(iVar1))[4].adj,&param_1->base.irq_slot.vtable);
  return;
}

/* @k10d handle_event_0x2e @ 0x1040fbc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1040fbda) overlaps instruction at (ram,0x1040fbd8)
    */

uint32_t apex_handle_event_0x2e(ApexModeCtrl *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  if (param_2 != 0x2e) {
    return 0;
  }
  console_trace_exit_noop(0);
  if (param_1->field_0xc0 != '\0') {
    iVar4 = *(int *)(param_1->field_0x6c + 4);
    (((vtbl_entry*)(iVar4))[11].fn)(param_1->field_0x6c + (int)((vtbl_entry*)(iVar4))[11].adj);
    rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->event_flag), 0x1);
    return 0;
  }
  uVar1 = param_1->field_0x70;
  if (uVar1 == (uVar1 - ((int)uVar1 >> 0x1f) & 0xfffffffe)) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x44));
    iVar2 = param_1->field_0x70;
    if (iVar2 < 6) {
      iVar4 = param_1->field_0x6c;
      uVar3 = 0x50;
    }
    else if (iVar2 < 0xc) {
      iVar4 = param_1->field_0x6c;
      uVar3 = 0x6e;
    }
    else {
      iVar4 = param_1->field_0x6c;
      if (0x11 < iVar2) {
        (((vtbl_entry*)(*(int *)(iVar4 + 4)))[11].fn)(iVar4 + ((vtbl_entry*)(*(int *)(iVar4 + 4)))[11].adj);
        goto code_r0x1040fcca;
      }
      uVar3 = 0x8c;
    }
  }
  else {
    if (0x12 < (int)uVar1) {
      iVar4 = *(int *)(param_1->field_0x6c + 4);
      (((vtbl_entry*)(iVar4))[11].fn)(param_1->field_0x6c + (int)((vtbl_entry*)(iVar4))[11].adj);
      gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x44));
code_r0x1040fcca:
      rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->event_flag), 0x1);
      goto code_r0x1040fcd8;
    }
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x44));
    iVar4 = param_1->field_0x6c;
    uVar3 = 10;
  }
  reload_timer_channel_set_reload_us((ReloadTimerChannel *)(void *)(uintptr_t)iVar4, uVar3);
  reload_timer_channel_trigger((ReloadTimerChannel *)(void *)(uintptr_t)param_1->field_0x6c);
code_r0x1040fcd8:
  param_1->field_0x70 = param_1->field_0x70 + 1;
  return 0;
}

/* @k10d toggle_subobject_by_flag_1040fce6 @ 0x1040fce6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls one of two helper functions on the object pointer stored at offset 0x54, selected
 *   by whether param_2 is zero.
 * summary:
 *   Reads the pointer at param_1+0x54 and passes it to clear_flag_with_notify when param_2
 *   is 0, otherwise to set_flag_with_notify. The two callees are adjacent in address and
 *   unnamed, so the specific subsystem effect is unknown. This is virtual slot 5 of
 *   cls_1059be70.
 * @end */

void apex_toggle_subobject_by_flag_1040fce6(ApexModeCtrl *param_1,int param_2)

{
  if (param_2 == 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x54));
  }
  else {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x54));
  }
  return;
}

/* @k10d toggle_subobject_by_flag_1040fd08 @ 0x1040fd08
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls one of two helper functions on the object pointer stored at offset 0x50, selected
 *   by whether param_2 is zero.
 * summary:
 *   Reads the pointer at param_1+0x50 and passes it to clear_flag_with_notify when param_2
 *   is 0, otherwise to set_flag_with_notify. The two callees are adjacent in the ROM and
 *   likely represent two states or modes of the same sub-object. No camera-specific
 *   behavior is evident from the pseudocode alone.
 * @end */

void apex_toggle_subobject_by_flag_1040fd08(ApexModeCtrl *param_1,int param_2)

{
  if (param_2 == 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x50));
  }
  else {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x50));
  }
  return;
}

/* @k10d apply_mode_parameter_set @ 0x1040fd2a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Branches on a mode index (0 or 1) and writes a fixed set of parameter values to an
 *   object via helper calls.
 * summary:
 *   The function selects between two branches based on param_2. Both branches call
 *   set_two_config_values and configure_mode_parameter_table with different second
 *   arguments (2 vs 3), then invoke send_two_byte_pairs_over_ch2 seven times with specific
 *   hex IDs (0x841, 0x845, 0x85d, 0x867, 0x84b, 0x840) and values derived from object
 *   fields or constants. Finally, it calls send_nine_param_updates with values from
 *   different object offsets depending on the mode. The specific subsystem is not
 *   identified because the callee names are unknown.
 * @end */

void apex_apply_mode_parameter_set(ApexModeCtrl *param_1,int param_2)

{
  if (param_2 == 0) {
    apex_set_two_config_values((uint32_t)(param_1),(int)(0));
    apex_configure_mode_parameter_table((int)(param_1),(int)(2));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x841),(int)(0),(int)(0));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x845),(int)(0),(int)(0));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x85d),(int)(param_1->field_0x9a),(int)(param_1->field_0x9c));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x867),(int)(0x14),(int)(0x14));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x84b),(int)(0x100),(int)(0x100));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x840),(int)(param_1->field_0xca),(int)(param_1->field_0xca));
#ifdef K10D_CUSTOM_LVGL_LUA
    {
      extern void k10d_afe_lab_on_afe_apply(void *afe_ptr, int field_idx, uint16_t pga0, uint16_t pga1);
      k10d_afe_lab_on_afe_apply((void *)param_1, 0, param_1->field_0x9a, param_1->field_0x9c);
    }
#endif
    apex_send_nine_param_updates((int)(param_1),(uint)(param_1->field_0xac),(uint)(param_1->field_0xb4));
  }
  else if (param_2 == 1) {
    apex_set_two_config_values((uint32_t)(param_1),(int)(0));
    apex_configure_mode_parameter_table((int)(param_1),(int)(3));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x841),(int)(0),(int)(0));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x845),(int)(0),(int)(0));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x85d),(int)(param_1->field_0x9a),(int)(param_1->field_0x9c));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x867),(int)(0x14),(int)(0x14));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x84b),(int)(0x100),(int)(0x100));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x840),(int)(param_1->field_0xca),(int)(param_1->field_0xca));
#ifdef K10D_CUSTOM_LVGL_LUA
    {
      extern void k10d_afe_lab_on_afe_apply(void *afe_ptr, int field_idx, uint16_t pga0, uint16_t pga1);
      k10d_afe_lab_on_afe_apply((void *)param_1, 1, param_1->field_0x9a, param_1->field_0x9c);
    }
#endif
    apex_send_nine_param_updates((int)(param_1),(uint)(param_1->field_0xb0),(uint)(param_1->field_0xb8));
  }
  return;
}

/* @k10d write_object_fields_by_mode @ 0x1040fe8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes a set of field values to an object based on a mode parameter and internal state
 *   flags.
 * summary:
 *   The function calls send_two_byte_pairs_over_ch2 repeatedly to write specific values
 *   (like 0xffff or computed shifts) to offsets 0x802-0x86b within the object pointed to by
 *   param_1. It branches on param_2 (0 or 1) to determine which subset of fields to update
 *   and whether to call set_two_config_values and call_helper_with_fixed_params_1041017e.
 *   It also reads state from get_sysparam_store_instance to conditionally update fields
 *   0x861-0x86b.
 * @end */

void apex_write_object_fields_by_mode(ApexModeCtrl *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uStack_c;
  
  uStack_c = 0x80;
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0xd));
  uVar4 = 0x80;
  if (iVar2 != 0) {
    iVar2 = get_sysparam_store_instance();
    uVar4 = *(uint *)(iVar2 + 0x24);
    iVar2 = get_sysparam_store_instance();
    uStack_c = *(uint *)(iVar2 + 0x28);
  }
  if (param_2 == 0) {
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x808),(int)(0xffff),(int)(0xffff));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x809),(int)(0xffff),(int)(0xffff));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x80a),(int)(0xffff),(int)(0xffff));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x80b),(int)(0xffff),(int)(0xffff));
    if (param_1->field_0xc3 != '\0') {
      if (param_1->field_0xc7 == '\0') {
        apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x802),(int)(9),(int)(9));
      }
      else {
        apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x802),(int)(0xb),(int)(0xb));
      }
    }
    if ((param_1->field_0xbd != '\0') && ((uVar4 != 0 || (uStack_c != 0)))) {
      uVar3 = uVar4 >> 5 & 0xffff;
      iVar5 = (uVar4 & 0x1f) << 2;
      uVar4 = uStack_c >> 5 & 0xffff;
      iVar2 = (uStack_c & 0x1f) << 2;
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x861),(int)(uVar3),(int)(uVar4));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x862),(int)(uVar3),(int)(uVar4));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x863),(int)(uVar3),(int)(uVar4));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x864),(int)(uVar3),(int)(uVar4));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x868),(int)(iVar5),(int)(iVar2));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x869),(int)(iVar5),(int)(iVar2));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x86a),(int)(iVar5),(int)(iVar2));
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x86b),(int)(iVar5),(int)(iVar2));
    }
    apex_set_two_config_values((uint32_t)(param_1),(int)(1));
    apex_call_helper_with_fixed_params_1041017e((uint32_t)(param_1));
  }
  else if (param_2 == 1) {
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x808),(int)(0xffff),(int)(0xffff));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x809),(int)(0xffff),(int)(0xffff));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x80a),(int)(0xffff),(int)(0xffff));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x80b),(int)(0xffff),(int)(0xffff));
    if (param_1->field_0xc3 != '\0') {
      if (param_1->field_0xc7 == '\0') {
        apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x802),(int)(9),(int)(9));
      }
      else {
        apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x802),(int)(0xb),(int)(0xb));
      }
    }
    apex_set_two_config_values((uint32_t)(param_1),(int)(1));
  }
  return;
}

/* @k10d set_flag_with_constant_id @ 0x104100ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Sets a flag to 0 or 2 based on param_2 and passes it to a helper with a fixed ID.
 * summary:
 *   The function computes a value (0 if param_2 is 0, otherwise 2) and calls
 *   send_two_word_pair_over_ch2 with param_1, the constant 0x1428, the computed value, and
 *   1. It acts as a wrapper to set a specific state or flag identified by 0x1428.
 * @end */

void apex_set_flag_with_constant_id(ApexModeCtrl *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1428,uVar1,1);
  return;
}

/* @k10d dispatch_virtual_event_if_idle @ 0x10410106
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks two status flags and conditionally invokes two virtual methods on the object
 *   before calling a helper with fixed parameters.
 * summary:
 *   The function retrieves a pointer via get_sysparam_store_instance and checks a status
 *   byte via read_sysparam_byte. If both that status and the byte at offset 0x9f of the
 *   object are zero, it calls virtual slots 27 and 19 (derived from vtable offsets 0x11c
 *   and 0xfc) with arguments 0xf and none respectively. Finally, it unconditionally calls
 *   send_two_word_pair_over_ch2 with the object, 0x1428, 3, and 1.
 * @end */

void apex_dispatch_virtual_event_if_idle(ApexModeCtrl *param_1)

{
  uint8_t *puVar1;
  char cVar2;
  
  puVar1 = (uint8_t *)get_sysparam_store_instance();
  cVar2 = read_sysparam_byte(puVar1);
  if ((cVar2 == '\0') && (param_1->field_0x9f == '\0')) {
    (((vtbl_entry*)(param_1->base.base.vtable))[35].fn)
              ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[35].adj,0xf);
    (((vtbl_entry*)(param_1->base.base.vtable))[31].fn)
              ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[31].adj);
  }
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x1428),(uint32_t)(3),(int)(1));
  return;
}

/* @k10d call_helper_with_fixed_params_10410168 @ 0x10410168
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with the input argument and three fixed constants.
 * summary:
 *   This function is a thin wrapper that forwards param_1 to send_two_word_pair_over_ch2
 *   along with the constants 0x1428, 4, and 1. It is virtual method slot 11 of class
 *   cls_1059be70. No other operations or side effects are visible in the pseudocode.
 * @end */

void apex_call_helper_with_fixed_params_10410168(ApexModeCtrl *param_1)

{
  apex_send_two_word_pair_over_ch2((int)param_1,0x1428,4,1);
  return;
}

/* @k10d call_helper_with_fixed_params_1041017e @ 0x1041017e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with the input argument and three fixed constants.
 * summary:
 *   The function is a thin wrapper that forwards param_1 to send_two_word_pair_over_ch2
 *   along with the constants 0x1428, 0xb, and 1. It is invoked as virtual method slot 9 of
 *   class cls_1059be70. No other operations or side effects are visible in this function.
 * @end */

void apex_call_helper_with_fixed_params_1041017e(uint32_t param_1)

{
  apex_send_two_word_pair_over_ch2(param_1,0x1428,0xb,1);
  return;
}

/* @k10d reset_object_state_flags @ 0x10410194
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Resets internal state by calling four helper functions with specific flag values on the
 *   object.
 * summary:
 *   The function takes an object pointer (param_1) and invokes a sequence of four helper
 *   functions: set_two_config_values with 0, configure_mode_parameter_table with 1,
 *   set_two_config_values with 1, and send_two_byte_pairs_over_ch2 with 0x802, 0, 0. The
 *   repeated calls to set_two_config_values with different arguments suggest toggling or
 *   setting specific state bits or modes. The final call to send_two_byte_pairs_over_ch2
 *   with 0x802 likely triggers a specific event or configuration change. No camera-specific
 *   subsystem is clearly indicated by the callees or arguments.
 * @end */

void apex_reset_object_state_flags(ApexModeCtrl *param_1)

{
  apex_set_two_config_values((uint)param_1,0);
  apex_configure_mode_parameter_table((uint)param_1,1);
  apex_set_two_config_values((uint)param_1,1);
  apex_send_two_byte_pairs_over_ch2((uint)param_1,0x802,0,0);
  return;
}

/* @k10d loop_until_flag_clear @ 0x104101d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Repeats a sequence of state updates and virtual calls until a flag at offset 0xce is
 *   cleared.
 * summary:
 *   The function executes a do-while loop that sets a flag at offset 0x10, calls several
 *   helper functions with parameters derived from the object, and performs multiple virtual
 *   method calls. It continues looping as long as the byte at offset 0xce is non-zero.
 * @end */

void apex_loop_until_flag_clear(ApexModeCtrl *param_1)

{
  uint32_t uVar1;
  
  do {
#ifdef K10D_CUSTOM_LVGL_LUA
    {
      extern void k10d_afe_lab_on_afe_init(void *afe_ptr);
      k10d_afe_lab_on_afe_init((void *)param_1);
    }
#endif
    param_1->field_0x10 = 1;
    check_kernel_call_success_10459fea(0x4);
    gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x60));
    check_kernel_call_success_10459fea(0x2);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x3c));
    apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0),(uint32_t)(0),(int)(1));
    apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x1400),(int)(1));
    param_1->field_0xbc = (char)((int)(uint)(byte)param_1->field_0x1e >> 6);
    console_trace_enter_noop(0);
    param_1->field_0xbd = param_1->field_0xbc == '\x02';
    if (param_1->field_0xbd == '\0') {
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x44),(int)(0x800),(int)(0x800));
      uVar1 = 0x44;
    }
    else {
      apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x4b),(int)(1),(int)(1));
      uVar1 = 0x4b;
    }
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(uVar1),(int)(0),(int)(0));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0),(int)(0x8700),(int)(0x8700));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0),(int)(0),(int)(0));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x800),(int)(0x7f),(int)(0x7f));
    apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x800),(int)(0),(int)(0));
    apex_init_sensor_readout_params((int)(param_1));
    if (param_1->field_0xce != '\0') {
      (((vtbl_entry*)(param_1->base.base.vtable))[15].fn)
                ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[15].adj,0);
      check_kernel_call_success_10459fea(0x64);
      (((vtbl_entry*)(param_1->base.base.vtable))[15].fn)
                ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[15].adj,1);
    }
  } while (param_1->field_0xce != '\0');
  return;
}

/* @k10d invoke_virtual_slot_twelve @ 0x1041032e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions on the object then invokes virtual slot 12 with argument 1.
 * summary:
 *   The function takes an object pointer (param_1), calls
 *   invoke_fourteen_helpers_on_subobject and release_subobject_triplets with that pointer,
 *   then performs a virtual call through the vtable at offset 4 of the object. The virtual
 *   call targets slot 12 (offset 0x7c in the vtable) with a this-adjustment read from
 *   offset 0x78 and passes the integer 1 as the first argument. The two callees are
 *   unnamed, so the specific subsystem role is not determinable from the available
 *   information.
 * @end */

void apex_invoke_virtual_slot_twelve(ApexModeCtrl *param_1)

{
  apex_invoke_fourteen_helpers_on_subobject(param_1);
  apex_release_subobject_triplets(param_1);
  (((vtbl_entry*)(param_1->base.base.vtable))[15].fn)
            ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[15].adj,1);
  return;
}

/* @k10d FUN_10410360 @ 0x10410360
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 256 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_virtual_slot_twelve 0x1041032e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void apex_FUN_10410360(int param_1,uint param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  
  if (0x75814 < param_2) {
    param_2 = 0x75814;
  }
  if (0x75814 < param_3) {
    param_3 = 0x75814;
  }
  sVar1 = (short)((param_3 * 0x5ff + 0x3ac0a) / 0x75814);
  sVar2 = (short)((param_2 * 0x5ff + 0x3ac0a) / 0x75814);
  if (*(char *)(param_1 + 0xbd) == '\0') {
    *(short *)(param_1 + 0x9a) = sVar2 + *(short *)(param_1 + 0xa8);
    sVar1 = sVar1 + *(short *)(param_1 + 0xaa);
  }
  else {
    *(short *)(param_1 + 0x9a) = sVar2;
  }
  *(short *)(param_1 + 0x9c) = sVar1;
  if (0x5ff < *(ushort *)(param_1 + 0x9a)) {
    *(uint16_t *)(param_1 + 0x9a) = 0x5ff;
  }
  if (0x5ff < *(ushort *)(param_1 + 0x9c)) {
    *(uint16_t *)(param_1 + 0x9c) = 0x5ff;
  }
  return;
}

/* @k10d set_mode_config_flags @ 0x10410460
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Selects configuration values based on a mode index and a state flag, then writes them
 *   to an object.
 * summary:
 *   The function checks a byte at offset 0xbd in the object pointed to by param_1.
 *   Depending on this flag and the value of param_2 (0, 1, 2, or other), it selects
 *   specific 16-bit and 32-bit values. It writes the 16-bit value to offset 0xca. If the
 *   flag is non-zero, it calls two helper functions and potentially sets bit 9 (0x200) in
 *   the values if the second helper returns non-zero. It also sets bit 4 (0x10) in the
 *   value at 0xca if a byte at offset 0xc7 is non-zero. Finally, it calls
 *   send_two_byte_pairs_over_ch2 with the object, a constant 0x44, and the selected values.
 * @end */

void apex_set_mode_config_flags(ApexModeCtrl *param_1,int param_2)

{
  uint16_t uVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  if (param_1->field_0xbd == '\0') {
    if (param_2 == 0) {
      param_1->field_0xca = 0x6100;
      uVar5 = 0x720;
      uVar4 = 0x20;
    }
    else if (param_2 == 1) {
      param_1->field_0xca = 0x7100;
      uVar5 = 0x723;
      uVar4 = 0x23;
    }
    else if (param_2 == 2) {
      param_1->field_0xca = 0x8100;
      uVar5 = 0x727;
      uVar4 = 0x27;
    }
    else {
      param_1->field_0xca = 0x6100;
      uVar4 = 0x20;
      uVar5 = 0x720;
    }
  }
  else {
    if (param_2 == 0) {
      uVar1 = 0x3100;
      uVar5 = 0x3881;
      uVar4 = 0x81;
    }
    else if (param_2 == 1) {
      uVar1 = 0x4100;
      uVar5 = 0x3883;
      uVar4 = 0x83;
    }
    else if (param_2 == 2) {
      uVar1 = 0x5100;
      uVar5 = 0x3885;
      uVar4 = 0x85;
    }
    else {
      uVar1 = 0x3100;
      uVar4 = 0x81;
      uVar5 = 0x3881;
    }
    param_1->field_0xca = uVar1;
    uVar2 = get_sysparam_store_instance();
    iVar3 = get_sysparam_store_byte((uint8_t *)(uVar2),(uint32_t)(0xe));
    if (iVar3 != 0) {
      uVar4 = uVar4 | 0x200;
      uVar5 = uVar5 | 0x200;
    }
    if (param_1->field_0xc7 != '\0') {
      param_1->field_0xca = param_1->field_0xca | 0x10;
    }
  }
  apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x44),(int)(uVar4),(int)(uVar5));
  return;
}

/* @k10d manage_object_state_transition @ 0x1041054a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_manage_object_state_transition(ApexModeCtrl *param_1,int param_2)

{
  if (param_2 == 0) {
    if (param_1->field_0x10 != 0) {
      (((vtbl_entry*)(param_1->base.base.vtable))[15].fn)
                ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[15].adj,1);
      apex_toggle_state_machine(param_1,1);
      param_1->field_0x10 = 0;
    }
  }
  else if ((param_2 == 1) && (param_1->field_0x10 != 3)) {
    apex_toggle_state_machine(param_1,0);
    param_1->field_0x10 = 3;
  }
  return;
}

/* @k10d store_six_values_and_notify @ 0x104105ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_store_six_values_and_notify(ApexModeCtrl *param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,
                 uint16_t param_5,uint16_t param_6,uint16_t param_7)

{
  if (param_1->field_0xc5 != '\0') {
    param_1->field_0x7e = param_2;
    param_1->field_0x80 = param_3;
    param_1->field_0x82 = param_4;
    param_1->field_0x84 = param_5;
    param_1->field_0x86 = param_6;
    param_1->field_0x88 = param_7;
    apex_write_three_mmio_registers_10412506((uint32_t)param_1,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1402,param_1->field_0x86,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1403,param_1->field_0x88,1);
  }
  return;
}

/* @k10d store_and_notify_seven_values @ 0x10410616
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_store_and_notify_seven_values(ApexModeCtrl *param_1,uint32_t param_2,uint16_t param_3,uint16_t param_4,
                 uint16_t param_5,uint16_t param_6,uint16_t param_7,uint16_t param_8,
                 uint16_t param_9)

{
  if (param_1->field_0xc5 != '\0') {
    param_1->field_0x8a = (short)param_2;
    param_1->field_0x8c = param_3;
    param_1->field_0x8e = param_4;
    param_1->field_0x90 = param_5;
    param_1->field_0x92 = param_6;
    param_1->field_0x94 = param_7;
    param_1->field_0x96 = param_9;
    param_1->field_0x98 = param_8;
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1404,param_2,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1405,param_1->field_0x8c,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1406,param_1->field_0x90,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1407,param_1->field_0x92,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1408,param_1->field_0x98,1);
    apex_send_two_word_pair_over_ch2((uint32_t)param_1,0x1409,param_1->field_0x96,1);
  }
  return;
}

/* @k10d FUN_104106d0 @ 0x104106d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_104106d0(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x7e;
  if (param_2 == 0) {
    iVar1 = 0x84;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_104106dc @ 0x104106dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_104106dc(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x80;
  if (param_2 == 0) {
    iVar1 = 0x86;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_104106e8 @ 0x104106e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_104106e8(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x82;
  if (param_2 == 0) {
    iVar1 = 0x88;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_104106f4 @ 0x104106f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_104106f4(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x8a;
  if (param_2 == 0) {
    iVar1 = 0x8c;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_10410700 @ 0x10410700
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_10410700(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x90;
  if (param_2 == 0) {
    iVar1 = 0x92;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_1041070c @ 0x1041070c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_1041070c(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x98;
  if (param_2 == 0) {
    iVar1 = 0x96;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_10410718 @ 0x10410718
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 097_display_spi_state (address-natural: after store_and_notify_seven_values 0x10410616)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void apex_FUN_10410718(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  *(uint32_t *)(param_1 + 0xac) = param_2;
  *(uint32_t *)(param_1 + 0xb0) = param_3;
  *(uint32_t *)(param_1 + 0xb4) = param_4;
  *(uint32_t *)(param_1 + 0xb8) = param_5;
  return;
}

/* @k10d read_four_values_via_helper_10410730 @ 0x10410730
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_read_four_values_via_helper_10410730(ApexModeCtrl *param_1,uint16_t *param_2,uint16_t *param_3,uint16_t *param_4,
                 uint16_t *param_5,uint8_t param_6)

{
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x808,param_6);
  *param_2 = *(uint16_t *)&param_1->field_0x1e;
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x809,param_6);
  *param_3 = *(uint16_t *)&param_1->field_0x1e;
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x80a,param_6);
  *param_4 = *(uint16_t *)&param_1->field_0x1e;
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x80b,param_6);
  *param_5 = *(uint16_t *)&param_1->field_0x1e;
  return;
}

/* @k10d read_four_values_via_helper_104107e2 @ 0x104107e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_read_four_values_via_helper_104107e2(ApexModeCtrl *param_1,uint16_t *param_2,uint16_t *param_3,uint16_t *param_4,
                 uint16_t *param_5,uint8_t param_6)

{
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x845,param_6);
  *param_2 = *(uint16_t *)&param_1->field_0x1e;
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x846,param_6);
  *param_3 = *(uint16_t *)&param_1->field_0x1e;
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x847,param_6);
  *param_4 = *(uint16_t *)&param_1->field_0x1e;
  apex_write_two_byte_pair_to_ch2((uint32_t)param_1,0x848,param_6);
  *param_5 = *(uint16_t *)&param_1->field_0x1e;
  return;
}

/* @k10d FUN_10410894 @ 0x10410894
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 097_display_spi_state (address-natural: after read_four_values_via_helper_104107e2 0x104107e2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void apex_FUN_10410894(int param_1,uint8_t *param_2)

{
  *(uint8_t *)(param_1 + 0xc3) = *param_2;
  *(uint8_t *)(param_1 + 0xc4) = param_2[1];
  *(uint8_t *)(param_1 + 0xc5) = param_2[2];
  *(uint8_t *)(param_1 + 0xc6) = param_2[3];
  *(uint8_t *)(param_1 + 199) = 0;
  *(uint16_t *)(param_1 + 200) = *(uint16_t *)(param_2 + 6);
  return;
}

/* @k10d measure_and_calibrate_sensor_timing @ 0x104108c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_measure_and_calibrate_sensor_timing(ApexModeCtrl *param_1)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  uint16_t uVar4;
  uint16_t uVar5;
  uint16_t uVar6;
  uint16_t uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint8_t *puVar11;
  char cVar14;
  uint32_t uVar12;
  int iVar13;
  
  param_1->field_0x9f = 0;
  puVar11 = (uint8_t *)get_sysparam_store_instance();
  cVar14 = read_sysparam_byte(puVar11);
  if (cVar14 != '\0') {
    uVar12 = get_sysparam_store_instance();
    iVar13 = get_sysparam_store_byte((uint8_t *)(uVar12),(uint32_t)(0xf));
    if (iVar13 == 0) {
      return;
    }
  }
  apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x808),(int)(0x8000),(int)(0x8000));
  apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x49),(int)(0x100),(int)(0x100));
  param_1->field_0xce = 0;
  iVar13 = 0;
  bVar2 = false;
  bVar3 = false;
  do {
    if ((!bVar2) && (apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x808),(int)(1)), (param_1->field_0x1e & 0x80) != 0)) {
      bVar2 = true;
    }
    if ((!bVar3) && (apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x808),(int)(0)), (param_1->field_0x1e & 0x80) != 0)) {
      bVar3 = true;
    }
    check_kernel_call_success_10459fea(0x1);
    iVar13 = iVar13 + 1;
    if (0x14 < iVar13) {
      param_1->field_0xce = 1;
      break;
    }
  } while ((!bVar2) || (!bVar3));
  apex_send_two_byte_pairs_over_ch2((int)(param_1),(uint32_t)(0x49),(int)(0),(int)(0));
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0x40),(int)(1));
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0x25),(int)(1));
  apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x81),(int)(1));
  uVar4 = (uint16_t)(((uint16_t)(uint8_t)param_1->field_0x1e << 8) | (uint8_t)param_1->field_0x1f);
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0x26),(int)(1));
  apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x81),(int)(1));
  uVar5 = (uint16_t)(((uint16_t)(uint8_t)param_1->field_0x1e << 8) | (uint8_t)param_1->field_0x1f);
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0),(int)(1));
  uVar1 = CONCAT22(uVar5,uVar4);
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0x40),(int)(0));
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0x25),(int)(0));
  apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x81),(int)(0));
  uVar6 = (uint16_t)(((uint16_t)(uint8_t)param_1->field_0x1e << 8) | (uint8_t)param_1->field_0x1f);
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0x26),(int)(0));
  apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(0x81),(int)(0));
  uVar7 = (uint16_t)(((uint16_t)(uint8_t)param_1->field_0x1e << 8) | (uint8_t)param_1->field_0x1f);
  apex_send_two_word_pair_over_ch2((int)(param_1),(uint32_t)(0x80),(uint32_t)(0),(int)(0));
  uVar9 = CONCAT22(uVar7,uVar6);
  param_1->field_0xa0 = uVar1;
  param_1->field_0xa4 = uVar9;
  param_1->field_0xa8 = 100;
  param_1->field_0xaa = 100;
  uVar8 = 0;
  do {
    uVar10 = *(uint *)(uVar8 * 4 + 0x1059b5d8/*ROM*/);
    if (uVar10 < uVar9) {
      param_1->field_0xaa = (short)uVar8;
      goto joined_r0x10410b1c;
    }
    if (uVar10 < uVar1) {
      param_1->field_0xa8 = (short)uVar8;
      goto joined_r0x10410b48;
    }
    uVar8 = uVar8 + 1 & 0xffff;
  } while (uVar8 < 0x65);
  goto LAB_10410b78;
joined_r0x10410b48:
  if (100 < uVar8) goto LAB_10410b78;
  if (*(uint *)(uVar8 * 4 + 0x1059b5d8/*ROM*/) < uVar9) {
    param_1->field_0xaa = (short)uVar8;
    goto LAB_10410b78;
  }
  uVar8 = uVar8 + 1 & 0xffff;
  goto joined_r0x10410b48;
  while (uVar1 <= *(uint *)(uVar8 * 4 + 0x1059b5d8/*ROM*/)) {
joined_r0x10410b1c:
    uVar9 = uVar8 + 1;
    uVar8 = uVar9 & 0xffff;
    if (100 < uVar8) goto LAB_10410b78;
  }
  param_1->field_0xa8 = (short)uVar9;
LAB_10410b78:
  if (((((uint)param_1->field_0xa0 < 0x2fe4c5) && (0x1813aa < (uint)param_1->field_0xa0)) &&
      ((uint)param_1->field_0xa4 < 0x2fe4c5)) && (0x1813aa < (uint)param_1->field_0xa4)) {
    param_1->field_0x9f = 1;
  }
  else {
    param_1->field_0x9f = 0;
  }
  return;
}

/* @k10d FUN_10410bb0 @ 0x10410bb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after measure_and_calibrate_sensor_timing 0x104108c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void apex_FUN_10410bb0(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x9e) = param_2;
  return;
}

/* @k10d FUN_10410bb6 @ 0x10410bb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after measure_and_calibrate_sensor_timing 0x104108c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t apex_FUN_10410bb6(int param_1)

{
  return *(uint8_t *)(param_1 + 0x9f);
}

/* @k10d FUN_10410bbc @ 0x10410bbc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after measure_and_calibrate_sensor_timing 0x104108c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_FUN_10410bbc(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xa0;
  if (param_2 == 0) {
    iVar1 = 0xa4;
  }
  return *(uint32_t *)(iVar1 + param_1);
}

/* @k10d write_low_nibble_and_call_helper @ 0x10410bc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_write_low_nibble_and_call_helper(ApexModeCtrl *param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = param_2 & 0xf | 0x200;
  param_1->field_0xcc = param_2 & 0xf;
  apex_send_two_byte_pairs_over_ch2((uint)param_1,0x45,uVar1,uVar1);
  return;
}

/* @k10d FUN_10410bec @ 0x10410bec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after write_low_nibble_and_call_helper 0x10410bc8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t apex_FUN_10410bec(int param_1)

{
  return *(uint16_t *)(param_1 + 0xcc);
}

/* @k10d FUN_10410bf2 @ 0x10410bf2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after FUN_10410bec 0x10410bec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t apex_FUN_10410bf2(int param_1)

{
  return *(uint8_t *)(param_1 + 0xbc);
}

/* @k10d FUN_10410bf8 @ 0x10410bf8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after FUN_10410bec 0x10410bec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t apex_FUN_10410bf8(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc1);
}

/* @k10d FUN_10410bfe @ 0x10410bfe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after FUN_10410bf8 0x10410bf8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t apex_FUN_10410bfe(int param_1)

{
  return *(uint8_t *)(param_1 + 0xbe);
}

/* @k10d FUN_10410c04 @ 0x10410c04
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after FUN_10410bec 0x10410bec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t apex_FUN_10410c04(int param_1)

{
  return *(uint8_t *)(param_1 + 0xc6);
}

/* @k10d return_0x3a_stub_10410c0a @ 0x10410c0a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after FUN_10410bec 0x10410bec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_return_0x3a_stub_10410c0a(void)

{
  return 0x3a;
}

/* @k10d dispatch_object_state_change_10410c0e @ 0x10410c0e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Conditionally invokes a virtual method and helper functions on an object, then calls a
 *   final state-update routine.
 * summary:
 *   The function checks if param_2 is non-zero. If so, it calls release_subobject_triplets
 *   and check_kernel_call_success_10459fea, then performs a virtual call on the object
 *   pointed to by param_1 (specifically slot 15, offset 0x7c) with an argument of 1.
 *   Finally, it calls toggle_state_machine with the object and a boolean flag indicating
 *   whether param_2 was non-zero. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */

void apex_dispatch_object_state_change_10410c0e(ApexModeCtrl *param_1,int param_2)

{
  if (param_2 != 0) {
    apex_release_subobject_triplets(param_1);
    check_kernel_call_success_10459fea(0x1);
    (((vtbl_entry*)(param_1->base.base.vtable))[15].fn)
              ((uint8_t *)&param_1->base.base.service_id + ((vtbl_entry*)(param_1->base.base.vtable))[15].adj,1);
  }
  apex_toggle_state_machine(param_1,(uint)(param_2 != 0));
  return;
}

/* @k10d empty_stub_10410c56 @ 0x10410c56
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_object_state_change_10410c0e 0x10410c0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_empty_stub_10410c56(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_and_read_offset_30 @ 0x10410c58
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1, param_2, and 1, then returns the 16-bit value at
 *   param_1+0x1e.
 * summary:
 *   The function invokes write_two_byte_pair_to_ch2 with the first two arguments and a
 *   constant third argument of 1. It then reads and returns a 16-bit value from offset 0x1e
 *   (30) of the structure pointed to by param_1. The specific role of the helper and the
 *   structure field is not determinable from the provided information.
 * @end */

uint16_t apex_call_helper_and_read_offset_30(ApexModeCtrl *param_1,uint32_t param_2)

{
  uint16_t uVar1;
  
  apex_write_two_byte_pair_to_ch2((int)(param_1),(uint32_t)(param_2),(int)(1));
  uVar1 = (uint16_t)(((uint16_t)(uint8_t)param_1->field_0x1e << 8) | (uint8_t)param_1->field_0x1f);
  return uVar1;
}

/* @k10d toggle_object_subsystem_state @ 0x10410c8a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Toggles a state flag at offset 0x7d, calling paired enable/disable helpers on object
 *   pointers at offsets 0x3c, 0x40, 0x58, and 0x60.
 * summary:
 *   The function branches on param_2. If 0, it clears the flag at 0x7d and calls
 *   clear_flag_with_notify on pointers at 0x3c, 0x60, and 0x40, with
 *   check_kernel_call_success_10459fea(1) in between, and conditionally on 0x58 if flag
 *   0xbf is set. If param_2 is non-zero and the flag at 0x7d is clear, it sets the flag and
 *   calls set_flag_with_notify on pointers at 0x58 (if 0xbf is set) and 0x40. The pattern
 *   suggests enabling/disabling sub-components of the object.
 * @end */

void apex_toggle_object_subsystem_state(ApexModeCtrl *param_1,int param_2)

{
  if (param_2 == 0) {
    param_1->field_0x7d = 0;
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x3c));
    check_kernel_call_success_10459fea(0x1);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x60));
    gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x60));
    check_kernel_call_success_10459fea(0x1);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x40));
    if (param_1->field_0xbf != '\0') {
      check_kernel_call_success_10459fea(0x1);
      gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x58));
    }
  }
  else if (param_1->field_0x7d == '\0') {
    param_1->field_0x7d = 1;
    if (param_1->field_0xbf != '\0') {
      gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x58));
      check_kernel_call_success_10459fea(0x1);
    }
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x40));
  }
  return;
}

/* @k10d FUN_10410d3c @ 0x10410d3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 097_display_spi_state (address-natural: after toggle_object_subsystem_state 0x10410c8a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int apex_FUN_10410d3c(int param_1)

{
  return param_1 + 0xd0;
}

/* @k10d configure_mode_parameter_table @ 0x10410d44
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes a set of global offset variables and calls a helper to configure parameter
 *   values based on a mode parameter.
 * summary:
 *   The function calculates two base offsets based on a flag at param_1+0xc1. It then
 *   performs a one-time initialization of numerous global variables
 *   (iRam8001d000..iRam8001d094) with derived offsets. Finally, it branches on param_2 (1,
 *   2, or 3) to call send_two_byte_pairs_over_ch2 with specific IDs and value pairs, likely
 *   setting up a configuration table for a subsystem.
 * @end */

void apex_configure_mode_parameter_table(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  
  sVar2 = 6;
  if (*(char *)(param_1 + 0xc1) == '\0') {
    sVar2 = 8;
  }
  sVar1 = 8;
  if (*(char *)(param_1 + 0xc1) == '\0') {
    sVar1 = 6;
  }
  if (iRam8001d000 == 0) {
    iRam8001d000 = 1;
    sRam8001cfb4 = sVar2 + 0x14d;
  }
  if (iRam8001d004 == 0) {
    iRam8001d004 = 1;
    sRam8001cfb6 = sVar1 + 0x14d;
  }
  if (iRam8001d008 == 0) {
    iRam8001d008 = 1;
    sRam8001cfb8 = sRam8001cfb4;
  }
  if (iRam8001d00c == 0) {
    iRam8001d00c = 1;
    sRam8001cfba = sRam8001cfb4 + 0x514;
  }
  if (iRam8001d010 == 0) {
    iRam8001d010 = 1;
    sRam8001cfbc = sRam8001cfb6;
  }
  if (iRam8001d014 == 0) {
    iRam8001d014 = 1;
    sRam8001cfbe = sRam8001cfb6 + 0x514;
  }
  if (iRam8001d018 == 0) {
    iRam8001d018 = 1;
    sRam8001cfc0 = sRam8001cfb4;
  }
  if (iRam8001d01c == 0) {
    iRam8001d01c = 1;
    sRam8001cfc2 = sRam8001cfb4 + 0x200;
  }
  if (iRam8001d020 == 0) {
    iRam8001d020 = 1;
    sRam8001cfc4 = sRam8001cfb6;
  }
  if (iRam8001d024 == 0) {
    iRam8001d024 = 1;
    sRam8001cfc6 = sRam8001cfb6 + 0x200;
  }
  if (iRam8001d028 == 0) {
    iRam8001d028 = 1;
    sRam8001cfc8 = sRam8001cfb4 + 10;
  }
  if (iRam8001d02c == 0) {
    iRam8001d02c = 1;
    sRam8001cfca = sRam8001cfc8 + 2;
  }
  if (iRam8001d030 == 0) {
    iRam8001d030 = 1;
    sRam8001cfcc = sRam8001cfb6 + 10;
  }
  if (iRam8001d034 == 0) {
    iRam8001d034 = 1;
    sRam8001cfce = sRam8001cfcc + 2;
  }
  if (iRam8001d038 == 0) {
    iRam8001d038 = 1;
    sRam8001cfd0 = sRam8001cfb4;
  }
  if (iRam8001d03c == 0) {
    iRam8001d03c = 1;
    sRam8001cfd2 = sRam8001cfb4 + 0xa84;
  }
  if (iRam8001d040 == 0) {
    iRam8001d040 = 1;
    sRam8001cfd4 = sRam8001cfb6;
  }
  if (iRam8001d044 == 0) {
    iRam8001d044 = 1;
    sRam8001cfd6 = sRam8001cfb6 + 0xa84;
  }
  if (iRam8001d048 == 0) {
    iRam8001d048 = 1;
    sRam8001cfd8 = sRam8001cfb4 + 0x442;
  }
  if (iRam8001d04c == 0) {
    iRam8001d04c = 1;
    sRam8001cfda = sRam8001cfd8 + 0x200;
  }
  if (iRam8001d050 == 0) {
    iRam8001d050 = 1;
    sRam8001cfdc = sRam8001cfb6 + 0x442;
  }
  if (iRam8001d054 == 0) {
    iRam8001d054 = 1;
    sRam8001cfde = sRam8001cfdc + 0x200;
  }
  if (iRam8001d058 == 0) {
    iRam8001d058 = 1;
    sRam8001cfe0 = sRam8001cfb4 + 0xa86;
  }
  if (iRam8001d05c == 0) {
    iRam8001d05c = 1;
    sRam8001cfe2 = sRam8001cfe0 + 8;
  }
  if (iRam8001d060 == 0) {
    iRam8001d060 = 1;
    sRam8001cfe4 = sRam8001cfb6 + 0xa86;
  }
  if (iRam8001d064 == 0) {
    iRam8001d064 = 1;
    sRam8001cfe6 = sRam8001cfe4 + 8;
  }
  if (iRam8001d068 == 0) {
    iRam8001d068 = 1;
    sRam8001cfe8 = sRam8001cfb4;
  }
  if (iRam8001d06c == 0) {
    iRam8001d06c = 1;
    sRam8001cfea = sRam8001cfb4 + 0xa84;
  }
  if (iRam8001d070 == 0) {
    iRam8001d070 = 1;
    sRam8001cfec = sRam8001cfb6;
  }
  if (iRam8001d074 == 0) {
    iRam8001d074 = 1;
    sRam8001cfee = sRam8001cfb6 + 0xa84;
  }
  if (iRam8001d078 == 0) {
    iRam8001d078 = 1;
    sRam8001cff0 = sRam8001cfb4 + 0x442;
  }
  if (iRam8001d07c == 0) {
    iRam8001d07c = 1;
    sRam8001cff2 = sRam8001cff0 + 0x200;
  }
  if (iRam8001d080 == 0) {
    iRam8001d080 = 1;
    sRam8001cff4 = sRam8001cfb6 + 0x442;
  }
  if (iRam8001d084 == 0) {
    iRam8001d084 = 1;
    sRam8001cff6 = sRam8001cff4 + 0x200;
  }
  if (iRam8001d088 == 0) {
    iRam8001d088 = 1;
    sRam8001cff8 = sRam8001cfb4 + 0xa86;
  }
  if (iRam8001d08c == 0) {
    iRam8001d08c = 1;
    sRam8001cffa = sRam8001cff8 + 8;
  }
  if (iRam8001d090 == 0) {
    iRam8001d090 = 1;
    sRam8001cffc = sRam8001cfb6 + 0xa86;
  }
  if (iRam8001d094 == 0) {
    iRam8001d094 = 1;
    sRam8001cffe = sRam8001cffc + 8;
  }
  if (param_2 == 1) {
    if (*(char *)(param_1 + 0xbd) == '\0') {
      apex_send_two_byte_pairs_over_ch2(param_1,0x861,0,0);
      apex_send_two_byte_pairs_over_ch2(param_1,0x862,0,0);
      apex_send_two_byte_pairs_over_ch2(param_1,0x863,0,0);
      apex_send_two_byte_pairs_over_ch2(param_1,0x864,0,0);
    }
    apex_send_two_byte_pairs_over_ch2(param_1,0x84c,6,6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84d,10,6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84e,sRam8001cfb8,sRam8001cfbc);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84f,sRam8001cfba,sRam8001cfbe);
    apex_send_two_byte_pairs_over_ch2(param_1,0x854,6,6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x850,2,2);
    apex_send_two_byte_pairs_over_ch2(param_1,0x851,4,4);
    apex_send_two_byte_pairs_over_ch2(param_1,0x852,sRam8001cfc0,sRam8001cfc4);
    apex_send_two_byte_pairs_over_ch2(param_1,0x853,sRam8001cfc2,sRam8001cfc6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x859,2,2);
    apex_send_two_byte_pairs_over_ch2(param_1,0x855,6,6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x856,10,10);
    apex_send_two_byte_pairs_over_ch2(param_1,0x857,sRam8001cfc8,sRam8001cfcc);
    sVar2 = sRam8001cfca;
    sVar1 = sRam8001cfce;
  }
  else if (param_2 == 2) {
    apex_send_two_byte_pairs_over_ch2(param_1,0x84c,0xcc,0xcc);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84d,0x49c,0x49c);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84e,sRam8001cfd0,sRam8001cfd4);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84f,sRam8001cfd2,sRam8001cfd6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x854,10,10);
    apex_send_two_byte_pairs_over_ch2(param_1,0x850,200,200);
    apex_send_two_byte_pairs_over_ch2(param_1,0x851,0xca,0xca);
    apex_send_two_byte_pairs_over_ch2(param_1,0x852,sRam8001cfd8,sRam8001cfdc);
    apex_send_two_byte_pairs_over_ch2(param_1,0x853,sRam8001cfda,sRam8001cfde);
    apex_send_two_byte_pairs_over_ch2(param_1,0x859,5,5);
    apex_send_two_byte_pairs_over_ch2(param_1,0x855,0xcc,0xcc);
    apex_send_two_byte_pairs_over_ch2(param_1,0x856,0x49c,0x49c);
    apex_send_two_byte_pairs_over_ch2(param_1,0x857,sRam8001cfe0,sRam8001cfe4);
    sVar2 = sRam8001cfe2;
    sVar1 = sRam8001cfe6;
  }
  else {
    if (param_2 != 3) {
      return;
    }
    apex_send_two_byte_pairs_over_ch2(param_1,0x84c,0x6b,0x6b);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84d,0x43b,0x43b);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84e,sRam8001cfe8,sRam8001cfec);
    apex_send_two_byte_pairs_over_ch2(param_1,0x84f,sRam8001cfea,sRam8001cfee);
    apex_send_two_byte_pairs_over_ch2(param_1,0x854,10,10);
    apex_send_two_byte_pairs_over_ch2(param_1,0x850,0x67,0x67);
    apex_send_two_byte_pairs_over_ch2(param_1,0x851,0x69,0x69);
    apex_send_two_byte_pairs_over_ch2(param_1,0x852,sRam8001cff0,sRam8001cff4);
    apex_send_two_byte_pairs_over_ch2(param_1,0x853,sRam8001cff2,sRam8001cff6);
    apex_send_two_byte_pairs_over_ch2(param_1,0x859,5,5);
    apex_send_two_byte_pairs_over_ch2(param_1,0x855,0x6b,0x6b);
    apex_send_two_byte_pairs_over_ch2(param_1,0x856,0x43b,0x43b);
    apex_send_two_byte_pairs_over_ch2(param_1,0x857,sRam8001cff8,sRam8001cffc);
    sVar2 = sRam8001cffa;
    sVar1 = sRam8001cffe;
  }
  apex_send_two_byte_pairs_over_ch2(param_1,0x858,sVar2,sVar1);
  return;
}

/* @k10d ch2_buffer_xfer @ 0x104115ec
 * name: verified (structural evidence: emulator: device on ch2 sends 0x88 then 0xff x3; completion bit must be modelled or the capture task hangs)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Transfers a buffer over serial channel 2 (0x5c004020): writes each byte to the data
 *   port (+3) and spins on status bit 0x800 (done). Part of the capture task's device
 *   start-up.
 * summary:
 *   VERIFIED: emulator: device on ch2 sends 0x88 then 0xff x3; completion bit must be
 *   modelled or the capture task hangs
 * @end */

uint32_t apex_ch2_buffer_xfer(int param_1,void *param_2,uint32_t param_3)

{
  uint8_t uVar2;
  int iVar1;
  SpiPortDriver *pvVar3;
  uint32_t *puVar4;
  
  puVar4 = (uint32_t *)(param_1 + 0x24);
  init_three_field_struct(puVar4,param_2,param_3);
  spi_read_byte(*(SpiPortDriver **)(param_1 + 0x30));
  pvVar3 = *(SpiPortDriver **)(param_1 + 0x30);
  uVar2 = fetch_and_increment_pointer(puVar4);
  spi_write_byte(pvVar3,uVar2);
  spi_start_xfer(*(SpiPortDriver **)(param_1 + 0x30));
  iVar1 = check_buffer_length_within_limit(puVar4);
  while (iVar1 == 0) {
    iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x30));
    while (iVar1 == 0) {
      iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x30));
    }
    spi_port_driver_clear_rx_flag(*(SpiPortDriver **)(param_1 + 0x30));
    iVar1 = *(int *)(param_1 + 0x2c);
    uVar2 = spi_read_byte(*(SpiPortDriver **)(param_1 + 0x30));
    *(uint8_t *)(iVar1 + -1) = uVar2;
    pvVar3 = *(SpiPortDriver **)(param_1 + 0x30);
    uVar2 = fetch_and_increment_pointer((char *)(param_1 + 0x24));
    spi_write_byte(pvVar3,uVar2);
    spi_start_xfer(*(SpiPortDriver **)(param_1 + 0x30));
    iVar1 = check_buffer_length_within_limit((int *)(param_1 + 0x24));
  }
  iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x30));
  while (iVar1 == 0) {
    iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x30));
  }
  spi_port_driver_clear_rx_flag(*(SpiPortDriver **)(param_1 + 0x30));
  iVar1 = *(int *)(param_1 + 0x2c);
  uVar2 = spi_read_byte(*(SpiPortDriver **)(param_1 + 0x30));
  *(uint8_t *)(iVar1 + -1) = uVar2;
  init_three_field_struct(puVar4,(void *)0x0,0);
  return 1;
}

/* @k10d clear_struct_field_at_offset_0x24 @ 0x10411712
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void apex_clear_struct_field_at_offset_0x24(int param_1)

{
  init_three_field_struct((uint32_t *)(param_1 + 0x24),(void *)0x0,0);
  *(uint8_t *)(param_1 + 0x22) = 0;
  return;
}

/* @k10d toggle_state_machine @ 0x10411734
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Toggles a state flag at offset 0x7c, executing distinct initialization or teardown
 *   sequences based on the flag and a secondary condition at 0xc0.
 * summary:
 *   The function acts as a state machine controller. If param_2 is 0, it clears the state
 *   flag and calls cleanup routines (clear_flag_with_notify,
 *   check_kernel_call_success_10459fea) on pointers stored in the object. If param_2 is
 *   non-zero and the flag is clear, it sets the flag and executes a complex sequence
 *   involving virtual calls, timer-like operations (eventflag_clr_flg, twai_flg_obj), and
 *   specific helper calls (apply_range_swap_if_inverted, call_single_helper_1043ed1e) that
 *   differ based on the value at offset 0xc0. The specific subsystem is not identifiable
 *   from the available callee names.
 * @end */

/* WARNING: Instruction at (ram,0x1041174e) overlaps instruction at (ram,0x1041174c)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void apex_toggle_state_machine(void *param_1,int param_2)

{
  int iVar1;
  uint32_t *puVar2;
  
  if (param_2 == 0) {
    *(uint8_t *)((int)param_1 + 0x7c) = 0;
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x4c)));
    check_kernel_call_success_10459fea(0x5);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x48)));
    check_kernel_call_success_10459fea(0x5);
    if (*(char *)((int)param_1 + 0xc0) == '\0') {
      gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x44)));
    }
    else {
      multi_timer_ch_driver_pin_out_write_func((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 0);
      multi_timer_ch_driver_pin_out_write_data((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 0);
    }
  }
  else if (*(char *)((int)param_1 + 0x7c) == '\0') {
    *(uint8_t *)((int)param_1 + 0x7c) = 1;
    if (*(char *)((int)param_1 + 0xc0) == '\0') {
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x74)), 1);
      *(uint32_t *)((int)param_1 + 0x70) = 0;
      gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x44)));
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x6c) + 4);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)((int)param_1 + 0x6c) + (int)((vtbl_entry*)(iVar1))[8].adj,10,1,0);
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x74)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x6c) + 4);
      (((vtbl_entry*)(iVar1))[5].fn)(*(int *)((int)param_1 + 0x6c) + (int)((vtbl_entry*)(iVar1))[5].adj);
    }
    else {
      *(uint32_t *)((int)param_1 + 0x70) = 0;
      multi_timer_ch_driver_reset_regs((MultiTimerChDriver *)(*(void **)((int)param_1 + 100)));
      multi_timer_ch_driver_pin_out_write_func((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 1);
      multi_timer_ch_driver_pin_out_write_data((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 0);
      multi_timer_ch_driver_enable_output((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)));
      multi_timer_ch_driver_start_pwm((MultiTimerChDriver *)(*(void **)((int)param_1 + 100)), 0, 0x457, 0x30a);
      puVar2 = (uint32_t *)((int)param_1 + 0x74);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x6c) + 4);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)((int)param_1 + 0x6c) + (int)((vtbl_entry*)(iVar1))[8].adj,0x9c4,1,0);
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x6c) + 4);
      (((vtbl_entry*)(iVar1))[5].fn)(*(int *)((int)param_1 + 0x6c) + (int)((vtbl_entry*)(iVar1))[5].adj);
      multi_timer_ch_driver_stop_alias((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)));
      multi_timer_ch_driver_start_pwm((MultiTimerChDriver *)(*(void **)((int)param_1 + 100)), 0, 0x457, 999);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x6c) + 4);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)((int)param_1 + 0x6c) + (int)((vtbl_entry*)(iVar1))[8].adj,0x5dc,1,0);
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x6c) + 4);
      (((vtbl_entry*)(iVar1))[5].fn)(*(int *)((int)param_1 + 0x6c) + (int)((vtbl_entry*)(iVar1))[5].adj);
      multi_timer_ch_driver_stop_alias((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)));
      multi_timer_ch_driver_disable_output((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)));
      multi_timer_ch_driver_pin_out_write_func((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 0);
      multi_timer_ch_driver_pin_out_write_data((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 1);
    }
    console_trace_enter_noop(0);
    check_kernel_call_success_10459fea(0x1);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x48)));
    check_kernel_call_success_10459fea(0x3);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x4c)));
    check_kernel_call_success_10459fea(0x4);
  }
  return;
}

/* @k10d send_two_byte_pairs_over_ch2 @ 0x104119ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes one or two 16-bit values to a device over serial channel 2, storing the returned
 *   bytes into the object's state fields.
 * summary:
 *   The function takes a 16-bit value (param_2) and one or two additional 16-bit values
 *   (param_3, param_4). It writes each value as two bytes into the object at offset 0x14,
 *   calls ch2_buffer_xfer to transmit them, and stores the resulting bytes into offsets
 *   0x1c-0x1d and 0x1e-0x1f. It calls clear_flag_with_notify and set_flag_with_notify on
 *   pointers at offsets 0x34 and 0x38 before and after each transfer, likely to manage
 *   channel state or interrupts. The number of transfers depends on whether param_3 equals
 *   param_4.
 * @end */

uint32_t apex_send_two_byte_pairs_over_ch2(int param_1,uint32_t param_2,int param_3,int param_4)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  uint8_t *puVar4;
  uint8_t uVar5;
  
  uVar5 = (uint8_t)param_2;
  uVar1 = (uint8_t)((uint)param_2 >> 8);
  uVar2 = (uint8_t)((uint)param_3 >> 8);
#ifdef K10D_CUSTOM_LVGL_LUA
  {
    extern void k10d_afe_lab_on_spi_write(uint16_t reg, uint16_t v0, uint16_t v1);
    k10d_afe_lab_on_spi_write((uint16_t)param_2, (uint16_t)param_3, (uint16_t)param_4);
  }
#endif
  if (param_3 == param_4) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
    puVar4 = (uint8_t *)(param_1 + 0x14);
    *puVar4 = uVar1;
    *(uint8_t *)(param_1 + 0x15) = uVar5;
    apex_ch2_buffer_xfer(param_1,puVar4,2);
    *(uint8_t *)(param_1 + 0x1c) = *puVar4;
    *(uint8_t *)(param_1 + 0x1d) = *(uint8_t *)(param_1 + 0x15);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
    *puVar4 = uVar2;
    *(char *)(param_1 + 0x15) = (char)param_3;
    uVar3 = apex_ch2_buffer_xfer(param_1,puVar4,2);
    *(uint8_t *)(param_1 + 0x1e) = *puVar4;
    *(uint8_t *)(param_1 + 0x1f) = *(uint8_t *)(param_1 + 0x15);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
  }
  else {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    puVar4 = (uint8_t *)(param_1 + 0x14);
    *puVar4 = uVar1;
    *(uint8_t *)(param_1 + 0x15) = uVar5;
    apex_ch2_buffer_xfer(param_1,puVar4,2);
    *(uint8_t *)(param_1 + 0x1c) = *puVar4;
    *(uint8_t *)(param_1 + 0x1d) = *(uint8_t *)(param_1 + 0x15);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    *puVar4 = uVar2;
    *(char *)(param_1 + 0x15) = (char)param_3;
    apex_ch2_buffer_xfer(param_1,puVar4,2);
    *(uint8_t *)(param_1 + 0x1e) = *puVar4;
    *(uint8_t *)(param_1 + 0x1f) = *(uint8_t *)(param_1 + 0x15);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x34)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
    *puVar4 = uVar1;
    *(uint8_t *)(param_1 + 0x15) = uVar5;
    apex_ch2_buffer_xfer(param_1,puVar4,2);
    *(uint8_t *)(param_1 + 0x1c) = *puVar4;
    *(uint8_t *)(param_1 + 0x1d) = *(uint8_t *)(param_1 + 0x15);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
    *puVar4 = (char)((uint)param_4 >> 8);
    *(char *)(param_1 + 0x15) = (char)param_4;
    uVar3 = apex_ch2_buffer_xfer(param_1,puVar4,2);
    *(uint8_t *)(param_1 + 0x1e) = *puVar4;
    *(uint8_t *)(param_1 + 0x1f) = *(uint8_t *)(param_1 + 0x15);
  }
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x38)));
  return uVar3;
}

/* @k10d send_two_word_pair_over_ch2 @ 0x10411b70
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes two 16-bit values into a struct and transmits each over serial channel 2 with
 *   lock/unlock calls.
 * summary:
 *   Stores param_2 and param_3 as big-endian 16-bit values at offsets 0x14 and 0x1c of the
 *   object pointed to by param_1. Calls ch2_buffer_xfer to transmit each 2-byte field over
 *   the 0x5c004020 serial channel. Wraps each transfer with calls to clear_flag_with_notify
 *   and set_flag_with_notify on a pointer selected from the object at offset 0x34 or 0x38
 *   based on param_4, likely acquiring and releasing a lock or channel state. Returns the
 *   result of the second ch2_buffer_xfer call.
 * @end */

uint32_t apex_send_two_word_pair_over_ch2(int param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  
  if (param_4 == 0) {
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0x34;
  }
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  puVar2 = (uint8_t *)(param_1 + 0x14);
  *puVar2 = (char)((uint)param_2 >> 8);
  *(char *)(param_1 + 0x15) = (char)param_2;
  apex_ch2_buffer_xfer(param_1,puVar2,2);
  *(uint8_t *)(param_1 + 0x1c) = *puVar2;
  *(uint8_t *)(param_1 + 0x1d) = *(uint8_t *)(param_1 + 0x15);
  if (param_4 == 0) {
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0x34;
  }
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  iVar3 = 0x34;
  if (param_4 == 0) {
    iVar3 = 0x38;
  }
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  *puVar2 = (char)((uint)param_3 >> 8);
  *(char *)(param_1 + 0x15) = (char)param_3;
  uVar1 = apex_ch2_buffer_xfer(param_1,puVar2,2);
  *(uint8_t *)(param_1 + 0x1e) = *puVar2;
  *(uint8_t *)(param_1 + 0x1f) = *(uint8_t *)(param_1 + 0x15);
  if (param_4 == 0) {
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0x34;
  }
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  return uVar1;
}

/* @k10d write_two_byte_pair_to_ch2 @ 0x10411c1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t apex_write_two_byte_pair_to_ch2(int param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  byte *pbVar2;
  int iVar3;
  
  if (param_3 == 0) {
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0x34;
  }
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  pbVar2 = (byte *)(param_1 + 0x14);
  *pbVar2 = (byte)((uint)param_2 >> 8) | 0x80;
  *(char *)(param_1 + 0x15) = (char)param_2;
  apex_ch2_buffer_xfer(param_1,pbVar2,2);
  *(byte *)(param_1 + 0x1c) = *pbVar2;
  *(uint8_t *)(param_1 + 0x1d) = *(uint8_t *)(param_1 + 0x15);
  if (param_3 == 0) {
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0x34;
  }
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  iVar3 = 0x34;
  if (param_3 == 0) {
    iVar3 = 0x38;
  }
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  *pbVar2 = 0;
  *(uint8_t *)(param_1 + 0x15) = 0;
  uVar1 = apex_ch2_buffer_xfer(param_1,pbVar2,2);
  *(byte *)(param_1 + 0x1e) = *pbVar2;
  *(uint8_t *)(param_1 + 0x1f) = *(uint8_t *)(param_1 + 0x15);
  if (param_3 == 0) {
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0x34;
  }
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(iVar3 + param_1)));
  return uVar1;
}

/* @k10d init_sensor_readout_params @ 0x10411ccc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes sensor readout configuration and performs a multi-frame calibration
 *   sequence.
 * summary:
 *   The function configures a device object (param_1) by writing multiple 16-bit parameters
 *   to offsets 0x7e-0x98, likely representing sensor timing or gain settings. It then
 *   executes a loop that iterates 9 times, calling virtual methods to trigger readouts or
 *   status checks, and stores results in an array at offset 0xd8. The logic branches based
 *   on flags at 0xbd and 0xce, suggesting different modes for sensor initialization or
 *   calibration.
 * @end */

void apex_init_sensor_readout_params(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint16_t uVar4;
  uint8_t *puVar3;
  char cVar5;
  uint32_t uVar6;
  uint32_t *puVar7;
  int iVar8;
  short sVar10;
  uint uVar9;
  uint uStack_c;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),5);
  uVar2 = FUN_10435ec2();
  uVar4 = FUN_10435d02((int)uVar2);
  *(uint16_t *)(param_1 + 0x7e) = uVar4;
  uVar4 = FUN_10435d08((int)(uVar2));
  *(uint16_t *)(param_1 + 0x80) = uVar4;
  uVar4 = FUN_10435d10((int)(uVar2));
  *(uint16_t *)(param_1 + 0x82) = uVar4;
  uVar4 = FUN_10435d18((int)(uVar2));
  *(uint16_t *)(param_1 + 0x86) = uVar4;
  uVar4 = FUN_10435d20((int)(uVar2));
  *(uint16_t *)(param_1 + 0x88) = uVar4;
  uVar4 = FUN_10435d28((int)(uVar2));
  *(uint16_t *)(param_1 + 0x8a) = uVar4;
  uVar4 = FUN_10435d30((int)(uVar2));
  *(uint16_t *)(param_1 + 0x8c) = uVar4;
  uVar4 = FUN_10435d38((int)(uVar2));
  *(uint16_t *)(param_1 + 0x90) = uVar4;
  uVar4 = FUN_10435d40((int)(uVar2));
  *(uint16_t *)(param_1 + 0x92) = uVar4;
  uVar4 = FUN_10435d48((int)(uVar2));
  *(uint16_t *)(param_1 + 0x98) = uVar4;
  uVar4 = FUN_10435d50((int)(uVar2));
  *(uint16_t *)(param_1 + 0x96) = uVar4;
  apex_send_two_byte_pairs_over_ch2(param_1,0x40,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x41,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x42,0,0);
  sVar10 = 0;
  uVar2 = get_sysparam_store_instance();
  iVar1 = get_sysparam_store_byte((void*)(uVar2),0xc);
  if (iVar1 != 0) {
    iVar1 = get_sysparam_store_instance();
    sVar10 = *(short *)(iVar1 + 0x22);
  }
  if (*(char *)(param_1 + 0xbd) == '\0') {
    if (sVar10 != 1) {
      if (sVar10 == 2) {
        uStack_c = 0x727;
        uVar9 = 0x27;
      }
      else {
        uVar9 = 0x20;
        uStack_c = 0x720;
      }
    }
    else {
      uStack_c = 0x723;
      uVar9 = 0x23;
    }
  }
  else {
    if (sVar10 != 1) {
      if (sVar10 == 2) {
        uStack_c = 0x3885;
        uVar9 = 0x85;
      }
      else {
        uVar9 = 0x81;
        uStack_c = 0x3881;
      }
    }
    else {
      uStack_c = 0x3883;
      uVar9 = 0x83;
    }
    uVar2 = get_sysparam_store_instance();
    iVar1 = get_sysparam_store_byte((void*)(uVar2),0xe);
    if (iVar1 != 0) {
      uVar9 = uVar9 | 0x200;
      uStack_c = uStack_c | 0x200;
    }
  }
  apex_send_two_byte_pairs_over_ch2(param_1,0x44,uVar9,uStack_c);
  apex_send_two_word_pair_over_ch2(param_1,0x1402,*(uint16_t *)(param_1 + 0x86),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1403,*(uint16_t *)(param_1 + 0x88),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1404,*(uint16_t *)(param_1 + 0x8a),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1405,*(uint16_t *)(param_1 + 0x8c),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1406,*(uint16_t *)(param_1 + 0x90),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1407,*(uint16_t *)(param_1 + 0x92),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1408,*(uint16_t *)(param_1 + 0x98),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1409,*(uint16_t *)(param_1 + 0x96),1);
  puVar3 = (uint8_t *)get_sysparam_store_instance();
  cVar5 = read_sysparam_byte(puVar3);
  if (cVar5 == '\0') {
    (((vtbl_entry*)(*(int *)(param_1 + 4)))[35].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 4)))[35].adj + param_1,8);
  }
  else {
    iVar8 = *(int *)(param_1 + 4);
    sVar10 = *(short *)(iVar8 + 0x118);
    iVar1 = get_sysparam_store_instance();
    (((vtbl_entry*)(iVar8))[35].fn)(sVar10 + param_1,*(uint16_t *)(iVar1 + 0x34));
  }
  apex_send_two_byte_pairs_over_ch2(param_1,0,0,0);
  if ((*(char *)(param_1 + 0xbd) == '\0') || (uVar2 = 8, *(char *)(param_1 + 0xc6) == '\0')) {
    uVar2 = 0;
    uVar6 = 0x20;
  }
  else {
    uVar6 = 0x28;
  }
  apex_send_two_byte_pairs_over_ch2(param_1,0x4a,uVar2,uVar6);
  apex_send_two_byte_pairs_over_ch2(param_1,0x43,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x81a,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x800,0x8000,0x8000);
  apex_send_two_byte_pairs_over_ch2(param_1,0x801,2,2);
  apex_write_two_register_values(param_1,1);
  apex_send_two_word_pair_over_ch2(param_1,0x1400,0,1);
  apex_write_three_mmio_registers_10412506(param_1,1);
  apex_write_pattern_values_to_object(param_1);
  apex_call_helper_with_fixed_params_10412270(param_1);
  apex_set_two_config_values(param_1,0);
  apex_configure_mode_parameter_table(param_1,1);
  if (*(char *)(param_1 + 0xbd) == '\0') {
    uVar4 = 0x6100;
  }
  else {
    uVar4 = 0x3100;
  }
  *(uint16_t *)(param_1 + 0xca) = uVar4;
  if (*(char *)(param_1 + 199) != '\0') {
    *(ushort *)(param_1 + 0xca) = *(ushort *)(param_1 + 0xca) | 0x10;
  }
  apex_send_two_byte_pairs_over_ch2(param_1,0x840,*(uint16_t *)(param_1 + 0xca),*(uint16_t *)(param_1 + 0xca));
  apex_send_two_byte_pairs_over_ch2(param_1,0x849,*(uint16_t *)(param_1 + 200),*(uint16_t *)(param_1 + 200));
  apex_send_two_byte_pairs_over_ch2(param_1,0x84a,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x841,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x842,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x843,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x844,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x845,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x846,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x847,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x848,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x85e,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x85f,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x860,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x865,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x866,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x85a,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x85b,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x85c,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x867,0,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x85d,*(uint16_t *)(param_1 + 0x9a),*(uint16_t *)(param_1 + 0x9c));
  apex_send_two_byte_pairs_over_ch2(param_1,0x818,0xf,0xf);
  apex_send_two_byte_pairs_over_ch2(param_1,0x818,0x1f,0x1f);
  puVar3 = (uint8_t *)get_sysparam_store_instance();
  cVar5 = read_sysparam_byte(puVar3);
  if (cVar5 == '\0') {
    check_kernel_call_success_10459fea(0x14);
  }
  (((vtbl_entry*)(*(int *)(param_1 + 4)))[31].fn)(((vtbl_entry*)(*(int *)(param_1 + 4)))[31].adj + param_1);
  uVar2 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].adj + param_1,1);
  *(uint32_t *)(param_1 + 0xd0) = uVar2;
  uVar2 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].adj + param_1,0);
  *(uint32_t *)(param_1 + 0xd4) = uVar2;
  puVar7 = (uint32_t *)(param_1 + 0xd8);
  if (*(char *)(param_1 + 0xce) == '\0') {
    puVar3 = (uint8_t *)get_sysparam_store_instance();
    cVar5 = read_sysparam_byte(puVar3);
    if (cVar5 == '\0') {
      uVar9 = 9;
      do {
        if (*(char *)(param_1 + 0x9f) != '\0') {
          return;
        }
        (((vtbl_entry*)(*(int *)(param_1 + 4)))[35].fn)
                  (((vtbl_entry*)(*(int *)(param_1 + 4)))[35].adj + param_1,uVar9 & 0xffff);
        (((vtbl_entry*)(*(int *)(param_1 + 4)))[31].fn)
                  (((vtbl_entry*)(*(int *)(param_1 + 4)))[31].adj + param_1);
        check_kernel_call_success_10459fea(0x2);
        uVar2 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].fn)
                          (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].adj + param_1,1);
        *puVar7 = uVar2;
        uVar9 = uVar9 + 1;
        uVar2 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].fn)
                          (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].adj + param_1,0);
        puVar7[1] = uVar2;
        puVar7 = puVar7 + 2;
      } while ((int)uVar9 < 0x10);
    }
    else {
      uVar2 = get_sysparam_store_instance();
      iVar1 = get_sysparam_store_byte((void*)(uVar2),0x10);
      if (iVar1 != 0) {
        uVar9 = 9;
        do {
          if (*(char *)(param_1 + 0x9f) != '\0') {
            return;
          }
          (((vtbl_entry*)(*(int *)(param_1 + 4)))[35].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 4)))[35].adj + param_1,uVar9 & 0xffff);
          (((vtbl_entry*)(*(int *)(param_1 + 4)))[31].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 4)))[31].adj + param_1);
          check_kernel_call_success_10459fea(0x2);
          uVar2 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].fn)
                            (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].adj + param_1,1);
          *puVar7 = uVar2;
          uVar9 = uVar9 + 1;
          uVar2 = (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].fn)
                            (((vtbl_entry*)(*(int *)(param_1 + 4)))[34].adj + param_1,0);
          puVar7[1] = uVar2;
          puVar7 = puVar7 + 2;
        } while ((int)uVar9 < 0x10);
      }
    }
  }
  return;
}

/* @k10d call_helper_with_fixed_params_10412270 @ 0x10412270
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the input argument and three fixed constants.
 * summary:
 *   This function is a thin wrapper that invokes send_two_word_pair_over_ch2, passing
 *   param_1 as the first argument followed by the constants 0x1400, 1, and 1. It performs
 *   no other operations and returns immediately after the call.
 * @end */

void apex_call_helper_with_fixed_params_10412270(uint32_t param_1)

{
  apex_send_two_word_pair_over_ch2(param_1,0x1400,1,1);
  return;
}

/* @k10d write_pattern_values_to_object @ 0x10412280
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes 16-bit values from ROM tables into an object at specific indices based on a flag
 *   at offset 0xc2.
 * summary:
 *   The function checks a byte at offset 0xc2 of the object pointed to by param_1.
 *   Depending on this flag, it iterates through one of two 16-bit tables in ROM (0x1059b2b8
 *   or 0x1059ba42) and writes the values to indices starting at 0x1200 using
 *   send_two_word_pair_over_ch2. It then writes a third table (0x1059b76c) starting at
 *   index 0x1000 and writes specific constant values to indices 0x13ff, 0x1429, 0x11ff, and
 *   0. The specific subsystem (display, sensor, etc.) is not identifiable from the code
 *   alone.
 * @end */

/* WARNING: Removing unreachable block (ram,0x104122a2) */

void apex_write_pattern_values_to_object(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  
  if (*(char *)(param_1 + 0xc2) == '\0') {
    sVar3 = 0x1200;
    iVar2 = 0;
    iVar1 = 0x18c;
    do {
      iVar4 = iVar1;
      apex_send_two_word_pair_over_ch2(param_1,sVar3,*(uint16_t *)(iVar2 + 0x1059b2b8/*ROM*/),1);
      apex_send_two_word_pair_over_ch2(param_1,sVar3 + 1,*(uint16_t *)(iVar2 + 0x1059b2ba/*ROM*/),1);
      apex_send_two_word_pair_over_ch2(param_1,sVar3 + 2,*(uint16_t *)(iVar2 + 0x1059b2bc/*ROM*/),1);
      iVar2 = iVar2 + 6;
      sVar3 = sVar3 + 3;
      iVar1 = iVar4 + -3;
    } while (-1 < iVar4 + -3);
    while (iVar4 = iVar4 + -1, -1 < iVar4) {
      apex_send_two_word_pair_over_ch2(param_1,sVar3,*(uint16_t *)(iVar2 + 0x1059b2b8/*ROM*/),1);
      iVar2 = iVar2 + 2;
      sVar3 = sVar3 + 1;
    }
  }
  else {
    sVar3 = 0x1200;
    iVar2 = 0;
    iVar1 = 0x11e;
    do {
      iVar4 = iVar1;
      apex_send_two_word_pair_over_ch2(param_1,sVar3,*(uint16_t *)(iVar2 + 0x1059ba42/*ROM*/),1);
      apex_send_two_word_pair_over_ch2(param_1,sVar3 + 1,*(uint16_t *)(iVar2 + 0x1059ba44/*ROM*/),1);
      apex_send_two_word_pair_over_ch2(param_1,sVar3 + 2,*(uint16_t *)(iVar2 + 0x1059ba46/*ROM*/),1);
      iVar2 = iVar2 + 6;
      sVar3 = sVar3 + 3;
      iVar1 = iVar4 + -3;
    } while (-1 < iVar4 + -3);
    while (iVar4 = iVar4 + -1, -1 < iVar4) {
      apex_send_two_word_pair_over_ch2(param_1,sVar3,*(uint16_t *)(iVar2 + 0x1059ba42/*ROM*/),1);
      iVar2 = iVar2 + 2;
      sVar3 = sVar3 + 1;
    }
  }
  apex_send_two_word_pair_over_ch2(param_1,0x13ff,0,1);
  apex_send_two_word_pair_over_ch2(param_1,0x1429,0x1000,1);
  sVar3 = 0x1000;
  iVar2 = 0;
  iVar1 = 0x168;
  do {
    iVar4 = iVar1;
    apex_send_two_word_pair_over_ch2(param_1,sVar3,*(uint16_t *)(iVar2 + 0x1059b76c/*ROM*/),1);
    apex_send_two_word_pair_over_ch2(param_1,sVar3 + 1,*(uint16_t *)(iVar2 + 0x1059b76e/*ROM*/),1);
    apex_send_two_word_pair_over_ch2(param_1,sVar3 + 2,*(uint16_t *)(iVar2 + 0x1059b770/*ROM*/),1);
    iVar2 = iVar2 + 6;
    sVar3 = sVar3 + 3;
    iVar1 = iVar4 + -3;
  } while (-1 < iVar4 + -3);
  while (iVar4 = iVar4 + -1, -1 < iVar4) {
    apex_send_two_word_pair_over_ch2(param_1,sVar3,*(uint16_t *)(iVar2 + 0x1059b76c/*ROM*/),1);
    iVar2 = iVar2 + 2;
    sVar3 = sVar3 + 1;
  }
  apex_send_two_word_pair_over_ch2(param_1,0x11ff,0,1);
  apex_send_two_word_pair_over_ch2(param_1,0,0x200,1);
  apex_send_two_word_pair_over_ch2(param_1,0,0,1);
  apex_send_two_word_pair_over_ch2(param_1,0x1429,0,1);
  return;
}

/* @k10d write_two_register_values @ 0x104124be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes two consecutive register values (0x140d and 0x140e) via a helper, selecting
 *   values based on a flag.
 * summary:
 *   The function calls send_two_word_pair_over_ch2 twice. First, it writes to register
 *   0x140d with either 0 or 0x4924 depending on param_2. Second, it writes to register
 *   0x140e with either 0 or 0x924. The helper send_two_word_pair_over_ch2 is used for both
 *   writes, suggesting it is a generic register write or command dispatch function. The
 *   specific register addresses and values do not clearly map to a known camera subsystem
 *   without more context on send_two_word_pair_over_ch2.
 * @end */

void apex_write_two_register_values(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    apex_send_two_word_pair_over_ch2(param_1,0x140d,0,1);
    uVar1 = 0;
  }
  else {
    apex_send_two_word_pair_over_ch2(param_1,0x140d,0x4924,0x1);
    uVar1 = 0x924;
  }
  apex_send_two_word_pair_over_ch2(param_1,0x140e,uVar1,1);
  return;
}

/* @k10d write_three_mmio_registers_10412506 @ 0x10412506
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes three 16-bit values to consecutive MMIO offsets based on a mode flag.
 * summary:
 *   Selects source offsets (0x80/0x82/0x7e or 0x86/0x88/0x84) from param_1 based on
 *   param_2. Calls send_two_word_pair_over_ch2 three times with fixed destination offsets
 *   0x47, 0x48, and 0x46, passing the loaded values (with 0x1000 ORed to the third). The
 *   role of send_two_word_pair_over_ch2 and the specific hardware registers is not
 *   determinable from the provided context.
 * @end */

void apex_write_three_mmio_registers_10412506(int param_1,int param_2)

{
  uint16_t uVar1;
  uint16_t uVar2;
  ushort uVar3;
  int iVar4;
  
  if (param_2 == 0) {
    uVar1 = *(uint16_t *)(param_1 + 0x86);
    uVar2 = *(uint16_t *)(param_1 + 0x88);
    iVar4 = 0x84;
  }
  else {
    uVar1 = *(uint16_t *)(param_1 + 0x80);
    uVar2 = *(uint16_t *)(param_1 + 0x82);
    iVar4 = 0x7e;
  }
  uVar3 = *(ushort *)(iVar4 + param_1);
  apex_send_two_word_pair_over_ch2(param_1,0x47,uVar1,param_2);
  apex_send_two_word_pair_over_ch2(param_1,0x48,uVar2,param_2);
  apex_send_two_word_pair_over_ch2(param_1,0x46,uVar3 | 0x1000,param_2);
  return;
}

/* @k10d send_eight_param_updates @ 0x10412564
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a helper eight times to send consecutive parameter IDs with values read from an
 *   object.
 * summary:
 *   The function takes an object pointer in param_1 and calls send_two_word_pair_over_ch2
 *   eight times. Each call passes the object, a sequential 16-bit ID starting at 0x1402, a
 *   16-bit value read from the object at offsets 0x86 through 0x98, and a constant 1. The
 *   specific meaning of the IDs and the helper's role are unknown.
 * @end */

void apex_send_eight_param_updates(int param_1)

{
  apex_send_two_word_pair_over_ch2(param_1,0x1402,*(uint16_t *)(param_1 + 0x86),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1403,*(uint16_t *)(param_1 + 0x88),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1404,*(uint16_t *)(param_1 + 0x8a),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1405,*(uint16_t *)(param_1 + 0x8c),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1406,*(uint16_t *)(param_1 + 0x90),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1407,*(uint16_t *)(param_1 + 0x92),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1408,*(uint16_t *)(param_1 + 0x98),1);
  apex_send_two_word_pair_over_ch2(param_1,0x1409,*(uint16_t *)(param_1 + 0x96),1);
  return;
}

/* @k10d set_four_equal_values_and_one_fixed @ 0x1041260e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Clamps a 16-bit value and writes it to four consecutive IDs plus one fixed value via a
 *   helper.
 * summary:
 *   If a flag byte at offset 0xbd in the object is zero, param_2 is clamped to 0xfff and
 *   masked to 16 bits. It then calls set_two_config_values with 0, writes the (possibly
 *   clamped) value to IDs 0x845-0x848 and 0x84b (with 0x200) via
 *   send_two_byte_pairs_over_ch2, and finally calls set_two_config_values with 1. The
 *   specific subsystem is not identifiable from the available information.
 * @end */

void apex_set_four_equal_values_and_one_fixed(int param_1,uint param_2)

{
  if (*(char *)(param_1 + 0xbd) == '\0') {
    if (0xfff < param_2) {
      param_2 = 0xfff;
    }
    param_2 = param_2 & 0xffff;
  }
  apex_set_two_config_values(param_1,0);
  apex_send_two_byte_pairs_over_ch2(param_1,0x845,param_2,param_2);
  apex_send_two_byte_pairs_over_ch2(param_1,0x846,param_2,param_2);
  apex_send_two_byte_pairs_over_ch2(param_1,0x847,param_2,param_2);
  apex_send_two_byte_pairs_over_ch2(param_1,0x848,param_2,param_2);
  apex_send_two_byte_pairs_over_ch2(param_1,0x84b,0x200,0x200);
  apex_set_two_config_values(param_1,1);
  return;
}

/* @k10d set_two_config_values @ 0x1041269c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Computes two values based on a boolean flag and passes them to a configuration helper.
 * summary:
 *   The function takes an object pointer (param_1) and a flag (param_2). If the flag is
 *   zero, it sets the third argument to 0 and the fourth to 0. Otherwise, it sets the third
 *   argument to 8 and the fourth to 10. It then calls send_two_byte_pairs_over_ch2 with the
 *   object, a constant 0x818, and the two computed values. The specific meaning of 0x818
 *   and the values 8/10/0 is not determinable from the pseudocode alone.
 * @end */

void apex_set_two_config_values(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = 8;
  if (param_2 == 0) {
    uVar1 = 0;
    uVar2 = 0;
  }
  else {
    uVar2 = 10;
  }
  apex_send_two_byte_pairs_over_ch2(param_1,0x818,uVar1,uVar2);
  return;
}

/* @k10d send_nine_param_updates @ 0x104126bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Conditionally sends nine parameter updates via a helper if two object flags are non-
 *   zero.
 * summary:
 *   Checks two byte fields at offsets 0xbd and 0xc4 in the object pointed to by param_1. If
 *   both are non-zero, it calls send_two_byte_pairs_over_ch2 nine times with specific
 *   command codes (0x861-0x864, 0x868-0x86b) and derived values from param_2 and param_3.
 *   The derived values are bit-shifted and masked versions of the input parameters,
 *   suggesting they represent scaled dimensions or configuration values.
 * @end */

void apex_send_nine_param_updates(int param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  
  if ((*(char *)(param_1 + 0xbd) != '\0') && (*(char *)(param_1 + 0xc4) != '\0')) {
    uVar1 = (param_2 ^ 0xffffffff) + 1;
    uVar2 = (param_3 ^ 0xffffffff) + 1;
    apex_send_two_byte_pairs_over_ch2(param_1,0x861,uVar1 >> 5 & 0xffff,uVar2 >> 5 & 0xffff);
    apex_send_two_byte_pairs_over_ch2(param_1,0x862,0,0);
    apex_send_two_byte_pairs_over_ch2(param_1,0x863,0,0);
    apex_send_two_byte_pairs_over_ch2(param_1,0x864,0,0);
    apex_send_two_byte_pairs_over_ch2(param_1,0x868,uVar1 * 4 & 0x7c,uVar2 * 4 & 0x7c);
    apex_send_two_byte_pairs_over_ch2(param_1,0x869,0,0);
    apex_send_two_byte_pairs_over_ch2(param_1,0x86a,0,0);
    apex_send_two_byte_pairs_over_ch2(param_1,0x86b,0,0);
  }
  return;
}

/* @k10d release_subobject_triplets @ 0x10412796
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Iterates over a fixed set of sub-object pointers in a struct and calls three helper
 *   functions on each, with conditional branches based on two flag bytes.
 * summary:
 *   The function takes a struct pointer and accesses member pointers at offsets 0x34
 *   through 0x60. For most members it calls clear_flag3_with_notify, then either
 *   set_flag_with_notify or clear_flag_with_notify, then set_flag2_with_notify. Two flag
 *   bytes at offsets 0xbf and 0xc0 control which members are processed and whether an
 *   alternative set of four functions (call_helper_with_zero_and_two_1043ed7c,
 *   call_helper_if_flag_set_1043ee88, call_helper_if_offset_0x14_set,
 *   call_helper_if_flag_set_1043ee5c) is called on the member at offset 0x44. The pattern
 *   suggests a cleanup or state-transition routine for a group of related sub-objects.
 * @end */

void apex_release_subobject_triplets(void *param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x34)));
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x34)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x34)));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x38)));
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x38)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x38)));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x3c)));
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x3c)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x3c)));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x40)));
  if (*(char *)((int)param_1 + 0xbf) != '\0') {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x40)));
  }
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x40)));
  if (*(char *)((int)param_1 + 0xc0) == '\0') {
    gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x44)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x44)));
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x44)));
  }
  else {
    multi_timer_ch_driver_disable_output((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)));
    multi_timer_ch_driver_pin_out_write_func((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 1);
    multi_timer_ch_driver_pin_out_write_dir((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 1);
    multi_timer_ch_driver_pin_out_write_data((MultiTimerChDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 100)), 0);
  }
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x48)));
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x48)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x48)));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x4c)));
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x4c)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x4c)));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x54)));
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x54)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x54)));
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x50)));
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x50)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x50)));
  if (*(char *)((int)param_1 + 0xbf) != '\0') {
    gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x58)));
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x58)));
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x58)));
  }
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x60)));
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x60)));
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x60)));
  return;
}

/* @k10d invoke_fourteen_helpers_on_subobject @ 0x10412980
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls fourteen helper functions in sequence, passing the pointer stored at offset 0x30
 *   of the input object.
 * summary:
 *   The function dereferences param_1 + 0x30 to obtain a sub-object pointer and passes it
 *   as the first argument to fourteen consecutive calls (write_three_words_to_param through
 *   invoke_object_method_at_offset_0x18_1044087a). Two of the calls also pass small integer
 *   constants (0xc and 0x20) as a second argument. The callees are unnamed, so the specific
 *   subsystem or side effects cannot be determined from this code alone.
 * @end */

void apex_invoke_fourteen_helpers_on_subobject(void *param_1)

{
  spi_port_driver_reset_regs(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_pin0_set_data(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_pin2_set_data((SpiPortDriver *)(*(void **)((int)param_1 + 0x30)));
  spi_port_driver_pin0_set_periph_mode(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_pin2_set_periph_mode((SpiPortDriver *)(*(void **)((int)param_1 + 0x30)));
  spi_port_driver_pin1_set_periph_mode((SpiPortDriver *)(*(void **)((int)param_1 + 0x30)));
  spi_port_driver_configure_mode(*(SpiPortDriver **)((int)param_1 + 0x30),0xc);
  spi_port_driver_set_ctrl_bit2(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_set_bit_order(*(SpiPortDriver **)((int)param_1 + 0x30),0x20);
  spi_port_driver_enable_clock(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_enable_baud(*(SpiPortDriver **)((int)param_1 + 0x30));
  spi_port_driver_pin0_set_output((SpiPortDriver *)(*(void **)((int)param_1 + 0x30)));
  spi_port_driver_pin1_set_input((SpiPortDriver *)(*(void **)((int)param_1 + 0x30)));
  spi_port_driver_pin2_set_output((SpiPortDriver *)(*(void **)((int)param_1 + 0x30)));
  return;
}

/* @k10d return_0_stub_10412a38 @ 0x10412a38
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_fourteen_helpers_on_subobject 0x10412980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_return_0_stub_10412a38(void)

{
  return 0;
}

/* @k10d empty_stub_10412a3c @ 0x10412a3c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_fourteen_helpers_on_subobject 0x10412980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_empty_stub_10412a3c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10412a3e @ 0x10412a3e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_fourteen_helpers_on_subobject 0x10412980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_empty_stub_10412a3e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10412a40 @ 0x10412a40
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_fourteen_helpers_on_subobject 0x10412980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_empty_stub_10412a40(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10412a42 @ 0x10412a42
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_fourteen_helpers_on_subobject 0x10412980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_empty_stub_10412a42(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10412a44 @ 0x10412a44
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_fourteen_helpers_on_subobject 0x10412980)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t apex_empty_stub_10412a44(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
