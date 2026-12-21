#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "spi_context_ops.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "irq_dispatcher.h"
#include "rtos_task.h"
#include "service_registry.h"
#include "irq_driver_base.h"

/* @k10d cls_1059cbf0_new @ 0x1041ab6e
 * name: verified (structural evidence: heap_alloc(0x90) when NULL; stores vtable 0x1059cbf0; returns param_1)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059cbf0 (vtable 0x1059cbf0, 0x90 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x90) when NULL; stores vtable 0x1059cbf0; returns param_1
 * @end */

uint32_t * cls_1059cbf0_new(cls_1059cbf0 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x90), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(param_1 + 1)));
    irq_source_slot_new((IrqSourceSlot *)(param_1 + 2));
    rtos_task_new((RtosTask *)(param_1 + 4));
    *param_1 = 0x1059cbf0/*ROM*/;
    param_1[1] = 0x1059cce0/*ROM*/;
    param_1[2] = 0x1059cd00/*ROM*/;
    param_1[8] = 0x1059cd28/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    *(uint8_t *)(param_1 + 0x17) = 0;
    *(uint8_t *)((int)param_1 + 0x5d) = 0;
    *(uint8_t *)((int)param_1 + 0x5e) = 0;
    *(uint8_t *)((int)param_1 + 0x5f) = 1;
    *(uint8_t *)(param_1 + 0x18) = 0;
    param_1[0x19] = 0;
    *(uint8_t *)(param_1 + 0x1a) = 0;
    *(uint8_t *)((int)param_1 + 0x69) = 0;
    *(uint8_t *)((int)param_1 + 0x6a) = 0;
    *(uint8_t *)((int)param_1 + 0x6b) = 1;
    *(uint8_t *)(param_1 + 0x1b) = 0;
    param_1[0x1c] = 0;
    *(uint8_t *)(param_1 + 0x1e) = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x1f)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x21)));
    *(uint8_t *)(param_1 + 0x23) = 0;
    *(uint8_t *)((int)param_1 + 0x8d) = 0;
    *(uint8_t *)((int)param_1 + 0x8e) = 0;
  }
  return param_1;
}

/* @k10d cls_1059cbf0_delete @ 0x1041ac7e
 * name: verified (structural evidence: stores vtable 0x1059cbf0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059cbf0 (vtable 0x1059cbf0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059cbf0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059cbf0_delete(cls_1059cbf0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059cbf0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1059cbf0/*ROM*/);
    param_1->field_0x4 = 0x1059cce0/*ROM*/;
    param_1->field_0x8 = 0x1059cd00/*ROM*/;
    param_1->field_0x20 = 0x1059cd28/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x84), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x7c), 2);
    rtos_task_delete((RtosTask *)(&param_1->field_0x10),0);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x8,0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_state_1041ad18 @ 0x1041ad18
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes object fields by calling helper functions and invoking virtual methods on a
 *   sub-object.
 * summary:
 *   The function writes return values from get_or_init_singleton_object_1051d40e,
 *   get_sysparam_store_instance, and read_table_entry_field into specific offsets of the
 *   object. It then performs a series of virtual calls (slot 3) on an object pointer stored
 *   at offset 0x24, passing incrementing integer arguments. Finally, it updates a pointer
 *   at offset 0x3c and calls wait_flg_obj on two other offsets.
 * @end */

uint32_t initialize_object_state_1041ad18(cls_1059cbf0 *param_1)

