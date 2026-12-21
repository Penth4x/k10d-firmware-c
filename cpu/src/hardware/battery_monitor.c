#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "cpucom_batt_channel.h"
#include "cpucom_batt_info.h"
#include "cpucom_channel_mgr.h"
#include "battery_monitor.h"

/* @k10d cls_105b6e5c_new @ 0x104aa45e
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105b6e5c; returns param_1)
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6e5c (vtable 0x105b6e5c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105b6e5c; returns param_1
 * @end */
BatteryMonitor * battery_monitor_new(BatteryMonitor *self)

{
  if ((self != (BatteryMonitor *)0x0) ||
     (self = (BatteryMonitor *)heap_alloc((void *)0x24), self != (BatteryMonitor *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)&self->vtable_listener));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(&self->vtable_reply));
    self->vtable = 0x105b6e5c/*ROM*/;
    self->vtable_listener = 0x105b6e9c/*ROM*/;
    self->vtable_reply = 0x105b6ebc/*ROM*/;
    self->batt_buf = (uint8_t *)0x0;
    self->batt_ch = (CpucomBattChannel *)0x0;
    self->listener = (void *)0x0;
    self->muted = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)(&self->ack_flg));
  }
  return self;
}

/* @k10d cls_105b6e5c_delete @ 0x104aa4de
 * name: verified (structural evidence: stores vtable 0x105b6e5c to *this; heap_free(this) under (param_2 & 1))
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6e5c (vtable 0x105b6e5c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6e5c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void battery_monitor_delete(BatteryMonitor *self,uint param_2)

{
  if (self != (BatteryMonitor *)0x0) {
    self->vtable = 0x105b6e5c/*ROM*/;
    self->vtable_listener = 0x105b6e9c/*ROM*/;
    self->vtable_reply = 0x105b6ebc/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)((uint32_t *)&self->ack_flg), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)&self->vtable_reply),0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)&self->vtable_listener),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d init_object_with_heap_buffer_104aa552 @ 0x104aa552
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
uint32_t battery_monitor_init(BatteryMonitor *self)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((uint32_t *)&self->ack_flg), 0);
  iVar2 = cpucom_channel_mgr_get_instance();
  pvVar3 = *(void **)(iVar2 + 0x24);
  self->batt_ch = (CpucomBattChannel *)pvVar3;
  cpucom_batt_alloc_listener_slot((CpucomBattChannel *)pvVar3,(uint32_t)&self->vtable_listener);
  iVar2 = heap_alloc_2(6);
  self->batt_buf = (uint8_t *)(uintptr_t)iVar2;
  iVar2 = 0;
  iVar1 = 1;
  do {
    self->batt_buf[iVar2] = 0;
    self->batt_buf[iVar2 + 1] = 0;
    self->batt_buf[iVar2 + 2] = 0;
    iVar1 = iVar1 + -1;
    iVar2 = iVar2 + 3;
  } while (-1 < iVar1);
  return 1;
}

