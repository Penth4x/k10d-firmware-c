/*
 * CameraModeOpsD (63 camera mode/shooting helpers from 255_, VA 0x104ed518..0x104efa02)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104ed518..0x104efa02.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_mode_ops_d.h"
#include "prime_b2y_lut_driver.h"
#include "object_base.h"
#include "service_registry.h"
#include "prime_sensor_fe_driver.h"
#include "display_settings_init.h"
#include "runtime_list_ops.h"
#include "event_display_buffer.h"
#include "exif_sr_meta_ops.h"
#include "settings_mgr_288.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "rtos_semaphore.h"
#include "img_engine_400d_driver.h"
#include "ae_ev_offset_control_ops.h"
#include "rtos_event_flag.h"
#include "fat_drive_desc.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "camera_settings_mgr.h"
#include "media_root_mgr.h"
#include "cpucom_channel_mgr.h"
#include "top_lcd_subsystem.h"
#include "console_uart.h"
#include "camera_mode_ops_c.h"

/* @k10d return_constant_one_104ed518 @ 0x104ed518
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_one_104ed518(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ed51c @ 0x104ed51c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_constant_one_104ed518 0x104ed518)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104ed51c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d invoke_virtual_method_on_pair @ 0x104ed51e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object at param_1+8, passing two 16-bit values from arrays
 *   indexed by param_2.
 * summary:
 *   The function performs a single indirect call through a function pointer at 0x1044e772.
 *   It passes the object pointer located at param_1+8 as the first argument, and two 16-bit
 *   values retrieved from the arrays pointed to by param_3 and param_3[1] (both indexed by
 *   param_2) as the second and third arguments. No other side effects or memory writes are
 *   visible in the pseudocode.
 * @end */

void invoke_virtual_method_on_pair(cls_105c2c2c *param_1,int param_2,int *param_3)

{
  prime_b2y_lut_set_reg_0700
            (param_1->field_0x8,*(uint16_t *)(*param_3 + param_2 * 2),
             *(uint16_t *)(param_3[1] + param_2 * 2));
  return;
}

/* @k10d cls_105c2c74_new @ 0x104ed53e
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2c74; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2c74 (vtable 0x105c2c74, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2c74; returns param_1
 * @end */

uint32_t * cls_105c2c74_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2c74/*ROM*/;
    param_1[1] = 0x105c2ca4/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2c74_delete @ 0x104ed58e
 * name: verified (structural evidence: stores vtable 0x105c2c74 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2c74 (vtable 0x105c2c74): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2c74 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c2c74_delete(cls_105c2c74 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2c74 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2c74/*ROM*/);
    param_1->field_0x4 = 0x105c2ca4/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_result_at_offset_eight_104ed5dc @ 0x104ed5dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   The function takes an object pointer (param_1), calls get_or_init_sram_buffer_104277bc
 *   to obtain a pointer, then calls read_table_entry_field with that pointer and the
 *   constant 0xb9. The return value of read_table_entry_field is written to *(param_1 + 8).
 *   The function always returns 1. It is virtual method slot 2 of class cls_105c2c74.
 * @end */

uint32_t store_result_at_offset_eight_104ed5dc(cls_105c2c74 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xb9);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_one_stub_104ed600 @ 0x104ed600
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_one_stub_104ed600(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ed604 @ 0x104ed604
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_one_stub_104ed600 0x104ed600)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104ed604(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d write_struct_fields_to_object @ 0x104ed606
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Copies fields from a descriptor array into an object via a series of indirect setter
 *   calls.
 * summary:
 *   The function iterates through a table of offsets (param_3) and reads values from a
 *   source buffer (param_2). It calls a sequence of indirect functions at fixed addresses
 *   (0x1044dba2 through 0x1044de7c), passing the target object (derived from param_1) and
 *   the extracted data. One field is mapped from a 3-value enum (0,1,2) to (0,1,3) before
 *   being written three times. The specific subsystem is not identifiable from the code
 *   alone.
 * @end */

void write_struct_fields_to_object(cls_105c2c74 *param_1,int param_2,int *param_3)

{
  short sVar1;
  int iVar2;
  uint16_t *puVar3;
  uint16_t *puVar4;
  uint16_t *puVar5;
  uint32_t uStack_c = 0;
  
  prime_sensor_fe_set_reg_832c
            (param_1->field_0x8 + 0x10,*(uint8_t *)(param_3[1] + param_2),
             *(uint8_t *)(param_3[2] + param_2));
  iVar2 = param_2 * 2;
  prime_sensor_fe_set_reg_832e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[3] + iVar2)));
  prime_sensor_fe_set_reg_8330((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[4] + iVar2)));
  prime_sensor_fe_set_reg_8332((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[5] + iVar2)));
  sVar1 = *(short *)(*param_3 + iVar2);
  if (sVar1 == 0) {
    uStack_c = 0;
  }
  else if (sVar1 == 1) {
    uStack_c = 1;
  }
  else if (sVar1 == 2) {
    uStack_c = 3;
  }
  prime_sensor_fe_set_reg_8334((uint32_t)(param_1->field_0x8 + 0x10), (short)(uStack_c));
  prime_sensor_fe_set_reg_8334_2((uint32_t)(param_1->field_0x8 + 0x10), (short)(uStack_c));
  prime_sensor_fe_set_reg_8334_3((uint32_t)(param_1->field_0x8 + 0x10), (short)(uStack_c));
  prime_sensor_fe_set_reg_8334_4
            (param_1->field_0x8 + 0x10,*(uint8_t *)(param_3[6] + param_2),
             *(uint8_t *)(param_3[7] + param_2),*(uint16_t *)(param_3[8] + iVar2));
  prime_sensor_fe_set_reg_8336
            (param_1->field_0x8 + 0x10,*(uint16_t *)(param_3[9] + iVar2),
             *(uint16_t *)(param_3[9] + iVar2));
  prime_sensor_fe_set_reg_833a
            (param_1->field_0x8 + 0x10,*(uint16_t *)(param_3[10] + iVar2),
             *(uint16_t *)(param_3[10] + iVar2));
  prime_sensor_fe_set_reg_833e
            (param_1->field_0x8 + 0x10,*(uint16_t *)(param_3[0xb] + iVar2),
             *(uint16_t *)(param_3[0xb] + iVar2));
  iVar2 = param_2 * 4;
  puVar5 = *(uint16_t **)(param_3[0xc] + iVar2);
  puVar4 = *(uint16_t **)(param_3[0xd] + iVar2);
  puVar3 = *(uint16_t **)(iVar2 + param_3[0xe]);
  prime_sensor_fe_set_reg_8342((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*puVar5), (ushort)(puVar5[1]), (ushort)(puVar5[2]));
  prime_sensor_fe_set_reg_8348((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*puVar4), (ushort)(puVar4[1]), (ushort)(puVar4[2]));
  prime_sensor_fe_set_reg_834e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*puVar3), (ushort)(puVar3[1]), (ushort)(puVar3[2]));
  return;
}

/* @k10d cls_105c2cdc_new @ 0x104ed78e
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105c2cdc; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2cdc (vtable 0x105c2cdc, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105c2cdc; returns param_1
 * @end */

