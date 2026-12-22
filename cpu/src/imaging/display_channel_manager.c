/* Target #178 Phase A: DisplayChannelManager (269_display_channel_manager) verbatim consolidation (117 -> 1).
 * 0x10506c36..0x1050d12e consolidated from cpu/src/269_display_channel_manager/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_pipeline_clients.h"
#include "ae_metering_sensor_ops.h"
#include "imgp_engine_scheduler.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"
#include "prime_resize_dma_driver.h"
#include "cpucom_poll_timeout.h"
#include "prime_ccd_dma_driver.h"
#include "spi_context_ops.h"
#include "rtos_mutex.h"
#include "rtos_event_flag.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "rtos_msg_task.h"
#include "exif_image_slot_table.h"
#include "dcf_file_info.h"
#include "fat_dev_ctx.h"
#include "rtos_cyclic.h"
#include "ae_register_writer_ops.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "fat_drive_desc.h"
#include "syscall_traps.h"
#include "rtos_semaphore.h"
#include "service_registry.h"
#include "rtos_heap_pool.h"
#include "rtos_task.h"
#include "calendar_date.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"
#include "prime_b2y_lut_driver.h"

/* @k10d call_two_helpers_on_object_10506c36 @ 0x10506c36
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the object pointer and a field at offset 0x18.
 * summary:
 *   The function takes a single pointer argument and calls
 *   spc_release_object_at_offset_0x18_10506c0c with it. It then dereferences the pointer at
 *   offset 0x18 and passes that value to cpucom_poll_timeout_rst_low. No other operations or
 *   side effects are visible in the pseudocode.
 * @end */

void call_two_helpers_on_object_10506c36(int param_1)

{
  spc_release_object_at_offset_0x18_10506c0c(param_1);
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_on_field_0x18_10506c50 @ 0x10506c50
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to
 *   cpucom_poll_timeout_rdy_disable_irq.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0x18 and forwards that value as
 *   the sole argument to cpucom_poll_timeout_rdy_disable_irq. It is called from several sites,
 *   including execute_capture_sequence, but the callee's role is unknown, so no camera-
 *   subsystem meaning can be assigned. No other side effects are visible in this function.
 * @end */

void call_helper_on_field_0x18_10506c50(int param_1)

{
  cpucom_poll_timeout_rdy_disable_irq((CpucomPollTimeout *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)));
  return;
}

/* @k10d signal_twai_flag_object @ 0x10506c62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void signal_twai_flag_object(int param_1)

{
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1c)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d clear_twai_flag @ 0x10506c82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_twai_flag(int param_1)

{
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1c)), 2, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d query_object_property_slot3 @ 0x10506ca2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to it, and returns the result
 *   of virtual slot 3.
 * summary:
 *   Allocates a stack instance of cls_105a6eac. Calls
 *   cpucom_status_get_pkt_at with the value at offset 0x14 of param_1 and
 *   the new object. Invokes virtual method slot 3 (cpucom_status_at_pkt_has_field) on the object
 *   with argument 7. Deletes the object and returns the result of the virtual call.
 * @end */

uint32_t query_object_property_slot3(int param_1)

{
  uint32_t uVar1;
  cls_105a6eac cStack_10;
  
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x14)),&cStack_10);
  uVar1 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 7);
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return uVar1;
}

/* @k10d cls_105d518c_new @ 0x10506cea
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105d518c; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d518c (vtable 0x105d518c, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105d518c; returns param_1
 * @end */

uint32_t * cls_105d518c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d518c/*ROM*/;
    param_1[1] = 0x105d51bc/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 5)));
  }
  return param_1;
}

/* @k10d cls_105d518c_delete @ 0x10506d4a
 * name: verified (structural evidence: stores vtable 0x105d518c to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d518c (vtable 0x105d518c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d518c to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d518c": ignoring multiple overlapping fields */

void cls_105d518c_delete(cls_105d518c *param_1,uint param_2)

{
  if (param_1 != (cls_105d518c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d518c/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d51bc/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_event_id @ 0x10506da6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by storing a value from a helper and invoking a virtual method
 *   with a fixed ID.
 * summary:
 *   The function calls get_or_init_sram_buffer_104277bc to get a pointer, then passes it
 *   and the constant 199 to read_table_entry_field, storing the result at offset 0xc of the
 *   object. It then performs a virtual call on an object pointer found at offset 0x10 (slot
 *   3) with arguments including the object's offset 4 and the constant 0x8000000d. Finally,
 *   it calls forward_three_args_to_helper_10459edc with a pointer to offset 0x18 and two
 *   1s, returning 1.
 * @end */

/* WARNING: Struct "cls_105d518c": ignoring multiple overlapping fields */

uint32_t init_object_with_event_id(cls_105d518c *param_1)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,199);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[3]);
  iVar3 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar3))[3].fn)((char*)puVar2 + ((vtbl_entry*)(iVar3))[3].adj + 4,&param_1->field_0x4,0x8000000d/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x14))[1]), 1, 1);
  return 1;
}

/* @k10d return_constant_one_10506dfe @ 0x10506dfe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10506dfe(void)

{
  return 1;
}

/* @k10d invoke_virtual_slot_4_on_nested_object_10506e02 @ 0x10506e02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d518c": ignoring multiple overlapping fields */

void invoke_virtual_slot_4_on_nested_object_10506e02(cls_105d518c *param_1)

{
  int iVar1;
  void *puVar2;
  
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[3]);
  iVar1 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar1))[4].fn)((char*)puVar2 + ((vtbl_entry*)(iVar1))[4].adj + 4,&param_1->field_0x4);
  return;
}

/* @k10d conditionally_call_helper_with_magic_guard @ 0x10506e26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Calls invoke_virtual_slot_two_104272e4 on a derived pointer only when param_2 matches a
 *   specific constant and param_3 has certain bits set.
 * summary:
 *   The function checks if param_2 equals 0x8000000d (represented as -0x7ffffff3) and if
 *   param_3 has either bit 0 or bit 31 set. If both conditions are true, it calls
 *   invoke_virtual_slot_two_104272e4 with param_1 + 0x14, 0x1010000, and 0. It always
 *   returns 0. The role of the callee and the specific meaning of the magic constants are
 *   not determinable from the provided context.
 * @end */

/* WARNING: Struct "cls_105d518c": ignoring multiple overlapping fields */

uint32_t conditionally_call_helper_with_magic_guard(cls_105d518c *param_1,int param_2,uint param_3)

{
  if ((param_2 == -0x7ffffff3) && ((param_3 & 0x8000000d/*SDRAM*/) != 0)) {
    async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,0x1010000,0);
  }
  return 0;
}

/* @k10d apply_param_struct_to_object @ 0x10506e52
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Maps two index fields to bitmasks and writes many fields from a parameter struct onto
 *   an object via a series of setter calls.
 * summary:
 *   The function takes an object pointer, a data pointer, and a parameter struct. It calls
 *   set_pointer_and_clear_flag on a sub-object at offset 0x14. It then maps the first field
 *   of the parameter struct to a bitmask (0x800, 0x400, 0, 0x8000, 0x100, 0x200) and passes
 *   it to set_bits_12_14_of_dat_400a0020. It maps the second field to another bitmask (0,
 *   0x1000, 0x2000, 0x3000) for set_mmio_bitfield_400a0020. It subsequently calls a series
 *   of functions (set_bit_14_of_dat_400a0020 through write_masked_value_to_mmio_10458556)
 *   passing individual fields from the parameter struct to a sub-object at offset 0xc.
 *   Finally, it conditionally calls dispatch_heap_operation_1045857a,
 *   dispatch_heap_operation_1045888c, and dispatch_heap_operation_10458c40 based on the
 *   mode, and finishes with calls to aeev_set_irq_enable_bit and set_mmio_flag_bit14. The
 *   pattern is a generic configuration application routine where the specific subsystem is
 *   not identifiable from the code alone.
 * @end */

void apply_param_struct_to_object(int param_1,void *param_2,int *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),param_2);
  switch(*param_3) {
  case 0:
    uVar2 = 0x800;
    break;
  case 1:
    uVar2 = 0x400;
    break;
  case 2:
    uVar2 = 0;
    break;
  case 3:
    uVar2 = 0x8000;
    break;
  case 4:
    uVar2 = 0x100;
    break;
  case 5:
    uVar2 = 0x200;
    break;
  default:
    goto switchD_10506e76_default;
  }
  prime_resize_dma_set_mode_bits((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(uint16_t)uVar2);
switchD_10506e76_default:
  iVar1 = param_3[1];
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_10506ede:
    prime_resize_dma_set_channel_bits((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(uint16_t)uVar2);
  }
  else {
    if (iVar1 == 1) {
      uVar2 = 0x1000;
      goto LAB_10506ede;
    }
    if (iVar1 == 2) {
      uVar2 = 0x2000;
      goto LAB_10506ede;
    }
    if (iVar1 == 3) {
      uVar2 = 0x3000;
      goto LAB_10506ede;
    }
  }
  prime_resize_dma_set_mode_flag_bit14((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint8_t *)(param_3 + 2));
  prime_resize_dma_set_src_width((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)(param_3 + 3));
  prime_resize_dma_set_src_height((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)((int)param_3 + 0xe));
  prime_resize_dma_set_src_stride((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)((int)param_3 + 10));
  prime_resize_dma_set_src_addr((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(uint32_t)param_3[4]);
  prime_resize_dma_set_dst_stride((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)(param_3 + 5));
  prime_resize_dma_set_dst_addr((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(uint32_t)param_3[6]);
  iVar1 = param_3[1];
  uVar2 = 0;
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    if (iVar1 == 1) {
      uVar2 = 0x1000;
      iVar1 = *param_3;
      goto LAB_10506f8a;
    }
    if (iVar1 == 2) {
      uVar2 = 0x2000;
      iVar1 = *param_3;
      goto LAB_10506f8a;
    }
    if (iVar1 != 3) {
      iVar1 = *param_3;
      goto LAB_10506f8a;
    }
    uVar2 = 0x3000;
  }
  iVar1 = *param_3;
LAB_10506f8a:
  if ((iVar1 != 0) && (iVar1 != 1)) {
    if (iVar1 != 5) {
      prime_resize_dma_write_lut_a((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(int32_t)uVar2,(const uint16_t *)(uintptr_t)param_3[7]);
      prime_resize_dma_write_lut_b((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(int32_t)uVar2,(const uint16_t *)(uintptr_t)param_3[8]);
    }
    if (*param_3 != 4) {
      prime_resize_dma_write_lut_c((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),(int32_t)uVar2,(const uint16_t *)(uintptr_t)param_3[9]);
    }
  }
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x10),-0x7ffffff3,0);
  prime_resize_dma_set_run((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),1);
  return;
}

/* @k10d reset_object_three_fields @ 0x10506ffa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Resets three fields of a struct by calling three helper functions on offsets 0x10, 0xc,
 *   and 0x14.
 * summary:
 *   The function takes a pointer to a struct and calls three unnamed helpers on specific
 *   offsets. It passes the value at offset 0x10 to aeev_set_irq_mask_by_channel with constants
 *   -0x7ffffff3 and 1, passes the value at offset 0xc to set_mmio_flag_bit14 with 0, and
 *   passes the address of offset 0x14 to delete_signal_semaphore. The specific roles of
 *   these helpers and the struct are unknown.
 * @end */

void reset_object_three_fields(int param_1)

{
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x10),-0x7ffffff3,1);
  prime_resize_dma_set_run((PrimeResizeDmaDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14));
  return;
}

/* @k10d copy_structured_record_10507034 @ 0x10507034
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void copy_structured_record_10507034(uint8_t *param_1,void *param_2)

{
  uint8_t uVar2;
  uint32_t uVar1;
  
  uVar2 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)(param_2));
  *param_1 = uVar2;
  uVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)((int)param_2));
  param_1[1] = (char)uVar1;
  uVar2 = fat_drive_desc_is_present((FatDriveDesc *)(uintptr_t)((int)(param_2)));
  param_1[2] = uVar2;
  param_1[3] = *(uint8_t *)((int)param_2 + 1);
  param_1[4] = *(uint8_t *)((int)param_2 + 2);
  param_1[5] = *(uint8_t *)((int)param_2 + 3);
  param_1[6] = *(uint8_t *)((int)param_2 + 4);
  param_1[7] = *(uint8_t *)((int)param_2 + 5);
  return;
}

/* @k10d FUN_10507092 @ 0x10507092
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 269_display_channel_manager (address-natural: after copy_structured_record_10507034 0x10507034)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10507092(int param_1,uint32_t param_2)

{
  *(uint8_t *)(param_1 + 8) = 1;
  *(uint32_t *)(param_1 + 0xc) = param_2;
  return;
}

/* @k10d FUN_1050709e @ 0x1050709e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 269_display_channel_manager (address-natural: after FUN_10507092 0x10507092)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1050709e(int param_1)

{
  *(uint8_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  return;
}

/* @k10d FUN_105070aa @ 0x105070aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 269_display_channel_manager (address-natural: after copy_structured_record_10507034 0x10507034)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_105070aa(uint8_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  return;
}

/* @k10d check_struct_has_nonzero_bytes @ 0x105070de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

bool check_struct_has_nonzero_bytes(int param_1)

{
  return *(char *)(param_1 + 0x11) != '\0' ||
         (*(char *)(param_1 + 0x10) != '\0' ||
         (*(char *)(param_1 + 7) != '\0' ||
         (*(char *)(param_1 + 6) != '\0' ||
         ((*(char *)(param_1 + 4) != '\0' ||
          (*(char *)(param_1 + 1) == '\0' || *(char *)(param_1 + 3) == '\0')) ||
         *(char *)(param_1 + 5) == '\0'))));
}

/* @k10d cls_105d51fc_new @ 0x10507150
 * name: verified (structural evidence: heap_alloc(0x330) when NULL; stores vtable 0x105d51fc; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d51fc (vtable 0x105d51fc, 0x330 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x330) when NULL; stores vtable 0x105d51fc; returns param_1
 * @end */

uint32_t * cls_105d51fc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x330), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)(param_1 + 2));
    *param_1 = 0x105d51fc/*ROM*/;
    param_1[1] = 0x105d5234/*ROM*/;
    param_1[6] = 0x105d524c/*ROM*/;
    get_lens_fw_update_status((char *)param_1 + 0x24, 2, 0x34, (vec_ctor_fn)alloc_and_zero_struct_10508a50);
    param_1[0x23] = 0;
    param_1[0x24] = 0;
    dcf_file_info_new((DcfFileInfo *)(param_1 + 0x25));
    fat_dev_ctx_new((FatDevCtx *)(uintptr_t)((cls_105aae7c *)(param_1 + 0x71)));
    exif_image_slot_table_new((ExifImageSlotTable *)(uintptr_t)(param_1 + 0xb9));
    param_1[0xbf] = 0;
    param_1[0xc0] = 0;
    param_1[0xc1] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(param_1 + 0xc2)));
    param_1[0xc4] = 0;
    param_1[0xc5] = 0;
    param_1[0xc6] = 0;
    *(uint8_t *)(param_1 + 199) = 0;
    *(uint8_t *)((int)param_1 + 0x31d) = 0;
    param_1[200] = 0;
    param_1[0xc9] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0xca)));
  }
  return param_1;
}

/* @k10d cls_105d51fc_delete @ 0x10507246
 * name: verified (structural evidence: stores vtable 0x105d51fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d51fc (vtable 0x105d51fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d51fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d51fc_delete(cls_105d51fc *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_14[2];
  
  puVar1 = (uint32_t *)auStack_14;
  if (param_1 != (cls_105d51fc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d51fc/*ROM*/);
    param_1->field_0x4 = 0x105d5234/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d524c/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x328), 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x308, 2);
    exif_image_slot_table_delete((ExifImageSlotTable *)(uintptr_t)(&param_1->field_0x2e4),2);
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)&param_1->field_0x1c4), 2);
    dcf_file_info_delete((DcfFileInfo *)&param_1->field_0x94,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x24 + (uint32_t)param_1,0x2,0x34,(void *)free_object_if_flag_set_10508ac0,0);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_three_pools @ 0x1050731a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x330-byte object by allocating three memory pool blocks and setting
 *   initial state flags.
 * summary:
 *   The function takes an object pointer (param_1) and performs initialization. It calls
 *   two unknown setup functions on offsets 0x328 and 0x308. It then allocates three blocks
 *   from the system heap using mempool_get_block, storing the pointers at offsets 0x310,
 *   0x314, and 0x318. It sets offset 0x24 to 0 and offset 0x58 to 1. Finally, it calls
 *   rtos_task_alloc_and_create with parameters (0xe, 0x1000, 4) on offset 8 and returns 1.
 *   The specific camera subsystem is not identifiable from the provided callees.
 * @end */

uint32_t init_object_with_three_pools(cls_105d51fc *param_1)

{
  void *pvVar1;
  void *pvVar2;
  uint32_t uVar3;
  uint8_t uStack_9;
  
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x328), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x308, 1, 0x1f);
  pvVar1 = (void *)get_system_heap();
  pvVar2 = (void *)return_constant_0x33((uint32_t)(&uStack_9));
  uVar3 = mempool_get_block((RtosHeapPool *)pvVar1,pvVar2,0);
  param_1->field_0x310 = uVar3;
  pvVar1 = (void *)get_system_heap();
  pvVar2 = (void *)return_constant_0x5468((uint32_t)(&uStack_9));
  uVar3 = mempool_get_block((RtosHeapPool *)pvVar1,pvVar2,0);
  param_1->field_0x314 = uVar3;
  pvVar1 = (void *)get_system_heap();
  pvVar2 = (void *)call_subroutine_and_return_0x2026((uint32_t)(&uStack_9));
  uVar3 = mempool_get_block((RtosHeapPool *)pvVar1,pvVar2,0);
  param_1->field_0x318 = uVar3;
  param_1->field_0x24 = 0;
  param_1->field_0x58 = 1;
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xe,0x1000,4);
  return 1;
}

/* @k10d call_helper_with_constant_args_105073ee @ 0x105073ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper to obtain a pointer, then passes it with constants 0xf and 0 to a second
 *   helper, returning 1.
 * summary:
 *   The function calls get_or_init_singleton_object_1051d40e to get a pointer, then calls
 *   update_camera_state_flags with that pointer, 0xf, and 0. It unconditionally returns 1.
 *   The callees are unnamed, so the specific subsystem role is not determinable from the
 *   pseudocode alone.
 * @end */

uint32_t call_helper_with_constant_args_105073ee(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0xf,0);
  return 1;
}

/* @k10d release_three_heap_blocks @ 0x1050740a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void release_three_heap_blocks(cls_105d51fc *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x310);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x314);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x318);
  return;
}

/* @k10d set_status_flag_by_code @ 0x10507458
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Maps a numeric code to a specific bit in a status word within a sub-object array and
 *   sets it.
 * summary:
 *   The function first calls dispatch_mode_update_request_10507fb0 to determine an index or
 *   validity. It then calculates a pointer to a sub-object (stride 0x34) based on a count
 *   at offset 0x8c. Depending on the value of param_2 (e.g., 0x10000, 0x10002, 0x10008,
 *   0x42000), it sets a specific bit (1, 2, 4, 8, 0x10, 0x20, 0x40) in the word at offset
 *   0x30 of that sub-object. Finally, it calls set_flg_obj on a flag object at offset
 *   0x328.
 * @end */

uint32_t set_status_flag_by_code(cls_105d51fc *param_1,int param_2,int *param_3)

{
  uint32_t *status;
  uint32_t bit;
  int iVar3;

  iVar3 = dispatch_mode_update_request_10507fb0((int)(param_1),(int *)(param_3));
  status = (uint32_t *)0x0;
  if ((int)param_1->field_0x8c < 2) {
    status = &param_1->field_0x24 + param_1->field_0x8c * 0xd;
  }
  if ((iVar3 == 0) && (status != (uint32_t *)0x0)) {
    status[0xc] = 0;
  }
  /* stock: every case jumps into one shared tail with its own bit in r5 (set in the branch delay
     slot), whether or not the request succeeded; an unknown code returns without raising a flag */
  switch (param_2) {
  case 0x10000: bit = 0x01; break;
  case 0x10002: bit = 0x02; break;
  case 0x10003: bit = 0x04; break;
  case 0x42000: bit = 0x08; break;
  case 0x10036: bit = 0x10; break;
  case 0x1000f: bit = 0x20; break;
  case 0x10008: bit = 0x40; break;
  default: return 0;
  }
  if ((iVar3 != 0) && (status != (uint32_t *)0x0)) {
    status[0xc] |= bit;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x328), bit);
  return 0;
}

/* @k10d dispatch_event_by_type_105076d8 @ 0x105076d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches an event based on its type ID (0x800001-0x800004) and invokes a virtual
 *   callback on the event object.
 * summary:
 *   The function checks two flag bytes at offsets 0x31c and 0x31d of the object. If both
 *   are zero, it performs type-specific actions (calling helpers like
 *   process_four_parameter_blocks or invoke_object_method_chain) before invoking a virtual
 *   method (slot 2) on the event object pointed to by param_2. If the flags are set, it
 *   skips the helper calls and directly invokes the virtual callback. The virtual call
 *   passes the event type and a status parameter derived from the event data.
 * @end */

/* WARNING: Instruction at (ram,0x10507704) overlaps instruction at (ram,0x10507702)
    */

void dispatch_event_by_type_105076d8(cls_105d51fc *param_1,int *param_2)

{
  bool bVar1;
  bool bVar2;
  void *pvVar3;
  int iVar4;
  int iVar5;
  
  if ((param_1->field_0x31c == '\0') && (param_1->field_0x31d == '\0')) {
    if (param_2[2] == 0x800001) {
      iVar5 = param_2[1];
      if (iVar5 != 0) {
        process_four_parameter_blocks((int)(param_1),(int *)(iVar5));
        if ((*(char *)(iVar5 + 8) == '\0') && (*(char *)(iVar5 + 9) == '\0')) {
          bVar1 = false;
        }
        else {
          bVar1 = true;
        }
        if ((*(char *)(iVar5 + 0x14) == '\0') && (*(char *)(iVar5 + 0x15) == '\0')) {
          bVar2 = false;
        }
        else {
          bVar2 = true;
        }
        if (bVar1) {
          init_entry_and_dispatch((int)(param_1),(int)(0));
        }
        if (bVar2) {
          init_entry_and_dispatch((int)(param_1),(int)(1));
        }
      }
      iVar5 = *(int *)*param_2;
      (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800001,param_2[3]);
    }
    else {
      if (param_2[2] == 0x800002) {
        if (param_2[1] != 0) {
          invoke_object_method_chain((int)(param_1),(uint32_t *)param_2[1]);
        }
        iVar5 = *(int *)*param_2;
        (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800002,param_2[3]);
        return;
      }
      if (param_2[2] != 0x800003) {
        if (param_2[2] != 0x800004) {
          return;
        }
        iVar4 = update_subobject_state((int)(param_1),(int)(param_2[1]));
        init_entry_and_dispatch((int)(param_1),(int)(param_2[1]));
        iVar5 = *(int *)*param_2;
        (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800004,iVar4 != 0);
        return;
      }
      pvVar3 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar3,0xf,3);
      init_entry_and_dispatch((int)(param_1),(int)(param_2[1]));
      iVar5 = *(int *)*param_2;
      (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800003,0);
    }
    pvVar3 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar3,0xf,0);
    return;
  }
  if (param_2[2] == 0x800001) {
    iVar5 = *(int *)*param_2;
    (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800001,param_2[3]);
    return;
  }
  if (param_2[2] == 0x800002) {
    iVar5 = *(int *)*param_2;
    (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800002,param_2[3]);
    return;
  }
  if (param_2[2] == 0x800003) {
    iVar5 = *(int *)*param_2;
    (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800003,0);
    return;
  }
  if (param_2[2] != 0x800004) {
    return;
  }
  iVar5 = *(int *)*param_2;
  (((vtbl_entry*)(iVar5))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar5))[2].adj,0x800004,0);
  return;
}