{
  void *pv_alloc_;
  uint32_t uVar1;
  void *pvVar2;
  uint32_t *puVar3;
  int iVar4;
  
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),10,0x2000,4);
  pv_alloc_ = get_or_init_singleton_object_1051d40e();
  uVar1 = (uintptr_t)pv_alloc_;
  param_1->field_0x44 = uVar1;
  uVar1 = get_sysparam_store_instance();
  param_1->field_0x48 = uVar1;
  pvVar2 = (void *)service_registry_get_instance();
  uVar1 = service_registry_lookup(pvVar2,0xc1);
  param_1->field_0x4c = uVar1;
  uVar1 = service_registry_lookup(pvVar2,0xb8);
  param_1->field_0x2c = uVar1;
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  puVar3 = &param_1->field_0x8;
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x80000003/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x80000004/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x80000005/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x80000006/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x80000008/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x80000009/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x8000000b/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x8000000c/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,puVar3,0x8000001a/*SDRAM*/);
  *(uint32_t **)(param_1->field_0x3c + 0x10) = &param_1->field_0x4;
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x7c), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x84), 0);
  return 1;
}

/* @k10d return_constant_one_1041aeb6 @ 0x1041aeb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_1041aeb6(void)

{
  return 1;
}

/* @k10d invoke_virtual_slot_3_three_times @ 0x1041aeba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_3_three_times(cls_1059cbf0 *param_1)

{
  uint32_t *puVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1->field_0x24 + 4);
  puVar1 = &param_1->field_0x8;
  (((vtbl_entry*)(iVar2))[4].fn)(param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar2))[4].adj,puVar1);
  iVar2 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar2))[4].fn)(param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar2))[4].adj,puVar1);
  iVar2 = *(int *)(param_1->field_0x24 + 4);
  (((vtbl_entry*)(iVar2))[4].fn)(param_1->field_0x24 + 4 + (int)((vtbl_entry*)(iVar2))[4].adj,puVar1);
  return;
}

/* @k10d state_accessor_disp @ 0x1041af14
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_virtual_slot_by_cmd)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Dispatches to a virtual method slot on param_1 based on the value of param_2.
 * summary:
 *   The function switches on param_2 and, for specific command values, invokes a virtual
 *   method on the object pointed to by param_1. It uses the Cfront virtual call idiom,
 *   selecting the vtable slot and this-adjustment from offsets 0xac, 0xb4, 0xbc, or 0xc4 in
 *   the object. The return value is always 0.
 * @end */

/* Generic state-field accessor dispatcher: 25-arm jmp table @0x1059cd40; arms read index slots
   [obj+0xa8/0xb0/0xb8/0xc0]. */

uint32_t state_accessor_disp(cls_1059d1d8 *param_1,uint32_t param_2)

{
  switch(param_2) {
  case 0x80000003/*SDRAM*/:
    (((vtbl_entry*)(param_1->field_0x0))[21].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[21].adj,param_2);
    break;
  case 0x80000004/*SDRAM*/:
  case 0x80000005/*SDRAM*/:
  case 0x80000006/*SDRAM*/:
    (((vtbl_entry*)(param_1->field_0x0))[21].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[21].adj);
    break;
  case 0x80000008/*SDRAM*/:
  case 0x80000009/*SDRAM*/:
    (((vtbl_entry*)(param_1->field_0x0))[22].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[22].adj);
    break;
  case 0x8000000b/*SDRAM*/:
  case 0x8000000c/*SDRAM*/:
    (((vtbl_entry*)(param_1->field_0x0))[23].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[23].adj);
    break;
  case 0x8000001a/*SDRAM*/:
    (((vtbl_entry*)(param_1->field_0x0))[24].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[24].adj);
  default:
  }
  return 0;
}