uint32_t * cls_105c2cdc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105c2cdc/*ROM*/;
    param_1[1] = 0x105c2d0c/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2cdc_delete @ 0x104ed7de
 * name: verified (structural evidence: stores vtable 0x105c2cdc to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2cdc (vtable 0x105c2cdc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2cdc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c2cdc_delete(cls_105c2cdc *param_1,uint param_2)

{
  if (param_1 != (cls_105c2cdc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2cdc/*ROM*/);
    param_1->field_0x4 = 0x105c2d0c/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_result_at_offset_eight_104ed82c @ 0x104ed82c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second helper's return value at offset 8 of the
 *   object.
 * summary:
 *   Retrieves a pointer via get_or_init_sram_buffer_104277bc, passes it with constant 0xba
 *   to read_table_entry_field, and writes the resulting value to *(param_1 + 8). Returns 1
 *   unconditionally. The specific roles of the callees are unknown, so the operation is
 *   described mechanically as storing a computed value into the object's second word.
 * @end */

uint32_t store_result_at_offset_eight_104ed82c(cls_105c2cdc *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d return_one_stub_104ed850 @ 0x104ed850
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_one_stub_104ed850(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104ed854 @ 0x104ed854
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_one_stub_104ed850 0x104ed850)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104ed854(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d read_two_values_via_handle @ 0x104ed856
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads two values from an object handle, stores them via helper calls, and resets
 *   associated state fields.
 * summary:
 *   The function takes a handle at param_1+8 and performs a sequence of operations: it
 *   enables a flag, reads a value, stores it via a helper at 0x1053076c, reads a byte from
 *   a buffer pointed to by param_3, writes it back to the handle, disables the flag, and
 *   sets three fields to 0xfff. It then reads a second value and stores it via a helper at
 *   0x1053072c. The specific subsystem is not identifiable from the pseudocode alone.
 * @end */

void read_two_values_via_handle(cls_105c2cdc *param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  
  prime_b2y_lut_set_reg_0a00((uint32_t)(param_1->field_0x8), (int)(1));
  uVar1 = (uint32_t)prime_b2y_lut_set_reg_b000((uint32_t)(param_1->field_0x8));
  FUN_1053076c((int)(param_3), (uint32_t)(param_2), (int)(uVar1));
  prime_b2y_lut_set_reg_0a00_2((uint32_t)(param_1->field_0x8), (int)(*(uint8_t *)(*(int *)(param_3 + 4) + param_2)));
  prime_b2y_lut_set_reg_0a00_3((uint32_t)(param_1->field_0x8), (ushort)(0));
  prime_b2y_lut_set_reg_0a02((uint32_t)(param_1->field_0x8), (ushort)(0xfff));
  prime_b2y_lut_set_reg_0a04((uint32_t)(param_1->field_0x8), (ushort)(0xfff));
  prime_b2y_lut_set_reg_0a06((uint32_t)(param_1->field_0x8), (ushort)(0xfff));
  uVar1 = (uint32_t)prime_b2y_lut_set_reg_c000((uint32_t)(param_1->field_0x8));
  FUN_1053072c((int)(param_3), (int)(param_2), (int)(uVar1));
  return;
}

/* @k10d free_object_if_flag_set_104ed8f8 @ 0x104ed8f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a fixed pointer into an object field and frees the object if a flag bit is set.
 * summary:
 *   Takes an object pointer and a flags word. If the pointer is non-NULL, it stores the
 *   constant 0x105c2cbc at offset 0x14 of the object. If bit 0 of the flags word is set, it
 *   calls heap_free on the object. This matches the C++ operator delete idiom where the
 *   flag indicates the object was heap-allocated.
 * @end */

void free_object_if_flag_set_104ed8f8(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x14) = 0x105c2cbc/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_104ed91a @ 0x104ed91a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104ed91a(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x24) = 0x105c2ccc/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105f91c0_delete_2 @ 0x104ed93c
 * name: verified (structural evidence: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f91c0 (vtable 0x105f91c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105f91c0_delete_2(int param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != 0) {
    *(void **)(param_1 + 0x208) = &DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(param_1 + 8,0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d alloc_or_zero_four_words @ 0x104ed9a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Uses param_1 if non-null, otherwise heap-allocates 0x10 bytes, then zeroes the first
 *   four words.
 * summary:
 *   Takes a pointer in r4; if it is NULL it calls heap_alloc(0x16) (0x10 bytes) and uses
 *   the result. In either case it writes 0 to the first four 32-bit words of the buffer.
 *   The allocated pointer is not returned, so the caller must already hold the pointer or
 *   the allocation is discarded when param_1 was NULL.
 * @end */

__attribute__((noinline, noipa)) void alloc_or_zero_four_words(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ed9d0 @ 0x104ed9d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104ed9d0(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_16_bytes_104ed9e8 @ 0x104ed9e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_16_bytes_104ed9e8(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104eda10 @ 0x104eda10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104eda10(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c2d24_new @ 0x104eda28
 * name: verified (structural evidence: heap_alloc(0x3130) when NULL; stores vtable 0x105c2d24; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2d24 (vtable 0x105c2d24, 0x3130 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3130) when NULL; stores vtable 0x105c2d24; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105c2d24_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x3130), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105c2d24/*ROM*/;
    initialize_seven_subobject_container(param_1 + 1);
    param_1[0xc48] = 0x105f9304/*ROM*/;
    *(uint8_t *)(param_1 + 0xc49) = 0;
    cls_105fa760_new((cls_105fa760 *)(param_1 + 0xc4a));
    alloc_if_null((void *)(param_1 + 0xc4b));
  }
  return param_1;
}

/* @k10d cls_105c2d24_delete @ 0x104eda9a
 * name: verified (structural evidence: stores vtable 0x105c2d24 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2d24 (vtable 0x105c2d24): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2d24 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Instruction at (ram,0x104edab0) overlaps instruction at (ram,0x104edaae)
    */

__attribute__((noinline, noipa)) void cls_105c2d24_delete(cls_105c2d24 *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_38[2];
  
  puVar1 = (uint32_t *)auStack_38;
  if (param_1 != (cls_105c2d24 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2d24/*ROM*/);
    free_heap_if_flagged_1052e424(&param_1[3].field_0x7f8,2);
    cls_105fa760_delete(&param_1[3].field_0x7f4,2);
    *(uint32_t *)&param_1[3].field_0x7ec = 0x105f9304/*ROM*/;
    *(uint32_t *)&param_1[3].field_0x7ec = 0x105d9168/*ROM*/;
    param_1->field_0x4 = 0x105f9a44/*ROM*/;
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x1058),0x10,0x20c,(void *)cls_105f91c0_delete_2,0x0);
    *(void **)&param_1[1].field_0x250 = &DAT_105f9250/*ROM*/;
    *(void **)&param_1[1].field_0x250 = &DAT_105f91c0/*ROM*/;
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xf0c),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xe0c),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0xdb8 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xcb8),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xbb8),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0xb64 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xa64),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x964),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0x910 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x810),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x710),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0x6bc = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x5bc),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x4bc),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0x468 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x368),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x268),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0x214 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x114),0x10,0x10,(void *)free_heap_if_flag_set_104eda10,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x14),0x10,0x10,(void *)free_heap_if_flag_set_104ed9d0,0x0);
    param_1->field_0x4 = 0x105d9168/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_104edd0a @ 0x104edd0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_one_104edd0a(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d return_constant_one_104edd0e @ 0x104edd0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_constant_one_104edd0e(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_104edd12 @ 0x104edd12
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after return_constant_one_104edd0e 0x104edd0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104edd12(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_parameter_update @ 0x104edd14
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Routes a parameter update to one of three handlers based on flags in a state structure,
 *   then invokes a callback.
 * summary:
 *   The function checks byte offset 0x61 and int offset 0x20 of the structure at param_3 to
 *   select one of three callees (compute_wb_gain_from_meter, compute_sensor_readout_params,
 *   or compute_aperture_scale_factors). It stores values from offsets 0x30 and 0x34 of
 *   param_3 into a local stack buffer, along with param_5. Finally, it calls the function
 *   pointer at 0x1052e43c with param_1+0x312c and the values from offsets 0x28, 0x2c, and
 *   0x34 of param_3. The specific camera subsystem is not identifiable from the provided
 *   pseudocode and unnamed callees.
 * @end */

__attribute__((noinline, noipa)) void dispatch_parameter_update(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5)

{
  uint32_t stk_frame[6];   /* frame slots Ghidra left untyped (stack0xffffffe8..) */
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint8_t *puVar4;
  uint32_t *puVar5;
  uint8_t *puVar6;
  
  puVar5 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar6 = ((uint8_t *)stk_frame + 0x0);
  puVar4 = ((uint8_t *)stk_frame + 0x0);
  if (*(char *)(param_3 + 0x61) == '\0') {
    if (*(int *)(param_3 + 0x20) == 0) {
      compute_sensor_readout_params(param_1,param_2,param_3,param_4,param_5);
    }
    else {
      compute_aperture_scale_factors(param_1,param_2,param_3,param_4,param_5);
      puVar5 = (uint32_t *)puVar6;
    }
  }
  else {
    compute_wb_gain_from_meter(param_1,param_2,param_3,param_4,param_5);
    puVar5 = (uint32_t *)puVar4;
  }
  uVar1 = *(uint32_t *)(param_3 + 0x28);
  uVar2 = *(uint32_t *)(param_3 + 0x2c);
  uVar3 = *(uint32_t *)(param_3 + 0x34);
  *puVar5 = *(uint32_t *)(param_3 + 0x30);
  puVar5[1] = (uintptr_t)(param_5);
  FUN_1052e43c((uint32_t)(param_1 + 0x312c), (uint32_t)(uVar1), (int)(uVar2), (uint32_t)(uVar3), (int)(*puVar5), (int)(puVar5[1]));
  return;
}

/* @k10d compute_aperture_scale_factors @ 0x104edda4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calculates aperture-related scaling coefficients and writes them to a parameter buffer
 *   based on lens data and mode.
 * summary:
 *   The function retrieves lens data via get_or_init_sram_buffer_1052c5b8 and performs
 *   fixed-point arithmetic (shifting by 0xd) to derive scaling factors from offsets
 *   0x18-0x3c of the lens structure. It branches on a mode field at param_3+0x1c to select
 *   different calculation paths or virtual method calls (compute_awb_gain_and_status,
 *   scale_sensor_readings_by_gain). The resulting values are stored in param_5 and passed
 *   to copy_two_point_arrays_to_struct, suggesting it prepares aperture or exposure scaling
 *   parameters for the image pipeline or metering subsystem.
 * @end */

/* WARNING: Instruction at (ram,0x104ede68) overlaps instruction at (ram,0x104ede66)
    */

__attribute__((noinline, noipa)) void compute_aperture_scale_factors(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5)

{
  struct {
    ushort uStack_9c;
    ushort uStack_9a;
    ushort uStack_98;
    ushort uStack_96;
    uint16_t uStack_94;
    uint16_t uStack_92;
    uint16_t uStack_90;
    uint16_t uStack_8e;
    ushort uStack_8c;
    short sStack_8a;
    short sStack_88;
    short sStack_86;
    int aiStack_84[6];  /* +0x18 */
    uint16_t uStack_6c;  /* +0x30 */
    uint16_t uStack_6a;  /* +0x32 */
    uint16_t uStack_68;  /* +0x34 */
    uint16_t uStack_66;  /* +0x36 */
    uint32_t uStack_64;  /* +0x38 */
    uint32_t uStack_60;  /* +0x3c */
    uint32_t uStack_5c;  /* +0x40 */
    uint32_t uStack_58;  /* +0x44 */
    uint32_t uStack_54;  /* +0x48 */
    uint32_t uStack_50;  /* +0x4c */
    uint32_t uStack_4c;  /* +0x50 */
    uint32_t uStack_48;  /* +0x54 */
    uint32_t uStack_44;  /* +0x58 */
    uint32_t uStack_40;  /* +0x5c */
    uint32_t uStack_3c;  /* +0x60 */
    uint32_t uStack_38;  /* +0x64 */
    uint32_t uStack_34;  /* +0x68 */
    uint32_t uStack_30;  /* +0x6c */
    uint32_t uStack_2c;  /* +0x70 */
    uint32_t uStack_28;  /* +0x74 */
    uint32_t uStack_24;  /* +0x78 */
    uint32_t uStack_20;  /* +0x7c */
    uint32_t uStack_1c;  /* +0x80 */
    uint32_t uStack_18;  /* +0x84 */
    uint32_t uStack_14;  /* +0x88 */
    uint32_t uStack_10;  /* +0x8c */
    uint8_t uStack_c;  /* +0x90 */
    uint8_t uStack_b;  /* +0x91 */
  } _cfg_9c;
  ushort uVar1;
  int iVar2;
  int iVar3;
  ushort *puVar4;
  uint uVar5;
  short *psVar6;
  int *piVar7;
  uint32_t auStack_c8[2];
  
  piVar7 = (int *)auStack_c8;
  _cfg_9c.uStack_6c = 0x100;
  _cfg_9c.uStack_6a = 0x100;
  _cfg_9c.uStack_68 = 0x100;
  _cfg_9c.uStack_66 = 0x100;
  _cfg_9c.aiStack_84[0] = -0x44;
  _cfg_9c.aiStack_84[1] = 0xffffffbc;
  _cfg_9c.uStack_64 = 0;
  _cfg_9c.uStack_60 = 0;
  _cfg_9c.uStack_5c = 0;
  _cfg_9c.uStack_58 = 0;
  _cfg_9c.uStack_54 = 0;
  _cfg_9c.uStack_50 = 0;
  _cfg_9c.uStack_4c = 0;
  _cfg_9c.uStack_48 = 0;
  _cfg_9c.aiStack_84[3] = 0x40;
  _cfg_9c.uStack_18 = 0xd;
  _cfg_9c.aiStack_84[2] = 8;
  _cfg_9c.aiStack_84[4] = 0;
  _cfg_9c.aiStack_84[5] = 0;
  _cfg_9c.uStack_44 = 0;
  _cfg_9c.uStack_40 = 0;
  _cfg_9c.uStack_3c = 0;
  _cfg_9c.uStack_38 = 0;
  _cfg_9c.uStack_34 = 0;
  _cfg_9c.uStack_30 = 0;
  _cfg_9c.uStack_2c = 0;
  _cfg_9c.uStack_28 = 0;
  _cfg_9c.uStack_24 = 0;
  _cfg_9c.uStack_20 = 0;
  _cfg_9c.uStack_1c = 0;
  _cfg_9c.uStack_14 = 8;
  _cfg_9c.uStack_10 = 0;
  _cfg_9c.uStack_c = 0;
  _cfg_9c.uStack_b = 0;
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  iVar2 = *(int *)(param_3 + 0x58);
  uVar5 = *(uint *)(iVar2 + 0x40);
  _cfg_9c.uStack_94 = 0x2000;
  _cfg_9c.uStack_92 = 0x2000;
  _cfg_9c.uStack_90 = 0x2000;
  if (iVar2 == 0) {
    _cfg_9c.uStack_8e = 0x2000;
    _cfg_9c.uStack_9c = param_5[0xd];
    _cfg_9c.uStack_9a = param_5[0xe];
    _cfg_9c.uStack_98 = param_5[0xf];
    _cfg_9c.uStack_96 = param_5[0x10];
  }
  else {
    _cfg_9c.uStack_9c = (ushort)(((uint)(*(int *)(iVar2 + 0x30) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff)
                         * uVar5 >> 0xd);
    _cfg_9c.uStack_9a = (ushort)(((*(uint *)(iVar2 + 0x34) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff) *
                         uVar5 >> 0xd);
    _cfg_9c.uStack_98 = (ushort)(((uint)(*(int *)(iVar2 + 0x38) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff)
                         * uVar5 >> 0xd);
    _cfg_9c.uStack_96 = (ushort)(((uint)(*(int *)(iVar2 + 0x3c) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff)
                         * uVar5 >> 0xd);
    _cfg_9c.uStack_94 = (uint16_t)((uint)(*(int *)(iVar2 + 0x18) << 0xd) / *(uint *)(iVar2 + 0x1c));
    _cfg_9c.uStack_92 = (uint16_t)((*(uint *)(iVar2 + 0x1c) << 0xd) / *(uint *)(iVar2 + 0x1c));
    _cfg_9c.uStack_90 = (uint16_t)((uint)(*(int *)(iVar2 + 0x20) << 0xd) / *(uint *)(iVar2 + 0x1c));
    _cfg_9c.uStack_8e = (uint16_t)((uint)(*(int *)(iVar2 + 0x24) << 0xd) / *(uint *)(iVar2 + 0x1c));
  }
  psVar6 = *(short **)(iVar3 + 0x38);
  _cfg_9c.uStack_8c = *psVar6 << 5;
  _cfg_9c.sStack_8a = psVar6[1] << 5;
  _cfg_9c.sStack_88 = psVar6[2] << 5;
  _cfg_9c.sStack_86 = psVar6[3] << 5;
  *piVar7 = param_3;
  piVar7[1] = param_4;
  populate_struct_from_sources(param_1,(int)_cfg_9c.aiStack_84,&_cfg_9c.uStack_9c,param_2,*piVar7,piVar7[1]);
  switch(*(uint32_t *)(param_3 + 0x1c)) {
  case 0:
    puVar4 = *(ushort **)(iVar3 + 0x3c);
    _cfg_9c.uStack_6c = (uint16_t)((uint)_cfg_9c.uStack_9c * (uint)*puVar4 >> 0xd);
    _cfg_9c.uStack_6a = (uint16_t)((uint)_cfg_9c.uStack_9a * (uint)puVar4[1] >> 0xd);
    _cfg_9c.uStack_68 = (uint16_t)((uint)_cfg_9c.uStack_98 * (uint)puVar4[2] >> 0xd);
    _cfg_9c.uStack_66 = (uint16_t)((uint)_cfg_9c.uStack_96 * (uint)puVar4[3] >> 0xd);
    compute_awb_gain_and_status(param_1 + 4,_cfg_9c.aiStack_84,param_5);
    goto LAB_104ee2f8;
  case 1:
    puVar4 = *(ushort **)(iVar3 + 0x40);
    *piVar7 = (int)param_5;
    break;
  case 2:
    puVar4 = *(ushort **)(iVar3 + 0x44);
    *piVar7 = (int)param_5;
    break;
  case 3:
    puVar4 = *(ushort **)(iVar3 + 0x48);
    *piVar7 = (int)param_5;
    break;
  case 4:
    puVar4 = *(ushort **)(iVar3 + 0x4c);
    *piVar7 = (int)param_5;
    break;
  case 5:
    puVar4 = *(ushort **)(iVar3 + 0x50);
    *piVar7 = (int)param_5;
    break;
  case 6:
    puVar4 = *(ushort **)(iVar3 + 0x54);
    *piVar7 = (int)param_5;
    break;
  case 7:
    puVar4 = *(ushort **)(iVar3 + 0x58);
    *piVar7 = (int)param_5;
    break;
  case 8:
    puVar4 = *(ushort **)(iVar3 + 0x5c);
    *piVar7 = (int)param_5;
    break;
  case 9:
    param_5[4] = (ushort)((uint)_cfg_9c.uStack_9c * (uint)*param_5 >> 0xd);
    param_5[5] = (ushort)((uint)_cfg_9c.uStack_9a * (uint)param_5[1] >> 0xd);
    param_5[6] = (ushort)((uint)_cfg_9c.uStack_98 * (uint)param_5[2] >> 0xd);
    param_5[7] = (ushort)((uint)_cfg_9c.uStack_96 * (uint)param_5[3] >> 0xd);
    param_5[8] = 0;
    goto LAB_104ee2f8;
  case 0xc:
  case 0xd:
  case 0xe:
    scale_sensor_readings_by_gain((cls_105fa760 *)(param_1 + 0x3128),_cfg_9c.aiStack_84,param_5);
    goto LAB_104ee2f8;
  default:
  case 10:
  case 0xb:
    param_5[4] = _cfg_9c.uStack_9c;
    param_5[5] = _cfg_9c.uStack_9a;
    param_5[6] = _cfg_9c.uStack_98;
    param_5[7] = _cfg_9c.uStack_96;
    param_5[8] = 0xffff;
    goto LAB_104ee2f8;
  }
  compute_ratio_of_three_arrays(param_1,&_cfg_9c.uStack_8c,&_cfg_9c.uStack_9c,puVar4,*piVar7);
LAB_104ee2f8:
  if (*(char *)(param_3 + 0x60) != '\0') {
    uVar1 = (ushort)(uVar5 >> 5);
    param_5[4] = uVar1;
    param_5[5] = uVar1;
    param_5[6] = uVar1;
    param_5[7] = uVar1;
  }
  *piVar7 = (int)param_5;
  copy_two_point_arrays_to_struct(param_1,&_cfg_9c.uStack_9c,&_cfg_9c.uStack_94,(short)uVar5,*piVar7);
  return;
}

/* @k10d compute_sensor_readout_params @ 0x104ee33a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calculates sensor readout timing and scaling parameters based on lens and mode data.
 * summary:
 *   The function initializes a parameter block with default values (0x100, 0x2000) and
 *   computes derived values from fields in the object pointed to by param_3. It calls
 *   populate_struct_from_sources and copy_two_point_arrays_to_struct with these computed
 *   parameters, and conditionally calls a virtual method (compute_awb_gain_and_status) if a
 *   specific mode flag is zero. The logic involves scaling factors and divisions typical of
 *   sensor readout or exposure timing calculations.
 * @end */

/* WARNING: Instruction at (ram,0x104ee3fa) overlaps instruction at (ram,0x104ee3f8)
    */

__attribute__((noinline, noipa)) void compute_sensor_readout_params(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5)

{
  struct {
    ushort uStack_94;
    ushort uStack_92;
    ushort uStack_90;
    ushort uStack_8e;
    uint16_t uStack_8c;
    uint16_t uStack_8a;
    uint16_t uStack_88;
    uint16_t uStack_86;
    int aiStack_84[6];  /* +0x10 */
    uint16_t uStack_6c;  /* +0x28 */
    uint16_t uStack_6a;  /* +0x2a */
    uint16_t uStack_68;  /* +0x2c */
    uint16_t uStack_66;  /* +0x2e */
    uint32_t uStack_64;  /* +0x30 */
    uint32_t uStack_60;  /* +0x34 */
    uint32_t uStack_5c;  /* +0x38 */
    uint32_t uStack_58;  /* +0x3c */
    uint32_t uStack_54;  /* +0x40 */
    uint32_t uStack_50;  /* +0x44 */
    uint32_t uStack_4c;  /* +0x48 */
    uint32_t uStack_48;  /* +0x4c */
    uint32_t uStack_44;  /* +0x50 */
    uint32_t uStack_40;  /* +0x54 */
    uint32_t uStack_3c;  /* +0x58 */
    uint32_t uStack_38;  /* +0x5c */
    uint32_t uStack_34;  /* +0x60 */
    uint32_t uStack_30;  /* +0x64 */
    uint32_t uStack_2c;  /* +0x68 */
    uint32_t uStack_28;  /* +0x6c */
    uint32_t uStack_24;  /* +0x70 */
    uint32_t uStack_20;  /* +0x74 */
    uint32_t uStack_1c;  /* +0x78 */
    uint32_t uStack_18;  /* +0x7c */
    uint32_t uStack_14;  /* +0x80 */
    uint32_t uStack_10;  /* +0x84 */
    uint8_t uStack_c;  /* +0x88 */
    uint8_t uStack_b;  /* +0x89 */
  } _cfg_94;
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ushort *puVar5;
  int *piVar6;
  uint32_t auStack_c0[2];
  
  piVar6 = (int *)auStack_c0;
  _cfg_94.uStack_6c = 0x100;
  _cfg_94.uStack_6a = 0x100;
  _cfg_94.uStack_68 = 0x100;
  _cfg_94.uStack_66 = 0x100;
  _cfg_94.aiStack_84[0] = -0x44;
  _cfg_94.aiStack_84[1] = 0xffffffbc;
  _cfg_94.uStack_64 = 0;
  _cfg_94.uStack_60 = 0;
  _cfg_94.uStack_5c = 0;
  _cfg_94.uStack_58 = 0;
  _cfg_94.uStack_54 = 0;
  _cfg_94.uStack_50 = 0;
  _cfg_94.uStack_4c = 0;
  _cfg_94.uStack_48 = 0;
  _cfg_94.aiStack_84[3] = 0x40;
  _cfg_94.uStack_18 = 0xd;
  _cfg_94.aiStack_84[2] = 8;
  _cfg_94.aiStack_84[4] = 0;
  _cfg_94.aiStack_84[5] = 0;
  _cfg_94.uStack_44 = 0;
  _cfg_94.uStack_40 = 0;
  _cfg_94.uStack_3c = 0;
  _cfg_94.uStack_38 = 0;
  _cfg_94.uStack_34 = 0;
  _cfg_94.uStack_30 = 0;
  _cfg_94.uStack_2c = 0;
  _cfg_94.uStack_28 = 0;
  _cfg_94.uStack_24 = 0;
  _cfg_94.uStack_20 = 0;
  _cfg_94.uStack_1c = 0;
  _cfg_94.uStack_14 = 8;
  _cfg_94.uStack_10 = 0;
  _cfg_94.uStack_c = 0;
  _cfg_94.uStack_b = 0;
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  iVar2 = *(int *)(param_3 + 0x58);
  uVar4 = *(uint *)(iVar2 + 0x40);
  _cfg_94.uStack_94 = 0x2000;
  _cfg_94.uStack_92 = 0x2000;
  _cfg_94.uStack_90 = 0x2000;
  _cfg_94.uStack_8e = 0x2000;
  _cfg_94.uStack_8c = 0x2000;
  _cfg_94.uStack_8a = 0x2000;
  _cfg_94.uStack_88 = 0x2000;
  if (iVar2 == 0) {
    _cfg_94.uStack_86 = 0x2000;
  }
  else {
    _cfg_94.uStack_94 = (ushort)(((uint)(*(int *)(iVar2 + 0x30) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff)
                         * uVar4 >> 0xd);
    _cfg_94.uStack_92 = (ushort)(((*(uint *)(iVar2 + 0x34) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff) *
                         uVar4 >> 0xd);
    _cfg_94.uStack_90 = (ushort)(((uint)(*(int *)(iVar2 + 0x38) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff)
                         * uVar4 >> 0xd);
    _cfg_94.uStack_8e = (ushort)(((uint)(*(int *)(iVar2 + 0x3c) << 0xd) / *(uint *)(iVar2 + 0x34) & 0xffff)
                         * uVar4 >> 0xd);
    _cfg_94.uStack_8c = (uint16_t)((uint)(*(int *)(iVar2 + 0x18) << 0xd) / *(uint *)(iVar2 + 0x1c));
    _cfg_94.uStack_8a = (uint16_t)((*(uint *)(iVar2 + 0x1c) << 0xd) / *(uint *)(iVar2 + 0x1c));
    _cfg_94.uStack_88 = (uint16_t)((uint)(*(int *)(iVar2 + 0x20) << 0xd) / *(uint *)(iVar2 + 0x1c));
    _cfg_94.uStack_86 = (uint16_t)((uint)(*(int *)(iVar2 + 0x24) << 0xd) / *(uint *)(iVar2 + 0x1c));
  }
  *piVar6 = param_3;
  piVar6[1] = param_4;
  populate_struct_from_sources(param_1,(int)_cfg_94.aiStack_84,&_cfg_94.uStack_94,param_2,*piVar6,piVar6[1]);
  if (*(int *)(param_3 + 0x1c) == 0) {
    puVar5 = *(ushort **)(iVar3 + 0x3c);
    _cfg_94.uStack_6c = (uint16_t)((uint)_cfg_94.uStack_94 * (uint)*puVar5 >> 0xd);
    _cfg_94.uStack_6a = (uint16_t)((uint)_cfg_94.uStack_92 * (uint)puVar5[1] >> 0xd);
    _cfg_94.uStack_68 = (uint16_t)((uint)_cfg_94.uStack_90 * (uint)puVar5[2] >> 0xd);
    _cfg_94.uStack_66 = (uint16_t)((uint)_cfg_94.uStack_8e * (uint)puVar5[3] >> 0xd);
    compute_awb_gain_and_status(param_1 + 4,_cfg_94.aiStack_84,param_5);
  }
  else if (*(int *)(param_3 + 0x1c) == 9) {
    param_5[4] = (ushort)((uint)_cfg_94.uStack_94 * (uint)*param_5 >> 0xd);
    param_5[5] = (ushort)((uint)_cfg_94.uStack_92 * (uint)param_5[1] >> 0xd);
    param_5[6] = (ushort)((uint)_cfg_94.uStack_90 * (uint)param_5[2] >> 0xd);
    param_5[7] = (ushort)((uint)_cfg_94.uStack_8e * (uint)param_5[3] >> 0xd);
    param_5[8] = 0;
  }
  else {
    param_5[4] = _cfg_94.uStack_94 >> 5;
    param_5[5] = _cfg_94.uStack_92 >> 5;
    param_5[6] = _cfg_94.uStack_90 >> 5;
    param_5[7] = _cfg_94.uStack_8e >> 5;
    param_5[8] = 0xffff;
  }
  if (*(char *)(param_3 + 0x60) != '\0') {
    uVar1 = (ushort)(uVar4 >> 5);
    param_5[4] = uVar1;
    param_5[5] = uVar1;
    param_5[6] = uVar1;
    param_5[7] = uVar1;
  }
  *piVar6 = (int)param_5;
  copy_two_point_arrays_to_struct(param_1,&_cfg_94.uStack_94,&_cfg_94.uStack_8c,(short)uVar4,*piVar6);
  return;
}

/* @k10d compute_wb_gain_from_meter @ 0x104ee7c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes white balance gain coefficients from metering data and dispatches to a WB
 *   processing routine based on a mode selector.
 * summary:
 *   The function reads a 16-bit mode selector from param_3+0x1c and a set of metering/scene
 *   parameters from a structure pointed to by param_3+0x58. It performs fixed-point
 *   arithmetic (shifting by 0xd and dividing) to derive four gain values, which are then
 *   passed to one of several virtual method callees (populate_struct_from_sources,
 *   compute_awb_gain_and_status, compute_ratio_of_three_arrays,
 *   calculate_white_balance_gains, scale_sensor_readings_by_gain) depending on the mode.
 *   The presence of four-channel gain calculations and mode-specific branches (including
 *   cases 0x0c-0x0e which likely correspond to custom WB or flash modes) strongly suggests
 *   this is the core white balance (WB) gain computation and dispatch logic.
 * @end */

__attribute__((noinline, noipa)) void compute_wb_gain_from_meter(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5)

{
  struct {
    ushort uStack_9c;
    uint16_t uStack_9a;
    uint16_t uStack_98;
    uint16_t uStack_96;
    ushort auStack_94[5];  /* +0x08 */
    ushort uStack_8a;  /* +0x12 */
    ushort uStack_88;  /* +0x14 */
    ushort uStack_86;  /* +0x16 */
    int aiStack_84[6];  /* +0x18 */
    ushort uStack_6c;  /* +0x30 */
    ushort uStack_6a;  /* +0x32 */
    ushort uStack_68;  /* +0x34 */
    ushort uStack_66;  /* +0x36 */
    uint32_t uStack_64;  /* +0x38 */
    uint32_t uStack_60;  /* +0x3c */
    uint32_t uStack_5c;  /* +0x40 */
    uint32_t uStack_58;  /* +0x44 */
    uint32_t uStack_54;  /* +0x48 */
    uint32_t uStack_50;  /* +0x4c */
    uint32_t uStack_4c;  /* +0x50 */
    uint32_t uStack_48;  /* +0x54 */
    uint32_t uStack_44;  /* +0x58 */
    uint32_t uStack_40;  /* +0x5c */
    uint32_t uStack_3c;  /* +0x60 */
    uint32_t uStack_38;  /* +0x64 */
    uint32_t uStack_34;  /* +0x68 */
    uint32_t uStack_30;  /* +0x6c */
    uint32_t uStack_2c;  /* +0x70 */
    uint32_t uStack_28;  /* +0x74 */
    uint32_t uStack_24;  /* +0x78 */
    uint32_t uStack_20;  /* +0x7c */
    uint32_t uStack_1c;  /* +0x80 */
    uint32_t uStack_18;  /* +0x84 */
    uint32_t uStack_14;  /* +0x88 */
    uint32_t uStack_10;  /* +0x8c */
    uint8_t uStack_c;  /* +0x90 */
    uint8_t uStack_b;  /* +0x91 */
  } _cfg_9c;
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  ushort *puVar12;
  int *piVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint32_t auStack_c8[2];
  
  piVar13 = (int *)auStack_c8;
  _cfg_9c.uStack_6c = 0x100;
  _cfg_9c.uStack_6a = 0x100;
  _cfg_9c.uStack_68 = 0x100;
  _cfg_9c.uStack_66 = 0x100;
  _cfg_9c.aiStack_84[0] = -0x44;
  _cfg_9c.aiStack_84[1] = 0xffffffbc;
  _cfg_9c.uStack_64 = 0;
  _cfg_9c.uStack_60 = 0;
  _cfg_9c.uStack_5c = 0;
  _cfg_9c.uStack_58 = 0;
  _cfg_9c.uStack_54 = 0;
  _cfg_9c.uStack_50 = 0;
  _cfg_9c.uStack_4c = 0;
  _cfg_9c.uStack_48 = 0;
  _cfg_9c.aiStack_84[3] = 0x40;
  _cfg_9c.uStack_18 = 0xd;
  _cfg_9c.aiStack_84[2] = 8;
  _cfg_9c.aiStack_84[4] = 0;
  _cfg_9c.aiStack_84[5] = 0;
  _cfg_9c.uStack_44 = 0;
  _cfg_9c.uStack_40 = 0;
  _cfg_9c.uStack_3c = 0;
  _cfg_9c.uStack_38 = 0;
  _cfg_9c.uStack_34 = 0;
  _cfg_9c.uStack_30 = 0;
  _cfg_9c.uStack_2c = 0;
  _cfg_9c.uStack_28 = 0;
  _cfg_9c.uStack_24 = 0;
  _cfg_9c.uStack_20 = 0;
  _cfg_9c.uStack_1c = 0;
  _cfg_9c.uStack_14 = 8;
  _cfg_9c.uStack_10 = 0;
  _cfg_9c.uStack_c = 0;
  _cfg_9c.uStack_b = 0;
  iVar10 = get_or_init_sram_buffer_1052c5b8();
  iVar11 = *(int *)(param_3 + 0x58);
  iVar9 = *(int *)(iVar11 + 0x40);
  iVar5 = *(int *)(iVar11 + 0x30);
  uVar8 = *(uint *)(iVar11 + 0x34);
  iVar6 = *(int *)(iVar11 + 0x38);
  iVar7 = *(int *)(iVar11 + 0x3c);
  uVar1 = param_5[0xd];
  uVar2 = param_5[0xe];
  uVar3 = param_5[0xf];
  uVar4 = param_5[0x10];
  uVar14 = ((uint)*(ushort *)(iVar11 + 0x4c) << 0xd) / (uint)*(ushort *)(iVar11 + 0x10);
  _cfg_9c.uStack_9c = (ushort)uVar14;
  uVar15 = ((uint)*(ushort *)(iVar11 + 0x4e) << 0xd) / (uint)*(ushort *)(iVar11 + 0x12);
  _cfg_9c.uStack_9a = (uint16_t)uVar15;
  uVar16 = ((uint)*(ushort *)(iVar11 + 0x50) << 0xd) / (uint)*(ushort *)(iVar11 + 0x14);
  _cfg_9c.uStack_98 = (uint16_t)uVar16;
  uVar17 = ((uint)*(ushort *)(iVar11 + 0x52) << 0xd) / (uint)*(ushort *)(iVar11 + 0x16);
  _cfg_9c.uStack_96 = (uint16_t)uVar17;
  _cfg_9c.auStack_94[0] = 0x2000;
  _cfg_9c.auStack_94[1] = 0x2000;
  _cfg_9c.auStack_94[2] = 0x2000;
  _cfg_9c.auStack_94[3] = 0x2000;
  puVar12 = *(ushort **)(iVar10 + 0x38);
  _cfg_9c.auStack_94[4] = (ushort)((uint)*puVar12 * (uVar14 & 0xffff) >> 8);
  _cfg_9c.uStack_8a = (ushort)((uint)puVar12[1] * (uVar15 & 0xffff) >> 8);
  _cfg_9c.uStack_88 = (ushort)((uint)puVar12[2] * (uVar16 & 0xffff) >> 8);
  _cfg_9c.uStack_86 = (ushort)((uint)puVar12[3] * (uVar17 & 0xffff) >> 8);
  *piVar13 = param_3;
  piVar13[1] = param_4;
  populate_struct_from_sources(param_1,(int)_cfg_9c.aiStack_84,_cfg_9c.auStack_94 + 4,param_2,*piVar13,piVar13[1]);
  switch(*(uint32_t *)(param_3 + 0x1c)) {
  case 0:
    puVar12 = *(ushort **)(iVar10 + 0x3c);
    _cfg_9c.uStack_6c = (ushort)((uint)_cfg_9c.auStack_94[4] * (uint)*puVar12 >> 0xd);
    _cfg_9c.uStack_6a = (ushort)((uint)_cfg_9c.uStack_8a * (uint)puVar12[1] >> 0xd);
    _cfg_9c.uStack_68 = (ushort)((uint)_cfg_9c.uStack_88 * (uint)puVar12[2] >> 0xd);
    _cfg_9c.uStack_66 = (ushort)((uint)_cfg_9c.uStack_86 * (uint)puVar12[3] >> 0xd);
  case 10:
  case 0xb:
LAB_104eecf4:
    compute_awb_gain_and_status(param_1 + 4,_cfg_9c.aiStack_84,param_5);
    return;
  case 1:
    iVar5 = 0x40;
    break;
  case 2:
    puVar12 = *(ushort **)(iVar10 + 0x44);
    *piVar13 = (int)param_5;
    goto LAB_104eec56;
  case 3:
    puVar12 = *(ushort **)(iVar10 + 0x48);
    *piVar13 = (int)param_5;
    goto LAB_104eec56;
  case 4:
    puVar12 = *(ushort **)(iVar10 + 0x4c);
    goto LAB_104eebe0;
  case 5:
    iVar5 = 0x50;
    break;
  case 6:
    iVar5 = 0x54;
    break;
  case 7:
    iVar5 = 0x58;
    break;
  case 8:
    iVar5 = 0x5c;
    break;
  case 9:
    if (*(char *)(param_3 + 0x40) == '\0') {
      param_5[4] = (ushort)((uint)_cfg_9c.auStack_94[4] * (uint)*param_5 >> 0xd);
      param_5[5] = (ushort)((uint)_cfg_9c.uStack_8a * (uint)param_5[1] >> 0xd);
      param_5[6] = (ushort)((uint)_cfg_9c.uStack_88 * (uint)param_5[2] >> 0xd);
      param_5[7] = (ushort)((uint)_cfg_9c.uStack_86 * (uint)param_5[3] >> 0xd);
    }
    else {
      _cfg_9c.uStack_6c = (ushort)((((uint)(iVar5 << 0xd) / uVar8 & 0xffff) * iVar9 >> 0xd & 0xffff) *
                           (uint)uVar1 >> 0xd) >> 5;
      _cfg_9c.uStack_6a = (ushort)((((uVar8 << 0xd) / uVar8 & 0xffff) * iVar9 >> 0xd & 0xffff) * (uint)uVar2
                          >> 0xd) >> 5;
      _cfg_9c.uStack_68 = (ushort)((((uint)(iVar6 << 0xd) / uVar8 & 0xffff) * iVar9 >> 0xd & 0xffff) *
                           (uint)uVar3 >> 0xd) >> 5;
      _cfg_9c.uStack_66 = (ushort)((((uint)(iVar7 << 0xd) / uVar8 & 0xffff) * iVar9 >> 0xd & 0xffff) *
                           (uint)uVar4 >> 0xd) >> 5;
      *(uint8_t *)(param_1 + 0x3124) = *(uint8_t *)(param_3 + 0x41);
      calculate_white_balance_gains(param_1 + 0x3120,_cfg_9c.aiStack_84,param_5);
    }
    param_5[8] = 0;
    return;
  case 0xc:
  case 0xd:
  case 0xe:
    scale_sensor_readings_by_gain((cls_105fa760 *)(param_1 + 0x3128),_cfg_9c.aiStack_84,param_5);
    return;
  default:
    goto LAB_104eecf4;
  }
  puVar12 = *(ushort **)(iVar5 + iVar10);
LAB_104eebe0:
  *piVar13 = (int)param_5;
LAB_104eec56:
  compute_ratio_of_three_arrays(param_1,_cfg_9c.auStack_94,&_cfg_9c.uStack_9c,puVar12,*piVar13);
  return;
}

/* @k10d compute_ratio_of_three_arrays @ 0x104eed0e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Computes four 16-bit ratios (param_3[i]*param_4[i])/param_2[i] and stores them in a
 *   struct.
 * summary:
 *   The function takes three arrays of unsigned shorts (param_2, param_3, param_4) and an
 *   output pointer (param_5). It calculates the element-wise product of param_3 and param_4
 *   divided by param_2 for indices 0 through 3, storing the results as signed 16-bit
 *   integers at offsets 8, 10, 12, and 14 of the output structure. It also writes 0xffff to
 *   offset 16 of the output structure. No callees are invoked.
 * @end */

__attribute__((noinline, noipa)) void compute_ratio_of_three_arrays(uint32_t param_1,ushort *param_2,ushort *param_3,ushort *param_4,int param_5)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  
  uVar1 = param_3[1];
  uVar2 = param_4[1];
  uVar3 = param_2[1];
  uVar4 = param_3[2];
  uVar5 = param_4[2];
  uVar6 = param_2[2];
  uVar7 = param_3[3];
  uVar8 = param_4[3];
  uVar9 = param_2[3];
  *(short *)(param_5 + 8) = (short)((int)((uint)*param_3 * (uint)*param_4) / (int)(uint)*param_2);
  *(short *)(param_5 + 10) = (short)((int)((uint)uVar1 * (uint)uVar2) / (int)(uint)uVar3);
  *(short *)(param_5 + 0xc) = (short)((int)((uint)uVar4 * (uint)uVar5) / (int)(uint)uVar6);
  *(short *)(param_5 + 0xe) = (short)((int)((uint)uVar7 * (uint)uVar8) / (int)(uint)uVar9);
  *(uint16_t *)(param_5 + 0x10) = 0xffff;
  return;
}

/* @k10d populate_struct_from_sources @ 0x104eee8c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Copies fields from three source pointers into a destination struct at param_2.
 * summary:
 *   The function performs a series of direct memory copies from param_3, param_4, param_5,
 *   and param_6 into offsets within the structure pointed to by param_2. It shifts 16-bit
 *   values from param_3 right by 5 bits before storing them. No callees are invoked, and
 *   the specific semantic meaning of the data fields is not determinable from the
 *   pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) void populate_struct_from_sources(uint32_t param_1,int param_2,ushort *param_3,ushort *param_4,int param_5,
                 int param_6)

{
  *(uint *)(param_2 + 0x10) = (uint)*param_4;
  *(uint *)(param_2 + 0x14) = (uint)param_4[1];
  *(ushort *)(param_2 + 0x18) = *param_3 >> 5;
  *(ushort *)(param_2 + 0x1a) = param_3[1] >> 5;
  *(ushort *)(param_2 + 0x1c) = param_3[2] >> 5;
  *(ushort *)(param_2 + 0x1e) = param_3[3] >> 5;
  *(uint32_t *)(param_2 + 0x40) = *(uint32_t *)(param_6 + 0x18);
  *(uint32_t *)(param_2 + 0x44) = *(uint32_t *)(param_6 + 0x1c);
  *(uint32_t *)(param_2 + 0x48) = *(uint32_t *)(param_6 + 0x24);
  *(uint32_t *)(param_2 + 0x50) = *(uint32_t *)(param_6 + 0x28);
  *(uint32_t *)(param_2 + 0x4c) = *(uint32_t *)(param_6 + 0x20);
  *(uint32_t *)(param_2 + 0x30) = *(uint32_t *)(param_4 + 2);
  *(uint32_t *)(param_2 + 0x20) = *(uint32_t *)(param_4 + 4);
  *(uint32_t *)(param_2 + 0x24) = *(uint32_t *)(param_4 + 6);
  *(uint32_t *)(param_2 + 0x28) = *(uint32_t *)(param_4 + 8);
  *(uint32_t *)(param_2 + 0x2c) = *(uint32_t *)(param_4 + 10);
  *(uint32_t *)(param_2 + 0x38) = *(uint32_t *)(param_4 + 0xc);
  *(uint32_t *)(param_2 + 0x3c) = *(uint32_t *)(param_4 + 0xe);
  *(uint32_t *)(param_2 + 0x6c) = *(uint32_t *)(param_5 + 0x44);
  *(uint32_t *)(param_2 + 0x70) = *(uint32_t *)(param_5 + 0x48);
  *(uint32_t *)(param_2 + 0x74) = *(uint32_t *)(param_5 + 0x24);
  *(uint8_t *)(param_2 + 0x78) = *(uint8_t *)(param_6 + 0x34);
  *(uint8_t *)(param_2 + 0x79) = *(uint8_t *)(param_6 + 0x35);
  return;
}

/* @k10d copy_two_point_arrays_to_struct @ 0x104eef52
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Copies two 4-element 16-bit arrays and a single 16-bit value into a destination struct
 *   at fixed offsets.
 * summary:
 *   The function writes the first four 16-bit words from param_2 to offsets 0x1a-0x20 of
 *   the object pointed to by param_5. It then writes the first four 16-bit words from
 *   param_3 to offsets 0x12-0x18 of the same object. Finally, it stores the 16-bit value
 *   param_4 at offset 0x22. No other side effects or memory accesses are visible.
 * @end */

__attribute__((noinline, noipa)) void copy_two_point_arrays_to_struct(uint32_t param_1,uint16_t *param_2,uint16_t *param_3,uint16_t param_4,
                 int param_5)

{
  *(uint16_t *)(param_5 + 0x1a) = *param_2;
  *(uint16_t *)(param_5 + 0x1c) = param_2[1];
  *(uint16_t *)(param_5 + 0x1e) = param_2[2];
  *(uint16_t *)(param_5 + 0x20) = param_2[3];
  *(uint16_t *)(param_5 + 0x12) = *param_3;
  *(uint16_t *)(param_5 + 0x14) = param_3[1];
  *(uint16_t *)(param_5 + 0x16) = param_3[2];
  *(uint16_t *)(param_5 + 0x18) = param_3[3];
  *(uint16_t *)(param_5 + 0x22) = param_4;
  return;
}

/* @k10d cls_105f91c0_delete_3 @ 0x104eef9a
 * name: verified (structural evidence: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f91c0 (vtable 0x105f91c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f91c0_delete_3(int param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != 0) {
    *(void **)(param_1 + 0x208) = &DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_104ef06e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(param_1 + 8,0x10,0x10,(void *)free_heap_if_flag_set_104ef02e,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d alloc_or_zero_16_byte_block @ 0x104ef004
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_or_zero_16_byte_block(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ef02e @ 0x104ef02e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104ef02e(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_sixteen_bytes_104ef046 @ 0x104ef046
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_sixteen_bytes_104ef046(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ef06e @ 0x104ef06e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flag_set_104ef06e(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c2de4_new @ 0x104ef086
 * name: verified (structural evidence: heap_alloc(0x3140) when NULL; stores vtable 0x105c2de4; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2de4 (vtable 0x105c2de4, 0x3140 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3140) when NULL; stores vtable 0x105c2de4; returns param_1
 * @end */

uint32_t * cls_105c2de4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x3140), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105c2de4/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    cls_105c2d24_new(param_1 + 4);
  }
  return param_1;
}

/* @k10d cls_105c2de4_delete @ 0x104ef0d6
 * name: verified (structural evidence: stores vtable 0x105c2de4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2de4 (vtable 0x105c2de4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2de4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c2de4_delete(cls_105c2de4 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2de4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2de4/*ROM*/);
    cls_105c2d24_delete((cls_105c2d24 *)&param_1->field_0x10, 2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d read_three_word_values_into_struct @ 0x104ef11a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Fetches three 32-bit values via read_table_entry_field and stores them at offsets 4, 8,
 *   and 12 of the provided structure.
 * summary:
 *   The function calls get_or_init_sram_buffer_104277bc to obtain a context pointer, then
 *   uses read_table_entry_field to read values with identifiers 0xba, 0xb9, and 0xc1. These
 *   values are written to the first three 32-bit fields of the object pointed to by
 *   param_1. Finally, it invokes a virtual method (slot 2 of cls_105c2d24) on the fourth
 *   field of the object with an argument of 0.
 * @end */

uint32_t read_three_word_values_into_struct(cls_105c2de4 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x4 = uVar2;
  uVar2 = service_registry_lookup(pvVar1,0xb9);
  param_1->field_0x8 = uVar2;
  uVar2 = service_registry_lookup(pvVar1,0xc1);
  param_1->field_0xc = uVar2;
  return_constant_one_104edd0a((uint32_t)(&param_1->field_0x10),(uint32_t)(0));
  return 1;
}

/* @k10d initialize_object_with_two_calls @ 0x104ef16e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t initialize_object_with_two_calls(cls_105c2de4 *param_1)

{
  return_constant_one_104edd0e((uint32_t)&param_1->field_0x10,0);
  init_stack_buffer_with_constants((uint32_t)param_1);
  return 1;
}

/* @k10d call_subroutine_on_offset_field_104ef18e @ 0x104ef18e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer at 0x104edd12 with the object's field at offset 0x10 as the
 *   argument.
 * summary:
 *   This is a one-line wrapper that passes param_1 + 0x10 to the code located at
 *   0x104edd12. It serves as virtual method slot 4 of class cls_105c2de4. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

void call_subroutine_on_offset_field_104ef18e(cls_105c2de4 *param_1)

{
  empty_stub_104edd12((uint32_t)(&param_1->field_0x10));
  return;
}

/* @k10d init_stack_buffer_with_constants @ 0x104ef1a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void init_stack_buffer_with_constants(uint32_t param_x0)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x4a..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    uint16_t auStack_4a[10];
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t auStack_1a[9];
  } frame_;
  frame_.auStack_1a[0] = 0;
  frame_.auStack_1a[1] = 0;
  frame_.auStack_1a[2] = 0;
  frame_.auStack_1a[3] = 0;
  frame_.auStack_1a[4] = 0;
  frame_.auStack_1a[5] = 0;
  frame_.auStack_1a[6] = 0;
  frame_.auStack_1a[7] = 0;
  frame_.auStack_1a[8] = 0;
  frame_.auStack_4a[0] = 0x26;
  frame_.auStack_4a[1] = 0x4b;
  frame_.auStack_4a[2] = 0xf;
  frame_.auStack_4a[3] = 0xea;
  frame_.auStack_4a[4] = 0xd6;
  frame_.auStack_4a[5] = 0x40;
  frame_.auStack_4a[6] = 0x40;
  frame_.auStack_4a[7] = 0xca;
  frame_.auStack_4a[8] = 0xf6;
  frame_.uStack_36 = 0xfe;
  frame_.uStack_34 = 0xf;
  frame_.uStack_32 = 0xfe;
  frame_.uStack_30 = 5;
  frame_.uStack_2e = 0xfe;
  frame_.uStack_2c = 5;
  frame_.uStack_2a = 0xfe;
  frame_.uStack_28 = 5;
  frame_.uStack_26 = 0xfe;
  frame_.uStack_24 = 0xf;
  frame_.uStack_22 = 0xff;
  frame_.uStack_20 = 0;
  frame_.uStack_1e = 0xff;
  frame_.uStack_1c = 0;
  iVar2 = 2;
  iVar1 = 0;
  do {
    *(uint16_t *)((int)frame_.auStack_1a + iVar1) = *(uint16_t *)((int)frame_.auStack_4a + iVar1);
    *(uint16_t *)((int)frame_.auStack_1a + iVar1 + 2) = *(uint16_t *)((int)frame_.auStack_4a + iVar1 + 2);
    iVar2 = iVar2 + -1;
    *(uint16_t *)((int)frame_.auStack_1a + iVar1 + 4) = *(uint16_t *)((int)frame_.auStack_4a + iVar1 + 4);
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  empty_stub_104ef29e(0);
  return;
}

/* @k10d forward_params_to_subroutine @ 0x104ef27e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Passes its five arguments to dispatch_parameter_update with the second and fifth
 *   arguments swapped.
 * summary:
 *   This function is a thin wrapper that calls dispatch_parameter_update. It forwards
 *   param_1+0x10, param_3, param_4, param_5, and param_2 to the callee. No other operations
 *   or side effects are visible in the pseudocode.
 * @end */

void forward_params_to_subroutine(int param_1,ushort *param_2,ushort *param_3,int param_4,int param_5)

{
  dispatch_parameter_update(param_1 + 0x10,param_3,param_4,param_5,param_2);
  return;
}

/* @k10d empty_stub_104ef29e @ 0x104ef29e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t empty_stub_104ef29e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_ten_param_calls @ 0x104ef2a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void dispatch_ten_param_calls(int param_1,uint16_t *param_2)

{
  prime_b2y_lut_set_reg_0140((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(*param_2));
  prime_b2y_lut_set_reg_0142((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[3]));
  prime_b2y_lut_set_reg_0144((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[1]));
  prime_b2y_lut_set_reg_0146((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[2]));
  prime_sensor_fe_set_reg_8102_2((uint32_t)(*(uint32_t *)(param_1 + 8)), (ushort)(0));
  prime_b2y_lut_set_reg_0100((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[4]), (int)(0));
  prime_b2y_lut_set_reg_0102((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[7]), (int)(0));
  prime_b2y_lut_set_reg_0104((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[5]), (int)(0));
  prime_b2y_lut_set_reg_0106((uint32_t)(*(uint32_t *)(param_1 + 4)), (ushort)(param_2[6]), (int)(0));
  return;
}

/* @k10d cls_105c2e20_new @ 0x104ef340
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105c2e20; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2e20 (vtable 0x105c2e20, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105c2e20; returns param_1
 * @end */

uint32_t * cls_105c2e20_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105c2e20/*ROM*/;
    param_1[1] = 0x105c2e50/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 5)));
  }
  return param_1;
}

/* @k10d cls_105c2e20_delete @ 0x104ef3a0
 * name: verified (structural evidence: stores vtable 0x105c2e20 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2e20 (vtable 0x105c2e20): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2e20 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105c2e20": ignoring multiple overlapping fields */

void cls_105c2e20_delete(cls_105c2e20 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2e20 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2e20/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105c2e50/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_virtual_call_104ef3fc @ 0x104ef3fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105c2e20": ignoring multiple overlapping fields */

uint32_t init_object_with_virtual_call_104ef3fc(cls_105c2e20 *param_1)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xc2);
  ((uint32_t *)&(param_1->field_0x4))[3] = (uint32_t)(puVar2);
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[2]);
  iVar3 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar3))[3].fn)((char*)puVar2 + ((vtbl_entry*)(iVar3))[3].adj + 4,&param_1->field_0x4,0x80000014/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x14))[1]), 1, 1);
  return 1;
}