/* @k10d FUN_10507948 @ 0x10507948
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 269_display_channel_manager (address-natural: after dispatch_event_by_type_105076d8 0x105076d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10507948(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  return iVar1 + 0x1c;
}

/* @k10d compute_clamped_division_value @ 0x10507960
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint compute_clamped_division_value(uint param_1,int param_2,int param_3,uint32_t param_4,uint param_5,char param_6,
                 char param_7,uint param_8)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  else {
    iVar1 = 0;
  }
  if ((*(char *)(iVar1 + 0x18) == '\0') || (param_6 != '\0')) {
    init_entry_and_dispatch(param_1,0);
  }
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x308)));
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  else {
    iVar1 = 0;
  }
  uVar2 = combine_two_helper_results((char *)(iVar1 + 4),param_3,param_4);
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  else {
    iVar1 = 0;
  }
  uVar3 = get_field_if_flag_set(iVar1 + 4);
  if (param_5 < uVar3) {
    uVar3 = uVar3 - param_5;
    if ((param_7 == '\0') || (param_8 == 0)) {
      if (uVar3 < uVar2) {
        uVar2 = uVar3;
      }
    }
    else {
      uVar2 = 0;
      if (param_8 <= uVar3) {
        uVar4 = call_helper_with_three_args_104ce518(iVar1 + 4,param_3 * param_8,param_4);
        uVar2 = uVar3 / param_8;
        if (uVar4 <= uVar3 / param_8) {
          uVar2 = uVar4;
        }
      }
    }
  }
  else {
    uVar2 = 0;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x308)));
  return uVar2;
}

/* @k10d check_aperture_blade_state @ 0x10507ab0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Checks a specific bit in an aperture control structure and triggers a virtual update if
 *   a related flag is set.
 * summary:
 *   The function inspects a structure at param_1, specifically a field at offset 0x8c which
 *   appears to be an index (0 or 1) into an array of 0x34-byte elements starting at offset
 *   0x24. It calls check_struct_has_nonzero_bytes to check a condition. If the condition is
 *   met (or specific bytes at offsets 0x2c/0x2d are zero), it copies 4 bytes from offset
 *   0x9c to the stack, acquires a lock (eventflag_clr_flg), calls a virtual method (slot
 *   15) on an object at offset 0x2fc, and releases the lock. Finally, it returns true if
 *   bit 6 (0x40) of the word at offset 0x30 of the selected element is clear. The structure
 *   layout and bit check suggest management of aperture blade positions or states.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_aperture_blade_state(int param_1)

{
  int iVar1;
  uint32_t *puVar2;
  int iVar3;
  uint8_t auStack_10 [8];
  
  iVar1 = 0;
  if (*(int *)(param_1 + 0x8c) < 2) {
    iVar1 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
  }
  iVar1 = check_struct_has_nonzero_bytes(iVar1 + 0x1c);
  if (iVar1 == 0) {
    iVar1 = 4;
    do {
      iVar3 = iVar1 + -1;
      auStack_10[iVar3] = *(uint8_t *)(iVar3 + param_1 + 0x9c);
      iVar1 = iVar3;
    } while (iVar3 != 0);
    puVar2 = (uint32_t *)(param_1 + 0x328);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40);
    iVar1 = **(int **)(param_1 + 0x2fc);
    (((vtbl_entry*)(iVar1))[15].fn)
              ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar1))[15].adj,param_1 + 4,
               *(int *)(param_1 + 0x8c) != 0,auStack_10);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x40, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40);
  }
  else {
    iVar1 = 0;
    if (*(int *)(param_1 + 0x8c) < 2) {
      iVar1 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
    }
    if (*(char *)(iVar1 + 0x2d) == '\0') {
      iVar1 = 0;
      if (*(int *)(param_1 + 0x8c) < 2) {
        iVar1 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
      }
      if (*(char *)(iVar1 + 0x2c) == '\0') goto LAB_10507c08;
    }
    iVar1 = 4;
    do {
      iVar3 = iVar1 + -1;
      auStack_10[iVar1 + 3] = *(uint8_t *)(iVar3 + param_1 + 0x9c);
      iVar1 = iVar3;
    } while (iVar3 != 0);
    puVar2 = (uint32_t *)(param_1 + 0x328);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40);
    iVar1 = **(int **)(param_1 + 0x2fc);
    (((vtbl_entry*)(iVar1))[15].fn)
              ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar1))[15].adj,param_1 + 4,
               *(int *)(param_1 + 0x8c) != 0,auStack_10 + 4);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x40, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40);
  }
LAB_10507c08:
  iVar1 = 0;
  if (*(int *)(param_1 + 0x8c) < 2) {
    iVar1 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
  }
  return (*(uint *)(iVar1 + 0x30) & 0x40) == 0;
}

/* @k10d initialize_exposure_state_block @ 0x10507c34
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Copies exposure-related parameters from a source struct into a destination state block
 *   and invokes a virtual method on an embedded object.
 * summary:
 *   The function writes several fields from param_2 (offsets 0xe4, 0x4a8, 0x500, 0x504)
 *   into param_1 (offsets 0x1b4, 0x1b8, 0x1c0, 0x1c2). It calls
 *   dcf_file_info_reset (virtual slot 2) on param_1+0x94 if param_3 is zero.
 *   It performs a virtual call on an object pointer at param_1+0x2fc, passing param_1+4 and
 *   param_1+0x94 as arguments. Finally, it checks a bit in a sub-structure at param_1+0x24
 *   (indexed by param_1+0x8c) and returns the inverse of bit 0.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool initialize_exposure_state_block(int param_1,int param_2,int param_3)

{
  uint32_t *puVar1;
  int iVar2;
  
  if (param_3 == 0) {
    dcf_file_info_reset((DcfFileInfo *)(param_1 + 0x94));
  }
  *(int *)(param_1 + 0x1b4) = *(int *)(param_2 + 0xe4) + 0x164;
  calendar_date_copy((uint16_t *)(param_1 + 0x1b8),(uint16_t *)(*(int *)(param_2 + 0xe4) + 0x4a8));
  *(uint32_t *)(param_1 + 0x98) = *(uint32_t *)(param_1 + 0x90);
  *(uint *)(param_1 + 0xa0) = (uint)(*(int *)(param_1 + 0x8c) != 0);
  *(short *)(param_1 + 0x1c0) = (short)*(uint32_t *)(*(int *)(param_2 + 0xe4) + 0x500);
  *(short *)(param_1 + 0x1c2) = (short)*(uint32_t *)(*(int *)(param_2 + 0xe4) + 0x504);
  puVar1 = (uint32_t *)(param_1 + 0x328);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  iVar2 = **(int **)(param_1 + 0x2fc);
  (((vtbl_entry*)(iVar2))[5].fn)
            ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar2))[5].adj,param_1 + 4,
             param_1 + 0x94);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  iVar2 = 0;
  if (*(int *)(param_1 + 0x8c) < 2) {
    iVar2 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
  }
  return (*(uint *)(iVar2 + 0x30) & 1) == 0;
}

/* @k10d query_exposure_mode_state_10507d2e @ 0x10507d2e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag in an exposure mode entry to determine if a specific exposure mode is
 *   active or valid.
 * summary:
 *   The function selects an entry from an array of 0x34-byte structures based on a count at
 *   param_1+0x8c. It performs a virtual call on an object at param_1+0x2fc, passing
 *   different offsets (param_1+0x1c4 vs param_1+0x94) depending on param_2. It then checks
 *   bit 2 or bit 1 of the 0x30 offset in the selected structure to return 1 or 0. The use
 *   of param_2 to switch between two different data offsets and flag bits suggests it is
 *   distinguishing between two exposure modes (e.g., Tv vs Av) or states.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t query_exposure_mode_state_10507d2e(int param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  int iVar3;
  
  puVar2 = (uint32_t *)(param_1 + 0x328);
  if (param_2 == 0) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
    iVar3 = **(int **)(param_1 + 0x2fc);
    (((vtbl_entry*)(iVar3))[8].fn)
              ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar3))[8].adj,param_1 + 4,
               param_1 + 0x1c4);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
    iVar3 = 0;
    if (*(int *)(param_1 + 0x8c) < 2) {
      iVar3 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
    }
    uVar1 = 1;
    if ((*(uint *)(iVar3 + 0x30) & 4) != 0) {
      uVar1 = 0;
    }
  }
  else {
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
    iVar3 = **(int **)(param_1 + 0x2fc);
    (((vtbl_entry*)(iVar3))[7].fn)
              ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar3))[7].adj,param_1 + 4,
               param_1 + 0x94);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 2, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
    iVar3 = 0;
    if (*(int *)(param_1 + 0x8c) < 2) {
      iVar3 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
    }
    uVar1 = 1;
    if ((*(uint *)(iVar3 + 0x30) & 2) != 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d check_entry_flag_after_init @ 0x10507e24
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x328, invokes a virtual method, and returns whether
 *   bit 3 of a selected entry's flag word is clear.
 * summary:
 *   The function writes a pointer to param_1+0x94 into the object at offset 0x2e4. It calls
 *   eventflag_clr_flg on the sub-object at offset 0x328, then performs a virtual call
 *   through the vtable pointer at offset 0x304. It calls eventflag_wai_flg and
 *   eventflag_clr_flg again. Finally, it selects an entry from an array starting at
 *   param_1+0x24 (stride 0x34) based on a count at offset 0x8c, and returns true if bit 3
 *   (value 8) of the word at offset 0x30 of that entry is 0.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_entry_flag_after_init(int param_1)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x328);
  *(int *)(param_1 + 0x2e4) = param_1 + 0x94;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
  iVar2 = **(int **)(param_1 + 0x304);
  (((vtbl_entry*)(iVar2))[5].fn)
            ((int)*(int **)(param_1 + 0x304) + (int)((vtbl_entry*)(iVar2))[5].adj,param_1 + 4,
             (int *)(param_1 + 0x2e4));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 8, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
  iVar2 = 0;
  if (*(int *)(param_1 + 0x8c) < 2) {
    iVar2 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
  }
  return (*(uint *)(iVar2 + 0x30) & 8) == 0;
}

/* @k10d map_exposure_mode_to_index @ 0x10507eb2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Maps a raw exposure mode code to an internal index and updates a state structure.
 * summary:
 *   The function switches on the value pointed to by param_2 to determine an internal index
 *   (0-5) and stores it at offset 0x90 in the structure pointed to by param_1. It then
 *   calls exif_image_slot_table_set_slot multiple times with different offsets from param_2,
 *   likely copying configuration data based on the determined mode. Finally, it calls
 *   check_struct_has_nonzero_bytes on a calculated pointer and returns the result.
 * @end */

bool map_exposure_mode_to_index(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  switch(*param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 1;
    break;
  case 2:
  case 3:
    uVar1 = 2;
    break;
  case 4:
    uVar1 = 3;
    break;
  case 5:
    uVar1 = 4;
    break;
  case 6:
    uVar1 = 5;
    break;
  default:
    goto LAB_10507ef0;
  }
  *(uint32_t *)(param_1 + 0x90) = uVar1;
LAB_10507ef0:
  iVar2 = param_1 + 0x2e4;
  exif_image_slot_table_set_slot((ExifImageSlotTable *)(uintptr_t)(iVar2),2,param_2 + 1);
  exif_image_slot_table_set_slot((ExifImageSlotTable *)(uintptr_t)(iVar2),1,param_2 + 0xf);
  exif_image_slot_table_set_slot((ExifImageSlotTable *)(uintptr_t)(iVar2),0,param_2 + 0x1d);
  if ((*(int *)(param_1 + 0x90) == 2) || (*(int *)(param_1 + 0x90) == 3)) {
    exif_image_slot_table_set_slot((ExifImageSlotTable *)(uintptr_t)(iVar2),3,param_2 + 0x2b);
  }
  if (*(int *)(param_1 + 0x90) == 4) {
    exif_image_slot_table_set_slot((ExifImageSlotTable *)(uintptr_t)(iVar2),2,param_2 + 0x1d);
  }
  else if (*(int *)(param_1 + 0x90) == 5) {
    exif_image_slot_table_set_slot((ExifImageSlotTable *)(uintptr_t)(iVar2),2,param_2 + 0xf);
  }
  iVar2 = 0;
  if (*(int *)(param_1 + 0x8c) < 2) {
    iVar2 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
  }
  iVar2 = check_struct_has_nonzero_bytes(iVar2 + 0x1c);
  return iVar2 == 0;
}

/* @k10d dispatch_mode_update_request_10507fb0 @ 0x10507fb0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Routes a mode change request based on the value in param_2, calling a handler for mode
 *   1.
 * summary:
 *   Checks the integer pointed to by param_2. If it is 0, returns 0. If it is 1, calculates
 *   an offset into a structure at param_1 (using a count at offset 0x8c) and calls an
 *   unknown function at 0x10507092 with the calculated address and the second element of
 *   param_2. Returns 1 for all other cases. The caller is a virtual method, suggesting this
 *   is part of an object-oriented state machine or event handler.
 * @end */

uint32_t dispatch_mode_update_request_10507fb0(int param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 1;
  if (*param_2 == 0) {
    uVar2 = 0;
  }
  else if (*param_2 == 1) {
    iVar1 = 0;
    if (*(int *)(param_1 + 0x8c) < 2) {
      iVar1 = param_1 + 0x24 + *(int *)(param_1 + 0x8c) * 0x34;
    }
    FUN_10507092((int)(iVar1 + 0x1c), (uint32_t)(param_2[1]));
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d format_and_dispatch_four_items @ 0x10507ff6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void format_and_dispatch_four_items(int param_1,void *param_2,void *param_3)

{
  short sVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;
  char *pcVar5;
  uint32_t *puVar6;
  int iVar7;
  int *piVar8;
  /* stock frame offsets 0x78..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char* pcStack_78;
    uint8_t pad_0_[16];
    uint8_t auStack_64[80];
    uint8_t auStack_14[4];
    int iStack_10;
    uint32_t uStack_c;
  } frame_;
  if (((*(char *)((int)param_2 + 0x16) != '\0') &&
      (frame_.uStack_c = 0, *(int *)((int)param_2 + 0x18) != 0)) &&
     (*(char *)(*(int *)((int)param_2 + 0x18) + 0x40) != '\0')) {
    __trap_call_kernel_service_with_param(frame_.auStack_14);
    iVar7 = 0;
    *(int *)(param_1 + 800) = frame_.iStack_10 - *(int *)(param_1 + 800);
    append_bytes_to_ring_buffer(*(int *)((int)param_2 + 0x18),0x105d526c/*ROM*/,0);
    copy_stream_bytes_into_struct(*(uint32_t *)((int)param_2 + 0x18),(char *)(*(uint32_t *)(param_1 + 0x324)),1,0);
    append_newline_to_buffer(*(int *)((int)param_2 + 0x18),0);
    copy_stream_bytes_into_struct(*(uint32_t *)((int)param_2 + 0x18),(char *)(*(uint32_t *)(param_1 + 800)),1,0);
    append_newline_to_buffer(*(int *)((int)param_2 + 0x18),0);
    puVar6 = (uint32_t *)0x0;
    copy_stream_bytes_into_struct(*(uint32_t *)((int)param_2 + 0x18),(char *)(*(uint *)(param_1 + 0x324) / *(uint *)(param_1 + 800)),1,(void *)(0));
    append_newline_to_buffer(*(int *)((int)param_2 + 0x18),0);
    uVar2 = *(uint32_t *)((int)param_2 + 0x18);
    frame_.pcStack_78 = (char *)0x105d52c4/*ROM*/;
    do {
      iVar3 = compute_indexed_offset_delta(uVar2,iVar7);
      if (iVar3 != 0) {
        if (iVar7 == 0) {
          pcVar5 = (char *)0x105d5280/*ROM*/;
        }
        else if (iVar7 == 1) {
          pcVar5 = (char *)0x105d5290/*ROM*/;
        }
        else if (iVar7 == 2) {
          pcVar5 = (char *)0x105d52a0/*ROM*/;
        }
        else {
          pcVar5 = frame_.pcStack_78;
          if (iVar7 == 3) {
            pcVar5 = (char *)0x105d52b0/*ROM*/;
          }
        }
        format_string_to_buffer_10545140(frame_.auStack_64,pcVar5,param_3,puVar6);
        iVar3 = **(int **)(param_1 + 0x300);
        puVar6 = &frame_.uStack_c;
        iVar3 = (((vtbl_entry*)(iVar3))[5].fn)
                          ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar3))[5].adj,
                           frame_.auStack_64,0,puVar6);
        uVar2 = frame_.uStack_c;
        if (iVar3 != 0) {
          piVar8 = *(int **)(param_1 + 0x300);
          iVar3 = *piVar8;
          sVar1 = *(short *)(iVar3 + 0x40);
          uVar4 = read_fourth_word_from_array(*(uint32_t *)((int)param_2 + 0x18),iVar7);
          puVar6 = (uint32_t *)compute_indexed_offset_delta(*(uint32_t *)((int)param_2 + 0x18),iVar7);
          (((vtbl_entry*)(iVar3))[8].fn)((int)piVar8 + (int)sVar1,uVar2,uVar4,puVar6);
        }
        iVar3 = **(int **)(param_1 + 0x300);
        (((vtbl_entry*)(iVar3))[6].fn)
                  ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar3))[6].adj,frame_.uStack_c);
      }
      iVar7 = iVar7 + 1;
      uVar2 = *(uint32_t *)((int)param_2 + 0x18);
    } while (iVar7 < 4);
  }
  return;
}

/* @k10d process_four_entry_list @ 0x1050825e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a 4-entry array, calling a virtual method on an object for each non-null
 *   entry.
 * summary:
 *   The function loops four times, checking a flag at offset 0x1c and a pointer at offset
 *   0x20 of the param_2 array. For valid entries, it calls format_string_to_buffer_10545140
 *   to prepare a buffer, then invokes virtual slots 3, 5, and 4 on the object at
 *   param_1+0x300. The specific camera subsystem is not identifiable from the provided
 *   pseudocode and unknown callees.
 * @end */

void process_four_entry_list(int param_1,void *param_2,void *param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  /* stock frame offsets 0x6c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_6c;
    uint8_t pad_0_[12];
    uint8_t auStack_5c[80];
    uint32_t uStack_c;
  } frame_;
  iVar3 = 0;
  frame_.iStack_6c = 4;
  iVar2 = 0;
  do {
    if (*(char *)((int)param_2 + iVar3 + 0x1c) != '\0') {
      frame_.uStack_c = 0;
      if ((*(int *)((int)param_2 + iVar2 + 0x20) != 0) &&
         (**(int **)((int)param_2 + iVar2 + 0x20) != 0)) {
        format_string_to_buffer_10545140(frame_.auStack_5c,(char *)0x105d52d4/*ROM*/,
                     (char *)(*(int *)((int)param_2 + iVar2 + 0x20) + 8),param_3);
        iVar4 = **(int **)(param_1 + 0x300);
        iVar4 = (((vtbl_entry*)(iVar4))[5].fn)
                          ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar4))[5].adj,
                           frame_.auStack_5c,0,&frame_.uStack_c);
        if (iVar4 != 0) {
          if (*(int *)(*(int *)((int)param_2 + iVar2 + 0x20) + 0x58) != 0) {
            iVar4 = **(int **)(param_1 + 0x300);
            (((vtbl_entry*)(iVar4))[8].fn)
                      ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar4))[8].adj,frame_.uStack_c,
                       *(uint32_t *)(*(int *)((int)param_2 + iVar2 + 0x20) + 0x5c),
                       *(uint32_t *)(*(int *)((int)param_2 + iVar2 + 0x20) + 0x58));
          }
          iVar4 = **(int **)(param_1 + 0x300);
          (((vtbl_entry*)(iVar4))[8].fn)
                    ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar4))[8].adj,frame_.uStack_c,
                     *(uint32_t *)(*(int *)((int)param_2 + iVar2 + 0x20) + 4),
                     **(uint32_t **)((int)param_2 + iVar2 + 0x20));
        }
        iVar4 = **(int **)(param_1 + 0x300);
        (((vtbl_entry*)(iVar4))[6].fn)
                  ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar4))[6].adj,frame_.uStack_c);
      }
    }
    iVar3 = iVar3 + 1;
    iVar4 = frame_.iStack_6c + -1;
    bVar1 = 0 < frame_.iStack_6c;
    iVar2 = iVar2 + 4;
    frame_.iStack_6c = iVar4;
  } while (bVar1 && iVar4 != 0);
  return;
}

/* @k10d init_entry_and_dispatch @ 0x10508374
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x34-byte entry within an array, sets flags, and invokes a virtual method
 *   on a linked object.
 * summary:
 *   The function stores param_2 at offset 0x8c of the object. It calculates a pointer to an
 *   entry at offset 0x24 + param_2*0x34 (if param_2 < 2) and sets byte flags at offsets
 *   0x18 and 0x2d of that entry. It calls call_kernel_with_short_id and
 *   check_kernel_call_success_10459d88 on a sub-object at offset 0x308, and
 *   eventflag_clr_flg/eventflag_wai_flg on a sub-object at offset 0x328. It performs a
 *   virtual call (slot 0xd4) on an object pointed to by *(param_1 + 0x2fc), passing the
 *   object, param_2 != 0, and the calculated entry pointer.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_entry_and_dispatch(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint32_t *puVar3;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x308)));
  puVar3 = (uint32_t *)(param_1 + 0x328);
  *(int *)(param_1 + 0x8c) = param_2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x20);
  iVar1 = **(int **)(param_1 + 0x2fc);
  if (param_2 < 2) {
    iVar2 = param_1 + 0x24 + param_2 * 0x34;
  }
  else {
    iVar2 = 0;
  }
  (((vtbl_entry*)(iVar1))[26].fn)
            ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar1))[26].adj,param_1 + 4,
             param_2 != 0,iVar2 + 4);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x20, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x20);
  iVar1 = 0;
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  *(uint8_t *)(iVar1 + 0x18) = 1;
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  else {
    iVar1 = 0;
  }
  if (*(char *)(iVar1 + 0x10) == '\0') {
    iVar1 = 0;
    if (param_2 < 2) {
      iVar1 = param_1 + 0x24 + param_2 * 0x34;
    }
    *(uint8_t *)(iVar1 + 0x2d) = 1;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x308)));
  return;
}

/* @k10d process_four_parameter_blocks @ 0x10508468
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through four conditional blocks in param_2, initializing and configuring
 *   associated objects via helper calls.
 * summary:
 *   The function checks four specific byte offsets in param_2 (2, 5, 9, 0x15) to determine
 *   which of four sub-operations to perform. For each active block, it retrieves a pointer
 *   from param_2, calls map_exposure_mode_to_index and initialize_exposure_state_block to
 *   initialize state, and updates fields in param_1 and the object pointed to by iVar5. The
 *   third and fourth blocks involve complex pointer arithmetic and calls to functions at
 *   0x10530a48, 0x10530c06, and 0x1053109c to copy data into a stack buffer before writing
 *   results back to the object. It returns the result of the last executed
 *   query_exposure_mode_state_10507d2e call.
 * @end */