/* @k10d return_one_stub_104aa5be @ 0x104aa5be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
uint32_t battery_monitor_is_ready(void)

{
  return 1;
}

/* @k10d empty_stub_104aa5c2 @ 0x104aa5c2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 208_settings_manager (address-natural: after return_one_stub_104aa5be 0x104aa5be)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t battery_monitor_shutdown(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_1_stub_104aa5c4 @ 0x104aa5c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 208_settings_manager (address-natural: after return_one_stub_104aa5be 0x104aa5be)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t battery_monitor_on_event_noop(void)

{
  return 1;
}

/* @k10d handle_event_0x90001 @ 0x104aa5c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
uint32_t battery_monitor_on_batt_event(BatteryMonitor *self,int param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  cls_105a5d5c acStack_14 [3];
  
  if (param_2 == 0x90001) {
    cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
    cpucom_batt_get_info(self->batt_ch,acStack_14);
    cpucom_batt_info_copy_out((CpucomBattInfo *)(uintptr_t)((int)(acStack_14)), (void *)self->batt_buf);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->ack_flg), 0x1);
    piVar2 = (int *)self->listener;
    if ((piVar2 != (int *)0x0) && (self->muted == '\0')) {
      iVar4 = *piVar2;
      sVar1 = *(short *)(iVar4 + 0x18);
      uVar3 = battery_monitor_get_active_level(self);
      (((vtbl_entry*)(iVar4))[3].fn)((int)sVar1 + (int)piVar2,0xe0001,uVar3);
    }
    cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  }
  return 1;
}

/* @k10d handle_event_0x1020002 @ 0x104aa654
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
uint32_t battery_monitor_on_batt_reply(BatteryMonitor *self,int param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  cls_105a5d5c acStack_14 [3];
  
  if (param_2 == 0x1020002) {
    cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
    cpucom_batt_get_info(self->batt_ch,acStack_14);
    cpucom_batt_info_copy_out((CpucomBattInfo *)(uintptr_t)((int)(acStack_14)), (void *)self->batt_buf);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->ack_flg), 0x1);
    piVar2 = (int *)self->listener;
    if ((piVar2 != (int *)0x0) && (self->muted == '\0')) {
      iVar4 = *piVar2;
      sVar1 = *(short *)(iVar4 + 0x18);
      uVar3 = battery_monitor_get_active_level(self);
      (((vtbl_entry*)(iVar4))[3].fn)((int)sVar1 + (int)piVar2,0xe0001,uVar3);
    }
    cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  }
  return 0;
}

/* @k10d set_field_at_offset_0x14_104aa6e2 @ 0x104aa6e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
uint32_t battery_monitor_set_listener(BatteryMonitor *self,uint32_t param_2)

{
  self->listener = (void *)(uintptr_t)param_2;
  return 1;
}

/* @k10d store_byte_at_offset_0x18 @ 0x104aa6ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
void battery_monitor_set_muted(BatteryMonitor *self,uint8_t param_2)

{
  self->muted = param_2;
  return;
}

/* @k10d read_byte_at_offset_0x18_104aa6f0 @ 0x104aa6f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
uint8_t battery_monitor_is_muted(BatteryMonitor *self)

{
  return self->muted;
}

/* @k10d dispatch_class_state_two_or_three @ 0x104aa6f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105a5d5c object, queries its state, and dispatches to a handler for
 *   state 2 or 3.
 * summary:
 *   The function allocates a cls_105a5d5c instance on the stack and initializes it using a
 *   value from param_1+0xc. It calls virtual slot 2 (cpucom_batt_info_get_field) to
 *   retrieve a state code. If the code is 2, it calls query_class_property_value; if 3, it
 *   calls query_class_state_value_104aa7c2. The result of the dispatched handler is
 *   returned, and the object is destroyed before exit.
 * @end */
uint32_t battery_monitor_get_active_level(BatteryMonitor *self)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_info_copy_in((CpucomBattInfo *)(uintptr_t)(acStack_14),(void *)self->batt_buf);
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),0);
  uVar2 = 0;
  if (iVar1 == 2) {
    uVar2 = battery_monitor_get_body_level(self);
  }
  else if (iVar1 == 3) {
    uVar2 = battery_monitor_get_grip_level(self);
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return uVar2;
}

/* @k10d query_class_property_value @ 0x104aa758
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Instantiates a temporary object, sets a property from param_1, and queries its state
 *   via virtual slot 2.
 * summary:
 *   The function allocates a stack instance of cls_105a5d5c, calls cpucom_batt_info_copy_in to
 *   initialize it with the value at param_1+0xc, and then invokes virtual method slot 2
 *   (cpucom_batt_info_get_field) with argument 3. The return value is clamped to the
 *   range 0-4, mapping any other result to 0. The object is destroyed before returning.
 * @end */