/* @k10d clear_flag_if_set_104ef454 @ 0x104ef454
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105c2e20": ignoring multiple overlapping fields */

uint32_t clear_flag_if_set_104ef454(cls_105c2e20 *param_1)

{
  int iVar1;
  
  iVar1 = img_engine_400d_is_enabled(((uint32_t *)&(param_1->field_0x4))[3]);
  if (iVar1 != 0) {
    img_engine_400d_set_enable(((uint32_t *)&(param_1->field_0x4))[3],0);
  }
  return 1;
}

/* @k10d invoke_virtual_slot_4_on_nested_object_104ef480 @ 0x104ef480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105c2e20": ignoring multiple overlapping fields */

void invoke_virtual_slot_4_on_nested_object_104ef480(cls_105c2e20 *param_1)

{
  int iVar1;
  void *puVar2;
  
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[2]);
  iVar1 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar1))[4].fn)((char*)puVar2 + ((vtbl_entry*)(iVar1))[4].adj + 4,&param_1->field_0x4);
  return;
}

/* @k10d call_helper_on_offset_field_104ef4a4 @ 0x104ef4a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls invoke_virtual_slot_two_104272e4 on a field at offset 0x14 when param_2 matches a
 *   specific constant.
 * summary:
 *   Checks if param_2 equals 0x80000014 (the two's complement of -0x7fffffec). If true, it
 *   invokes invoke_virtual_slot_two_104272e4 with the address of the field at offset 0x14
 *   in the object pointed to by param_1, along with constants 0x10d0001 and 0. Returns 0
 *   unconditionally. The function is virtual slot 5 of cls_105c2e20.
 * @end */