/* stock passes (record address, value, value) in r4-r6; FUN_10530a48 is declared (uint32_t, uint16_t *, uint16_t *):
   same registers, only the C types differ */
#define FUN_10530a48(a, b, c) FUN_10530a48((uint32_t)(a), (uint16_t *)(b), (uint16_t *)(c))
#define FUN_10530c06(a, b, c) FUN_10530c06((uint32_t)(a), (ushort *)(b), (ushort *)(c))
#define FUN_1053109c(a, b, c) FUN_1053109c((uint32_t)(a), (uint8_t *)(b), (int)(c))

/* WARNING: Instruction at (ram,0x105085cc) overlaps instruction at (ram,0x105085ca)
    */

uint32_t process_four_parameter_blocks(int param_1,int *param_2)

{
  ushort uVar1;
  void *pvVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint32_t uVar6;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_14[4];
    uint32_t uStack_10;
    uint8_t pad_0_[2];
    uint8_t auStack_a[2];
  } frame_;
  uVar6 = 0;
  if (*(char *)(param_2 + 2) != '\0') {
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar2,0xf,1);
    iVar5 = *param_2;
    if (iVar5 != 0) {
      *(uint32_t *)(param_1 + 0x8c) = 0;
      iVar3 = map_exposure_mode_to_index((int)(param_1),(uint32_t *)(iVar5));
      if (iVar3 != 0) {
        iVar3 = initialize_exposure_state_block(param_1,iVar5,0);
        if (iVar3 == 0) {
          uVar6 = query_exposure_mode_state_10507d2e(param_1,1);
        }
        else {
          if (*(char *)((int)param_2 + 0x16) != '\0') {
            __trap_call_kernel_service_with_param(frame_.auStack_14);
            *(uint32_t *)(param_1 + 800) = frame_.uStack_10;
            *(uint32_t *)(param_1 + 0x324) = *(uint32_t *)(iVar5 + 0x1c);
          }
          *(uint32_t *)(param_1 + 0x2e8) = *(uint32_t *)(iVar5 + 0xe4);
          check_entry_flag_after_init(param_1);
          uVar1 = *(ushort *)(param_1 + 0x9e);
          uVar6 = query_exposure_mode_state_10507d2e(param_1,1);
          format_and_dispatch_four_items((int)(param_1),(void *)(param_2),(void *)((uint)uVar1));
          process_four_entry_list((int)(param_1),(void *)(param_2),(void *)((uint)uVar1));
        }
      }
    }
  }
  if (*(char *)(param_2 + 5) != '\0') {
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar2,0xf,1);
    iVar5 = param_2[3];
    if (iVar5 != 0) {
      *(uint32_t *)(param_1 + 0x8c) = 1;
      iVar3 = map_exposure_mode_to_index((int)(param_1),(uint32_t *)(iVar5));
      if (iVar3 != 0) {
        iVar3 = initialize_exposure_state_block(param_1,iVar5,0);
        if (iVar3 == 0) {
          uVar6 = query_exposure_mode_state_10507d2e(param_1,1);
        }
        else {
          *(uint32_t *)(param_1 + 0x2e8) = *(uint32_t *)(iVar5 + 0xe4);
          check_entry_flag_after_init((uint32_t)param_1);
          uVar6 = query_exposure_mode_state_10507d2e(param_1,1);
        }
      }
    }
  }
  if (*(char *)((int)param_2 + 9) != '\0') {
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar2,0xf,2);
    iVar5 = param_2[1];
    if (iVar5 != 0) {
      *(uint32_t *)(param_1 + 0x8c) = 0;
      iVar3 = map_exposure_mode_to_index((int)(param_1),(uint32_t *)(iVar5));
      if (iVar3 != 0) {
        if ((*(char *)(param_2 + 2) == '\0') || (uVar6 = 1, *(char *)((int)param_2 + 9) == '\0')) {
          uVar6 = 0;
        }
        FUN_10530a48((uint32_t)(&frame_.auStack_a[0]), (uint16_t *)(*(uint32_t *)(param_1 + 0x310)), (uint16_t *)(*(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4cc)));
        FUN_10530c06
                  ((uint32_t)(&frame_.auStack_a[0]), (ushort *)(*(uint32_t *)(param_1 + 0x314)), (ushort *)(*(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4c8)));
        FUN_1053109c
                  ((uint32_t)(&frame_.auStack_a[0]), (uint8_t *)(*(uint32_t *)(param_1 + 0x318)), (int)(*(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4c4)));
        iVar3 = *(int *)(iVar5 + 0xe4);
        uVar4 = return_constant_0x33((uint32_t)(&frame_.auStack_a[0]));
        *(uint32_t *)(iVar3 + 0x4ec) = uVar4;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4e8) = *(uint32_t *)(param_1 + 0x310);
        iVar3 = *(int *)(iVar5 + 0xe4);
        uVar4 = return_constant_0x5468((uint32_t)(&frame_.auStack_a[0]));
        *(uint32_t *)(iVar3 + 0x4fc) = uVar4;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f8) = *(uint32_t *)(param_1 + 0x314);
        iVar3 = *(int *)(iVar5 + 0xe4);
        uVar4 = call_subroutine_and_return_0x2026((uint32_t)(&frame_.auStack_a[0]));
        *(uint32_t *)(iVar3 + 0x4f4) = uVar4;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f0) = *(uint32_t *)(param_1 + 0x318);
        iVar3 = initialize_exposure_state_block(param_1,iVar5,uVar6);
        if (iVar3 != 0) {
          *(uint32_t *)(param_1 + 0x2e8) = *(uint32_t *)(iVar5 + 0xe4);
          check_entry_flag_after_init(param_1);
        }
        uVar6 = query_exposure_mode_state_10507d2e(param_1,1);
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4ec) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4e8) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4fc) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f8) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f4) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f0) = 0;
      }
    }
  }
  if (*(char *)((int)param_2 + 0x15) != '\0') {
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar2,0xf,2);
    iVar5 = param_2[4];
    if (iVar5 != 0) {
      *(uint32_t *)(param_1 + 0x8c) = 1;
      iVar3 = map_exposure_mode_to_index((int)(param_1),(uint32_t *)(iVar5));
      if (iVar3 != 0) {
        if ((*(char *)(param_2 + 2) == '\0') || (uVar6 = 1, *(char *)((int)param_2 + 9) == '\0')) {
          uVar6 = 0;
        }
        FUN_10530a48
                  ((uint32_t)(&frame_.auStack_a[1]), (uint16_t *)(*(uint32_t *)(param_1 + 0x310)), (uint16_t *)(*(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4cc)));
        FUN_10530c06
                  ((uint32_t)(&frame_.auStack_a[1]), (ushort *)(*(uint32_t *)(param_1 + 0x314)), (ushort *)(*(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4c8)));
        FUN_1053109c
                  ((uint32_t)(&frame_.auStack_a[1]), (uint8_t *)(*(uint32_t *)(param_1 + 0x318)), (int)(*(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4c4)));
        iVar3 = *(int *)(iVar5 + 0xe4);
        uVar4 = return_constant_0x33((uint32_t)(&frame_.auStack_a[1]));
        *(uint32_t *)(iVar3 + 0x4ec) = uVar4;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4e8) = *(uint32_t *)(param_1 + 0x310);
        iVar3 = *(int *)(iVar5 + 0xe4);
        uVar4 = return_constant_0x5468((uint32_t)(&frame_.auStack_a[1]));
        *(uint32_t *)(iVar3 + 0x4fc) = uVar4;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f8) = *(uint32_t *)(param_1 + 0x314);
        iVar3 = *(int *)(iVar5 + 0xe4);
        uVar4 = call_subroutine_and_return_0x2026((uint32_t)(&frame_.auStack_a[1]));
        *(uint32_t *)(iVar3 + 0x4f4) = uVar4;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f0) = *(uint32_t *)(param_1 + 0x318);
        iVar3 = initialize_exposure_state_block(param_1,iVar5,uVar6);
        if (iVar3 != 0) {
          *(uint32_t *)(param_1 + 0x2e8) = *(uint32_t *)(iVar5 + 0xe4);
          check_entry_flag_after_init(param_1);
        }
        uVar6 = query_exposure_mode_state_10507d2e(param_1,1);
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4ec) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4e8) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4fc) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f8) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f4) = 0;
        *(uint32_t *)(*(int *)(iVar5 + 0xe4) + 0x4f0) = 0;
      }
    }
  }
  return uVar6;
}

#undef FUN_10530a48
#undef FUN_10530c06
#undef FUN_1053109c

/* @k10d invoke_object_method_chain @ 0x105088e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

bool invoke_object_method_chain(int param_1,uint32_t *param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = **(int **)(param_1 + 0x300);
  iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                    ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar1))[5].adj,param_2 + 2,0,
                     &uStack_c);
  if (iVar1 != 0) {
    iVar2 = **(int **)(param_1 + 0x300);
    (((vtbl_entry*)(iVar2))[8].fn)
              ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar2))[8].adj,uStack_c,param_2[1],
               *param_2);
    iVar2 = **(int **)(param_1 + 0x300);
    (((vtbl_entry*)(iVar2))[6].fn)
              ((int)*(int **)(param_1 + 0x300) + (int)((vtbl_entry*)(iVar2))[6].adj,uStack_c);
  }
  return iVar1 != 0;
}

/* @k10d update_subobject_state @ 0x1050895e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Updates a sub-object at an index within a parent structure and invokes a virtual
 *   callback.
 * summary:
 *   The function stores param_2 into the parent object at offset 0x8c. It then calls a
 *   virtual method on an object pointer found at offset 0x2fc, passing the parent and a
 *   boolean derived from param_2. It subsequently manipulates a sub-object located at
 *   param_1 + 0x24 + param_2 * 0x34 (if param_2 < 2) by calling several helper functions
 *   (copy_structured_record_10507034, check_struct_has_nonzero_bytes) on its offset 0x1c.
 *   The return value is the result of check_struct_has_nonzero_bytes being zero.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool update_subobject_state(int param_1,int param_2)

{
  int iVar1;
  uint32_t *puVar2;
  uint8_t auStack_e [6];
  
  fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(auStack_e));
  puVar2 = (uint32_t *)(param_1 + 0x328);
  *(int *)(param_1 + 0x8c) = param_2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x10);
  iVar1 = **(int **)(param_1 + 0x2fc);
  (((vtbl_entry*)(iVar1))[19].fn)
            ((int)*(int **)(param_1 + 0x2fc) + (int)((vtbl_entry*)(iVar1))[19].adj,param_1 + 4,
             param_2 != 0,auStack_e);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x10, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x10);
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  else {
    iVar1 = 0;
  }
  FUN_105070aa((uint8_t *)(iVar1 + 0x1c));
  iVar1 = 0;
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  copy_structured_record_10507034((uint8_t *)(iVar1 + 0x1c),auStack_e);
  iVar1 = 0;
  if (param_2 < 2) {
    iVar1 = param_1 + 0x24 + param_2 * 0x34;
  }
  iVar1 = check_struct_has_nonzero_bytes(iVar1 + 0x1c);
  fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(auStack_e), 2);
  return iVar1 == 0;
}

/* @k10d alloc_and_zero_struct_10508a50 @ 0x10508a50
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x34-byte heap block and zeroes most of its fields, returning the pointer.
 * summary:
 *   If param_1 is NULL it calls heap_alloc(0x34); on success it sets the first word to 0,
 *   calls alloc_and_init_small_object on the second word, and explicitly zeroes a series of
 *   byte and word fields across the 0x34-byte structure. The function returns the (possibly
 *   caller-provided) pointer in r4. The role of the structure and the purpose of
 *   alloc_and_init_small_object are not determinable from the given pseudocode.
 * @end */

uint32_t * alloc_and_zero_struct_10508a50(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    alloc_and_init_small_object(param_1 + 1);
    *(uint8_t *)(param_1 + 6) = 0;
    *(uint8_t *)(param_1 + 7) = 0;
    *(uint8_t *)((int)param_1 + 0x1d) = 0;
    *(uint8_t *)((int)param_1 + 0x1e) = 0;
    *(uint8_t *)((int)param_1 + 0x1f) = 0;
    *(uint8_t *)(param_1 + 8) = 0;
    *(uint8_t *)((int)param_1 + 0x21) = 0;
    *(uint8_t *)((int)param_1 + 0x22) = 0;
    *(uint8_t *)((int)param_1 + 0x23) = 0;
    *(uint8_t *)(param_1 + 9) = 0;
    param_1[10] = 0;
    *(uint8_t *)(param_1 + 0xb) = 0;
    *(uint8_t *)((int)param_1 + 0x2d) = 0;
    param_1[0xc] = 0;
  }
  return param_1;
}

/* @k10d free_object_if_flag_set_10508ac0 @ 0x10508ac0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the object's second field, then frees the heap block if the second
 *   argument's low bit is set.
 * summary:
 *   Takes a heap pointer in param_1 and a flags word in param_2. If param_1 is non-NULL it
 *   calls destroy_and_maybe_free_object with (param_1+4) and the constant 2, then frees the
 *   block via heap_free when bit 0 of param_2 is set. The role of
 *   destroy_and_maybe_free_object is unknown, so the pre-free step is described
 *   mechanically.
 * @end */

void free_object_if_flag_set_10508ac0(int param_1,uint param_2)

{
  if ((param_1 != 0) && (destroy_and_maybe_free_object((void *)(param_1 + 4),2), (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d FUN_10508af0 @ 0x10508af0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 269_display_channel_manager (address-natural: after free_object_if_flag_set_10508ac0 0x10508ac0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10508af0(int param_1)

{
  *(uint32_t *)(param_1 + 4) = 0;
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0x18) = 0;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint32_t *)(param_1 + 0x20) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x24) = 0xffffffff;
  *(uint16_t *)(param_1 + 0x28) = 0;
  *(uint32_t *)(param_1 + 0x2c) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x30) = 0;
  *(uint32_t *)(param_1 + 0x34) = 0;
  *(uint8_t *)(param_1 + 0x38) = 0;
  *(uint32_t *)(param_1 + 0x3c) = 0;
  *(uint32_t *)(param_1 + 0x40) = 0;
  *(uint32_t *)(param_1 + 0x44) = 0;
  *(uint32_t *)(param_1 + 0x48) = 0;
  *(uint32_t *)(param_1 + 0x4c) = 0;
  *(uint32_t *)(param_1 + 0x50) = 0;
  *(uint32_t *)(param_1 + 0x54) = 0;
  *(uint32_t *)(param_1 + 0x58) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x5c) = 0xffffffff;
  *(uint16_t *)(param_1 + 0x60) = 0;
  *(uint32_t *)(param_1 + 100) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x68) = 0;
  *(uint32_t *)(param_1 + 0x6c) = 0;
  *(uint8_t *)(param_1 + 0x70) = 0;
  *(uint32_t *)(param_1 + 0x74) = 0;
  *(uint32_t *)(param_1 + 0x78) = 0;
  *(uint32_t *)(param_1 + 0x7c) = 0;
  *(uint32_t *)(param_1 + 0x80) = 0;
  *(uint32_t *)(param_1 + 0x84) = 0;
  *(uint32_t *)(param_1 + 0x88) = 0;
  *(uint32_t *)(param_1 + 0x8c) = 0;
  *(uint32_t *)(param_1 + 0x90) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x94) = 0xffffffff;
  *(uint16_t *)(param_1 + 0x98) = 0;
  *(uint32_t *)(param_1 + 0x9c) = 0xffffffff;
  *(uint32_t *)(param_1 + 0xa0) = 0;
  *(uint32_t *)(param_1 + 0xa4) = 0;
  *(uint8_t *)(param_1 + 0xa8) = 0;
  *(uint32_t *)(param_1 + 0xac) = 0;
  *(uint32_t *)(param_1 + 0xb0) = 0;
  *(uint32_t *)(param_1 + 0xb4) = 0;
  *(uint32_t *)(param_1 + 0xb8) = 0;
  *(uint32_t *)(param_1 + 0xbc) = 0;
  *(uint32_t *)(param_1 + 0xc0) = 0;
  *(uint32_t *)(param_1 + 0xc4) = 0;
  *(uint32_t *)(param_1 + 200) = 0xffffffff;
  *(uint32_t *)(param_1 + 0xcc) = 0xffffffff;
  *(uint16_t *)(param_1 + 0xd0) = 0;
  *(uint32_t *)(param_1 + 0xd4) = 0xffffffff;
  *(uint32_t *)(param_1 + 0xd8) = 0;
  *(uint32_t *)(param_1 + 0xdc) = 0;
  *(uint8_t *)(param_1 + 0xe0) = 0;
  return;
}

/* @k10d zero_initialize_0x30_struct @ 0x10508be4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes a 0x30-byte heap-allocated structure, allocating it first if the pointer is
 *   NULL.
 * summary:
 *   If param_1 is NULL it calls heap_alloc(0x30) to obtain a 0x30-byte block; on success it
 *   writes zeros across the entire 0x30-byte region (word and byte stores covering offsets
 *   0x00-0x1f). The function returns void and does not store the pointer back into the
 *   caller's variable, so the allocation is only useful when the caller already supplied a
 *   non-NULL buffer. It is invoked by the constructor of cls_1059e4d0 as part of object
 *   initialization.
 * @end */

void zero_initialize_0x30_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
    *(uint8_t *)((int)param_1 + 9) = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    *(uint8_t *)(param_1 + 5) = 0;
    *(uint8_t *)((int)param_1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + 0x16) = 0;
    param_1[6] = 0;
    *(uint8_t *)(param_1 + 7) = 0;
    param_1[8] = 0;
    *(uint8_t *)((int)param_1 + 0x1d) = 0;
    param_1[9] = 0;
    *(uint8_t *)((int)param_1 + 0x1e) = 0;
    param_1[10] = 0;
    *(uint8_t *)((int)param_1 + 0x1f) = 0;
    param_1[0xb] = 0;
  }
  return;
}

/* @k10d cls_105d5300_new @ 0x10508c4a
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d5300; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5300 (vtable 0x105d5300, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d5300; returns param_1
 * @end */

uint32_t * cls_105d5300_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d5300/*ROM*/;
    param_1[1] = 0x105d5338/*ROM*/;
    param_1[6] = 0x105d5350/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
  }
  return param_1;
}

/* @k10d cls_105d5300_delete @ 0x10508cc0
 * name: verified (structural evidence: stores vtable 0x105d5300 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5300 (vtable 0x105d5300): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5300 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5300_delete(cls_105d5300 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5300 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5300/*ROM*/);
    param_1->field_0x4 = 0x105d5338/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d5350/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x2c), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_helpers_10508d34 @ 0x10508d34
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on its fields at offsets 0x2c and
 *   8.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls wait_flg_obj on the field
 *   at offset 0x2c with a zero argument. It then calls rtos_task_alloc_and_create on the
 *   field at offset 8 with arguments 0xf, 0x1000, and 4. It returns 1. The callees are not
 *   named, so the specific subsystem is unknown.
 * @end */

uint32_t init_object_with_two_helpers_10508d34(cls_105d5300 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xf,0x1000,4);
  return 1;
}

/* @k10d FUN_10508d64 @ 0x10508d64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t FUN_10508d64(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x14,0);
  return 1;
}

/* @k10d empty_stub_10508d80 @ 0x10508d80
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 269_display_channel_manager (address-natural: after FUN_10508d64 0x10508d64)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10508d80(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_on_two_event_ids_10508d82 @ 0x10508d82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t set_flag_on_two_event_ids_10508d82(cls_105d5300 *param_1,int param_2)

{
  if (param_2 == 0x400001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x2c), 0x1);
  }
  if (param_2 == 0x300002) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x2c), 0x1);
  }
  return 0;
}

/* @k10d dispatch_event_900001 @ 0x10508dc2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Processes event ID 0x900001 by comparing two data structures and dispatching a virtual
 *   callback.
 * summary:
 *   The function checks if param_2[2] equals 0x900001. It retrieves two pointers from
 *   param_2[1] and compares specific fields (offsets 4 and 0x12). Based on the comparison
 *   results and other flags, it constructs a stack buffer with data from these structures
 *   and calls helper functions (imgp_c_program_and_start_104fe5ce or
 *   build_sensor_readout_params) to process the data. Finally, it invokes a virtual method
 *   (slot 2) on the object pointed to by *param_2, passing the event ID 0x900001.
 * @end */