/* @k10d return_1_stub_1041b00c @ 0x1041b00c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after state_accessor_disp 0x1041af14)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b00c(void)

{
  return 1;
}

/* @k10d handle_object_event_flags @ 0x1041b010
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t handle_object_event_flags(cls_1059d1d8 *param_1,int param_2,int param_3)

{
  if (param_2 == 0x80002) {
    param_1->field_0x78 = 1;
  }
  else if (param_2 < 0x80003) {
    if (param_2 == 0x80001) {
      param_1->field_0x78 = 0;
      rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x7c), 0x20);
    }
  }
  else if (param_2 == 0x160001) {
    param_1->field_0x8e = param_3 != 0;
  }
  return 1;
}

/* @k10d store_value_and_set_flag_1041b06c @ 0x1041b06c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void store_value_and_set_flag_1041b06c(cls_1059d1d8 *param_1,uint32_t param_2)

{
  param_1->field_0x50 = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x7c), 0x40);
  return;
}

/* @k10d poll_event_flags_and_dispatch_1041b086 @ 0x1041b086
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1041b212) overlaps instruction at (ram,0x1041b210)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_event_flags_and_dispatch_1041b086(cls_1059d1d8 *param_1)

{
  uint32_t *puVar1;
  int iVar2;
  uint uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(&param_1->field_0x7c), 0x40, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x7c), 0x40);
  (((vtbl_entry*)(param_1->field_0x0))[25].fn)
            ((int)&param_1->field_0x0 + (int)*(short *)(param_1->field_0x0 + 200));
  spc_wait_cpucom_line_clear_10506bc0(param_1->field_0x3c);
  (((vtbl_entry*)(param_1->field_0x0))[27].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[27].adj);
  set_flag_at_offset_0x84_1041b75a(param_1);
  iVar2 = *(int *)param_1->field_0x50;
  (((vtbl_entry*)(iVar2))[2].fn)((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00001,0);
  do {
    do {
      puVar1 = &param_1->field_0x7c;
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x1ba, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), uStack_c & 0x1ba);
      if ((uStack_c & 0x10) != 0) {
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20);
        spc_release_object_at_offset_0x18_10506bda(param_1->field_0x3c);
        iVar2 = *(int *)param_1->field_0x50;
        (((vtbl_entry*)(iVar2))[2].fn)
                  ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd0000e,0);
        param_1->field_0x8c = 1;
      }
      if ((uStack_c & 2) != 0) {
        if (param_1->field_0x8c != '\0') {
          call_helper_with_zero_flag_1041b732(param_1);
          call_two_helpers_on_object_10506c36(param_1->field_0x3c);
          (((vtbl_entry*)(param_1->field_0x0))[17].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[17].adj);
          call_helper_on_field_0x18_10506c50(param_1->field_0x3c);
        }
        iVar2 = *(int *)param_1->field_0x50;
        (((vtbl_entry*)(iVar2))[2].fn)
                  ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd0000d,0);
        param_1->field_0x8c = 0;
        param_1->field_0x8e = 0;
      }
      if ((uStack_c & 0x20) != 0) {
        iVar2 = call_with_second_field(param_1->field_0x38);
        if ((((iVar2 == 0) && (param_1->field_0x8c != '\0')) && (param_1->field_0x8d != '\0')) &&
           (param_1->field_0x8e == '\0')) {
          iVar2 = *(int *)param_1->field_0x50;
          iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                            ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd0000f,0);
          if (iVar2 == 0) {
            if (param_1->field_0x8c != '\0') {
              call_helper_with_zero_flag_1041b732(param_1);
              call_two_helpers_on_object_10506c36(param_1->field_0x3c);
              (((vtbl_entry*)(param_1->field_0x0))[17].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[17].adj);
              call_helper_on_field_0x18_10506c50(param_1->field_0x3c);
            }
            iVar2 = *(int *)param_1->field_0x50;
            (((vtbl_entry*)(iVar2))[2].fn)
                      ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd0000d,0);
            param_1->field_0x8c = 0;
            param_1->field_0x8e = 0;
          }
          else {
            iVar2 = (((vtbl_entry*)(param_1->field_0x0))[18].fn)
                              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[18].adj
                              );
            rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x7c), 0x10);
            rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x7c), 0x20);
            if (((iVar2 != 0) && (param_1->field_0x58 != 0)) &&
               (*(char *)(param_1->field_0x58 + 0x5d) == '\0')) {
              iVar2 = *(int *)param_1->field_0x50;
              (((vtbl_entry*)(iVar2))[2].fn)
                        ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00001,0);
            }
          }
        }
        else {
          if (param_1->field_0x8c != '\0') {
            call_helper_with_zero_flag_1041b732(param_1);
            call_two_helpers_on_object_10506c36(param_1->field_0x3c);
            (((vtbl_entry*)(param_1->field_0x0))[17].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[17].adj);
            call_helper_on_field_0x18_10506c50(param_1->field_0x3c);
          }
          iVar2 = *(int *)param_1->field_0x50;
          (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd0000d,0);
          param_1->field_0x8c = 0;
          param_1->field_0x8e = 0;
        }
      }
      if ((uStack_c & 0x80) != 0) {
        (((vtbl_entry*)(param_1->field_0x0))[19].fn)
                  ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[19].adj);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x10);
        iVar2 = *(int *)param_1->field_0x50;
        (((vtbl_entry*)(iVar2))[2].fn)
                  ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00001,0);
      }
      if ((uStack_c & 0x100) != 0) {
        (((vtbl_entry*)(param_1->field_0x0))[20].fn)
                  ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[20].adj);
      }
    } while ((uStack_c & 8) == 0);
    (((vtbl_entry*)(param_1->field_0x0))[29].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[29].adj);
  } while( true );
}

/* @k10d set_flag_and_store_byte_1041b406 @ 0x1041b406
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t set_flag_and_store_byte_1041b406(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x8d) = param_2;
  if (param_2 != 0) {
    return rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x10);
  }
  return rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x2);
}

/* @k10d set_flag_at_offset_0x7c_1041b42e @ 0x1041b42e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_flag_at_offset_0x7c_1041b42e(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x80);
  return;
}

/* @k10d store_value_and_set_flag_1041b444 @ 0x1041b444
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void store_value_and_set_flag_1041b444(cls_1059d1d8 *param_1,uint32_t param_2)

{
  param_1->field_0x74 = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x7c), 0x100);
  return;
}

/* @k10d empty_stub_1041b460 @ 0x1041b460
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after store_value_and_set_flag_1041b444 0x1041b444)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b460(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b462 @ 0x1041b462
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after store_value_and_set_flag_1041b444 0x1041b444)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b462(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_1041b464 @ 0x1041b464
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_value_and_set_flag_1041b444 0x1041b444)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b464(void)

{
  return 0;
}

/* @k10d empty_stub_1041b468 @ 0x1041b468
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after store_value_and_set_flag_1041b444 0x1041b444)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b468(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_1_stub_1041b46a @ 0x1041b46a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_value_and_set_flag_1041b444 0x1041b444)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b46a(void)

{
  return 1;
}

/* @k10d empty_stub_1041b46e @ 0x1041b46e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after store_value_and_set_flag_1041b444 0x1041b444)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b46e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d read_exposure_params_via_vtable @ 0x1041b470
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void read_exposure_params_via_vtable(int param_1,uint16_t *param_2)

{
  uint16_t uVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = **(int **)(param_1 + 0x30);
  iVar4 = (((vtbl_entry*)(iVar4))[2].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[2].adj,param_2);
  *param_2 = (short)((iVar4 * 3) / 2);
  iVar4 = **(int **)(param_1 + 0x30);
  uVar2 = (((vtbl_entry*)(iVar4))[3].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[3].adj);
  param_2[1] = uVar2;
  iVar4 = **(int **)(param_1 + 0x30);
  uVar2 = (((vtbl_entry*)(iVar4))[4].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[4].adj);
  param_2[2] = uVar2;
  iVar4 = **(int **)(param_1 + 0x30);
  uVar2 = (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[5].adj);
  param_2[3] = uVar2;
  iVar4 = **(int **)(param_1 + 0x30);
  uVar1 = (((vtbl_entry*)(iVar4))[6].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[6].adj);
  *(uint32_t *)(param_2 + 4) = uVar1;
  iVar4 = **(int **)(param_1 + 0x30);
  iVar4 = (((vtbl_entry*)(iVar4))[11].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[11].adj);
  if (iVar4 == 0) {
    uVar1 = 0;
  }
  else if (iVar4 == 1) {
    uVar1 = 4;
  }
  else if (iVar4 == 2) {
    uVar1 = 8;
  }
  else {
    uVar1 = 0xc;
  }
  *(uint32_t *)(param_2 + 6) = uVar1;
  iVar4 = **(int **)(param_1 + 0x30);
  uVar3 = (((vtbl_entry*)(iVar4))[79].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[79].adj);
  *(uint8_t *)(param_2 + 8) = uVar3;
  iVar4 = **(int **)(param_1 + 0x30);
  uVar2 = (((vtbl_entry*)(iVar4))[80].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[80].adj);
  param_2[9] = uVar2;
  iVar4 = **(int **)(param_1 + 0x30);
  uVar2 = (((vtbl_entry*)(iVar4))[81].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[81].adj);
  param_2[10] = uVar2;
  iVar4 = **(int **)(param_1 + 0x30);
  iVar4 = (((vtbl_entry*)(iVar4))[80].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[80].adj);
  iVar5 = **(int **)(param_1 + 0x30);
  iVar5 = (((vtbl_entry*)(iVar5))[81].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[81].adj);
  *(int *)(param_2 + 0xc) = iVar4 * 0x10 * iVar5;
  return;
}

/* @k10d empty_stub_1041b5ca @ 0x1041b5ca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after read_exposure_params_via_vtable 0x1041b470)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b5ca(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_sequential_state_transitions @ 0x1041b5cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Executes a fixed sequence of virtual calls and helper functions to advance an object
 *   through multiple states.
 * summary:
 *   The function takes a pointer to an object structure and performs a series of
 *   operations. It calls virtual methods on sub-objects located at offsets 0x14 and 0xd4,
 *   passing specific integer constants (0xd00002 through 0xd00005) as arguments. It also
 *   invokes several helper functions (FUN_105017xx and FUN_10506cxx) with pointers to other
 *   fields of the object. The sequence appears to be a state machine transition or a multi-
 *   step initialization/teardown routine.
 * @end */