/* WARNING: Struct "cls_105c2e20": ignoring multiple overlapping fields */

uint32_t call_helper_on_offset_field_104ef4a4(cls_105c2e20 *param_1,int param_2)

{
  if (param_2 == -0x7fffffec) {
    async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)&param_1->field_0x14,0x10d0001,0);
  }
  return 0;
}

/* @k10d write_exposure_params_to_mmio @ 0x104ef4cc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a series of exposure and sensor parameters from a struct to an MMIO device via a
 *   sequence of setter calls.
 * summary:
 *   The function takes a pointer to a device context (param_1) and a parameter struct
 *   (param_2). It extracts the device handle from param_1+0x10 and calls a series of
 *   functions at addresses 0x1044cf6e through 0x1044d49c, passing individual fields from
 *   param_2. It specifically maps an integer field at param_2+4 to specific values (0,
 *   0x400, 0x600, 0x200) before writing it, and splits several 32-bit fields into high and
 *   low 16-bit parts. The specific subsystem (e.g., AE, sensor) is not identifiable from
 *   the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) void write_exposure_params_to_mmio(int param_1,uint8_t *param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  int iVar5;
  
  img_engine_400d_set_ctrl02_field_a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(*param_2));
  img_engine_400d_set_ctrl02_field_b((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[1]));
  img_engine_400d_set_ctrl02_field_c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[2]));
  img_engine_400d_set_ctrl02_field_d((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[3]));
  iVar5 = *(int *)(param_2 + 4);
  if (iVar5 == 0) {
    uVar4 = 0;
  }
  else if (iVar5 == 1) {
    uVar4 = 0x400;
  }
  else if (iVar5 == 2) {
    uVar4 = 0x600;
  }
  else {
    if (iVar5 != 3) goto LAB_104ef552;
    uVar4 = 0x200;
  }
  img_engine_400d_set_ctrl02_mode((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar4));
LAB_104ef552:
  img_engine_400d_set_reg_0010((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 8)));
  img_engine_400d_set_reg_0012((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 10)));
  img_engine_400d_set_reg_0014((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0xc)));
  img_engine_400d_set_reg_0018((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x10)));
  img_engine_400d_set_reg_0020((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x14)));
  img_engine_400d_set_reg_0024((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x18)));
  img_engine_400d_set_reg_0028((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x1c)));
  img_engine_400d_set_reg_002c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x20)));
  img_engine_400d_set_reg_0040((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x24)));
  img_engine_400d_set_reg_0042((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x26)));
  img_engine_400d_set_reg_0044((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x28)));
  img_engine_400d_set_reg_0046((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2a)));
  img_engine_400d_set_reg_0048((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2c)));
  img_engine_400d_set_reg_004a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2e)));
  img_engine_400d_set_reg_004c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x30)));
  img_engine_400d_set_reg_004e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x32)));
  uVar4 = *(uint32_t *)(param_1 + 0x10);
  uVar1 = param_2[0x34];
  uVar2 = param_2[0x35];
  uVar3 = param_2[0x36];
  img_engine_400d_set_regs_0070_0072((uint32_t)(uVar4), (ushort)(uVar1), (short)(uVar2), (short)(uVar3), (byte)(param_2[0x37]));
  img_engine_400d_set_reg_0050((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x38) >> 0x10));
  img_engine_400d_set_reg_0052((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x38) & 0xffff));
  img_engine_400d_set_reg_0060((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x3c) >> 0x10));
  img_engine_400d_set_reg_0062((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x3c) & 0xffff));
  img_engine_400d_set_reg_0064((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x40) >> 0x10));
  img_engine_400d_set_reg_0066((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x40) & 0xffff));
  img_engine_400d_set_reg_0068((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x44) >> 0x10));
  img_engine_400d_set_reg_006a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x44) & 0xffff));
  img_engine_400d_set_reg_006c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x48) >> 0x10));
  img_engine_400d_set_reg_006e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x48) & 0xffff));
  img_engine_400d_set_reg_0074((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4c]));
  img_engine_400d_set_reg_0075((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4e]));
  img_engine_400d_set_reg_0076((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x50]));
  img_engine_400d_set_reg_0077((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x52]));
  img_engine_400d_set_reg_0078((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4d]));
  img_engine_400d_set_reg_0079((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4f]));
  img_engine_400d_set_reg_007a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x51]));
  img_engine_400d_set_reg_007b((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x53]));
  return;
}

/* @k10d init_object_with_four_calls_104ef7b8 @ 0x104ef7b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling four helper functions on its fields and a global
 *   pointer.
 * summary:
 *   The function takes an object pointer (param_1) and two additional parameters. It calls
 *   set_pointer_and_clear_flag on the field at offset 0x14 with param_2, calls
 *   write_exposure_params_to_mmio with the object and param_3, calls aeev_set_irq_enable_bit
 *   with the field at offset 0xc and constants, and finally invokes a function pointer
 *   stored at 0x1044d0aa using the field at offset 0x10. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as a sequence of initialization
 *   or setup calls on object fields.
 * @end */