/* WARNING: Instruction at (ram,0x10508dde) overlaps instruction at (ram,0x10508ddc)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_900001(cls_105d5300 *param_1,int *param_2)

{
  struct {
    int iStack_b4;
    int iStack_b0;
    uint16_t uStack_ac;
    uint16_t uStack_aa;
    uint16_t uStack_a8;
    uint16_t uStack_a6;
    uint16_t uStack_a4;
    uint16_t uStack_a2;
    uint16_t uStack_a0;
    uint16_t uStack_9e;
    uint32_t uStack_9c;
    int iStack_98;
    uint16_t uStack_94;
    uint16_t uStack_92;
    uint16_t uStack_90;
    int iStack_8c;
    uint16_t uStack_88;
    uint16_t uStack_86;
    uint16_t uStack_84;
    uint16_t uStack_82;
    uint16_t uStack_80;
    uint16_t uStack_7e;
    uint16_t uStack_7c;
    uint16_t uStack_7a;
    uint8_t uStack_78;
    uint8_t uStack_77;
    uint32_t uStack_74;
    uint8_t uStack_70;
    uint8_t uStack_6f;
    uint8_t uStack_6e;
    uint16_t uStack_6c;
    uint16_t uStack_6a;
    uint8_t uStack_68;
    uint16_t uStack_66;
    uint16_t uStack_64;
    int iStack_60;
    int iStack_5c;
    uint16_t uStack_58;
    uint16_t uStack_56;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint32_t uStack_48;
    int iStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    int iStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint32_t uStack_20;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint8_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint32_t uStack_c;
  } _cfg_b4;
  bool bVar1;
  uint32_t *puVar2;
  void *pvVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  uint32_t *puVar7;
  int iVar8;
  if (param_2 != (int *)0x0) {
    if (param_2[2] == 0x900001) {
      pvVar3 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar3,0x14,1);
      puVar7 = (uint32_t *)param_2[1];
      piVar6 = (int *)*puVar7;
      piVar5 = (int *)puVar7[1];
      if ((*(short *)(piVar6 + 4) == *(short *)(piVar5 + 4)) &&
         (*(short *)((int)piVar6 + 0x12) == *(short *)((int)piVar5 + 0x12))) {
        _cfg_b4.iStack_b4 = piVar6[1];
        _cfg_b4.iStack_b0 = piVar5[1];
        _cfg_b4.uStack_ac = *(uint16_t *)(piVar5 + 4);
        _cfg_b4.uStack_aa = *(uint16_t *)((int)piVar5 + 0x12);
        _cfg_b4.uStack_a8 = *(uint16_t *)(piVar6 + 5);
        _cfg_b4.uStack_a6 = *(uint16_t *)(piVar5 + 5);
        _cfg_b4.uStack_a4 = *(uint16_t *)((int)piVar6 + 0x16);
        _cfg_b4.uStack_a2 = *(uint16_t *)(piVar6 + 6);
        _cfg_b4.uStack_a0 = *(uint16_t *)((int)piVar5 + 0x16);
        _cfg_b4.uStack_9e = *(uint16_t *)(piVar5 + 6);
        puVar2 = &param_1->field_0x2c;
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24),&param_1->field_0x4,&_cfg_b4.iStack_b4);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24));
        bVar1 = false;
      }
      else {
        _cfg_b4.uStack_78 = 0;
        _cfg_b4.uStack_77 = 0;
        _cfg_b4.uStack_74 = 0;
        _cfg_b4.uStack_70 = 0;
        _cfg_b4.uStack_6f = 0;
        _cfg_b4.uStack_6e = 0;
        _cfg_b4.uStack_6c = 0;
        _cfg_b4.uStack_6a = 0;
        _cfg_b4.uStack_68 = 0;
        _cfg_b4.uStack_66 = 0;
        _cfg_b4.uStack_64 = 0;
        _cfg_b4.uStack_9c = 0;
        _cfg_b4.iStack_98 = piVar6[1];
        _cfg_b4.uStack_94 = *(uint16_t *)(piVar6 + 5);
        _cfg_b4.uStack_92 = *(uint16_t *)(piVar6 + 4);
        _cfg_b4.uStack_90 = *(uint16_t *)((int)piVar6 + 0x12);
        _cfg_b4.iStack_8c = piVar5[1];
        _cfg_b4.uStack_88 = *(uint16_t *)(piVar5 + 5);
        _cfg_b4.uStack_86 = *(uint16_t *)(piVar5 + 4);
        _cfg_b4.uStack_84 = *(uint16_t *)((int)piVar5 + 0x12);
        _cfg_b4.uStack_82 = *(uint16_t *)((int)piVar6 + 0x16);
        _cfg_b4.uStack_80 = *(uint16_t *)(piVar6 + 6);
        _cfg_b4.uStack_7e = *(uint16_t *)((int)piVar5 + 0x16);
        _cfg_b4.uStack_7c = *(uint16_t *)(piVar5 + 6);
        _cfg_b4.uStack_7a = *(uint16_t *)(puVar7 + 2);
        puVar2 = &param_1->field_0x2c;
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)param_1->field_0x28,1,&param_1->field_0x4,&_cfg_b4.uStack_9c);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)param_1->field_0x28,1);
        bVar1 = true;
      }
      if ((bVar1) || (*piVar6 != *piVar5)) {
        _cfg_b4.uStack_24 = 0;
        _cfg_b4.uStack_23 = 0;
        _cfg_b4.uStack_20 = 0;
        _cfg_b4.uStack_1c = 0;
        _cfg_b4.uStack_1b = 0;
        _cfg_b4.uStack_1a = 0;
        _cfg_b4.uStack_18 = 0;
        _cfg_b4.uStack_16 = 0;
        _cfg_b4.uStack_14 = 0;
        _cfg_b4.uStack_12 = 0;
        _cfg_b4.uStack_10 = 0;
        _cfg_b4.uStack_48 = 0;
        _cfg_b4.iStack_44 = piVar6[2];
        _cfg_b4.iStack_38 = piVar5[2];
        _cfg_b4.uStack_40 = (uint16_t)((int)(uint)*(ushort *)(piVar6 + 5) >> 1);
        _cfg_b4.uStack_34 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 5) >> 1);
        _cfg_b4.uStack_3e = (uint16_t)((int)(uint)*(ushort *)(piVar6 + 4) >> 1);
        if (*piVar6 == 1) {
          _cfg_b4.uStack_3c = *(uint16_t *)((int)piVar6 + 0x12);
        }
        else {
          _cfg_b4.uStack_3c = (uint16_t)((int)(uint)*(ushort *)((int)piVar6 + 0x12) >> 1);
        }
        _cfg_b4.uStack_32 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 4) >> 1);
        if (*piVar5 == 1) {
          _cfg_b4.uStack_30 = *(uint16_t *)((int)piVar5 + 0x12);
        }
        else {
          _cfg_b4.uStack_30 = (uint16_t)((int)(uint)*(ushort *)((int)piVar5 + 0x12) >> 1);
        }
        _cfg_b4.uStack_2e = (uint16_t)((int)(uint)*(ushort *)((int)piVar6 + 0x16) >> 1);
        if (*piVar6 == 1) {
          _cfg_b4.uStack_2c = *(uint16_t *)(piVar6 + 6);
        }
        else {
          _cfg_b4.uStack_2c = (uint16_t)((int)(uint)*(ushort *)(piVar6 + 6) >> 1);
        }
        _cfg_b4.uStack_2a = (uint16_t)((int)(uint)*(ushort *)((int)piVar5 + 0x16) >> 1);
        if (*piVar5 == 1) {
          _cfg_b4.uStack_28 = *(uint16_t *)(piVar5 + 6);
        }
        else {
          _cfg_b4.uStack_28 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 6) >> 1);
        }
        _cfg_b4.uStack_26 = *(uint16_t *)((int)puVar7 + 10);
        uVar4 = FUN_1050a63a((int)(piVar6));
        if ((uVar4 & 1) != 0) {
          _cfg_b4.uStack_1c = 1;
        }
        if ((*piVar6 == 2) && ((*(ushort *)(piVar6 + 6) & 1) != 0)) {
          _cfg_b4.uStack_1b = 1;
        }
        puVar2 = &param_1->field_0x2c;
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)param_1->field_0x28,1,&param_1->field_0x4,&_cfg_b4.uStack_48);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)param_1->field_0x28,1);
        _cfg_b4.iStack_44 = piVar6[3];
        _cfg_b4.iStack_38 = piVar5[3];
        _cfg_b4.uStack_26 = *(uint16_t *)(puVar7 + 3);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)param_1->field_0x28,1,&param_1->field_0x4,&_cfg_b4.uStack_48);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
        prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)param_1->field_0x28,1);
      }
      else {
        _cfg_b4.iStack_60 = piVar6[2];
        _cfg_b4.iStack_5c = piVar5[2];
        _cfg_b4.uStack_58 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 4) >> 1);
        if (*piVar6 == 1) {
          _cfg_b4.uStack_56 = *(uint16_t *)((int)piVar5 + 0x12);
        }
        else {
          _cfg_b4.uStack_56 = (uint16_t)((int)(uint)*(ushort *)((int)piVar5 + 0x12) >> 1);
        }
        _cfg_b4.uStack_54 = (uint16_t)((int)(uint)*(ushort *)(piVar6 + 5) >> 1);
        _cfg_b4.uStack_52 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 5) >> 1);
        _cfg_b4.uStack_50 = (uint16_t)((int)(uint)*(ushort *)((int)piVar6 + 0x16) >> 1);
        if (*piVar6 == 1) {
          _cfg_b4.uStack_4e = *(uint16_t *)(piVar6 + 6);
        }
        else {
          _cfg_b4.uStack_4e = (uint16_t)((int)(uint)*(ushort *)(piVar6 + 6) >> 1);
        }
        _cfg_b4.uStack_4c = (uint16_t)((int)(uint)*(ushort *)((int)piVar5 + 0x16) >> 1);
        if (*piVar5 == 1) {
          _cfg_b4.uStack_4a = *(uint16_t *)(piVar5 + 6);
        }
        else {
          _cfg_b4.uStack_4a = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 6) >> 1);
        }
        puVar7 = &param_1->field_0x2c;
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
        imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24),&param_1->field_0x4,&_cfg_b4.iStack_60);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
        imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24));
        _cfg_b4.iStack_60 = piVar6[3];
        _cfg_b4.iStack_5c = piVar5[3];
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
        imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24),&param_1->field_0x4,&_cfg_b4.iStack_60);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
        imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24));
      }
      iVar8 = *(int *)*param_2;
      (((vtbl_entry*)(iVar8))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar8))[2].adj,0x900001,param_2[3]);
    }
    pvVar3 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar3,0x14,0);
    return;
  }
  return;
}

/* @k10d cls_105d5370_new @ 0x1050936e
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105d5370; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5370 (vtable 0x105d5370, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105d5370; returns param_1
 * @end */

uint32_t * cls_105d5370_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x1c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105d5370/*ROM*/;
    *(uint8_t *)(param_1 + 1) = 0;
    *(uint8_t *)((int)param_1 + 5) = 0;
    *(uint8_t *)((int)param_1 + 6) = 0;
    *(uint16_t *)(param_1 + 2) = 0;
    *(uint16_t *)((int)param_1 + 10) = 0;
    *(uint16_t *)(param_1 + 3) = 0;
    *(uint16_t *)((int)param_1 + 0xe) = 0;
    *(uint16_t *)(param_1 + 4) = 0;
    *(uint8_t *)((int)param_1 + 0x12) = 1;
    *(uint16_t *)(param_1 + 5) = 0;
    *(uint16_t *)((int)param_1 + 0x16) = 0;
    param_1[6] = 0;
  }
  return param_1;
}

/* @k10d cls_105d5370_delete @ 0x105093dc
 * name: verified (structural evidence: stores vtable 0x105d5370 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5370 (vtable 0x105d5370): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5370 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5370_delete(cls_105d5370 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5370 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5370/*ROM*/);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_offset_from_helper @ 0x10509412
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores the second result plus 0x14 into the object at offset
 *   0x18.
 * summary:
 *   This virtual method (slot 2 of cls_105d5370) calls get_or_init_sram_buffer_104277bc to
 *   obtain a pointer, then passes that pointer and the constant 0xc1 to
 *   read_table_entry_field. The integer result of read_table_entry_field is incremented by
 *   0x14 and written to the caller-provided object at offset 0x18. The function returns 1
 *   unconditionally. The specific roles of the two callees are unknown, so the operation is
 *   described mechanically.
 * @end */

uint32_t store_offset_from_helper(cls_105d5370 *param_1)

{
  void *pvVar1;
  int iVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  iVar2 = service_registry_lookup(pvVar1,0xc1);
  param_1->field_0x18 = iVar2 + 0x14;
  return 1;
}

/* @k10d release_object_resource @ 0x1050943a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Checks a resource handle at offset 0x18 and conditionally releases it before calling a
 *   cleanup routine.
 * summary:
 *   The function reads a pointer from offset 0x18 of the object. It calls
 *   test_high_bit_of_first_word to check the state of this resource; if non-zero, it calls
 *   set_bit15_of_first_word to reset or release it. Finally, it calls
 *   set_object_flag_bits_0x110 with the resource pointer and zero arguments, likely
 *   performing final cleanup or deallocation. The function always returns 1.
 * @end */

uint32_t release_object_resource(cls_105d5370 *param_1)

{
  int iVar1;
  
  iVar1 = prime_ccd_ch_op_4562((void *)param_1->field_0x18);
  if (iVar1 != 0) {
    set_bit15_of_first_word((uint32_t *)(param_1->field_0x18),0);
  }
  prime_ccd_ch_reg_110_4cc8((void *)param_1->field_0x18,0,0);
  return 1;
}

/* @k10d empty_stub_10509476 @ 0x10509476
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 269_display_channel_manager (address-natural: after release_object_resource 0x1050943a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10509476(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_when_second_arg_zero @ 0x10509478
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper with two derived arguments only when the second parameter is zero.
 * summary:
 *   Checks if param_2 equals zero. If true, calls write_twelve_bytes_to_mmio_block with
 *   param_1 and param_1 + 4 as arguments. Otherwise, returns immediately without side
 *   effects. The role of the callee is unknown.
 * @end */

void call_helper_when_second_arg_zero(int param_1,int param_2)

{
  if (param_2 == 0) {
    write_twelve_bytes_to_mmio_block(param_1,(char *)(param_1 + 4));
  }
  return;
}

/* @k10d call_helper_with_offset_0x18_10509488 @ 0x10509488
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x18 to set_object_flag_bits_0x110 with arguments 1 and 0.
 * summary:
 *   The function dereferences the field at offset 0x18 of the object pointed to by param_1
 *   and passes it as the first argument to set_object_flag_bits_0x110, along with the
 *   constants 1 and 0. No other operations or side effects are visible in the pseudocode.
 *   The role of set_object_flag_bits_0x110 is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_offset_0x18_10509488(int param_1)

{
  prime_ccd_ch_reg_110_4cc8((int *)(*(uint32_t *)(param_1 + 0x18)),1,0);
  return;
}

/* @k10d call_helper_with_offset_0x18_1050949e @ 0x1050949e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from param_1+0x18 and passes it with 0 and param_2 to
 *   set_object_flag_bits_0x110.
 * summary:
 *   The function dereferences the field at offset 0x18 of the object pointed to by param_1
 *   and forwards it, along with the constant 0 and param_2, to the callee
 *   set_object_flag_bits_0x110. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */

void call_helper_with_offset_0x18_1050949e(int param_1,uint32_t param_2)

{
  prime_ccd_ch_reg_110_4cc8((int *)(*(uint32_t *)(param_1 + 0x18)),(int)(0),(int)(param_2));
  return;
}

/* @k10d write_twelve_bytes_to_mmio_block @ 0x105094b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void write_twelve_bytes_to_mmio_block(int param_1,uint8_t *param_2)

{
  prime_ccd_ch_reg_110_4d22((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(*param_2));
  prime_ccd_ch_reg_110_4daa((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[1]));
  prime_ccd_ch_reg_110_4dee((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[2]));
  prime_ccd_ch_reg_110_4e32((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  prime_ccd_ch_reg_112_4ea2((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_ccd_ch_reg_114_4ec4((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 6)));
  prime_ccd_ch_reg_116_4ee6((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 8)));
  prime_ccd_ch_reg_118_4f08((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 10)));
  prime_ccd_ch_reg_110_4e76((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0xc)));
  prime_ccd_ch_reg_110_4d66((int *)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[0xe]));
  prime_ccd_ch_reg_11a_4f2a((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0x10)));
  prime_ccd_ch_reg_11c_4f4c((int *)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 0x12)));
  return;
}

/* @k10d cls_105d5398_new @ 0x1050957e
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d5398; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5398 (vtable 0x105d5398, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d5398; returns param_1
 * @end */

uint32_t * cls_105d5398_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105d5398/*ROM*/;
  }
  return param_1;
}

/* @k10d cls_105d5398_delete @ 0x105095b2
 * name: verified (structural evidence: stores vtable 0x105d5398 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5398 (vtable 0x105d5398): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5398 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5398_delete(cls_105d5398 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5398 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105d5398/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_105095e8 @ 0x105095e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_105095e8(void)

{
  return 1;
}

/* @k10d return_true_stub_105095ec @ 0x105095ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105d5398 that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role is
 *   not determinable from the code alone.
 * @end */

uint32_t return_true_stub_105095ec(void)

{
  return 1;
}

/* @k10d empty_stub_105095f0 @ 0x105095f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 269_display_channel_manager (address-natural: after return_true_stub_105095ec 0x105095ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_105095f0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_105095f2 @ 0x105095f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 96 bytes)
 * unit: 269_display_channel_manager (address-natural: after return_true_stub_105095ec 0x105095ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x10509650) overlaps instruction at (ram,0x1050964e)
    */

void FUN_105095f2(uint32_t param_1,int param_2,int param_3)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  uint16_t *puVar11;
  uint16_t *puVar12;
  int iVar13;
  uint uVar14;
  uint16_t uVar15;
  uint16_t *puStack_ac;
  uint16_t *puStack_a8;
  uint16_t *puStack_a4;
  int *piStack_a0;
  int *piStack_9c;
  uint uStack_98;
  uint uStack_94;
  uint uStack_90;
  uint uStack_8c;
  int iStack_78;
  uint uStack_5c;
  int iStack_1c;
  int iStack_18;
  
  piVar6 = *(int **)(param_2 + 0x10);
  piVar5 = *(int **)(param_2 + 0x14);
  piStack_9c = *(int **)(param_2 + 0x18);
  piStack_a0 = *(int **)(param_2 + 0x1c);
  puStack_a4 = *(uint16_t **)(param_3 + 4);
  puStack_a8 = *(uint16_t **)(param_3 + 8);
  puStack_ac = *(uint16_t **)(param_3 + 0xc);
  puVar12 = *(uint16_t **)(param_3 + 0x10);
  puVar11 = *(uint16_t **)(param_3 + 0x14);
  puVar7 = *(uint **)(param_3 + 0x18);
  puVar9 = *(uint **)(param_3 + 0x1c);
  uVar2 = (uint)*(ushort *)(param_2 + 6);
  uVar3 = (uint)*(ushort *)(param_2 + 4);
  if (*(char *)(param_2 + 2) == '\0') {
    iStack_18 = 0;
    if (uVar2 != 0) {
      do {
        if (uVar3 != 0) {
          iVar13 = uVar3 - 2;
          if (1 < iVar13) {
            while( true ) {
              *puStack_a4 = (short)((uint)(*piVar6 + *piVar5) >> 0xb);
              *puVar7 = piVar6[3];
              *puVar9 = piVar5[3];
              if (*puVar7 == 0) {
                uVar15 = 0;
                *puStack_a8 = 0;
              }
              else {
                *puStack_a8 = (short)((uint)piVar6[1] / *puVar7);
                uVar15 = (uint16_t)((uint)piVar6[2] / *puVar7);
              }
              *puStack_ac = uVar15;
              if (*puVar9 == 0) {
                uVar15 = 0;
                *puVar11 = 0;
              }
              else {
                *puVar11 = (short)((uint)piVar5[1] / *puVar9);
                uVar15 = (uint16_t)((uint)piVar5[2] / *puVar9);
              }
              *puVar12 = uVar15;
              puStack_a4[1] = (short)((uint)(piVar6[4] + piVar5[4]) >> 0xb);
              puVar8 = puVar7 + 1;
              *puVar8 = piVar6[7];
              puVar10 = puVar9 + 1;
              *puVar10 = piVar5[7];
              if (*puVar8 == 0) {
                uVar15 = 0;
                puStack_a8[1] = 0;
              }
              else {
                puStack_a8[1] = (short)((uint)piVar6[5] / *puVar8);
                uVar15 = (uint16_t)((uint)piVar6[6] / *puVar8);
              }
              puStack_ac[1] = uVar15;
              if (*puVar10 == 0) {
                uVar15 = 0;
                puVar11[1] = 0;
              }
              else {
                puVar11[1] = (short)((uint)piVar5[5] / *puVar10);
                uVar15 = (uint16_t)((uint)piVar5[6] / *puVar10);
              }
              puVar12[1] = uVar15;
              piVar5 = piVar5 + 8;
              puStack_a4 = puStack_a4 + 2;
              piVar6 = piVar6 + 8;
              puStack_a8 = puStack_a8 + 2;
              puVar12 = puVar12 + 2;
              puStack_ac = puStack_ac + 2;
              puVar11 = puVar11 + 2;
              puVar7 = puVar7 + 2;
              iVar13 = iVar13 + -2;
              if (iVar13 < 0) break;
              puVar9 = puVar9 + 2;
            }
            puVar9 = puVar9 + 2;
          }
          iVar13 = iVar13 + 1;
          if (-1 < iVar13) {
            while( true ) {
              *puStack_a4 = (short)((uint)(*piVar6 + *piVar5) >> 0xb);
              *puVar7 = piVar6[3];
              *puVar9 = piVar5[3];
              if (*puVar7 == 0) {
                uVar15 = 0;
                *puStack_a8 = 0;
              }
              else {
                *puStack_a8 = (short)((uint)piVar6[1] / *puVar7);
                uVar15 = (uint16_t)((uint)piVar6[2] / *puVar7);
              }
              *puStack_ac = uVar15;
              if (*puVar9 == 0) {
                uVar15 = 0;
                *puVar11 = 0;
              }
              else {
                *puVar11 = (short)((uint)piVar5[1] / *puVar9);
                uVar15 = (uint16_t)((uint)piVar5[2] / *puVar9);
              }
              *puVar12 = uVar15;
              puStack_a4 = puStack_a4 + 1;
              puVar12 = puVar12 + 1;
              puStack_a8 = puStack_a8 + 1;
              piVar6 = piVar6 + 4;
              puStack_ac = puStack_ac + 1;
              puVar11 = puVar11 + 1;
              piVar5 = piVar5 + 4;
              puVar7 = puVar7 + 1;
              iVar13 = iVar13 + -1;
              if (iVar13 < 0) break;
              puVar9 = puVar9 + 1;
            }
            puVar9 = puVar9 + 1;
          }
        }
        iStack_18 = iStack_18 + 1;
      } while (iStack_18 < (int)uVar2);
    }
  }
  else {
    iStack_1c = 0;
    if (uVar2 != 0) {
      do {
        uStack_5c = uVar3;
        if (uVar3 != 0) {
          do {
            iStack_78 = ((uint)(*piVar6 + *piVar5) >> 0xb) -
                        ((uint)(*piStack_9c + *piStack_a0) >> 0xb);
            if (iStack_78 < 0) {
              iStack_78 = 0;
            }
            *puVar7 = piVar6[3];
            uStack_94 = piVar5[3];
            *puVar9 = uStack_94;
            uVar14 = piStack_9c[3];
            uVar4 = piStack_a0[3];
            uStack_90 = *puVar7;
            if (uStack_90 == 0) {
              uStack_8c = 0;
              uStack_90 = 0;
            }
            else if (uVar14 == 0) {
              uStack_8c = (uint)piVar6[1] / uStack_90;
              uStack_90 = (uint)piVar6[2] / uStack_90;
            }
            else {
              uStack_8c = (uint)piVar6[1] / uStack_90 - (uint)piStack_9c[1] / uVar14;
              uStack_90 = (uint)piVar6[2] / uStack_90 - (uint)piStack_9c[2] / uVar14;
            }
            if (uStack_94 == 0) {
              uStack_98 = 0;
              uStack_94 = 0;
            }
            else if (uVar4 == 0) {
              uStack_98 = (uint)piVar5[1] / uStack_94;
              uStack_94 = (uint)piVar5[2] / uStack_94;
            }
            else {
              uStack_98 = (uint)piVar5[1] / uStack_94 - (uint)piStack_a0[1] / uVar4;
              uStack_94 = (uint)piVar5[2] / uStack_94 - (uint)piStack_a0[2] / uVar4;
            }
            if ((int)uStack_8c < 0) {
              uStack_8c = 0;
            }
            if ((int)uStack_90 < 0) {
              uStack_90 = 0;
            }
            if ((int)uStack_98 < 0) {
              uStack_98 = 0;
            }
            if ((int)uStack_94 < 0) {
              uStack_94 = 0;
            }
            *puStack_a4 = (short)iStack_78;
            piVar6 = piVar6 + 4;
            *puStack_a8 = (short)uStack_8c;
            piVar5 = piVar5 + 4;
            *puStack_ac = (short)uStack_90;
            puVar7 = puVar7 + 1;
            *puVar11 = (short)uStack_98;
            puVar11 = puVar11 + 1;
            *puVar12 = (short)uStack_94;
            puVar12 = puVar12 + 1;
            piStack_9c = piStack_9c + 4;
            puVar9 = puVar9 + 1;
            piStack_a0 = piStack_a0 + 4;
            puStack_a4 = puStack_a4 + 1;
            puStack_a8 = puStack_a8 + 1;
            puStack_ac = puStack_ac + 1;
            uVar4 = uStack_5c - 1;
            bVar1 = 0 < (int)uStack_5c;
            uStack_5c = uVar4;
          } while (bVar1 && uVar4 != 0);
        }
        iStack_1c = iStack_1c + 1;
      } while (iStack_1c < (int)uVar2);
    }
  }
  return;
}