uint32_t dispatch_sequential_state_transitions(cls_1059cbf0 *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  call_helper_on_field_0x18_10506c50(param_1->field_0x3c);
  iVar2 = *(int *)param_1->field_0x50;
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00002,0);
  param_1->field_0x54 = uVar1;
  (((vtbl_entry*)(param_1->field_0x0))[28].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[28].adj,
             param_1->field_0x54 + 0x60,0);
  release_object_at_offset_four_10501766(param_1->field_0x38);
  (((vtbl_entry*)(param_1->field_0x0))[26].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[26].adj,0);
  wait_cpucom_line_clear_10501778(param_1->field_0x38);
  (((vtbl_entry*)(param_1->field_0x0))[26].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[26].adj,0);
  iVar2 = *(int *)param_1->field_0x50;
  (((vtbl_entry*)(iVar2))[2].fn)((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00003,0);
  spc_release_object_at_offset_0x18_10506c1e(param_1->field_0x3c);
  spc_empty_stub_10506c30((uint32_t)(param_1->field_0x3c));
  call_helper_with_global_arg(param_1->field_0x38);
  spc_empty_stub_10506c32((uint32_t)(param_1->field_0x3c));
  release_object_at_offset_four_105017ac(param_1->field_0x38);
  iVar2 = *(int *)param_1->field_0x50;
  (((vtbl_entry*)(iVar2))[2].fn)((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00004,0);
  (((vtbl_entry*)(param_1->field_0x0))[26].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[26].adj,0);
  spc_empty_stub_10506c34((uint32_t)(param_1->field_0x3c));
  wait_cpucom_line_clear_105017be(param_1->field_0x38);
  call_two_helpers_on_object_10506c36(param_1->field_0x3c);
  iVar2 = *(int *)param_1->field_0x50;
  (((vtbl_entry*)(iVar2))[2].fn)((int)param_1->field_0x50 + (int)((vtbl_entry*)(iVar2))[2].adj,0xd00005,0);
  return 1;
}

/* @k10d empty_stub_1041b726 @ 0x1041b726
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_sequential_state_transitions 0x1041b5cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b726(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b728 @ 0x1041b728
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_sequential_state_transitions 0x1041b5cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b728(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b72a @ 0x1041b72a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_sequential_state_transitions 0x1041b5cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b72a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b72c @ 0x1041b72c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_sequential_state_transitions 0x1041b5cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b72c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b72e @ 0x1041b72e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_sequential_state_transitions 0x1041b5cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b72e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b730 @ 0x1041b730
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_sequential_state_transitions 0x1041b5cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b730(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_with_zero_flag_1041b732 @ 0x1041b732
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a pointer offset, a constant, a zero flag, and a timeout value.
 * summary:
 *   The function sets a local variable to 0 and passes it by reference to
 *   eventflag_wai_flg. It also passes a pointer offset by 0x84 from the input parameter,
 *   the integer 1, and the constant 500. The return value of the helper is returned to the
 *   caller. The specific role of eventflag_wai_flg is unknown, so the mechanical behavior
 *   is described as a wrapper call.
 * @end */

uint32_t call_helper_with_zero_flag_1041b732(void *param_1)

{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x84)), 1, (uint32_t *)(void *)(&uStack_c), 500);
  return uStack_c;
}