void init_object_with_four_calls_104ef7b8(int param_1,int param_2,void *param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),(void *)param_2);
  write_exposure_params_to_mmio(param_1,param_3);
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0xc),-0x7fffffec,0);
  img_engine_400d_start_trigger((uint32_t)(*(uint32_t *)(param_1 + 0x10)));
  return;
}

/* @k10d release_object_resources_104ef7f8 @ 0x104ef7f8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Releases or resets three fields of an object passed in param_1 by calling three helper
 *   functions.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs cleanup or reset
 *   operations on three distinct members. It calls aeev_set_irq_mask_by_channel with the member
 *   at offset 0xc and constants -0x7fffffec and 0. It then calls an unknown function at
 *   0x1044d0c2 with the member at offset 0x10. Finally, it calls delete_signal_semaphore
 *   with the member at offset 0x14. The specific roles of these members and the helpers are
 *   not determinable from the provided pseudocode and callee names.
 * @end */

void release_object_resources_104ef7f8(int param_1)

{
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0xc),-0x7fffffec,0);
  img_engine_400d_stop_trigger((uint32_t)(*(uint32_t *)(param_1 + 0x10)));
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14));
  return;
}

/* @k10d cls_105c2e90_new @ 0x104ef830
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105c2e90; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2e90 (vtable 0x105c2e90, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105c2e90; returns param_1
 * @end */