/* @k10d send_grid_data_in_blocks @ 0x1050a058
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a 2D grid of 32-bit values and sends each element via a write function,
 *   with periodic control calls.
 * summary:
 *   The function checks a flag at param_2+0x40 and, if set, reads row/column dimensions
 *   from param_3. It then loops through two data arrays (pointers at param_3+0x10 and
 *   param_3+0x14), calling copy_stream_bytes_into_struct for each element. It intersperses
 *   calls to append_newline_to_buffer and append_bytes_to_ring_buffer with specific
 *   constants, likely for synchronization or mode switching. The structure suggests
 *   transmitting a matrix of values, possibly for a histogram or metering display.
 * @end */

void send_grid_data_in_blocks(uint32_t param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint32_t *puVar3;
  int iVar4;
  int iVar5;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  
  if (*(char *)(param_2 + 0x40) != '\0') {
    uVar1 = (uint)*(ushort *)(param_3 + 6);
    uVar2 = (uint)*(ushort *)(param_3 + 4);
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d53c0/*ROM*/,0);
    puVar3 = *(uint32_t **)(param_3 + 0x10);
    iStack_10 = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar4 = uVar2 - 3;
          if (2 < iVar4) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(void *)(*puVar3),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(void *)(puVar3[4]),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(void *)(puVar3[8]),(int)(1),(void *)(0));
              iVar4 = iVar4 + -3;
              puVar3 = puVar3 + 0xc;
            } while (-1 < iVar4);
          }
          for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(void *)(*puVar3),(int)(1),(void *)(0));
            puVar3 = puVar3 + 4;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_10 = iStack_10 + 1;
      } while (iStack_10 < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d53cc/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x10);
    iStack_14 = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar5 = uVar2 - 3;
          if (2 < iVar5) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 4)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x14)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x24)),(int)(1),(void *)(0));
              iVar5 = iVar5 + -3;
              iVar4 = iVar4 + 0x30;
            } while (-1 < iVar5);
          }
          for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 4)),(int)(1),(void *)(0));
            iVar4 = iVar4 + 0x10;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_14 = iStack_14 + 1;
      } while (iStack_14 < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d53d8/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x10);
    iStack_18 = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar5 = uVar2 - 3;
          if (2 < iVar5) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 8)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x18)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x28)),(int)(1),(void *)(0));
              iVar5 = iVar5 + -3;
              iVar4 = iVar4 + 0x30;
            } while (-1 < iVar5);
          }
          for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 8)),(int)(1),(void *)(0));
            iVar4 = iVar4 + 0x10;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_18 = iStack_18 + 1;
      } while (iStack_18 < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d53e4/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x10);
    iStack_1c = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar5 = uVar2 - 3;
          if (2 < iVar5) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0xc)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x1c)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x2c)),(int)(1),(void *)(0));
              iVar5 = iVar5 + -3;
              iVar4 = iVar4 + 0x30;
            } while (-1 < iVar5);
          }
          for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0xc)),(int)(1),(void *)(0));
            iVar4 = iVar4 + 0x10;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_1c = iStack_1c + 1;
      } while (iStack_1c < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d53f4/*ROM*/,0);
    puVar3 = *(uint32_t **)(param_3 + 0x14);
    iStack_20 = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar4 = uVar2 - 3;
          if (2 < iVar4) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(void *)(*puVar3),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(void *)(puVar3[4]),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(void *)(puVar3[8]),(int)(1),(void *)(0));
              iVar4 = iVar4 + -3;
              puVar3 = puVar3 + 0xc;
            } while (-1 < iVar4);
          }
          for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(void *)(*puVar3),(int)(1),(void *)(0));
            puVar3 = puVar3 + 4;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_20 = iStack_20 + 1;
      } while (iStack_20 < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d5400/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x14);
    iStack_24 = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar5 = uVar2 - 3;
          if (2 < iVar5) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 4)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x14)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x24)),(int)(1),(void *)(0));
              iVar5 = iVar5 + -3;
              iVar4 = iVar4 + 0x30;
            } while (-1 < iVar5);
          }
          for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 4)),(int)(1),(void *)(0));
            iVar4 = iVar4 + 0x10;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_24 = iStack_24 + 1;
      } while (iStack_24 < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d540c/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x14);
    iStack_28 = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar5 = uVar2 - 3;
          if (2 < iVar5) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 8)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x18)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x28)),(int)(1),(void *)(0));
              iVar5 = iVar5 + -3;
              iVar4 = iVar4 + 0x30;
            } while (-1 < iVar5);
          }
          for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 8)),(int)(1),(void *)(0));
            iVar4 = iVar4 + 0x10;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_28 = iStack_28 + 1;
      } while (iStack_28 < (int)uVar1);
    }
    append_newline_to_buffer(param_2,0);
    append_bytes_to_ring_buffer(param_2,0x105d5418/*ROM*/,0);
    iVar4 = *(int *)(param_3 + 0x14);
    iStack_2c = 0;
    if (uVar1 != 0) {
      do {
        if (uVar2 != 0) {
          iVar5 = uVar2 - 3;
          if (2 < iVar5) {
            do {
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0xc)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x1c)),(int)(1),(void *)(0));
              copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0x2c)),(int)(1),(void *)(0));
              iVar5 = iVar5 + -3;
              iVar4 = iVar4 + 0x30;
            } while (-1 < iVar5);
          }
          for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
            copy_stream_bytes_into_struct((int)(param_2),(char *)(*(uint32_t *)(iVar4 + 0xc)),(int)(1),(void *)(0));
            iVar4 = iVar4 + 0x10;
          }
        }
        append_newline_to_buffer(param_2,0);
        iStack_2c = iStack_2c + 1;
      } while (iStack_2c < (int)uVar1);
    }
  }
  return;
}

/* @k10d FUN_1050a63a @ 0x1050a63a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 269_display_channel_manager (address-natural: after send_grid_data_in_blocks 0x1050a058)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1050a63a(int param_1)

{
  return (uint)*(ushort *)(param_1 + 0x14) * (uint)*(ushort *)(param_1 + 0x18) +
         *(int *)(param_1 + 4) + (uint)*(ushort *)(param_1 + 0x16);
}

/* @k10d compute_scaled_offset_sum @ 0x1050a656
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

int compute_scaled_offset_sum(int *param_1)

{
  int iVar1;
  
  if (*param_1 == 1) {
    iVar1 = ((int)(uint)*(ushort *)(param_1 + 5) >> 1) * (uint)*(ushort *)(param_1 + 6) + param_1[2]
            + ((int)(uint)*(ushort *)((int)param_1 + 0x16) >> 1);
  }
  else if (*param_1 == 0) {
    iVar1 = (uint)*(ushort *)(param_1 + 5) * (uint)*(ushort *)(param_1 + 6) + param_1[2] +
            (uint)*(ushort *)((int)param_1 + 0x16);
  }
  else {
    iVar1 = ((int)(uint)*(ushort *)(param_1 + 5) >> 1) * ((int)(uint)*(ushort *)(param_1 + 6) >> 1)
            + param_1[2] + ((int)(uint)*(ushort *)((int)param_1 + 0x16) >> 1);
  }
  return iVar1;
}

/* @k10d compute_scaled_sum_from_struct @ 0x1050a6b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Computes a sum of three fields from a struct, applying conditional right-shifts to two
 *   of them based on a mode byte.
 * summary:
 *   Reads a mode byte at the start of the input struct. If the mode is 1, it right-shifts
 *   the field at offset 0x0a by 1 before multiplying it by the field at offset 0x0c, adds
 *   the field at offset 0x0c, and adds the field at offset 0x16 right-shifted by 1. If the
 *   mode is 0, it performs the same calculation without any shifts. For any other mode, it
 *   right-shifts both the field at offset 0x0a and the field at offset 0x0c by 1 before
 *   multiplying them, then adds the field at offset 0x0c and the field at offset 0x16
 *   right-shifted by 1. Returns the resulting integer.
 * @end */

int compute_scaled_sum_from_struct(int *param_1)

{
  int iVar1;
  
  if (*param_1 == 1) {
    iVar1 = ((int)(uint)*(ushort *)(param_1 + 5) >> 1) * (uint)*(ushort *)(param_1 + 6) + param_1[3]
            + ((int)(uint)*(ushort *)((int)param_1 + 0x16) >> 1);
  }
  else if (*param_1 == 0) {
    iVar1 = (uint)*(ushort *)(param_1 + 5) * (uint)*(ushort *)(param_1 + 6) + param_1[3] +
            (uint)*(ushort *)((int)param_1 + 0x16);
  }
  else {
    iVar1 = ((int)(uint)*(ushort *)(param_1 + 5) >> 1) * ((int)(uint)*(ushort *)(param_1 + 6) >> 1)
            + param_1[3] + ((int)(uint)*(ushort *)((int)param_1 + 0x16) >> 1);
  }
  return iVar1;
}

/* @k10d clone_struct_with_heap_alloc @ 0x1050a70e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void clone_struct_with_heap_alloc(uint32_t *param_1,uint32_t *param_2)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x1c), param_1 != (uint32_t *)0x0)) {
    *param_1 = 1;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    *(uint16_t *)(param_1 + 4) = 0;
    *(uint16_t *)((int)param_1 + 0x12) = 0;
    *(uint16_t *)(param_1 + 5) = 0;
    *(uint16_t *)((int)param_1 + 0x16) = 0;
    *(uint16_t *)(param_1 + 6) = 0;
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    param_1[3] = param_2[3];
    *(uint16_t *)(param_1 + 4) = *(uint16_t *)(param_2 + 4);
    *(uint16_t *)((int)param_1 + 0x12) = *(uint16_t *)((int)param_2 + 0x12);
    *(uint16_t *)(param_1 + 5) = *(uint16_t *)(param_2 + 5);
    *(uint16_t *)((int)param_1 + 0x16) = *(uint16_t *)((int)param_2 + 0x16);
    *(uint16_t *)(param_1 + 6) = *(uint16_t *)(param_2 + 6);
  }
  return;
}

/* @k10d FUN_1050a788 @ 0x1050a788
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 269_display_channel_manager (address-natural: after clone_struct_with_heap_alloc 0x1050a70e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1050a788(uint32_t *param_1,uint32_t *param_2)

{
  if (param_1 != param_2) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    param_1[3] = param_2[3];
    *(uint16_t *)(param_1 + 4) = *(uint16_t *)(param_2 + 4);
    *(uint16_t *)((int)param_1 + 0x12) = *(uint16_t *)((int)param_2 + 0x12);
    *(uint16_t *)(param_1 + 5) = *(uint16_t *)(param_2 + 5);
    *(uint16_t *)((int)param_1 + 0x16) = *(uint16_t *)((int)param_2 + 0x16);
    *(uint16_t *)(param_1 + 6) = *(uint16_t *)(param_2 + 6);
  }
  return;
}

/* @k10d cls_105d5428_new @ 0x1050a7c2
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105d5428; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5428 (vtable 0x105d5428, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105d5428; returns param_1
 * @end */

uint32_t * cls_105d5428_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    cls_105c2a40_new((cls_105c2a40 *)((param_1 + 1)));
    *param_1 = 0x105d5428/*ROM*/;
    param_1[1] = 0x105d5458/*ROM*/;
    param_1[2] = 0;
  }
  return param_1;
}

/* @k10d cls_105d5428_delete @ 0x1050a812
 * name: verified (structural evidence: stores vtable 0x105d5428 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5428 (vtable 0x105d5428): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5428 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5428_delete(cls_105d5428 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5428 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5428/*ROM*/);
    param_1->field_0x4 = 0x105d5458/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_query_result_at_offset_8_1050a860 @ 0x1050a860
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Calls an object getter and a query function with constant 0xba, storing the result at
 *   offset 8 of the object.
 * summary:
 *   Retrieves a pointer from get_or_init_sram_buffer_104277bc, passes it to
 *   read_table_entry_field with argument 0xba, and writes the returned value to *(param_1 +
 *   8). Returns 1 unconditionally. The specific roles of the callees are unknown, so the
 *   operation is described mechanically as a query-and-store pattern.
 * @end */

uint32_t store_query_result_at_offset_8_1050a860(cls_105d5428 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xba);
  param_1->field_0x8 = uVar2;
  return 1;
}

/* @k10d virtual_slot3_stub_1050a884 @ 0x1050a884
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 as a virtual method implementation.
 * summary:
 *   This function is a trivial stub that returns 1. It is identified as virtual method slot
 *   3 of class cls_105d5428. No other logic, memory access, or side effects are present in
 *   the pseudocode.
 * @end */

uint32_t virtual_slot3_stub_1050a884(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1050a888 @ 0x1050a888
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 269_display_channel_manager (address-natural: after virtual_slot3_stub_1050a884 0x1050a884)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1050a888(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d reset_six_config_slots @ 0x1050a88a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Invokes six distinct subroutines with a derived pointer and specific constant
 *   arguments.
 * summary:
 *   The function extracts a pointer from offset 8 of the input parameter and adds 0x13 to
 *   it. It then calls six different functions at fixed addresses (0x10450cfe through
 *   0x10450e88), passing the derived pointer and various constants (0, 1, 0x80) as
 *   arguments. No other side effects or memory writes are visible in the pseudocode.
 * @end */

void reset_six_config_slots(cls_105d5428 *param_1)

{
  prime_b2y_lut_set_reg_0c00_2((uint32_t)(param_1->field_0x8 + 0x13), (int)(0));
  prime_b2y_lut_set_reg_0c00_3((uint32_t)(param_1->field_0x8 + 0x13), (int)(0));
  prime_b2y_lut_set_reg_0c00_4((uint32_t)(param_1->field_0x8 + 0x13), (int)(0));
  prime_b2y_lut_set_reg_0c00_5((uint32_t)(param_1->field_0x8 + 0x13), (int)(1));
  prime_b2y_lut_set_reg_0c00_6((uint32_t)(param_1->field_0x8 + 0x13), (ushort)(0), (ushort)(0));
  prime_b2y_lut_set_reg_0c02((uint32_t)(param_1->field_0x8 + 0x13), (short)(0x80), (ushort)(0x80));
  return;
}

/* @k10d cls_105d5470_new @ 0x1050a8fc
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105d5470; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5470 (vtable 0x105d5470, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105d5470; returns param_1
 * @end */

uint32_t * cls_105d5470_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d5470/*ROM*/;
    param_1[1] = 0x105d54a8/*ROM*/;
    param_1[6] = 0x105d54c0/*ROM*/;
    param_1[9] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 10))));
  }
  return param_1;
}

/* @k10d cls_105d5470_delete @ 0x1050a96e
 * name: verified (structural evidence: stores vtable 0x105d5470 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5470 (vtable 0x105d5470): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5470 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5470_delete(cls_105d5470 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5470 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5470/*ROM*/);
    param_1->field_0x4 = 0x105d54a8/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d54c0/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x28), 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x8,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_helpers_1050a9e2 @ 0x1050a9e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on its fields at offsets 0x28 and
 *   8.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls wait_flg_obj on the field
 *   at offset 0x28 with a zero argument. It then calls rtos_task_alloc_and_create on the
 *   field at offset 8 with arguments 0x10, 0x1000, and 4. It returns 1. The specific roles
 *   of the callees and the object fields are not determinable from the provided
 *   information.
 * @end */

uint32_t init_object_with_two_helpers_1050a9e2(cls_105d5470 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x28), 0);
  rtos_task_alloc_and_create((RtosTask *)&param_1->field_0x8,0x10,0x1000,4);
  return 1;
}

/* @k10d virtual_slot3_set_flag_19 @ 0x1050aa12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t virtual_slot3_set_flag_19(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x13,0);
  return 1;
}

/* @k10d empty_stub_1050aa2e @ 0x1050aa2e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 269_display_channel_manager (address-natural: after virtual_slot3_set_flag_19 0x1050aa12)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1050aa2e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_on_two_event_ids_1050aa30 @ 0x1050aa30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t set_flag_on_two_event_ids_1050aa30(cls_105d5470 *param_1,int param_2)

{
  if (param_2 == 0x300001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x28), 0x1);
  }
  if (param_2 == 0x300002) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x28), 0x2);
  }
  return 0;
}

/* @k10d dispatch_virtual_event_with_guard @ 0x1050aa70
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object if a specific tag matches, wrapping the call with
 *   helper functions.
 * summary:
 *   Checks if param_2 is non-null and if param_2[2] equals 0x1130001. If so, it calls
 *   get_or_init_singleton_object_1051d40e and update_camera_state_flags (with args 0x13,
 *   1), then process_exposure_parameter_update, and finally performs a virtual call via the
 *   vtable at offset 0x14. It always calls get_or_init_singleton_object_1051d40e and
 *   update_camera_state_flags (with args 0x13, 0) at the end if param_2 is non-null. The
 *   specific tag 0x1130001 and the virtual call pattern suggest an event or message
 *   dispatch mechanism, but the specific subsystem is not identifiable from the provided
 *   callees.
 * @end */

void dispatch_virtual_event_with_guard(cls_105d5470 *param_1,int *param_2)

{
  void *pvVar1;
  int iVar2;
  
  if (param_2 != (int *)0x0) {
    if (param_2[2] == 0x1130001) {
      pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar1,0x13,1);
      process_exposure_parameter_update((int)(param_1),(int *)(param_2[1]));
      iVar2 = *(int *)*param_2;
      (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0x1130001,param_2[3]);
    }
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar1,0x13,0);
  }
  return;
}

/* @k10d compute_clipped_viewport @ 0x1050aade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t compute_clipped_viewport(uint32_t param_1,int *param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar9 = param_2[2];
  iVar7 = param_2[3];
  uVar1 = param_2[4] * *param_2;
  uVar2 = param_2[5] * param_2[1];
  iVar4 = iVar9 - (uVar1 >> 1);
  iVar3 = iVar7 - (uVar2 >> 1);
  iVar6 = (uVar1 >> 1) + iVar9;
  iVar10 = param_2[6];
  iVar12 = param_2[7];
  iVar5 = (uVar2 >> 1) + iVar7;
  if ((uVar1 < (uint)(iVar10 * 0x100) || uVar1 + iVar10 * -0x100 == 0) &&
     (uVar2 < (uint)(iVar12 * 0x100) || uVar2 + iVar12 * -0x100 == 0)) {
    if (iVar4 < 0) {
      iVar11 = -iVar4;
      iVar9 = iVar9 + iVar11;
      iVar4 = 0;
      iVar6 = iVar11 + iVar6;
    }
    if (iVar3 < 0) {
      iVar11 = -iVar3;
      iVar7 = iVar7 + iVar11;
      iVar3 = 0;
      iVar5 = iVar11 + iVar5;
    }
    iVar11 = iVar6;
    if (iVar10 * 0x100 < iVar6) {
      iVar11 = (iVar10 + -1) * 0x100;
      iVar6 = iVar6 + (iVar10 + -1) * -0x100;
      iVar9 = iVar9 - iVar6;
      iVar4 = iVar4 - iVar6;
    }
    iVar6 = iVar5;
    if (iVar12 * 0x100 < iVar5) {
      iVar6 = (iVar12 + -1) * 0x100;
      iVar5 = iVar5 + (iVar12 + -1) * -0x100;
      iVar7 = iVar7 - iVar5;
      iVar3 = iVar3 - iVar5;
    }
    iVar5 = (int)(((uint)(iVar4 >> 0xb) >> 0x14) + iVar4) >> 0xc;
    iVar10 = iVar5 * 0x10;
    iVar13 = (int)(((uint)(iVar3 >> 7) >> 0x18) + iVar3) >> 8;
    iVar12 = iVar4 + iVar5 * -0x1000;
    iVar5 = iVar3 + iVar13 * -0x100;
    if (0x1000 < iVar12) {
      iVar12 = iVar12 + -0x1000;
      iVar10 = iVar10 + 0x10;
    }
    if (0x100 < iVar5) {
      iVar5 = iVar5 + -0x100;
      iVar13 = iVar13 + 1;
    }
    *param_3 = iVar9;
    param_3[1] = iVar7;
    param_3[2] = iVar4;
    param_3[3] = iVar3;
    param_3[4] = iVar11;
    param_3[5] = iVar6;
    param_3[6] = iVar10;
    param_3[7] = iVar13;
    param_3[8] = iVar12;
    param_3[9] = iVar5;
    uVar8 = 1;
  }
  else {
    uVar8 = 0;
  }
  return uVar8;
}

/* @k10d process_exposure_parameter_update @ 0x1050abea
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Updates exposure-related parameters and triggers a hardware sequence via helper calls.
 * summary:
 *   The function reads a block of 16-bit parameters from param_2, calls
 *   compute_clipped_viewport to process them, and writes results back to param_2. It then
 *   constructs a local structure and invokes a sequence of functions (eventflag_clr_flg,
 *   build_sensor_readout_params, eventflag_wai_flg, configure_timer_channel_state) that
 *   appear to control a hardware state machine or communication channel. The logic includes
 *   conditional bit-shifting of parameters based on flags in the input structure,
 *   suggesting adjustment of exposure values or timing parameters.
 * @end */

