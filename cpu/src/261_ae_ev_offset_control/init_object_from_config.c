/* @k10d init_object_from_config @ 0x104f9270
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes object fields at offsets 0x108-0x118 by reading values from a configuration
 *   source and registering sub-objects.
 * summary:
 *   The function calls forward_three_args_to_helper_10459d64 to initialize a sub-structure
 *   at offset 0x118. It retrieves a pointer via get_or_init_sram_buffer_104277bc and reads
 *   four values (keys 0xbb, 0xbc, 10, 0xb) using read_table_entry_field, storing them at
 *   offsets 0x108, 0x10c, 0x110, and 0x114. It then obtains another object via
 *   irq_dispatch_prologue and calls irq_table_register_slot twelve times with keys
 *   0x12-0x1f, passing the address of param_1+4 as the third argument. Returns 1 on
 *   success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "irq_dispatcher.h"
#include "service_registry.h"

uint32_t init_object_from_config(cls_105d4190 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  cls_1059e430 *pcVar3;
  
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x118, 1, 0x1f);
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xbb);
  param_1->field_0x108 = uVar2;
  uVar2 = service_registry_lookup(pvVar1,0xbc);
  param_1->field_0x10c = uVar2;
  uVar2 = service_registry_lookup(pvVar1,10);
  param_1->field_0x110 = uVar2;
  uVar2 = service_registry_lookup(pvVar1,0xb);
  param_1->field_0x114 = uVar2;
  uVar2 = irq_dispatch_prologue();
  pcVar3 = (cls_1059e430 *)&param_1->field_0x4;
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x12),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x13),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x14),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x15),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x16),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x17),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x18),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x19),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1a),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1b),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1c),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1f),(void *)((uint32_t)(pcVar3)));
  return 1;
}