uint32_t * cls_105c2e90_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x4c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    *param_1 = 0x105c2e90/*ROM*/;
    param_1[1] = 0x105c2ec0/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 10)));
    param_1[0xc] = 0;
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(param_1 + 0xd));
    param_1[0xf] = 0;
    *(uint16_t *)(param_1 + 0x10) = 0;
    *(uint8_t *)((int)param_1 + 0x42) = 0;
    param_1[0x11] = 0;
    *(uint8_t *)(param_1 + 0x12) = 0;
  }
  return param_1;
}

/* @k10d cls_105c2e90_delete @ 0x104ef8ce
 * name: verified (structural evidence: stores vtable 0x105c2e90 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2e90 (vtable 0x105c2e90): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2e90 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c2e90_delete(cls_105c2e90 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2e90 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2e90/*ROM*/);
    param_1->field_0x4 = 0x105c2ec0/*ROM*/;
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(&param_1->field_0x34), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x28), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d populate_object_from_globals @ 0x104ef938
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Fills a 0x4c-byte object structure with values retrieved from several global state
 *   accessors.
 * summary:
 *   The function writes multiple 32-bit values into the object pointed to by param_1 at
 *   offsets 0xc through 0x44. It retrieves these values by calling
 *   cpucom_channel_mgr_get_instance (five times),
 *   cpucom_cam_ctrl_mgr_instance, camera_settings_mgr_get_instance,
 *   media_root_mgr_get_instance, and get_or_init_heap_block. It also calls wait_flg_obj to
 *   initialize a sub-structure at offset 0x28 with a zero argument. The function returns 1
 *   upon completion.
 * @end */