/* WARNING: Instruction at (ram,0x1050ac84) overlaps instruction at (ram,0x1050ac82)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_exposure_parameter_update(int param_1,int *param_2)

{
  struct {
    uint uStack_90;
    uint uStack_8c;
    int iStack_88;
    int iStack_84;
    uint uStack_80;
    uint uStack_7c;
    uint uStack_78;
    uint uStack_74;
    int iStack_70;
    int iStack_6c;
    int iStack_68;
    int iStack_64;
    int iStack_60;
    int iStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint32_t uStack_48;
    int iStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    int iStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint32_t uStack_20;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint8_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint32_t uStack_c;
  } _cfg_90;
  ushort uVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  int *piVar4;
  int *piVar5;
  bool bVar6;
  bool bVar7;
  int iStack_a4;
  piVar5 = (int *)*param_2;
  piVar4 = (int *)param_2[1];
  _cfg_90.iStack_70 = 0;
  _cfg_90.iStack_6c = 0;
  _cfg_90.iStack_68 = 0;
  _cfg_90.iStack_64 = 0;
  _cfg_90.iStack_60 = 0;
  _cfg_90.iStack_5c = 0;
  _cfg_90.uStack_58 = 0;
  _cfg_90.uStack_54 = 0;
  _cfg_90.uStack_50 = 0;
  _cfg_90.uStack_4c = 0;
  _cfg_90.uStack_90 = (uint)*(ushort *)(param_2 + 2);
  _cfg_90.uStack_8c = (uint)*(ushort *)((int)param_2 + 10);
  _cfg_90.iStack_88 = (uint)*(ushort *)(param_2 + 3) << 8;
  _cfg_90.iStack_84 = (uint)*(ushort *)((int)param_2 + 0xe) << 8;
  _cfg_90.uStack_80 = (uint)*(ushort *)(piVar4 + 4);
  _cfg_90.uStack_7c = (uint)*(ushort *)((int)piVar4 + 0x12);
  _cfg_90.uStack_78 = (uint)*(ushort *)(piVar5 + 5);
  _cfg_90.uStack_74 = (uint)*(ushort *)((int)piVar5 + 0x12);
  iStack_a4 = compute_clipped_viewport(param_1,&_cfg_90.uStack_90,&_cfg_90.iStack_70);
  if (iStack_a4 != 0) {
    param_2[5] = _cfg_90.iStack_70;
    param_2[6] = _cfg_90.iStack_6c;
    param_2[7] = _cfg_90.iStack_68;
    param_2[8] = _cfg_90.iStack_64;
    param_2[9] = _cfg_90.iStack_60;
    param_2[10] = _cfg_90.iStack_5c;
    _cfg_90.uStack_24 = 0;
    _cfg_90.uStack_23 = 0;
    _cfg_90.uStack_20 = 0;
    _cfg_90.uStack_1c = 0;
    _cfg_90.uStack_1b = 0;
    _cfg_90.uStack_48 = 0;
    if (*(char *)((int)param_2 + 0x11) != '\0') {
      _cfg_90.uStack_48 = 3;
    }
    _cfg_90.iStack_44 = piVar5[1];
    _cfg_90.uStack_40 = *(uint16_t *)(piVar5 + 5);
    _cfg_90.uStack_3e = *(uint16_t *)(piVar5 + 4);
    _cfg_90.uStack_3c = *(uint16_t *)((int)piVar5 + 0x12);
    _cfg_90.iStack_38 = piVar4[1];
    _cfg_90.uStack_34 = *(uint16_t *)(piVar4 + 5);
    _cfg_90.uStack_32 = *(uint16_t *)(piVar4 + 4);
    _cfg_90.uStack_30 = *(uint16_t *)((int)piVar4 + 0x12);
    _cfg_90.uStack_2e = (uint16_t)_cfg_90.uStack_58;
    _cfg_90.uStack_2c = (uint16_t)_cfg_90.uStack_54;
    _cfg_90.uStack_2a = *(uint16_t *)((int)piVar4 + 0x16);
    _cfg_90.uStack_28 = *(uint16_t *)(piVar4 + 6);
    _cfg_90.uStack_26 = *(uint16_t *)(param_2 + 0xb);
    _cfg_90.uStack_1a = 1;
    _cfg_90.uStack_14 = 1;
    _cfg_90.uStack_18 = (uint16_t)_cfg_90.uStack_50;
    _cfg_90.uStack_16 = (uint16_t)_cfg_90.uStack_4c;
    _cfg_90.uStack_12 = *(uint16_t *)(param_2 + 2);
    _cfg_90.uStack_10 = *(uint16_t *)((int)param_2 + 10);
    puVar3 = (uint32_t *)(param_1 + 0x28);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),(int)(0),(char *)(param_1 + 4),(int *)(&_cfg_90.uStack_48));
    if (*(char *)(param_2 + 4) != '\0') {
      bVar6 = *piVar5 == 2;
      bVar7 = *piVar4 != 2;
      _cfg_90.uStack_90 = (uint)*(ushort *)(param_2 + 2);
      if ((bVar6) || (bVar7)) {
        _cfg_90.uStack_8c = (uint)*(ushort *)((int)param_2 + 10);
      }
      else {
        _cfg_90.uStack_8c = (uint)*(ushort *)((int)param_2 + 10) << 1;
      }
      _cfg_90.iStack_88 = (uint)*(ushort *)(param_2 + 3) << 7;
      _cfg_90.iStack_84 = (uint)*(ushort *)((int)param_2 + 0xe) << 8;
      if (bVar6) {
        _cfg_90.iStack_84 = (uint)*(ushort *)((int)param_2 + 0xe) << 7;
      }
      _cfg_90.uStack_80 = (int)(uint)*(ushort *)(piVar4 + 4) >> 1;
      if (bVar7) {
        _cfg_90.uStack_7c = (uint)*(ushort *)((int)piVar4 + 0x12);
      }
      else {
        _cfg_90.uStack_7c = (int)(uint)*(ushort *)((int)piVar4 + 0x12) >> 1;
      }
      _cfg_90.uStack_78 = (uint)(*(ushort *)(piVar5 + 5) >> 1);
      uVar1 = *(ushort *)((int)piVar5 + 0x12);
      if (bVar6) {
        uVar1 = uVar1 >> 1;
      }
      _cfg_90.uStack_74 = (uint)uVar1;
      iStack_a4 = compute_clipped_viewport(param_1,&_cfg_90.uStack_90,&_cfg_90.iStack_70);
      if (iStack_a4 != 0) {
        _cfg_90.iStack_44 = piVar5[2];
        _cfg_90.uStack_40 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 5) >> 1);
        _cfg_90.uStack_3e = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 4) >> 1);
        _cfg_90.uStack_3c = (uint16_t)((int)(uint)*(ushort *)((int)piVar5 + 0x12) >> 1);
        _cfg_90.iStack_38 = piVar4[2];
        _cfg_90.uStack_34 = (uint16_t)((int)(uint)*(ushort *)(piVar4 + 5) >> 1);
        _cfg_90.uStack_32 = (uint16_t)((int)(uint)*(ushort *)(piVar4 + 4) >> 1);
        if (bVar7) {
          _cfg_90.uStack_30 = *(uint16_t *)((int)piVar4 + 0x12);
        }
        else {
          _cfg_90.uStack_30 = (uint16_t)((int)(uint)*(ushort *)((int)piVar4 + 0x12) >> 1);
        }
        _cfg_90.uStack_2e = (uint16_t)_cfg_90.uStack_58;
        _cfg_90.uStack_2c = (uint16_t)_cfg_90.uStack_54;
        _cfg_90.uStack_2a = (uint16_t)((int)(uint)*(ushort *)((int)piVar4 + 0x16) >> 1);
        if (bVar7) {
          _cfg_90.uStack_28 = *(uint16_t *)(piVar4 + 6);
        }
        else {
          _cfg_90.uStack_28 = (uint16_t)((int)(uint)*(ushort *)(piVar4 + 6) >> 1);
        }
        _cfg_90.uStack_26 = *(uint16_t *)((int)param_2 + 0x2e);
        _cfg_90.uStack_1a = 1;
        _cfg_90.uStack_18 = (uint16_t)_cfg_90.uStack_50;
        _cfg_90.uStack_14 = 1;
        _cfg_90.uStack_16 = (uint16_t)_cfg_90.uStack_4c;
        _cfg_90.uStack_12 = (uint16_t)_cfg_90.uStack_90;
        _cfg_90.uStack_10 = (uint16_t)_cfg_90.uStack_8c;
        puVar2 = (uint32_t *)(param_1 + 0x28);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
        prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),(int)(1),(char *)(param_1 + 4),(int *)(&_cfg_90.uStack_48));
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 2, (uint32_t *)(void *)(&_cfg_90.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
        prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),1);
        _cfg_90.iStack_44 = piVar5[3];
        _cfg_90.iStack_38 = piVar4[3];
        _cfg_90.uStack_26 = *(uint16_t *)(param_2 + 0xc);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
        prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),(int)(1),(char *)(param_1 + 4),(int *)(&_cfg_90.uStack_48));
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 2, (uint32_t *)(void *)(&_cfg_90.uStack_c), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
        prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),1);
      }
    }
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)(&_cfg_90.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),0);
  }
  return iStack_a4;
}

/* @k10d cls_105d54e0_new @ 0x1050afe0
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105d54e0; returns param_1)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d54e0 (vtable 0x105d54e0, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105d54e0; returns param_1
 * @end */

int cls_105d54e0_new(cls_105d54e0 *param_1)

{
  if ((param_1 != (cls_105d54e0 *)0x0) ||
     (param_1 = (cls_105d54e0 *)heap_alloc((void *)0x24), param_1 != (cls_105d54e0 *)0x0)) {
    rtos_cyclic_new((RtosCyclic *)param_1);
    param_1->field_0x8 = (uintptr_t)((void *)0x105d54e0/*ROM*/);
    param_1->field_0xc = 0;
    param_1->field_0x10 = 10;
    param_1->field_0x14 = (uintptr_t)((void *)0x0);
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = (uintptr_t)((void *)0x0);
  }
  return (int)param_1;
}

/* @k10d cls_105d54e0_delete @ 0x1050b034
 * name: verified (structural evidence: stores vtable 0x105d54e0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d54e0 (vtable 0x105d54e0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d54e0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d54e0_delete(cls_105d54e0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d54e0 *)0x0) {
    param_1->field_0x8 = (uintptr_t)((void *)0x105d54e0/*ROM*/);
    rtos_cyclic_delete((RtosCyclic *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d set_field_and_call_helper_1050b06c @ 0x1050b06c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into the 5th element of the object pointed to by param_1, then calls
 *   rtos_cyclic_create with the same arguments.
 * summary:
 *   The function writes param_2 to offset 0x10 (index 4) of the structure referenced by
 *   param_1. It then invokes the unannotated callee rtos_cyclic_create, passing
 *   the object pointer and the stored value. No other side effects or MMIO operations are
 *   visible in this function.
 * @end */

void set_field_and_call_helper_1050b06c(int *param_1,int param_2)

{
  param_1[4] = param_2;
  rtos_cyclic_create((RtosCyclic *)param_1,param_2);
  return;
}

/* @k10d set_object_flag_and_reset @ 0x1050b07e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void set_object_flag_and_reset(int *param_1,int param_2)

{
  if (param_2 == 0) {
    rtos_cyclic_stop((RtosCyclic *)(param_1));
  }
  else {
    param_1[5] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    rtos_cyclic_start((RtosCyclic *)param_1,0);
  }
  *(char *)(param_1 + 3) = (char)param_2;
  return;
}

/* @k10d FUN_1050b0ba @ 0x1050b0ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 269_display_channel_manager (address-natural: after set_object_flag_and_reset 0x1050b07e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1050b0ba(int param_1)

{
  if (*(int *)(param_1 + 0x14) == 0) {
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x1c);
  }
  else {
    *(int *)(param_1 + 0x14) = (*(int *)(param_1 + 0x1c) + *(int *)(param_1 + 0x14)) / 2;
  }
  return *(uint32_t *)(param_1 + 0x14);
}

/* @k10d FUN_1050b0de @ 0x1050b0de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 269_display_channel_manager (address-natural: after set_object_flag_and_reset 0x1050b07e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1050b0de(int param_1)

{
  if (*(int *)(param_1 + 0x18) == 0) {
    *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x20);
  }
  else {
    *(int *)(param_1 + 0x18) = (*(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x18)) / 2;
  }
  return *(uint32_t *)(param_1 + 0x18);
}

/* @k10d cls_105d54e0_advance_offsets @ 0x1050b102
 * name: verified (task #24: recovered uncatalogued virtual slot 2 of cls_105d54e0 @ 0x105d54f4; 22 bytes)
 * unit: 269_display_channel_manager (address-natural: after cls_105d54e0_delete 0x1050b034)
 * purpose:
 *   Virtual method slot 2 of cls_105d54e0: adds field_0x10 to both field_0x1c and field_0x20.
 * summary:
 *   Stock disasm 0x1050b102..0x1050b118 (11 insns, leaf): loads uint32_t step = param_1->field_0x10,
 *   adds it to param_1->field_0x1c and param_1->field_0x20, and returns.
 * @end */

void cls_105d54e0_advance_offsets(cls_105d54e0 *param_1)
{
  uint32_t step = param_1->field_0x10;
  param_1->field_0x1c += step;
  param_1->field_0x20 += step;
}

/* @k10d get_or_create_singleton_object_1050b118 @ 0x1050b118
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_create_singleton_object_1050b118(void)

{
  if (_DAT_8005a114/*SDRAM*/ == 0) {
    _DAT_8005a114/*SDRAM*/ = 1;
    cls_105d5584_new((uint32_t *)0x8005a090/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80013330/*SDRAM*/);
  }
  return 0x8005a090/*SDRAM*/;
}

/* @k10d init_object_with_four_heap_blocks @ 0x1050b150
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by allocating four 0x142-byte heap blocks and configuring their
 *   internal parameters.
 * summary:
 *   The function initializes the object at param_1 by calling helper functions on sub-
 *   structures at offsets 0xc, 0x68, and 0x60. It allocates a memory pool block and stores
 *   it at offset 0x5c. It then allocates four 0x142-byte heap blocks, initializes each with
 *   init_0x142_byte_buffer, and stores them at offsets 0x70, 0x74, 0x78, and 0x7c. Finally,
 *   it configures each block by setting a flag at offset 0x140 and calling
 *   write_two_words_to_struct_10513bca with specific index and parameter values.
 * @end */

uint32_t init_object_with_four_heap_blocks(cls_105d5584 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0x10,0x1000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x68), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x60, 1, 0x1f);
  *(void ***)(param_1->field_0x28 + 0x6c) = (void **)&param_1->field_0x4;
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block((RtosHeapPool *)pvVar1,(void *)0xe1180,0);
  param_1->field_0x5c = uVar2;
  pvVar1 = (void *)heap_alloc((void *)0x142);
  if (pvVar1 == 0) {
    pvVar1 = (void *)0x0;
  }
  else {
    init_0x142_byte_buffer(pvVar1);
  }
  param_1->field_0x70 = (uintptr_t)(pvVar1);
  pvVar1 = (void *)heap_alloc((void *)0x142);
  if (pvVar1 == 0) {
    pvVar1 = (void *)0x0;
  }
  else {
    init_0x142_byte_buffer(pvVar1);
  }
  param_1->field_0x74 = (uintptr_t)(pvVar1);
  pvVar1 = (void *)heap_alloc((void *)0x142);
  if (pvVar1 == 0) {
    pvVar1 = (void *)0x0;
  }
  else {
    init_0x142_byte_buffer(pvVar1);
  }
  param_1->field_0x78 = (uintptr_t)(pvVar1);
  pvVar1 = (void *)heap_alloc((void *)0x142);
  if (pvVar1 == 0) {
    pvVar1 = (void *)0x0;
  }
  else {
    init_0x142_byte_buffer(pvVar1);
  }
  param_1->field_0x7c = (uintptr_t)(pvVar1);
  *(uint16_t *)((int)pvVar1 + 0x140) = 1;
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(0),(uint16_t)(2),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(1),(uint16_t)(8),(uint16_t)(6));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(2),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(3),(uint16_t)(0xb),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(4),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(5),(uint16_t)(0xc),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(6),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(7),(uint16_t)(1),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(8),(uint16_t)(0xf),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(9),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(10),(uint16_t)(1),(uint16_t)(0xc));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(0xb),(uint16_t)(0x14),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x7c),(int)(0xc),(uint16_t)(0x13),(uint16_t)(0));
  *(uint16_t *)((int)param_1->field_0x74 + 0x140) = 1;
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(0),(uint16_t)(2),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(1),(uint16_t)(8),(uint16_t)(6));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(2),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(3),(uint16_t)(0xb),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(4),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(5),(uint16_t)(1),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(6),(uint16_t)(0x14),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x74),(int)(7),(uint16_t)(0x13),(uint16_t)(0));
  *(uint16_t *)((int)param_1->field_0x78 + 0x140) = 1;
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0),(uint16_t)(2),(uint16_t)(1));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(1),(uint16_t)(0x1b),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(2),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(3),(uint16_t)(2),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(4),(uint16_t)(8),(uint16_t)(6));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(5),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(6),(uint16_t)(0xb),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(7),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(8),(uint16_t)(0xc),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(9),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(10),(uint16_t)(1),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0xb),(uint16_t)(1),(uint16_t)(1));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0xc),(uint16_t)(0xf),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0xd),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0xe),(uint16_t)(1),(uint16_t)(0xc));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0xf),(uint16_t)(0x14),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x78),(int)(0x10),(uint16_t)(0x13),(uint16_t)(0));
  *(uint16_t *)((int)param_1->field_0x70 + 0x140) = 1;
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(0),(uint16_t)(2),(uint16_t)(1));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(1),(uint16_t)(0x1b),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(2),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(3),(uint16_t)(2),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(4),(uint16_t)(8),(uint16_t)(6));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(5),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(6),(uint16_t)(0xb),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(7),(uint16_t)(0x13),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(8),(uint16_t)(1),(uint16_t)(2));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(9),(uint16_t)(1),(uint16_t)(1));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(10),(uint16_t)(0x14),(uint16_t)(0));
  write_two_words_to_struct_10513bca((void *)(param_1->field_0x70),(int)(0xb),(uint16_t)(0x13),(uint16_t)(0));
  return 1;
}

/* @k10d return_constant_one_1050b5f6 @ 0x1050b5f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_1050b5f6(void)

{
  return 1;
}

/* @k10d release_object_resources_1050b5fa @ 0x1050b5fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Releases four sub-objects at fixed offsets and frees a heap block associated with the
 *   object.
 * summary:
 *   This virtual method (slot 4) calls free_heap_if_flag_set_10513bb2 with argument 3 on
 *   pointers stored at offsets 0x70, 0x74, 0x78, and 0x7c of the object. It then retrieves
 *   the system heap and releases the memory block pointed to by the field at offset 0x5c.
 *   The pattern suggests a cleanup or destructor-like routine for a class with multiple
 *   sub-components.
 * @end */

void release_object_resources_1050b5fa(cls_105d5584 *param_1)

{
  void *pvVar1;
  
  free_heap_if_flag_set_10513bb2((void *)(param_1->field_0x70),(uint)(3));
  free_heap_if_flag_set_10513bb2((void *)(param_1->field_0x74),(uint)(3));
  free_heap_if_flag_set_10513bb2((void *)(param_1->field_0x78),(uint)(3));
  free_heap_if_flag_set_10513bb2((void *)(param_1->field_0x7c),(uint)(3));
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x5c);
  return;
}

/* @k10d dispatch_event_by_id_1050b652 @ 0x1050b652
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

/* Each event id that this object answers sets its own bit in the event flag at +0x68 (or, for 0xf00001 /
 * 0xf00007, does something else). Stock tests the ids in a compare tree and branches to one tail per bit
 * (0x1050b7e4..0x1050b824); every path returns 0. */
uint32_t dispatch_event_by_id_1050b652(cls_105d5584 *param_1,int param_2)

{
  int *piVar1;
  uint32_t bits;

  switch (param_2) {
  case 1:
  case 0x800001: case 0x800002:
  case 0xa00001: case 0xa00002: case 0xa00003: case 0xa00005: case 0xa00006:
  case 0xc00003:
  case 0x10e0001: case 0x10f0001: case 0x10f0002: case 0x10f0003:
    bits = 0x1; break;                                  /* 0x1050b7fc */
  case 0x600001:            bits = 0x10000; break;      /* 0x1050b7e4 */
  case 0x700003:
  case 0x700006:            bits = 0x20000; break;      /* 0x1050b7f4 */
  case 0x1130001:           bits = 0x40000; break;      /* 0x1050b812 */
  case 0xa00007:            bits = 0x80000; break;      /* 0x1050b80a */
  case 0x900001:            bits = 0x100000; break;     /* 0x1050b81a */
  case 0xf00003:            bits = 0x200000; break;     /* 0x1050b824 */
  case 0xa00004:            bits = 0x400000; break;     /* 0x1050b800 */
  case 0xf00001:                                        /* 0x1050b83a */
    piVar1 = (int *)(param_1->field_0x58);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x1160002);
    }
    return 0;
  case 0xf00007:                                        /* 0x1050b85e: stb */
    *(uint8_t *)&param_1->field_0x80 = 1;
    return 0;
  default:
    return 0;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x68), bits);
  return 0;
}

/* @k10d return_1_stub_1050b86a @ 0x1050b86a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 269_display_channel_manager (address-natural: after dispatch_event_by_id_1050b652 0x1050b652)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1050b86a(void)

{
  return 1;
}

/* @k10d return_1_stub_1050b86e @ 0x1050b86e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 269_display_channel_manager (address-natural: after dispatch_event_by_id_1050b652 0x1050b652)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1050b86e(void)

{
  return 1;
}

/* @k10d empty_stub_1050b872 @ 0x1050b872
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 269_display_channel_manager (address-natural: after dispatch_event_by_id_1050b652 0x1050b652)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1050b872(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d get_field_at_offset_0x28 @ 0x1050b874
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

uint32_t get_field_at_offset_0x28(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x28));
  return uVar1;
}

/* @k10d set_object_field_via_helper_1050b886 @ 0x1050b886
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_2 into the field at offset 0x28 of the object pointed to by param_1 via a
 *   helper call.
 * summary:
 *   The function dereferences param_1 + 0x28 and passes that value, along with param_2 and
 *   the constant 1, to arw_set_mode_state_and_notify. It acts as a thin wrapper around that
 *   helper, likely setting or updating a specific member of a UI or state object. No other
 *   side effects or MMIO operations are visible in this function itself.
 * @end */

void set_object_field_via_helper_1050b886(int param_1,uint32_t param_2)

{
  arw_set_mode_state_and_notify(*(uint32_t *)(param_1 + 0x28),param_2,1);
  return;
}

/* @k10d forward_params_via_offset @ 0x1050b89a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x28 of param_1 and forwards it with param_2 and param_3 to
 *   arw_prepare_and_dispatch_event_105154de.
 * summary:
 *   The function dereferences param_1 + 0x28 to obtain a pointer, then calls
 *   arw_prepare_and_dispatch_event_105154de with that pointer, a zero, param_2, param_3, and a
 *   trailing zero. It acts as a thin wrapper that indirections the first argument through a
 *   struct field before delegating to the callee. No other side effects or globals are
 *   touched.
 * @end */

uint forward_params_via_offset(int param_1,uint32_t param_2,uint32_t param_3)

{
  return arw_prepare_and_dispatch_event_105154de(*(uint32_t *)(param_1 + 0x28),0,param_2,param_3,0);
}

/* @k10d forward_params_via_offset_0x28 @ 0x1050b8bc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from param_1+0x28 and forwards it with three additional arguments to a
 *   callee.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x28 of the structure pointed to
 *   by param_1. It passes this dereferenced value as the first argument to
 *   arw_prepare_and_dispatch_event_105154de, along with param_2, param_3, and param_4. It acts
 *   as a simple wrapper or thunk that indirections the first argument through a struct
 *   member before calling the underlying routine.
 * @end */

uint forward_params_via_offset_0x28(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  return arw_prepare_and_dispatch_event_105154de(*(uint32_t *)(param_1 + 0x28),0,param_2,param_3,param_4);
}

/* @k10d call_with_offset_lock_1050b8de @ 0x1050b8de
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a lock/unlock pair around an offset pointer.
 * summary:
 *   The function calls call_kernel_with_short_id on the pointer at param_1 + 0x60, then
 *   calls dispatch_event_via_virtual_slot_1050d12e with the original three arguments, and
 *   finally calls check_kernel_call_success_10459d88 on the same offset pointer. It returns
 *   the result of the middle call. The pattern suggests a critical section or state
 *   transition around the core operation.
 * @end */

uint32_t call_with_offset_lock_1050b8de(int param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  uVar1 = dispatch_event_via_virtual_slot_1050d12e(param_1,param_2,param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return uVar1;
}

/* @k10d compute_offset_from_field_0x28 @ 0x1050b918
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from offset 0x28 of a struct, adds 0x6e8 if non-zero, and returns the
 *   result.
 * summary:
 *   The function calls call_kernel_with_short_id on a pointer at offset 0x60 of the input
 *   struct. It then calls arw_get_value_if_flag_set_10514eb4 with the value at offset 0x28. If
 *   the result is non-zero, it adds 0x6e8 to it. Finally, it calls
 *   check_kernel_call_success_10459d88 on the pointer at offset 0x60 and returns the
 *   computed value. The specific roles of the callees and the struct fields are not
 *   determinable from the provided information.
 * @end */

int compute_offset_from_field_0x28(int param_1)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = iVar1 + 0x6e8;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return iVar1;
}