/* @k10d set_flag_at_offset_0x84_1041b75a @ 0x1041b75a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_flag_at_offset_0x84_1041b75a(void *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x84)), 0x1);
  return;
}

/* @k10d set_flag_at_offset_0x84_1041b770 @ 0x1041b770
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_flag_at_offset_0x84_1041b770(void *param_1)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x84)), (uint)(1));
  return;
}

/* @k10d empty_stub_1041b786 @ 0x1041b786
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b786(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b788 @ 0x1041b788
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b788(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b78a @ 0x1041b78a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b78a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b78c @ 0x1041b78c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b78c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1041b78e @ 0x1041b78e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041b78e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_1041b790 @ 0x1041b790
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_at_offset_0x84_1041b770 0x1041b770)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_1041b790(uint32_t param_1,int param_2)

{
  return param_2 + 0xfU & 0xfffffff0;
}

/* @k10d cls_1059cda0_delete @ 0x1041b7ac
 * name: verified (structural evidence: stores vtable 0x1059cda0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059cda0 (vtable 0x1059cda0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059cda0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059cda0_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x1059cda0/*ROM*/;
    param_1->field_0x8 = 0x1059cf10/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1041b7ee @ 0x1041b7ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1041b7ee(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x1059cf38/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_1041b810 @ 0x1041b810
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x1059cf48 (a vtable pointer) into
 *   the first word of the object, and if bit 0 of param_2 is set, calls heap_free on the
 *   object. This matches the C++ operator delete idiom where the vtable is restored before
 *   freeing a polymorphic object.
 * @end */

void store_vtable_and_free_if_flagged_1041b810(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x1059cf48/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_1041b830 @ 0x1041b830
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b830(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b834 @ 0x1041b834
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b834(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b838 @ 0x1041b838
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b838(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b83c @ 0x1041b83c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b83c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b840 @ 0x1041b840
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b840(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b844 @ 0x1041b844
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b844(void)

{
  return 1;
}

/* @k10d return_1_stub_1041b848 @ 0x1041b848
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b848(void)

{
  return 1;
}

/* @k10d return_1_stub_1041b84c @ 0x1041b84c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b84c(void)

{
  return 1;
}

/* @k10d return_1_stub_1041b850 @ 0x1041b850
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b850(void)

{
  return 1;
}

/* @k10d return_2_stub_1041b854 @ 0x1041b854
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_2_stub_1041b854(void)

{
  return 2;
}

/* @k10d return_0_stub_1041b858 @ 0x1041b858
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b858(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b85c @ 0x1041b85c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b85c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b860 @ 0x1041b860
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b860(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b864 @ 0x1041b864
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b864(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b868 @ 0x1041b868
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b868(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b86c @ 0x1041b86c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b86c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b870 @ 0x1041b870
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b870(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b874 @ 0x1041b874
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b874(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b878 @ 0x1041b878
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b878(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b87c @ 0x1041b87c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b87c(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b880 @ 0x1041b880
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b880(void)

{
  return 1;
}

/* @k10d return_0_stub_1041b884 @ 0x1041b884
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b884(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b888 @ 0x1041b888
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b888(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b88c @ 0x1041b88c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b88c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b890 @ 0x1041b890
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b890(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b894 @ 0x1041b894
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b894(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b898 @ 0x1041b898
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b898(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b89c @ 0x1041b89c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b89c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8a0 @ 0x1041b8a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8a0(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8a4 @ 0x1041b8a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8a4(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8a8 @ 0x1041b8a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8a8(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8ac @ 0x1041b8ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8ac(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8b0 @ 0x1041b8b0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8b0(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8b4 @ 0x1041b8b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8b4(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8b8 @ 0x1041b8b8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8b8(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8bc @ 0x1041b8bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8bc(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8c0 @ 0x1041b8c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8c0(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8c4 @ 0x1041b8c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8c4(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b8c8 @ 0x1041b8c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b8c8(void)

{
  return 1;
}

/* @k10d return_0_stub_1041b8cc @ 0x1041b8cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8cc(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b8d0 @ 0x1041b8d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b8d0(void)

{
  return 1;
}

/* @k10d return_0_stub_1041b8d4 @ 0x1041b8d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8d4(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8d8 @ 0x1041b8d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8d8(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b8dc @ 0x1041b8dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b8dc(void)

{
  return 1;
}

/* @k10d return_0_stub_1041b8e0 @ 0x1041b8e0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8e0(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8e4 @ 0x1041b8e4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8e4(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8e8 @ 0x1041b8e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8e8(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8ec @ 0x1041b8ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8ec(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8f0 @ 0x1041b8f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8f0(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8f4 @ 0x1041b8f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8f4(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8f8 @ 0x1041b8f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8f8(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b8fc @ 0x1041b8fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b8fc(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b900 @ 0x1041b900
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b900(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b904 @ 0x1041b904
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b904(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b908 @ 0x1041b908
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b908(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b90c @ 0x1041b90c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b90c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b910 @ 0x1041b910
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b910(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b914 @ 0x1041b914
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b914(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b918 @ 0x1041b918
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b918(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b91c @ 0x1041b91c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b91c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b920 @ 0x1041b920
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b920(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b924 @ 0x1041b924
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b924(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b928 @ 0x1041b928
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b928(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b92c @ 0x1041b92c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b92c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b930 @ 0x1041b930
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b930(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b934 @ 0x1041b934
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b934(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b938 @ 0x1041b938
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b938(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b93c @ 0x1041b93c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b93c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b940 @ 0x1041b940
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b940(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b944 @ 0x1041b944
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b944(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b948 @ 0x1041b948
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b948(void)

{
  return 1;
}

/* @k10d return_0_stub_1041b94c @ 0x1041b94c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b94c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b950 @ 0x1041b950
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b950(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b954 @ 0x1041b954
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b954(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b958 @ 0x1041b958
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b958(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b95c @ 0x1041b95c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b95c(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b960 @ 0x1041b960
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b960(void)

{
  return 0;
}

/* @k10d return_1_stub_1041b964 @ 0x1041b964
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041b964(void)

{
  return 1;
}

/* @k10d return_0_stub_1041b968 @ 0x1041b968
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b968(void)

{
  return 0;
}

/* @k10d return_0_stub_1041b96c @ 0x1041b96c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041b810 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041b96c(void)

{
  return 0;
}