uint32_t populate_object_from_globals(cls_105c2e90 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x8 = *(uint32_t *)(iVar1 + 0x1c);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x10 = *(uint32_t *)(iVar1 + 8);
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  param_1->field_0x20 = *(uint32_t *)(iVar1 + 4);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x14 = *(uint32_t *)(iVar1 + 0xc);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x18 = *(uint32_t *)(iVar1 + 0x14);
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x1c = *(uint32_t *)(iVar1 + 0x20);
  iVar1 = camera_settings_mgr_get_instance();
  param_1->field_0xc = *(uint32_t *)(iVar1 + 8);
  iVar1 = media_root_mgr_get_instance();
  param_1->field_0x30 = *(uint32_t *)(iVar1 + 4);
  uVar2 = get_or_init_heap_block();
  param_1->field_0x44 = uVar2;
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x28), 0);
  return 1;
}

/* @k10d copy_field_from_global_struct @ 0x104ef9e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_field_from_global_struct(cls_105c2e90 *param_1)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
  param_1->field_0x24 = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d empty_stub_104efa00 @ 0x104efa00
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 255_debug_menu_settings (address-natural: after copy_field_from_global_struct 0x104ef9e2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104efa00(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d validate_event_id_and_set_flag @ 0x104efa02
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Validates an event ID against a large set of allowed values and sets a flag in an
 *   object if valid.
 * summary:
 *   The function performs a complex series of comparisons on param_2 to check if it matches
 *   one of many specific hexadecimal constants (event IDs). If the ID is not in the allowed
 *   set, it returns 0 immediately. If the ID is valid, it calls set_flg_obj on a pointer
 *   derived from param_1 (offset 0x28) and then returns 0. One specific branch also calls
 *   empty_stub_function_103b76f0 before proceeding to the flag-setting logic.
 * @end */