/* @k10d configure_pipeline_with_settings @ 0x1050b958
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Locks a context, configures a sub-object's geometry and four parameter values from a
 *   settings block, and dispatches a command via a virtual call.
 * summary:
 *   The function acquires a lock (call_kernel_with_short_id), retrieves an object via a
 *   vtable call, and configures its geometry based on width/height fields (offsets
 *   0x22/0x24). It updates a settings working copy (settings_refresh_working_copy) and
 *   writes four values to offsets 0x120-0x126. Finally, it constructs a command structure
 *   with a 0x900001 ID and dispatches it via a virtual call
 *   (virtual_destructor_free_10428222).
 * @end */

/* WARNING: Instruction at (ram,0x1050b97e) overlaps instruction at (ram,0x1050b97c)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char configure_pipeline_with_settings(int param_1,char *param_2)

{
  struct {
    uint32_t uStack_6c;
    int iStack_68;
    int iStack_64;
    int iStack_60;
    uint16_t uStack_5c;
    uint16_t uStack_5a;
    uint16_t uStack_58;
    uint16_t uStack_56;
    uint16_t uStack_54;
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint32_t uStack_48;
    uint32_t uStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    short sStack_38;
    uint32_t * puStack_34;
    uint32_t * puStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    int iStack_24;
    uint32_t **ppuStack_20;  /* +0x4c */
    uint32_t uStack_1c;  /* +0x50 */
    uint32_t uStack_18;  /* +0x54 */
    void *puStack_14;  /* +0x58 */
  
  uint8_t tail_[3];
} _cfg_6c;
  struct {
    uint8_t uStack_d;
    uint16_t uStack_c;
    short sStack_a;
  } _cfg_d;
  uint uVar1;
  ushort uVar2;
  char cVar3;
  uint uVar4;
  uint32_t *puVar5;
  int iVar6;
  uint32_t *puVar7;
  void *pvVar8;
  int iVar9;
  uint32_t uVar10;
  uint16_t uVar11;
  uint uVar12;
  int iVar13;
  int *piVar14;
  uint32_t auStack_e4[1];
  piVar14 = (int *)auStack_e4;
  cVar3 = '\0';
  iVar9 = get_field_at_offset_0x28(param_1);
  if (iVar9 == 0) {
    puVar5 = (uint32_t *)(param_1 + 0x60);
    rtos_mutex_lock((RtosMutex *)(void *)puVar5);
    *(uint8_t *)(param_1 + 0x81) = 1;
    iVar9 = arw_FUN_10514e9c((int)(*(uint32_t *)(param_1 + 0x28)));
    if (iVar9 != 0) {
      if (*(char *)(iVar9 + 0x2d) != '\0') {
        *(uint8_t *)(param_1 + 0x81) = 0;
code_r0x1050b9be:
        rtos_mutex_unlock((RtosMutex *)(void *)puVar5);
        goto code_r0x1050bf32;
      }
      uVar10 = test_mode_config_singleton();
      copy_settings_to_destination_buffer(uVar10,iVar9 + 0x148);
      iVar6 = *(int *)(iVar9 + 0x7f8);
      iVar13 = iVar9 + 0x2ac;
      uVar11 = read_two_byte_from_struct(iVar13,0,0);
      *(uint16_t *)(iVar6 + 0x120) = uVar11;
      iVar6 = *(int *)(iVar9 + 0x7f8);
      uVar11 = read_two_byte_from_struct(iVar13,0,2);
      *(uint16_t *)(iVar6 + 0x122) = uVar11;
      iVar6 = *(int *)(iVar9 + 0x7f8);
      uVar11 = read_two_byte_from_struct(iVar13,0,3);
      *(uint16_t *)(iVar6 + 0x124) = uVar11;
      iVar6 = *(int *)(iVar9 + 0x7f8);
      uVar11 = read_two_byte_from_struct(iVar13,0,1);
      *(uint16_t *)(iVar6 + 0x126) = uVar11;
      *(uint8_t *)(*(int *)(iVar9 + 0x7f8) + 0xe1) = 1;
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[24].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[24].adj + iVar9,0,1,1);
      *(uint8_t *)(*(int *)(iVar9 + 0x7f8) + 0xe1) = 1;
      if (*param_2 == '\x01') {
        *(uint8_t *)(*(int *)(iVar9 + 0x7f8) + 0xc0) = 1;
        *(char *)(*(int *)(iVar9 + 0x7f8) + 0xc1) = param_2[8];
        *(uint32_t *)(*(int *)(iVar9 + 0x7f8) + 0xc4) = *(uint32_t *)(param_2 + 0xc);
        *(uint32_t *)(*(int *)(iVar9 + 0x7f8) + 200) = *(uint32_t *)(param_2 + 0x10);
      }
      _cfg_6c.iStack_68 = 0;
      _cfg_6c.iStack_64 = 0;
      _cfg_6c.iStack_60 = 0;
      _cfg_6c.uStack_5c = 0;
      _cfg_6c.uStack_5a = 0;
      _cfg_6c.uStack_58 = 0;
      _cfg_6c.uStack_56 = 0;
      _cfg_6c.uStack_54 = 0;
      _cfg_6c.uStack_6c = 1;
      uVar12 = ((int)(uint)*(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x22) >> 3) + 0x3fU & 0xffc0;
      uVar4 = ((int)(uint)*(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x24) >> 3) + 0x3fU & 0xffc0;
      iVar6 = *(int *)(iVar9 + 0x50);
      if (iVar6 != 0) {
        uVar1 = uVar12 * uVar4;
        _cfg_6c.iStack_64 = iVar6 + uVar1;
        _cfg_6c.iStack_60 = uVar1 / 2 + _cfg_6c.iStack_64;
        _cfg_6c.uStack_5c = (uint16_t)uVar12;
        _cfg_6c.uStack_5a = (uint16_t)uVar4;
        _cfg_6c.uStack_56 = 0;
        _cfg_6c.uStack_54 = 0;
        *(uint8_t *)(*(int *)(iVar9 + 0x7f8) + 0x26) = 1;
        *(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x28) = 7;
        *(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x2a) = 7;
        *(uint32_t *)(*(int *)(iVar9 + 0x7f8) + 0x2c) = 0x8001331c/*SDRAM*/;
        *(uint32_t *)(*(int *)(iVar9 + 0x7f8) + 0x30) = 0x8001331c/*SDRAM*/;
        *(int *)(*(int *)(iVar9 + 0x7f8) + 0x14) = iVar6;
        *(int *)(*(int *)(iVar9 + 0x7f8) + 0x18) = _cfg_6c.iStack_64;
        *(int *)(*(int *)(iVar9 + 0x7f8) + 0x1c) = _cfg_6c.iStack_60;
        *(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x20) = _cfg_6c.uStack_5c;
        *(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x34) = _cfg_6c.uStack_5c;
        *(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x36) = _cfg_6c.uStack_5a;
        *(uint32_t *)(*(int *)(iVar9 + 0x7f8) + 8) = 1;
        *(uint32_t *)(iVar9 + 0x10) = 0x600001;
        *(int *)(iVar9 + 8) = param_1 + 4;
        *(uint32_t *)(iVar9 + 0xc) = *(uint32_t *)(iVar9 + 0x7f8);
        *(int *)(iVar9 + 0x14) = iVar9;
        _cfg_6c.iStack_68 = iVar6;
        _cfg_6c.uStack_58 = _cfg_6c.uStack_5c;
        iVar6 = arw_FUN_10514e9c((int)(*(uint32_t *)(param_1 + 0x28)));
        if (iVar9 != iVar6) {
          *(uint8_t *)(param_1 + 0x81) = 0;
          goto code_r0x1050b9be;
        }
        puVar7 = (uint32_t *)(param_1 + 0x68);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 0x10000);
        rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x30) + 8), (char *)(iVar9 + 8), 0x2);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 0x10000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 0x10000);
        cVar3 = '\x01';
        if ((*param_2 == '\x01') &&
           (cVar3 = *(char *)(*(int *)(iVar9 + 0x7f8) + 0x216c), cVar3 != '\0')) {
          iVar6 = camera_settings_mgr_get_instance();
          pvVar8 = *(void **)(iVar6 + 8);
          settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar8));
          iVar6 = *(int *)(iVar9 + 0x244);
          iVar6 = (((vtbl_entry*)(iVar6))[2].fn)(iVar9 + 0x244 + (int)((vtbl_entry*)(iVar6))[2].adj,0x19);
          if (iVar6 == 0x12) {
            uVar2 = *(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x120);
            *piVar14 = 0;
            camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar8),0,0,(uint)uVar2,*piVar14);
            uVar2 = *(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x126);
            *piVar14 = 0;
            camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar8),0,1,(uint)uVar2,*piVar14);
            uVar2 = *(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x122);
            *piVar14 = 0;
            camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar8),0,2,(uint)uVar2,*piVar14);
            uVar2 = *(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x124);
            *piVar14 = 0;
            camera_settings_store_set_bank_table_u16((CameraSettingsStore *)(uintptr_t)((int)pvVar8),0,3,(uint)uVar2,*piVar14);
          }
          else {
            camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar8),0,0,*(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x120));
            camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar8),0,1,*(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x126));
            camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar8),0,2,*(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x122));
            camera_settings_store_set_table38_u16((CameraSettingsStore *)(uintptr_t)(pvVar8),0,3,*(uint16_t *)(*(int *)(iVar9 + 0x7f8) + 0x124));
          }
        }
        _cfg_6c.uStack_5c = (short)((int)(uint)*(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x22) >> 3);
        _cfg_6c.uStack_5a = (short)((int)(uint)*(ushort *)(*(int *)(iVar9 + 0x7f8) + 0x24) >> 3);
        uVar10 = *(uint32_t *)(param_2 + 4);
        *(uint16_t *)((int)piVar14 + 2) = 0x80;
        initialize_sensor_readout_buffer(param_1,uVar10,4,0x80,*(uint16_t *)((int)piVar14 + 2));
        _cfg_6c.uStack_3e = 0;
        _cfg_6c.uStack_4c = 0;
        _cfg_6c.uStack_48 = 0;
        _cfg_6c.uStack_44 = 0;
        _cfg_6c.uStack_3a = 0;
        _cfg_6c.sStack_38 = 0;
        _cfg_6c.uStack_50 = **(uint32_t **)(param_2 + 4);
        _cfg_6c.uStack_40 = *(uint16_t *)(*(int *)(param_2 + 4) + 0x10);
        _cfg_d.uStack_c = 0;
        _cfg_6c.uStack_3c = *(uint16_t *)(*(int *)(param_2 + 4) + 0x14);
        _cfg_d.sStack_a = 0;
        iVar6 = *(int *)(param_2 + 4);
        *piVar14 = (int)&_cfg_d.uStack_c;
        compute_centered_range_bounds(&_cfg_d.uStack_d,(int)&_cfg_6c.uStack_6c,iVar6,&_cfg_d.sStack_a,(short *)*piVar14);
        _cfg_6c.uStack_3a = 0;
        _cfg_6c.uStack_3e = _cfg_d.uStack_c;
        _cfg_6c.sStack_38 = _cfg_d.sStack_a;
        _cfg_6c.uStack_4c = *(uint32_t *)(*(int *)(param_2 + 4) + 4);
        _cfg_6c.uStack_48 = *(uint32_t *)(*(int *)(param_2 + 4) + 8);
        _cfg_6c.uStack_44 = *(uint32_t *)(*(int *)(param_2 + 4) + 0xc);
        _cfg_6c.uStack_2a = 0x80;
        _cfg_6c.puStack_14 = &DAT_1059e4d0/*ROM*/;
        _cfg_6c.ppuStack_20 = &_cfg_6c.puStack_34;
        _cfg_6c.uStack_2c = 0;
        _cfg_6c.uStack_1c = 0x900001;
        _cfg_6c.uStack_18 = 0;
        _cfg_6c.puStack_34 = &_cfg_6c.uStack_6c;
        _cfg_6c.puStack_30 = &_cfg_6c.uStack_50;
        _cfg_6c.uStack_28 = _cfg_6c.uStack_2a;
        _cfg_6c.iStack_24 = param_1 + 4;
        iVar6 = arw_FUN_10514e9c((int)(*(uint32_t *)(param_1 + 0x28)));
        if (iVar9 != iVar6) {
          *(uint8_t *)(param_1 + 0x81) = 0;
          rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
          virtual_destructor_free_10428222(&_cfg_6c.iStack_24,2);
          goto code_r0x1050bf32;
        }
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 0x100000);
        rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x54) + 8), &_cfg_6c.iStack_24, 0x2);
        rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 0x100000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 0x100000);
        virtual_destructor_free_10428222(&_cfg_6c.iStack_24,2);
      }
    }
    *(uint8_t *)(param_1 + 0x81) = 0;
    rtos_mutex_unlock((RtosMutex *)(void *)puVar5);
  }
  else {
code_r0x1050bf32:
    cVar3 = '\0';
  }
  return cVar3;
}

/* @k10d init_buffer_and_dispatch_event_1050bfae @ 0x1050bfae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer structure at param_1+0x68 and dispatches a virtual event if a
 *   resource check passes.
 * summary:
 *   The function first calls call_kernel_with_short_id on param_1+0x60. It then checks a
 *   value derived from param_1+0x28 via arw_get_value_if_flag_set_10514eb4. If non-zero, it
 *   constructs a local structure on the stack, initializes a buffer at param_1+0x68 using
 *   eventflag_clr_flg and eventflag_wai_flg, and calls virtual_destructor_free_10428222
 *   (virtual slot 1) with a pointer to the local structure. Finally, it calls
 *   check_kernel_call_success_10459d88 on param_1+0x60 and returns the result of the
 *   initial check.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool init_buffer_and_dispatch_event_1050bfae(int param_1,uint16_t *param_2)

{
  struct {
    int iStack_1c;
    int * piStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  int iVar1;
  uint32_t *puVar2;
  struct {   /* stock frame layout: SP-0x50 .. SP-0x1e (0x32 bytes) */
    uint32_t auStack_50[2];
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint8_t uStack_40;
    uint8_t uStack_3f;
    uint8_t _pad_3e[2];
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
  
  uint8_t tail_[2];
} _cfg_50;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  if (iVar1 != 0) {
    _cfg_50.uStack_24 = 0;
    _cfg_50.uStack_22 = 0x80;
    _cfg_50.uStack_20 = 0x80;
    (*(int *)&_cfg_50.auStack_50[0]) = iVar1 + 0x6e8;
    _cfg_50.uStack_40 = 1;
    _cfg_50.uStack_3f = 0;
    _cfg_50.uStack_3c = 0;
    _cfg_50.uStack_38 = 0;
    _cfg_50.uStack_34 = 0;
    _cfg_50.uStack_30 = 0;
    _cfg_50.uStack_2c = 0;
    _cfg_50.uStack_28 = 0;
    _cfg_50.auStack_50[1] = *(uint32_t *)(param_2 + 4);
    _cfg_1c.piStack_18 = (int *)&_cfg_50.auStack_50[0];
    _cfg_50.uStack_48 = param_2[2];
    _cfg_50.uStack_46 = param_2[3];
    _cfg_50.uStack_44 = *param_2;
    _cfg_50.uStack_42 = param_2[1];
    _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
    _cfg_1c.uStack_14 = 0x1130001;
    _cfg_1c.iStack_1c = param_1 + 4;
    puVar2 = (uint32_t *)(param_1 + 0x68);
    _cfg_1c.uStack_10 = 0;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x50) + 8), &_cfg_1c.iStack_1c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x40000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x40000);
    *(uint32_t *)(param_2 + 6) = _cfg_50.uStack_3c;
    *(uint32_t *)(param_2 + 8) = _cfg_50.uStack_38;
    *(uint32_t *)(param_2 + 10) = _cfg_50.uStack_34;
    *(uint32_t *)(param_2 + 0xc) = _cfg_50.uStack_30;
    *(uint32_t *)(param_2 + 0xe) = _cfg_50.uStack_2c;
    *(uint32_t *)(param_2 + 0x10) = _cfg_50.uStack_28;
    virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return iVar1 != 0;
}

/* @k10d dispatch_event_with_payload_1050c0e0 @ 0x1050c0e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a stack-based event structure and dispatches it via a virtual method call.
 * summary:
 *   The function initializes a local structure with specific flags (0x20, 0xffffffff) and
 *   data derived from an object at param_1+0x28. It calls helper functions
 *   eventflag_clr_flg and eventflag_wai_flg with a size of 0x80000, likely for memory
 *   management or buffer setup. Finally, it invokes virtual method slot 1
 *   (virtual_destructor_free_10428222) on the constructed structure, passing a count of 2,
 *   and returns a boolean indicating if the initial lookup (arw_get_value_if_flag_set_10514eb4)
 *   succeeded.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool dispatch_event_with_payload_1050c0e0(int param_1,uint32_t param_2,uint *param_3)

{
  struct {
    int iStack_1c;
    int * piStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  int iVar1;
  uint32_t *puVar2;
  struct {   /* stock frame layout: SP-0x3c .. SP-0x1c (0x20 bytes) */
    int iStack_3c;  /* +0x00 */
    uint16_t uStack_38;  /* +0x04 */
    uint16_t uStack_36;  /* +0x06 */
    uint16_t uStack_34;  /* +0x08 */
    uint8_t _pad_0a[2];  /* +0x0a */
    uint32_t uStack_30;  /* +0x0c */
    ushort uStack_2c;  /* +0x10 */
    uint16_t uStack_2a;  /* +0x12 */
    uint16_t uStack_28;  /* +0x14 */
    uint8_t _pad_16[2];  /* +0x16 */
    uint32_t uStack_24;  /* +0x18 */
    uint32_t uStack_20;  /* +0x1c */
  
  uint8_t tail_[4];
} _cfg_3c;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  if (iVar1 != 0) {
    _cfg_3c.uStack_2c = 0;
    _cfg_3c.uStack_2a = 0x20;
    _cfg_3c.uStack_28 = 0x20;
    _cfg_3c.uStack_24 = 0xffffffff;
    _cfg_3c.uStack_20 = 0xffffffff;
    _cfg_3c.iStack_3c = *(int *)(iVar1 + 0x708) +
                (uint)*(ushort *)(iVar1 + 0x718) * (uint)*(ushort *)(iVar1 + 0x6a6);
    _cfg_3c.uStack_38 = *(uint16_t *)(iVar1 + 0x718);
    _cfg_3c.uStack_36 = *(uint16_t *)(iVar1 + 0x714);
    _cfg_3c.uStack_34 = *(uint16_t *)(iVar1 + 0x6a8);
    _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
    _cfg_1c.piStack_18 = &_cfg_3c.iStack_3c;
    _cfg_1c.uStack_14 = 0xa00007;
    _cfg_1c.iStack_1c = param_1 + 4;
    puVar2 = (uint32_t *)(param_1 + 0x68);
    _cfg_1c.uStack_10 = 0;
    _cfg_3c.uStack_30 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x80000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), &_cfg_1c.iStack_1c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x80000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x80000);
    *param_3 = (uint)_cfg_3c.uStack_2c;
    virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return iVar1 != 0;
}

/* @k10d configure_four_dma_channels @ 0x1050c1f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Configures and starts four sequential DMA transfers using a shared control block and
 *   distinct source/destination parameters.
 * summary:
 *   The function initializes a DMA control structure at param_1+0x60 and retrieves a handle
 *   from param_1+0x28. If the handle is valid, it performs four iterations of DMA setup,
 *   each calling eventflag_clr_flg, rtos_msg_task_send, and eventflag_wai_flg with specific
 *   sizes (0x20000 or 0x80000) and parameters derived from the handle and input arguments.
 *   It stores the result of each transfer into the output pointers param_3, param_5, and
 *   param_7, and finally calls a virtual method on the control block before cleaning up.
 * @end */

/* WARNING: Instruction at (ram,0x1050c234) overlaps instruction at (ram,0x1050c232)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint configure_four_dma_channels(int param_1,uint32_t param_2,uint *param_3,uint32_t param_4,uint *param_5,
                 uint32_t param_6,uint *param_7)

{
  struct {
    int iStack_3c;
    int * piStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    void * puStack_2c;
    int iStack_28;
    uint16_t uStack_24;
    uint16_t uStack_22;
    short sStack_20;
    uint32_t uStack_1c;
    ushort uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_3c;
  int iVar1;
  int iVar2;
  uint32_t *puVar3;
  uint32_t auStack_44[2];
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  iVar2 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  if (iVar2 != 0) {
    (*(int *)&auStack_44[0]) = iVar2 + 0x704;
    auStack_44[1] = *(uint32_t *)(param_1 + 0x5c);
    _cfg_3c.puStack_2c = &DAT_1059e4d0/*ROM*/;
    _cfg_3c.piStack_38 = (int *)&auStack_44[0];
    _cfg_3c.uStack_34 = 0x700004;
    iVar1 = param_1 + 4;
    puVar3 = (uint32_t *)(param_1 + 0x68);
    _cfg_3c.uStack_30 = 0;
    _cfg_3c.iStack_3c = iVar1;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x20000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x34) + 8), &_cfg_3c.iStack_3c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x20000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x20000);
    _cfg_3c.iStack_28 = *(int *)(param_1 + 0x5c) +
                ((*(ushort *)(iVar2 + 0x6a6) + 1 & 0xfffffffe) + 2) * 0x780;
    _cfg_3c.sStack_20 = (*(ushort *)(iVar2 + 0x6a8) & 0xfffe) - 4;
    _cfg_3c.uStack_18 = 0;
    _cfg_3c.uStack_14 = 0x20;
    _cfg_3c.uStack_24 = 0x780;
    _cfg_3c.uStack_22 = 0x780;
    _cfg_3c.uStack_16 = 6;
    _cfg_3c.uStack_34 = 0xa00007;
    _cfg_3c.uStack_c = 0xffffffff;
    _cfg_3c.uStack_10 = 0x90000000;
    _cfg_3c.uStack_30 = 0;
    _cfg_3c.iStack_3c = iVar1;
    _cfg_3c.piStack_38 = &_cfg_3c.iStack_28;
    _cfg_3c.uStack_1c = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x80000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), &_cfg_3c.iStack_3c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x80000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x80000);
    *param_3 = (uint)_cfg_3c.uStack_18;
    _cfg_3c.uStack_10 = 0x48000000;
    _cfg_3c.uStack_16 = 6;
    _cfg_3c.uStack_34 = 0xa00007;
    _cfg_3c.uStack_30 = 0;
    _cfg_3c.iStack_3c = iVar1;
    _cfg_3c.piStack_38 = &_cfg_3c.iStack_28;
    _cfg_3c.uStack_1c = param_4;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x80000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), &_cfg_3c.iStack_3c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x80000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x80000);
    *param_5 = (uint)_cfg_3c.uStack_18;
    _cfg_3c.uStack_16 = 6;
    _cfg_3c.uStack_1c = param_6;
    _cfg_3c.uStack_34 = 0xa00007;
    _cfg_3c.uStack_10 = 0x24000000;
    _cfg_3c.uStack_30 = 0;
    _cfg_3c.iStack_3c = iVar1;
    _cfg_3c.piStack_38 = &_cfg_3c.iStack_28;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x80000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), &_cfg_3c.iStack_3c, 0x2);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 0x80000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x80000);
    *param_7 = (uint)_cfg_3c.uStack_18;
    virtual_destructor_free_10428222(&_cfg_3c.iStack_3c,2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return (uint)(iVar2 != 0);
}

/* @k10d initialize_sensor_object_from_config @ 0x1050c472
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sensor/AFE object by copying configuration data from a source struct and
 *   setting up memory pools.
 * summary:
 *   The function acquires a sensor object via alloc_first_ring_entry and copies a large
 *   block of configuration data (approx 0x600 bytes) from param_5 into the object's fields.
 *   It initializes memory pools using mempool_get_block and sets up virtual method tables.
 *   The behavior branches based on param_2, likely configuring different sensor modes or
 *   states. It returns a boolean indicating success or failure of the initialization.
 * @end */