uint32_t battery_monitor_get_body_level(BatteryMonitor *self)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_info_copy_in((CpucomBattInfo *)(uintptr_t)(acStack_14),(void *)self->batt_buf);
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),3);
  if (iVar1 == 1) {
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    uVar2 = 2;
  }
  else if (iVar1 == 3) {
    uVar2 = 3;
  }
  else if (iVar1 == 4) {
    uVar2 = 4;
  }
  else {
    uVar2 = 0;
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return uVar2;
}

/* @k10d query_class_state_value_104aa7c2 @ 0x104aa7c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Instantiates a temporary cls_105a5d5c object, initializes it with a field from param_1,
 *   and returns the result of its virtual slot 2 call clamped to 0-4.
 * summary:
 *   The function allocates a cls_105a5d5c object on the stack and calls cpucom_batt_info_copy_in to
 *   initialize it using the value at offset 0xc of param_1. It then invokes virtual method
 *   slot 2 (cpucom_batt_info_get_field) with an argument of 2. The return value is
 *   normalized to a range of 0 to 4, where 0 indicates an out-of-range result. The object
 *   is destroyed before returning the normalized value.
 * @end */
uint32_t battery_monitor_get_grip_level(BatteryMonitor *self)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_info_copy_in((CpucomBattInfo *)(uintptr_t)(acStack_14),(void *)self->batt_buf);
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  if (iVar1 == 1) {
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    uVar2 = 2;
  }
  else if (iVar1 == 3) {
    uVar2 = 3;
  }
  else if (iVar1 == 4) {
    uVar2 = 4;
  }
  else {
    uVar2 = 0;
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return uVar2;
}

/* @k10d query_class_state_value_104aa82c @ 0x104aa82c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Instantiates a cls_105a5d5c object, initializes it with a field from param_1, and
 *   returns its state via virtual slot 2.
 * summary:
 *   The function allocates a cls_105a5d5c object on the stack and calls cpucom_batt_info_copy_in to
 *   initialize it with the value at offset 0xc of param_1. It then invokes virtual method
 *   slot 2 (cpucom_batt_info_get_field) with an argument of 0 to retrieve a state
 *   value. The return value is normalized to 0 if it is not in the range 1-4, and the
 *   object is destroyed before returning.
 * @end */
uint32_t battery_monitor_get_power_source(BatteryMonitor *self)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_info_copy_in((CpucomBattInfo *)(uintptr_t)(acStack_14),(void *)self->batt_buf);
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),0);
  if (iVar1 == 1) {
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    uVar2 = 2;
  }
  else if (iVar1 == 3) {
    uVar2 = 3;
  }
  else if (iVar1 == 4) {
    uVar2 = 4;
  }
  else {
    uVar2 = 0;
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return uVar2;
}

/* @k10d send_command_and_wait_ack @ 0x104aa896
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a flag to an object field, sends a command via a helper, and waits for an
 *   acknowledgment if the send succeeds.
 * summary:
 *   The function first calls eventflag_clr_flg with a pointer to offset 0x1c of the input
 *   object and the value 1. It then calls cpucom_batt_send_cmd with data from
 *   offset 0x10, a pointer to offset 8, and constants 1 and 0. If
 *   cpucom_batt_send_cmd returns non-zero, it calls twai_flg_obj to wait for a flag
 *   at offset 0x1c with a 1000ms timeout. The specific subsystem is not identifiable from
 *   the provided callees.
 * @end */
int battery_monitor_poll_sync(BatteryMonitor *self)

{
  int iVar1;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->ack_flg), 1);
  iVar1 = cpucom_batt_send_cmd(self->batt_ch,(char *)&self->vtable_reply,1,0);
  if (iVar1 != 0) {
    iVar1 = (int)rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)&self->ack_flg), 1, (uint32_t *)(void *)((void *)0x0), 1000);
  }
  return iVar1;
}