/* WARNING: Instruction at (ram,0x104efa16) overlaps instruction at (ram,0x104efa14)
    */

uint32_t validate_event_id_and_set_flag(cls_105c2e90 *param_1,int param_2)

{
  if (param_2 != 0xa0015) {
    if (param_2 < 0xa0016) {
      if (param_2 != 0xa000a) {
        if (0xa000a < param_2) {
          if (param_2 != 0xa000f) {
            if (param_2 < 0xa0010) {
              if ((((param_2 != 0xa000b) && (param_2 != 0xa000c)) && (param_2 != 0xa000d)) &&
                 (param_2 != 0xa000e)) {
                return 0;
              }
            }
            else if (param_2 != 0xa0012) {
              if (param_2 < 0xa0013) {
                if ((param_2 != 0xa0010) && (param_2 != 0xa0011)) {
                  return 0;
                }
              }
              else if ((param_2 != 0xa0013) && (param_2 != 0xa0014)) {
                return 0;
              }
            }
          }
          goto code_r0x104efcf8;
        }
        if (param_2 != 0xa0004) {
          if (param_2 < 0xa0005) {
            if (param_2 == 0x10036) goto code_r0x104efcf8;
            if (((param_2 != 0xa0001) && (param_2 != 0xa0002)) && (param_2 != 0xa0003)) {
              return 0;
            }
          }
          else if (param_2 != 0xa0007) {
            if (param_2 < 0xa0008) {
              if ((param_2 != 0xa0005) && (param_2 != 0xa0006)) {
                return 0;
              }
            }
            else if ((param_2 != 0xa0008) && (param_2 != 0xa0009)) {
              return 0;
            }
          }
        }
      }
      console_trace_enter_noop(0);
    }
    else if (param_2 != 0x1040009) {
      if (param_2 < 0x104000a) {
        if (param_2 != 0x1040003) {
          if (param_2 < 0x1040004) {
            if ((((param_2 != 0xa0016) && (param_2 != 0x1020002)) && (param_2 != 0x1040001)) &&
               (param_2 != 0x1040002)) {
              return 0;
            }
          }
          else if (param_2 != 0x1040006) {
            if (param_2 < 0x1040007) {
              if ((param_2 != 0x1040004) && (param_2 != 0x1040005)) {
                return 0;
              }
            }
            else if ((param_2 != 0x1040007) && (param_2 != 0x1040008)) {
              return 0;
            }
          }
        }
      }
      else if (param_2 != 0x1040011) {
        if (param_2 < 0x1040012) {
          if (param_2 != 0x104000c) {
            if (param_2 < 0x104000d) {
              if ((param_2 != 0x104000a) && (param_2 != 0x104000b)) {
                return 0;
              }
            }
            else if ((param_2 != 0x104000d) && (param_2 != 0x104000e)) {
              return 0;
            }
          }
        }
        else if (param_2 != 0x1070001) {
          if (param_2 < 0x1070002) {
            if ((param_2 != 0x1040012) && (param_2 != 0x1040013)) {
              return 0;
            }
          }
          else if ((param_2 != 0x1080001) && (param_2 != 0x1090001)) {
            return 0;
          }
        }
      }
    }
  }
code_r0x104efcf8:
  /* stock enters this tail from each group with its own bit in r5 (sim_case_table.py --func) */
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x28), param_2 == 0x10036 ? 0x2 :
              param_2 == 0x1020002 ? 0x8 :
              (0xa0001 <= param_2 && param_2 <= 0xa000a) ? 0x4 : 0x1);
  return 0;
}