/* WARNING: Instruction at (ram,0x1050c4ae) overlaps instruction at (ram,0x1050c4ac)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool initialize_sensor_object_from_config(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint32_t *puVar1;
  uint8_t uVar3;
  char cVar4;
  void *pvVar2;
  uint32_t *puVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  uint8_t uStack_9;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  puVar1 = (uint32_t *)capture_ring_pool_alloc_tail((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)),param_1 + 4);
  if (puVar1 == (uint32_t *)0x0) {
    bVar10 = false;
    goto LAB_1050d02a;
  }
  (((vtbl_entry*)(puVar1[0x235]))[2].fn)((int)((vtbl_entry*)(puVar1[0x235]))[2].adj + (int)puVar1,param_3);
  piVar6 = puVar1 + 0x52;
  test_mode_state_reset(piVar6);
  if (param_5 != 0) {
    iVar7 = 0x344;
    do {
      iVar7 = iVar7 + -4;
      *(uint32_t *)(iVar7 + (int)(puVar1 + 0xab)) = *(uint32_t *)(iVar7 + param_5 + 0x164);
    } while (iVar7 != 0);
    field_setter((int)(puVar1 + 0xab),0x51,0);
    empty_noop_stub_1050d3b0((uint32_t)(piVar6),param_5);
    iVar7 = 0x17;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x14b) = *(uint8_t *)(iVar8 + param_5 + 4);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x59),param_5 + 0x1c);
    iVar7 = 0x10;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x167) = *(uint8_t *)(iVar8 + param_5 + 0x20);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x5e),param_5 + 0x30);
    iVar7 = 0x45;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x17b) = *(uint8_t *)(iVar8 + param_5 + 0x34);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x71),param_5 + 0x7c);
    iVar7 = 0x1b;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x1c7) = *(uint8_t *)(iVar8 + param_5 + 0x80);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x79),param_5 + 0x9c);
    *(uint8_t *)(puVar1 + 0x7a) = *(uint8_t *)(param_5 + 0xa0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x7b),param_5 + 0xa4);
    iVar7 = 8;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x1ef) = *(uint8_t *)(iVar8 + param_5 + 0xa8);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x7e),param_5 + 0xb0);
    iVar7 = 0x10;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x1fb) = *(uint8_t *)(iVar8 + param_5 + 0xb4);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x83),param_5 + 0xc4);
    iVar7 = 0x10;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x20f) = *(uint8_t *)(iVar8 + param_5 + 200);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x88),param_5 + 0xd8);
    iVar7 = 0x10;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x223) = *(uint8_t *)(iVar8 + param_5 + 0xdc);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x8d),param_5 + 0xec);
    iVar7 = 0xc;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x237) = *(uint8_t *)(iVar8 + param_5 + 0xf0);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x95),param_5 + 0x10c);
    iVar7 = 4;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 599) = *(uint8_t *)(iVar8 + param_5 + 0x110);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x17e),param_5 + 0x4b0);
    iVar7 = 6;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x5fb) = *(uint8_t *)(iVar8 + param_5 + 0x4b4);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x181),param_5 + 0x4bc);
    iVar7 = 4;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x607) = *(uint8_t *)(iVar8 + param_5 + 0x4c0);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    calendar_date_copy((uint16_t *)(puVar1 + 0x17c),(uint16_t *)(param_5 + 0x4a8));
    iVar8 = puVar1[0x186];
    iVar7 = *(int *)(param_5 + 0x4d0);
    iVar9 = 0x40;
    do {
      iVar9 = iVar9 + -4;
      *(uint32_t *)(iVar9 + iVar8) = *(uint32_t *)(iVar9 + iVar7);
    } while (iVar9 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x97),param_5 + 0x114);
    iVar7 = 4;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x25f) = *(uint8_t *)(iVar8 + param_5 + 0x118);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x99),param_5 + 0x11c);
    iVar7 = 0x20;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x267) = *(uint8_t *)(iVar8 + param_5 + 0x120);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0xa2),param_5 + 0x140);
    iVar7 = 0x20;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x28b) = *(uint8_t *)(iVar8 + param_5 + 0x144);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    empty_noop_stub_1050d3b0((uint32_t)(puVar1 + 0x91),param_5 + 0xfc);
    iVar7 = 9;
    do {
      iVar8 = iVar7 + -1;
      *(uint8_t *)((int)puVar1 + iVar7 + 0x247) = *(uint8_t *)(iVar8 + param_5 + 0x100);
      iVar7 = iVar8;
    } while (iVar8 != 0);
    iVar7 = puVar1[0x183];
    iVar8 = *(int *)(param_5 + 0x4c4);
    *(uint16_t *)(iVar7 + 8) = *(uint16_t *)(iVar8 + 8);
    *(uint16_t *)(iVar7 + 10) = *(uint16_t *)(iVar8 + 10);
    *(uint16_t *)(iVar7 + 0xc) = *(uint16_t *)(iVar8 + 0xc);
    *(uint16_t *)(iVar7 + 0xe) = *(uint16_t *)(iVar8 + 0xe);
    *(uint16_t *)(iVar7 + 0x12) = *(uint16_t *)(iVar8 + 0x12);
    *(uint16_t *)(iVar7 + 0x14) = *(uint16_t *)(iVar8 + 0x14);
    *(uint16_t *)(iVar7 + 0x16) = *(uint16_t *)(iVar8 + 0x16);
    *(uint16_t *)(iVar7 + 0x18) = *(uint16_t *)(iVar8 + 0x18);
    *(uint16_t *)(iVar7 + 0x1a) = *(uint16_t *)(iVar8 + 0x1a);
    *(uint16_t *)(iVar7 + 0x1c) = *(uint16_t *)(iVar8 + 0x1c);
    *(uint16_t *)(iVar7 + 0x1e) = *(uint16_t *)(iVar8 + 0x1e);
    *(uint16_t *)(iVar7 + 0x20) = *(uint16_t *)(iVar8 + 0x20);
    *(uint16_t *)(iVar7 + 0x22) = *(uint16_t *)(iVar8 + 0x22);
    iVar7 = 0;
    do {
      *(uint32_t *)((int)puVar1 + iVar7 + 0x658) = *(uint32_t *)(iVar7 + param_5 + 0x510);
      iVar7 = iVar7 + 4;
    } while (iVar7 < 0x20);
    puVar1[0x187] = *(uint32_t *)(param_5 + 0x4d4);
    *(uint16_t *)(puVar1 + 0x188) = *(uint16_t *)(param_5 + 0x4d8);
    *(uint16_t *)((int)puVar1 + 0x622) = *(uint16_t *)(param_5 + 0x4da);
    *(uint16_t *)(puVar1 + 0x189) = *(uint16_t *)(param_5 + 0x4dc);
    *(uint16_t *)((int)puVar1 + 0x626) = *(uint16_t *)(param_5 + 0x4de);
    *(uint16_t *)(puVar1 + 0x18a) = *(uint16_t *)(param_5 + 0x4e0);
    *(uint16_t *)((int)puVar1 + 0x62a) = *(uint16_t *)(param_5 + 0x4e2);
    *(uint8_t *)((int)puVar1 + 0x62e) = *(uint8_t *)(param_5 + 0x4e6);
    *(uint16_t *)(puVar1 + 0x18b) = *(uint16_t *)(param_5 + 0x4e4);
    puVar1[0x194] = *(uint32_t *)(param_5 + 0x508);
    if (*(ushort **)(param_5 + 0x4f8) != (ushort *)0x0) {
      copy_structured_buffer_blocks(&uStack_9,*(ushort **)(param_5 + 0x4f8),(ushort *)puVar1[0x184]);
    }
    if (*(uint16_t **)(param_5 + 0x4e8) != (uint16_t *)0x0) {
      copy_0x32_byte_struct(&uStack_9,*(uint16_t **)(param_5 + 0x4e8),(uint16_t *)puVar1[0x185]);
    }
    iVar7 = param_5 + 0x164;
    puVar5 = puVar1 + 0xab;
    uVar3 = settings_getter(iVar7,0xd);
    field_setter((int)puVar5,0xd,uVar3);
    uVar3 = settings_getter(iVar7,0xe);
    field_setter((int)puVar5,0xe,uVar3);
    uVar3 = settings_getter(iVar7,0xf);
    field_setter((int)puVar5,0xf,uVar3);
    uVar3 = settings_getter(iVar7,0x10);
    field_setter((int)puVar5,0x10,uVar3);
    uVar3 = settings_getter(iVar7,0x11);
    field_setter((int)puVar5,0x11,uVar3);
    uVar3 = settings_getter(iVar7,0x12);
    field_setter((int)puVar5,0x12,uVar3);
    uVar3 = settings_getter(iVar7,0x13);
    field_setter((int)puVar5,0x13,uVar3);
    uVar3 = settings_getter(iVar7,0x14);
    field_setter((int)puVar5,0x14,uVar3);
    uVar3 = settings_getter(iVar7,0x15);
    field_setter((int)puVar5,0x15,uVar3);
    uVar3 = settings_getter(iVar7,0x16);
    field_setter((int)puVar5,0x16,uVar3);
    uVar3 = settings_getter(iVar7,0x17);
    field_setter((int)puVar5,0x17,uVar3);
    uVar3 = settings_getter(iVar7,0x18);
    field_setter((int)puVar5,0x18,uVar3);
    uVar3 = settings_getter(iVar7,0x19);
    field_setter((int)puVar5,0x19,uVar3);
    uVar3 = settings_getter(iVar7,0x1a);
    field_setter((int)puVar5,0x1a,uVar3);
    uVar3 = settings_getter(iVar7,0x1b);
    field_setter((int)puVar5,0x1b,uVar3);
    uVar3 = settings_getter(iVar7,0x1c);
    field_setter((int)puVar5,0x1c,uVar3);
    uVar3 = settings_getter(iVar7,0x1d);
    field_setter((int)puVar5,0x1d,uVar3);
    uVar3 = settings_getter(iVar7,0x1e);
    field_setter((int)puVar5,0x1e,uVar3);
    uVar3 = settings_getter(iVar7,0x1f);
    field_setter((int)puVar5,0x1f,uVar3);
    uVar3 = settings_getter(iVar7,0x20);
    field_setter((int)puVar5,0x20,uVar3);
    uVar3 = settings_getter(iVar7,0x21);
    field_setter((int)puVar5,0x21,uVar3);
    uVar3 = settings_getter(iVar7,0x22);
    field_setter((int)puVar5,0x22,uVar3);
    uVar3 = settings_getter(iVar7,0x23);
    field_setter((int)puVar5,0x23,uVar3);
    uVar3 = settings_getter(iVar7,0x24);
    field_setter((int)puVar5,0x24,uVar3);
    uVar3 = settings_getter(iVar7,0x25);
    field_setter((int)puVar5,0x25,uVar3);
    uVar3 = settings_getter(iVar7,0x26);
    field_setter((int)puVar5,0x26,uVar3);
    uVar3 = settings_getter(iVar7,0x27);
    field_setter((int)puVar5,0x27,uVar3);
    uVar3 = settings_getter(iVar7,0x28);
    field_setter((int)puVar5,0x28,uVar3);
    uVar3 = settings_getter(iVar7,0x29);
    field_setter((int)puVar5,0x29,uVar3);
    uVar3 = settings_getter(iVar7,0x2a);
    field_setter((int)puVar5,0x2a,uVar3);
    uVar3 = settings_getter(iVar7,0x2c);
    field_setter((int)puVar5,0x2c,uVar3);
    uVar3 = settings_getter(iVar7,0x2d);
    field_setter((int)puVar5,0x2d,uVar3);
    uVar3 = settings_getter(iVar7,0x2f);
    field_setter((int)puVar5,0x2f,uVar3);
    uVar3 = settings_getter(iVar7,0x30);
    field_setter((int)puVar5,0x30,uVar3);
    uVar3 = settings_getter(iVar7,0x2b);
    field_setter((int)puVar5,0x2b,uVar3);
    uVar3 = settings_getter(iVar7,0x2e);
    field_setter((int)puVar5,0x2e,uVar3);
    uVar3 = settings_getter(iVar7,0x31);
    field_setter((int)puVar5,0x31,uVar3);
  }
  (((vtbl_entry*)(puVar1[0x235]))[14].fn)((int)((vtbl_entry*)(puVar1[0x235]))[14].adj + (int)puVar1,4);
  cVar4 = settings_getter((int)(puVar1 + 0xab),0xd);
  if (((cVar4 == '\t') || (cVar4 == '\n')) || (cVar4 == '\v')) {
    *(uint16_t *)puVar1[0x183] = *(uint16_t *)(*(int *)(param_5 + 0x4c4) + 8);
    *(uint16_t *)(puVar1[0x183] + 2) = *(uint16_t *)(*(int *)(param_5 + 0x4c4) + 10);
    *(uint16_t *)(puVar1[0x183] + 4) = *(uint16_t *)(*(int *)(param_5 + 0x4c4) + 0xc);
    *(uint16_t *)(puVar1[0x183] + 6) = *(uint16_t *)(*(int *)(param_5 + 0x4c4) + 0xe);
  }
  iVar7 = (((vtbl_entry*)(*piVar6))[3].fn)((int)((vtbl_entry*)(*piVar6))[3].adj + (int)piVar6,0x10);
  if (iVar7 == 0) {
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x7c),1,8,6);
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x74),1,8,6);
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x78),4,8,6);
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x70),4,8,6);
  }
  else {
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x7c),1,8,4);
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x74),1,8,4);
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x78),4,8,4);
    write_two_words_to_struct_10513bca(*(void **)(param_1 + 0x70),4,8,4);
    *(uint16_t *)(puVar1[0x1fe] + 0x2170) = *(uint16_t *)(puVar1[0x1fe] + 0x128);
    *(uint16_t *)(puVar1[0x1fe] + 0x2172) = *(uint16_t *)(puVar1[0x1fe] + 0x12a);
    *(uint16_t *)(puVar1[0x1fe] + 0x2174) = *(uint16_t *)(puVar1[0x1fe] + 300);
    *(uint16_t *)(puVar1[0x1fe] + 0x2176) = *(uint16_t *)(puVar1[0x1fe] + 0x12e);
  }
  bVar10 = false;
  if (param_2 == 0) {
    (((vtbl_entry*)(puVar1[0x235]))[2].fn)((int)((vtbl_entry*)(puVar1[0x235]))[2].adj + (int)puVar1,param_3)
    ;
    iVar7 = 0x70;
LAB_1050cf78:
    set_object_field_0x20((int)puVar1,*(void **)(iVar7 + param_1));
  }
  else {
    if (param_2 == 1) {
      (((vtbl_entry*)(puVar1[0x235]))[2].fn)
                ((int)((vtbl_entry*)(puVar1[0x235]))[2].adj + (int)puVar1,param_3);
      pvVar2 = (void *)get_system_heap();
      iVar7 = mempool_get_block(pvVar2,(void *)puVar1[0x1c],0);
      bVar10 = iVar7 == 0;
      if (!bVar10) {
        (((vtbl_entry*)(puVar1[0x235]))[10].fn)((int)((vtbl_entry*)(puVar1[0x235]))[10].adj + (int)puVar1,iVar7);
      }
      iVar7 = 0x78;
      goto LAB_1050cf78;
    }
    if ((param_2 == 4) || (param_2 == 2)) {
      (((vtbl_entry*)(puVar1[0x235]))[2].fn)((int)((vtbl_entry*)(puVar1[0x235]))[2].adj + (int)puVar1,0);
      (((vtbl_entry*)(puVar1[0x235]))[4].fn)
                ((int)((vtbl_entry*)(puVar1[0x235]))[4].adj + (int)puVar1,param_3 + -0x600);
      iVar7 = 0x74;
      goto LAB_1050cf78;
    }
    if ((param_2 == 5) || (param_2 == 3)) {
      (((vtbl_entry*)(puVar1[0x235]))[2].fn)((int)((vtbl_entry*)(puVar1[0x235]))[2].adj + (int)puVar1,0);
      (((vtbl_entry*)(puVar1[0x235]))[4].fn)
                ((int)((vtbl_entry*)(puVar1[0x235]))[4].adj + (int)puVar1,param_3 + -0x600);
      pvVar2 = (void *)get_system_heap();
      iVar7 = mempool_get_block(pvVar2,(void *)puVar1[0x1c],0);
      if (iVar7 == 0) {
        bVar10 = true;
        iVar7 = 0x7c;
      }
      else {
        (((vtbl_entry*)(puVar1[0x235]))[10].fn)
                  ((int)((vtbl_entry*)(puVar1[0x235]))[10].adj + (int)puVar1,iVar7);
        iVar7 = 0x7c;
      }
      goto LAB_1050cf78;
    }
  }
  if (bVar10) {
    capture_ring_pool_release((CaptureRingPool *)(uintptr_t)(*(int *)(param_1 + 0x2c)),puVar1);
    bVar10 = false;
  }
  else {
    uint32_t *evflg = (uint32_t *)(param_1 + 0x68);
    *(uint8_t *)(param_1 + 0x80) = 0;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(evflg), 0x200000);
    arw_call_two_helpers_on_object_10514cfa(*(int *)(param_1 + 0x28),(uint)puVar1);
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(evflg), 0x200000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(evflg), 0x200000);
    if (param_4 != 0) {
      dispatch_event_via_virtual_slot_1050d12e(param_1,(void *)param_4,0);
    }
    bVar10 = *(char *)(param_1 + 0x80) == '\0';
    *(uint8_t *)(*(int *)(param_1 + 0x28) + 0x354) = 1;
    arw_set_flag_at_offset_0x34c(*(uint32_t *)(param_1 + 0x28));
  }
LAB_1050d02a:
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x60)));
  return bVar10;
}

/* @k10d empty_stub_1050d03e @ 0x1050d03e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void empty_stub_1050d03e(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)

{
  return;
}

/* @k10d empty_stub_function_1050d044 @ 0x1050d044
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void empty_stub_function_1050d044(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)

{
  return;
}

/* @k10d wait_for_flag_then_cleanup @ 0x1050d050
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */

void wait_for_flag_then_cleanup(int param_1)

{
  int iVar1;
  
  iVar1 = get_field_at_offset_0x28(param_1);
  while (iVar1 != 0) {
    check_kernel_call_success_10459fea(0x64);
    iVar1 = get_field_at_offset_0x28(param_1);
  }
  arw_call_subroutine_on_field_0x44(*(uint32_t *)(param_1 + 0x28));
  return;
}

/* @k10d initialize_sensor_readout_buffer @ 0x1050d08c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 4MB buffer and associated state for sensor data readout.
 * summary:
 *   The function sets up a structure at param_1, initializing a 4MB (0x400000) buffer at
 *   offset 0x68 via eventflag_clr_flg and eventflag_wai_flg. It also calls
 *   rtos_msg_task_send on a pointer derived from offset 0x40 and invokes a virtual method
 *   (slot 1) on a class instance. The repeated initialization of the 4MB buffer suggests
 *   preparation for a large data transfer, likely sensor readout.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_sensor_readout_buffer(int param_1,uint32_t param_2,uint16_t param_3,uint16_t param_4,
                 uint16_t param_5)

{
  struct {
    int iStack_1c;
    uint32_t * puStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  struct {   /* stock frame layout: SP-0x28 .. SP-0x1e (0xa bytes) */
    uint32_t uStack_28;  /* +0x00 */
    uint16_t uStack_24;  /* +0x04 */
    uint16_t uStack_22;  /* +0x06 */
    uint16_t uStack_20;  /* +0x08 */
  
  uint8_t tail_[4];
} _cfg_28;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  _cfg_1c.puStack_18 = &_cfg_28.uStack_28;
  _cfg_28.uStack_20 = param_5;
  _cfg_1c.uStack_14 = 0xa00004;
  _cfg_1c.iStack_1c = param_1 + 4;
  puVar1 = (uint32_t *)(param_1 + 0x68);
  _cfg_1c.uStack_10 = 0;
  _cfg_28.uStack_28 = param_2;
  _cfg_28.uStack_24 = param_3;
  _cfg_28.uStack_22 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x400000);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x40) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x400000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x400000);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return;
}

/* @k10d dispatch_event_via_virtual_slot_1050d12e @ 0x1050d12e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Builds a stack event structure and invokes virtual method slot 1 of a class object.
 * summary:
 *   The function retrieves a pointer from param_1+0x28 via arw_get_value_if_flag_set_10514eb4.
 *   If non-null, it constructs a stack-based structure containing fields from the retrieved
 *   object and param_2, then calls virtual_destructor_free_10428222 (virtual slot 1) with a
 *   pointer to this structure and the value 2. It also calls several other helpers
 *   (eventflag_clr_flg, rtos_msg_task_send, eventflag_wai_flg) with a pointer to
 *   param_1+0x68 and the constant 0x100000. Returns 1 on success, 0 if the initial lookup
 *   fails.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_event_via_virtual_slot_1050d12e(int param_1,void *param_2,int param_3)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  struct {   /* stock frame layout: the callee reads past puStack_48 */
    uint32_t * puStack_48;
    void * pvStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint8_t pad_3a[2];
    uint32_t auStack_38[4];
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint8_t pad_1e[2];
    int iStack_1c;
    uint32_t ** ppuStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_48;
  
  iVar1 = arw_get_value_if_flag_set_10514eb4(*(uint32_t *)(param_1 + 0x28));
  uVar3 = 0;
  if (iVar1 != 0) {
    _cfg_48.ppuStack_18 = &_cfg_48.puStack_48;
    _cfg_48.uStack_40 = 0;
    _cfg_48.uStack_3e = 0x80;
    _cfg_48.uStack_3c = 0x80;
    _cfg_48.puStack_48 = (uint32_t *)(iVar1 + 0x704);
    if (param_3 != 0) {
      _cfg_48.uStack_22 = 0;
      _cfg_48.auStack_38[0] = *_cfg_48.puStack_48;
      _cfg_48.auStack_38[1] = *(uint32_t *)(iVar1 + 0x708);
      _cfg_48.auStack_38[2] = *(uint32_t *)(iVar1 + 0x70c);
      _cfg_48.auStack_38[3] = *(uint32_t *)(iVar1 + 0x710);
      _cfg_48.uStack_28 = *(uint16_t *)(iVar1 + 0x714);
      _cfg_48.uStack_26 = *(uint16_t *)(iVar1 + 0x6a8);
      _cfg_48.uStack_24 = *(uint16_t *)(iVar1 + 0x718);
      _cfg_48.uStack_20 = *(uint16_t *)(iVar1 + 0x6a6);
      _cfg_48.puStack_48 = &_cfg_48.auStack_38[0];
    }
    _cfg_48.puStack_c = &DAT_1059e4d0/*ROM*/;
    _cfg_48.uStack_14 = 0x900001;
    _cfg_48.iStack_1c = param_1 + 4;
    puVar2 = (uint32_t *)(param_1 + 0x68);
    _cfg_48.uStack_10 = 0;
    _cfg_48.pvStack_44 = param_2;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x100000);
    rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x54) + 8), &_cfg_48.iStack_1c, 0x2);
    uVar3 = 1;
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 0x100000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 0x100000);
    virtual_destructor_free_10428222(&_cfg_48.iStack_1c,2);
  }
  return uVar3;
}

