/*
 * #220 ShootingSensorCfgOps (47 shooting/sensor config helpers from 257_): clean Phase-A consolidation
 * Consolidated from 257_sr_debug_interface (47 functions).
 * VA range: 0x104f2902..0x104f3aae.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_sensor_cfg_ops.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"
#include "cpucom_af_info.h"
#include "cpucom_camera_channel.h"
#include "cpucom_channel_mgr.h"
#include "console_uart.h"
#include "cpucom_svc_channel.h"
#include "camera_settings_store.h"
#include "cpucom_pint_shift_pkt.h"
#include "cpucom_ae_ram_dump.h"
#include "rtos_event_flag.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_pkt_t.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_ae_info.h"
#include "cpucom_release_count.h"
#include "cpucom_button_status.h"
#include "cpucom_batt_channel.h"
#include "cpucom_batt_info.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "nv_settings_blocks_b.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "ae_settings_mgr_277.h"
#include "sys_param_mgr.h"
#include "display_channel_manager.h"
#include "syscall_traps.h"
#include "prime_sensor_readout_ctrl.h"
#include "shooting_ctrl_ops_b.h"
#include "camera_mode_ops_c.h"
#include "camera_mode_ops_d.h"

/* @k10d check_mode_flag_condition @ 0x104f2902
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Evaluates a mode-specific condition by checking if a primary flag is set and a
 *   secondary flag is clear.
 * summary:
 *   The function initializes a temporary object (cls_105a6eac) and populates it with data
 *   from param_1+8. It retrieves three integer values (indices 8, 13, 14) from this object.
 *   Based on the return value of get_setting_by_mode_flag_104f147e (switching on cases
 *   2-5), it checks if the first value is non-zero and the corresponding secondary value
 *   (13 or 14) is zero. It returns 1 if the condition is met, otherwise 0. The caller
 *   process_mode_event_flags uses this to determine mode/display state transitions.
 * @end */

int check_mode_flag_condition(int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  cls_105a6eac cStack_10;
  
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar2 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 8);
  iVar3 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0xd);
  iVar4 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0xe);
  uVar5 = get_setting_by_mode_flag_104f147e(param_1,0);
  switch(uVar5) {
  case 2:
  case 3:
    bVar1 = iVar2 == 0;
    iVar2 = 1;
    if (bVar1 && iVar3 == 0) {
      iVar2 = 0;
    }
    break;
  case 4:
    bVar1 = iVar2 == 0;
    iVar2 = 1;
    if (bVar1 && iVar4 == 0) {
      iVar2 = 0;
    }
    break;
  case 5:
    bVar1 = iVar2 == 0;
    iVar2 = 1;
    if (bVar1 && iVar4 == 0) {
      iVar2 = 0;
    }
  default:
    break;
  }
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return iVar2;
}

/* @k10d query_object_via_temp_buffer_104f29ac @ 0x104f29ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns a 16-bit
 *   result from a virtual call.
 * summary:
 *   Allocates a stack object of class cls_105a6b04. Calls cpucom_status_get_pkt_d with
 *   the value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_af_info_get_field) on the object with argument 0. Deletes the temporary
 *   object and returns the lower 16 bits of the result.
 * @end */

uint query_object_via_temp_buffer_104f29ac(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xffff;
}

/* @k10d query_object_via_temp_buffer_104f29f6 @ 0x104f29f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to a helper with a field from param_1, and
 *   returns the low byte of a virtual call result.
 * summary:
 *   Allocates a stack object via cpucom_af_info_new. Calls cpucom_status_get_pkt_d with
 *   the value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_af_info_get_field) on the object with argument 1, then deletes the object
 *   and returns the result masked to 8 bits.
 * @end */

uint query_object_via_temp_buffer_104f29f6(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),1);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}

/* @k10d check_object_slot_two_equals_one_104f2a40 @ 0x104f2a40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6b04 object, passes it to a helper with a field from
 *   param_1, and returns whether its slot-2 method returns 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d with the value at param_1+8 and the new object. Then
 *   invokes virtual slot 2 (cpucom_af_info_get_field) on the object with argument 2,
 *   deletes the object, and returns true if the slot-2 result equals 1. The specific camera
 *   subsystem is not identifiable from the available callees.
 * @end */

bool check_object_slot_two_equals_one_104f2a40(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),2);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}

/* @k10d query_object_slot_two @ 0x104f2a8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to it, and returns the low 16
 *   bits of a virtual slot-2 call.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d with the value at param_1+8 and the new object, likely
 *   initializing or configuring it. Invokes virtual method slot 2
 *   (cpucom_af_info_get_field) with argument 3, then deletes the object and returns
 *   the lower 16 bits of the result.
 * @end */

uint query_object_slot_two(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),3);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xffff;
}

/* @k10d check_object_slot_two_equals_one_104f2ad8 @ 0x104f2ad8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6b04 object, invokes its virtual slot 2 with a value from
 *   param_1, and returns whether the result equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d passing the integer at param_1+8 and the new object. Then
 *   calls cpucom_af_info_get_field (virtual slot 2 of cls_105a6b04) with the object
 *   and argument 4. Deletes the temporary object and returns true if the slot-2 result was
 *   exactly 1.
 * @end */

bool check_object_slot_two_equals_one_104f2ad8(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),4);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}

/* @k10d check_object_slot_two_equals_one_104f2b26 @ 0x104f2b26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6b04 object, invokes its virtual slot 2 with argument 5,
 *   and returns whether the result equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d with the value at param_1+8 and the new object, then
 *   invokes virtual slot 2 (cpucom_af_info_get_field) on the object with argument 5.
 *   Deletes the object and returns true if the slot-2 result was exactly 1.
 * @end */

bool check_object_slot_two_equals_one_104f2b26(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),5);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}

/* @k10d check_object_property_equals_one @ 0x104f2b74
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to it, and returns whether a
 *   virtual query equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04, calls cpucom_status_get_pkt_d with the
 *   value at param_1+8 and the new object, then invokes virtual slot 2
 *   (cpucom_af_info_get_field) with argument 6. The result is compared to 1 and
 *   returned as a boolean. The temporary object is destroyed before returning.
 * @end */

bool check_object_property_equals_one(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),6);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}

/* @k10d check_class_method_result @ 0x104f2bc2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a temporary object and returns whether its result equals 1.
 * summary:
 *   Constructs a temporary cls_105a6b04 object on the stack, passes the value at param_1+8
 *   to cpucom_status_get_pkt_d, then calls virtual slot 2
 *   (cpucom_af_info_get_field) with argument 7. The temporary object is destroyed,
 *   and the function returns true if the virtual call returned 1. The specific subsystem
 *   role of the class or the meaning of argument 7 is not determinable from the provided
 *   information.
 * @end */

bool check_class_method_result(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),7);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}

/* @k10d query_object_via_temp_buffer_104f2c10 @ 0x104f2c10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, then calls
 *   virtual slot 2 with argument 10 and returns the low byte.
 * summary:
 *   Allocates a stack object via cpucom_af_info_new, calls cpucom_status_get_pkt_d with
 *   the value at param_1+8 and the new object, then invokes virtual method slot 2
 *   (cpucom_af_info_get_field) on that object with argument 10. The result is masked
 *   to 8 bits and returned. The temporary object is destroyed via cpucom_af_info_delete
 *   before returning.
 * @end */

uint query_object_via_temp_buffer_104f2c10(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),10);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}

/* @k10d query_object_byte_property_104f2c5a @ 0x104f2c5a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, and returns a
 *   byte from a virtual call.
 * summary:
 *   Allocates a stack object via cpucom_af_info_new. Calls cpucom_status_get_pkt_d with
 *   the value at param_1+8 and the new object. Invokes virtual slot 2
 *   (cpucom_af_info_get_field) on the object with argument 0xe, masks the result to a
 *   byte, deletes the object, and returns the byte.
 * @end */

uint query_object_byte_property_104f2c5a(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0xe);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}

/* @k10d read_byte_via_virtual_slot @ 0x104f2ca4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, calls a helper with a field from param_1, then reads one
 *   byte via virtual slot 2.
 * summary:
 *   Allocates a stack object of class cls_105a6b04, passes the value at param_1+8 to
 *   cpucom_status_get_pkt_d along with the object, then invokes virtual method slot 2
 *   (cpucom_af_info_get_field) with offset 8 to retrieve a value. The result is
 *   masked to 8 bits and returned. The temporary object is destroyed before returning.
 * @end */

uint read_byte_via_virtual_slot(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),8);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}

/* @k10d query_object_byte_property_104f2cee @ 0x104f2cee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, and returns a
 *   byte from a virtual call.
 * summary:
 *   The function allocates a temporary instance of cls_105a6b04 on the stack. It calls
 *   cpucom_status_get_pkt_d with the value at offset 8 of param_1 and the temporary
 *   object. It then invokes virtual slot 2 of the temporary object
 *   (cpucom_af_info_get_field) with an argument of 0xd, deletes the temporary object,
 *   and returns the low 8 bits of the result.
 * @end */

uint query_object_byte_property_104f2cee(int param_1)

{
  uint uVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0xd);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return uVar1 & 0xff;
}

/* @k10d get_field_from_context @ 0x104f2d38
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Fetches a context object and reads a field at offset 0x28, passing it to a helper with
 *   param_2.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer (likely a context or
 *   singleton). It then dereferences the pointer at offset 0x28 and passes that value along
 *   with param_2 to cpucom_cam_cmd_0xc3. The return value of cpucom_cam_cmd_0xc3 is
 *   returned directly. The specific roles of the callees and the data at offset 0x28 are
 *   unknown.
 * @end */

uint32_t get_field_from_context(uint32_t param_1,void *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  uVar2 = cpucom_cam_cmd_0xc3((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))), (ushort *)(param_2));
  return uVar2;
}

/* @k10d check_state_mismatch @ 0x104f2d5a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

uint32_t check_state_mismatch(int param_1)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  iVar1 = query_object_property_25((uint32_t)param_1);
  uVar2 = check_object_property_43(param_1);
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  if (((iVar1 == 0x12) && (uVar2 != 0)) || ((iVar1 != 0x12 && (uVar2 == 0)))) {
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d forward_three_arg_call @ 0x104f2daa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Builds a three-word stack argument block and forwards it to a helper via a pointer from
 *   a global getter.
 * summary:
 *   Stores param_2, param_3, and param_4 into a local stack frame. Calls
 *   cpucom_channel_mgr_get_instance to obtain a pointer, then calls
 *   cpucom_svc_read_companion_chunk with that pointer's offset-4 field, param_1+4, and the
 *   address of the local stack block. Returns the result of cpucom_svc_read_companion_chunk.
 *   The specific subsystem is not identifiable from the available callees.
 * @end */

uint32_t forward_three_arg_call(int param_1,uint32_t param_2,uint16_t param_3,void *param_4)

{
  struct {
    uint32_t uStack_14;
    uint16_t uStack_10;
    void * pvStack_c;
  } _cfg_14;
  int iVar1;
  uint32_t uVar2;
  _cfg_14.uStack_14 = param_2;
  _cfg_14.uStack_10 = param_3;
  _cfg_14.pvStack_c = param_4;
  iVar1 = cpucom_channel_mgr_get_instance();
  uVar2 = cpucom_svc_read_companion_chunk((CpucomSvcChannel *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),(char *)(param_1 + 4),&_cfg_14.uStack_14);
  return uVar2;
}

/* @k10d set_setting_and_dispatch @ 0x104f2de2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Writes a setting value if enabled, then calls a handler with the clamped value.
 * summary:
 *   Checks a flag at offset 0x48 of the object. If set, calls setting_set to store param_2
 *   into setting ID 0xa0. It then calls cpucom_channel_mgr_get_instance to get a
 *   pointer, and invokes a function at 0x104630b2 with a field from that pointer and a
 *   clamped version of param_2 (0-3). Returns the result of that final call.
 * @end */

uint32_t set_setting_and_dispatch(int param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x48) == '\0') {
    uVar1 = 0;
  }
  else {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xa0,param_2);
    uVar1 = 0;
    iVar2 = cpucom_channel_mgr_get_instance();
    if (param_2 == 0) {
      uVar1 = 0;
    }
    else if (param_2 == 1) {
      uVar1 = 1;
    }
    else if (param_2 == 2) {
      uVar1 = 2;
    }
    else if (param_2 == 3) {
      uVar1 = 3;
    }
    uVar1 = cpucom_cam_cmd_0xa5((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar2 + 0x28))), (uint32_t)(uVar1));
  }
  return uVar1;
}

/* @k10d get_setting_0xa0 @ 0x104f2e42
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

uint32_t get_setting_0xa0(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xa0);
  return uVar1;
}

/* @k10d write_value_to_struct_offset_104f2e56 @ 0x104f2e56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Writes param_2 to offset 0x28 of a structure obtained from
 *   cpucom_channel_mgr_get_instance.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer to a data structure.
 *   Passes the value at offset 0x28 of that structure and param_2 to
 *   cpucom_cam_cmd_0xa6. The specific roles of the callees and the
 *   data structure are unknown.
 * @end */

void write_value_to_struct_offset_104f2e56(uint32_t param_1,uint16_t param_2)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  cpucom_cam_cmd_0xa6((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(iVar1 + 0x28))), param_2);
  return;
}

/* @k10d query_object_via_temp_buffer_104f2e7a @ 0x104f2e7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

int query_object_via_temp_buffer_104f2e7a(int param_1)

{
  int iVar1;
  cls_105a6b4c cStack_10;
  
  cpucom_pint_shift_pkt_new((CpucomPintShiftPkt *)(&cStack_10));
  cpucom_status_get_pkt_w((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_pint_shift_pkt_get_field((CpucomPintShiftPkt *)(&cStack_10));
  cpucom_pint_shift_pkt_delete((CpucomPintShiftPkt *)(&cStack_10),2);
  return iVar1;
}

/* @k10d get_setting_0xce @ 0x104f2ec2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_0xce(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xce);
  return uVar1;
}

/* @k10d return_0x10_stub_104f2ed6 @ 0x104f2ed6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 257_sr_debug_interface (address-natural: after get_setting_0xce 0x104f2ec2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x10_stub_104f2ed6(uint32_t param_x0)

{
  return 0x10;
}

/* @k10d call_helper_with_object_field_104f2eda @ 0x104f2eda
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, passes a field from param_1 to a helper, and returns the
 *   helper's result.
 * summary:
 *   The function allocates a stack-based object via cpucom_ae_ram_dump_new. It then calls
 *   cpucom_status_get_pkt_j, passing the value at offset 8 of param_1 and the new
 *   object as arguments. The return value of cpucom_status_get_pkt_j is captured, the
 *   object is destroyed via cpucom_ae_ram_dump_delete, and the captured value is returned. The
 *   specific role of the helper and the object is unknown.
 * @end */

uint32_t call_helper_with_object_field_104f2eda(int param_1)

{
  uint32_t uVar1;
  cls_105a6d44 acStack_1c [5];
  
  cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)(acStack_1c));
  cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  uVar1 = (uint32_t)(uintptr_t)cpucom_ae_ram_dump_data_ptr((CpucomAeRamDump *)(uintptr_t)((int)(acStack_1c)));
  cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)(acStack_1c), 2);
  return uVar1;
}

/* @k10d read_twenty_byte_buffer @ 0x104f2f22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Reads a 20-byte buffer from an object and copies it to the output parameter.
 * summary:
 *   The function calls cpucom_status_request_pkt with a length of 10 (likely 20
 *   bytes) to perform a read operation. If successful, it initializes a temporary object
 *   via cpucom_ae_ram_dump_new, calls cpucom_status_get_pkt_j, and then extracts 20
 *   individual bytes (indices 0-19) from the temporary object using a helper at 0x1045fe1e,
 *   storing them sequentially into param_2. It finally cleans up the temporary object.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) int read_twenty_byte_buffer(int param_1,uint8_t *param_2)

{
  int iVar1;
  uint8_t uVar2;
  cls_105a6d44 acStack_20 [5];
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = cpucom_status_request_pkt((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),(char *)(param_1 + 4),10);
  if (iVar1 != 0) {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), 4, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), uStack_c);
    cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)(acStack_20));
    cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_20);
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0));
    *param_2 = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(1));
    param_2[1] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(2));
    param_2[2] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(3));
    param_2[3] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(4));
    param_2[4] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(5));
    param_2[5] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(6));
    param_2[6] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(7));
    param_2[7] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(8));
    param_2[8] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(9));
    param_2[9] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(10));
    param_2[10] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xb));
    param_2[0xb] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xc));
    param_2[0xc] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xd));
    param_2[0xd] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xe));
    param_2[0xe] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xf));
    param_2[0xf] = uVar2;
    cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)(acStack_20), 2);
  }
  return iVar1;
}

/* @k10d return_0x10_stub_104f30aa @ 0x104f30aa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 257_sr_debug_interface (address-natural: after read_twenty_byte_buffer 0x104f2f22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x10_stub_104f30aa(uint32_t param_x0)

{
  return 0x10;
}

/* @k10d call_function_on_object_field_104f30ae @ 0x104f30ae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, passes it to a helper with a field from param_1, and
 *   returns the helper's result.
 * summary:
 *   The function allocates a stack object via cpucom_eeprom_dump_pkt_new, calls
 *   cpucom_status_get_pkt_o with the integer at param_1+8 and the new
 *   object, then invokes an unknown function at 0x1045f990 on the object. It cleans up the
 *   object with cpucom_eeprom_dump_pkt_delete and returns the result from the 0x1045f990 call. The
 *   specific subsystem is not identifiable from the available callees.
 * @end */

uint32_t call_function_on_object_field_104f30ae(int param_1)

{
  uint32_t uVar1;
  cls_105a6c24 acStack_2c [9];
  
  cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)(acStack_2c));
  cpucom_status_get_pkt_o((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_2c);
  uVar1 = (uint32_t)(uintptr_t)cpucom_eeprom_dump_pkt_data_ptr((CpucomEepromDumpPkt *)(acStack_2c));
  cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)(acStack_2c),2);
  return uVar1;
}

/* @k10d extract_sixteen_shorts_from_object @ 0x104f30f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Copies 16 short values from a temporary object into an output array.
 * summary:
 *   Instantiates a temporary object of class cls_105a6c24 on the stack. Calls
 *   cpucom_status_get_pkt_o with a pointer from param_1+8 to initialize or
 *   populate the object. Then iterates 16 times, calling the virtual method slot 2
 *   (cpucom_eeprom_dump_pkt_get_field) with indices 0-15 to retrieve short values,
 *   storing them sequentially into the array pointed to by param_2. Finally, deletes the
 *   temporary object.
 * @end */

void extract_sixteen_shorts_from_object(int param_1,uint16_t *param_2)

{
  uint32_t uVar1;
  cls_105a6c24 acStack_2c [9];
  
  cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)(acStack_2c));
  cpucom_status_get_pkt_o((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_2c);
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),0);
  *param_2 = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),1);
  param_2[1] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),2);
  param_2[2] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),3);
  param_2[3] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),4);
  param_2[4] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),5);
  param_2[5] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),6);
  param_2[6] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),7);
  param_2[7] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),8);
  param_2[8] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),9);
  param_2[9] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),10);
  param_2[10] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),0xb);
  param_2[0xb] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),0xc);
  param_2[0xc] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),0xd);
  param_2[0xd] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),0xe);
  param_2[0xe] = (short)uVar1;
  uVar1 = cpucom_eeprom_dump_pkt_get_field((CpucomEepromDumpPkt *)(acStack_2c),0xf);
  param_2[0xf] = (short)uVar1;
  cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)(acStack_2c),2);
  return;
}

/* @k10d extract_four_short_fields @ 0x104f3230
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

void extract_four_short_fields(int param_1,uint16_t *param_2)

{
  uint32_t uVar1;
  cls_105a6b94 acStack_2c [9];
  
  cpucom_pkt_t_new((CpucomPktT *)(acStack_2c));
  cpucom_status_get_pkt_t((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_2c);
  uVar1 = cpucom_pkt_t_get_field((CpucomPktT *)(acStack_2c),0);
  *param_2 = (short)uVar1;
  uVar1 = cpucom_pkt_t_get_field((CpucomPktT *)(acStack_2c),1);
  param_2[1] = (short)uVar1;
  uVar1 = cpucom_pkt_t_get_field((CpucomPktT *)(acStack_2c),6);
  param_2[2] = (short)uVar1;
  uVar1 = cpucom_pkt_t_get_field((CpucomPktT *)(acStack_2c),7);
  param_2[3] = (short)uVar1;
  cpucom_pkt_t_delete((CpucomPktT *)(acStack_2c),2);
  return;
}

/* @k10d clamp_value_to_signed_byte @ 0x104f32aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Computes a value via a virtual call and clamps it to the signed 8-bit range.
 * summary:
 *   Creates a temporary object on the stack, passes a pointer from param_1+8 to
 *   cpucom_status_get_pkt_s, then calls virtual slot 2
 *   (cpucom_temp_pkt_get_field) with argument 0. If the result is greater than 0x7f, it
 *   subtracts 0x100 to wrap it into the negative signed byte range. The temporary object is
 *   then deleted before returning the clamped value.
 * @end */

int clamp_value_to_signed_byte(int param_1)

{
  int iVar1;
  cls_105a6f3c cStack_10;
  
  cpucom_temp_pkt_new((CpucomTempPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_s((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_temp_pkt_get_field((CpucomTempPkt *)(uintptr_t)(&cStack_10), 0);
  if (0x7f < iVar1) {
    iVar1 = iVar1 + -0x100;
  }
  cpucom_temp_pkt_delete((CpucomTempPkt *)(uintptr_t)(&cStack_10), 2);
  return iVar1;
}

/* @k10d extract_byte_from_virtual_query @ 0x104f32fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

void extract_byte_from_virtual_query(int param_1,uint8_t *param_2)

{
  int iVar1;
  cls_105a6eac cStack_10;
  
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0x1b);
  *param_2 = (char)((uint)iVar1 >> 0x18);
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = (byte)iVar1 & 0xf;
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return;
}

/* @k10d construct_and_call_with_param_104f3368 @ 0x104f3368
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, initializes it from param_1, calls a function with it
 *   and param_2, then destroys it.
 * summary:
 *   The function allocates a stack-based object using cpucom_ae_info_new. It passes the
 *   object and a value from param_1+8 to cpucom_status_get_pkt_c, likely for
 *   initialization. It then calls an unknown function at 0x1045f2da with the object and
 *   param_2. Finally, it cleans up the object with cpucom_ae_info_delete. The specific camera
 *   subsystem is not identifiable from the provided callees.
 * @end */

void construct_and_call_with_param_104f3368(int param_1,void *param_2)

{
  cls_105a6abc acStack_1c [5];
  
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  cpucom_ae_info_copy_out((CpucomAeInfo *)(acStack_1c), (void *)(uintptr_t)(param_2));
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  return;
}

/* @k10d construct_and_call_with_param_104f33b0 @ 0x104f33b0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, initializes it from param_1, and invokes a function
 *   pointer with param_2.
 * summary:
 *   Allocates a stack-based object via cpucom_af_info_new. Calls cpucom_status_get_pkt_d
 *   with a field from param_1 to initialize the object. Then calls the function pointer at
 *   0x1045f538 passing the object and param_2. Finally destroys the object with
 *   cpucom_af_info_delete. The specific subsystem is not identifiable from the provided
 *   callees.
 * @end */

void construct_and_call_with_param_104f33b0(int param_1,void *param_2)

{
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  cpucom_af_info_copy_out((CpucomAfInfo *)(acStack_18), (void *)(uintptr_t)(param_2));
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return;
}

/* @k10d query_object_via_temp_buffer_104f33f6 @ 0x104f33f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a field from param_1 to a helper, and returns the
 *   result of a virtual call on the temp object.
 * summary:
 *   Allocates a stack-based instance of cls_105a6e64. It calls
 *   cpucom_status_get_pkt_r with the value at param_1+8 and the
 *   temporary object as arguments. It then invokes virtual slot 2
 *   (cpucom_release_count_get_field) on the temporary object, cleans up the object, and
 *   returns the result of that virtual call.
 * @end */

uint32_t query_object_via_temp_buffer_104f33f6(int param_1)

{
  uint32_t uVar1;
  cls_105a6e64 cStack_10;
  
  cpucom_release_count_new((CpucomReleaseCount *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_r((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  uVar1 = cpucom_release_count_get_field((CpucomReleaseCount *)(uintptr_t)(&cStack_10));
  cpucom_release_count_delete((CpucomReleaseCount *)(uintptr_t)(&cStack_10), 2);
  return uVar1;
}

/* @k10d call_two_helpers_on_stack_object @ 0x104f343e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes it to two helper functions, then deletes it.
 * summary:
 *   Allocates a 16-byte stack object via cpucom_button_status_new. Calls cpucom_status_get_pkt_a
 *   with a value from param_1+8 and the stack object. Calls an unknown function at
 *   0x10460cf2 with the stack object and param_2. Finally destroys the stack object via
 *   cpucom_button_status_delete. The specific roles of the helpers are unknown.
 * @end */

void call_two_helpers_on_stack_object(int param_1,void *param_2)

{
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  cpucom_button_status_copy_out((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (void *)(uintptr_t)((int)(param_2)));
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return;
}

/* @k10d extract_eight_byte_record @ 0x104f3484
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Allocates a temporary object, populates it via a helper, and copies eight bytes of its
 *   state into a destination buffer.
 * summary:
 *   The function retrieves a pointer from cpucom_channel_mgr_get_instance and reads an
 *   offset at +0x24. It initializes a local object (cls_105a5d5c) and calls
 *   cpucom_batt_send_cmd with that offset and a pointer derived from param_1. If
 *   successful, it processes the object through eventflag_wai_flg and eventflag_clr_flg,
 *   then calls cpucom_batt_get_info. Finally, it extracts eight individual bytes
 *   from the object using a series of getter functions (cpucom_batt_get_active_level through
 *   cpucom_batt_get_body_load_ad) and writes them sequentially to param_2. The local
 *   object is deleted before returning.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void extract_eight_byte_record(int param_1,uint8_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t uVar3;
  int iVar4;
  cls_105a5d5c acStack_18 [3];
  uint32_t uStack_c;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  iVar4 = *(int *)(iVar1 + 0x24);
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_18));
  uStack_c = 0;
  iVar1 = cpucom_batt_send_cmd((CpucomBattChannel *)(uintptr_t)((int *)(iVar4)),(char *)(param_1 + 4),(int)(0),(uint8_t)(0));
  if (iVar1 != 0) {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), 8, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), uStack_c);
    cpucom_batt_get_info((CpucomBattChannel *)(uintptr_t)(iVar4),acStack_18);
    uVar2 = cpucom_batt_get_active_level((CpucomBattInfo *)(uintptr_t)(acStack_18));
    *param_2 = (char)uVar2;
    uVar2 = cpucom_batt_get_active_noload_ad((CpucomBattInfo *)(uintptr_t)(acStack_18));
    param_2[1] = (char)uVar2;
    uVar2 = cpucom_batt_get_active_load_ad((CpucomBattInfo *)(uintptr_t)(acStack_18));
    param_2[2] = (char)uVar2;
    uVar3 = cpucom_batt_get_kind((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[3] = uVar3;
    uVar2 = cpucom_batt_has_kind_flag((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[4] = (char)uVar2;
    uVar3 = cpucom_batt_get_body_level((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[5] = uVar3;
    uVar3 = cpucom_batt_get_body_noload_ad((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[6] = uVar3;
    uVar3 = cpucom_batt_get_body_load_ad((CpucomBattInfo *)(uintptr_t)((int *)acStack_18));
    param_2[7] = uVar3;
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_18),2);
  return;
}

/* @k10d query_object_state_flag_104f357a @ 0x104f357a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Retrieves an object pointer, sets a field to 3, and returns a boolean state from a
 *   helper.
 * summary:
 *   Calls nv_settings_subsystem_get_instance to get a base pointer, then calls nv_settings_mgr_get_module with
 *   the pointer at offset +4 and the constant 3. It then calls return_sram_address_10435ae4
 *   to get another pointer and passes it to debug_flag_reader_0x0c, returning the boolean
 *   result. The specific subsystem is not identifiable from the provided callees.
 * @end */

uint query_object_state_flag_104f357a(void)

{
  int iVar1;
  void *pvVar2;
  bool bVar3;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),3);
  pvVar2 = (void *)return_sram_address_10435ae4();
  bVar3 = debug_flag_reader_0x0c(pvVar2);
  return (uint)bVar3;
}

/* @k10d reset_and_query_state @ 0x104f35a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Resets a state object via a helper call and returns a status value from a query
 *   function.
 * summary:
 *   Calls nv_settings_subsystem_get_instance to obtain a pointer, then calls nv_settings_mgr_get_module with the
 *   second field of that structure and zero. Subsequently calls
 *   return_sram_address_0x8001e720 and returns the result of read_offset_0x14. The specific
 *   subsystem is not identifiable from the provided pseudocode and unknown callees.
 * @end */

uint32_t reset_and_query_state(void)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),0);
  uVar2 = read_offset_0x14(return_sram_address_0x8001e720());
  return uVar2;
}

/* @k10d cls_105c39a4_new @ 0x104f35d2
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105c39a4; returns param_1)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c39a4 (vtable 0x105c39a4, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105c39a4; returns param_1
 * @end */

uint32_t * cls_105c39a4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x40), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105c39a4/*ROM*/;
    param_1[1] = 0x105c39dc/*ROM*/;
    param_1[6] = 0x105c39f4/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    *(uint8_t *)(param_1 + 0xd) = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xe))));
  }
  return param_1;
}

/* @k10d cls_105c39a4_delete @ 0x104f3656
 * name: verified (structural evidence: stores vtable 0x105c39a4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c39a4 (vtable 0x105c39a4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c39a4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c39a4_delete(cls_105c39a4 *param_1,uint param_2)

{
  if (param_1 != (cls_105c39a4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c39a4/*ROM*/);
    param_1->field_0x4 = 0x105c39dc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105c39f4/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x38), 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x8,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_subfields_104f36ca @ 0x104f36ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Initializes two sub-structures within a 0x40-byte object by calling two helper
 *   functions with fixed parameters.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls wait_flg_obj on the field
 *   at offset 0x38 with a zero argument. It then calls rtos_task_alloc_and_create on the
 *   field at offset 8 with arguments 0xf, 0x1000, and 4. It returns 1. The specific roles
 *   of the callees are unknown, but the pattern suggests initialization or configuration of
 *   internal object state.
 * @end */

uint32_t init_object_subfields_104f36ca(cls_105c39a4 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x38), 0);
  rtos_task_alloc_and_create((RtosTask *)&param_1->field_0x8,0xf,0x1000,4);
  return 1;
}

/* @k10d call_helper_with_constant_args_104f36fa @ 0x104f36fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Calls a helper to obtain a pointer, then calls a second helper with that pointer and
 *   constants 0xc and 0.
 * summary:
 *   The function calls get_or_init_singleton_object_1051d40e to get a pointer, passes it
 *   along with the constants 0xc and 0 to update_camera_state_flags, and returns 1. The
 *   specific roles of the callees and the pointer are unknown.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_helper_with_constant_args_104f36fa(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0xc,0);
  return 1;
}

/* @k10d empty_stub_104f3716 @ 0x104f3716
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 257_sr_debug_interface (address-natural: after call_helper_with_constant_args_104f36fa 0x104f36fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104f3716(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d handle_event_0x200001 @ 0x104f3718
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Handles a specific event ID by setting a boolean flag and calling a helper on an object
 *   field.
 * summary:
 *   Checks if param_2 equals 0x200001. If so, it sets the boolean at offset 0x34 of the
 *   object pointed to by param_1 based on whether param_3 is zero, and then calls
 *   set_flg_obj on the pointer at offset 0x38. Returns 0 unconditionally.
 * @end */

uint32_t handle_event_0x200001(cls_105c39a4 *param_1,int param_2,int param_3)

{
  if (param_2 == 0x200001) {
    param_1->field_0x34 = param_3 == 0;
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x38), 0x1);
  }
  return 0;
}

/* @k10d process_event_0x600001 @ 0x104f3746
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104f375c) overlaps instruction at (ram,0x104f375a)
    */

void process_event_0x600001(cls_105c39a4 *param_1,int *param_2)

{
  char cVar1;
  short sVar5;
  uint32_t uVar2;
  int iVar3;
  void *pvVar4;
  int iVar6;
  int *piVar7;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_20[1];
    uint8_t pad_0_[18];
    short sStack_a;
  } frame_;
  piVar7 = (int *)frame_.auStack_20;
  if ((param_2 != (int *)0x0) && (param_2[2] == 0x600001)) {
    iVar6 = param_2[1];
    frame_.sStack_a = 0;
    sVar5 = call_kernel_with_zero_arg();
    __trap_get_entry_status_word((int)sVar5,&frame_.sStack_a);
    sVar5 = call_kernel_with_zero_arg();
    __trap_set_timer_channel_value((int)sVar5,0x10);
    uVar2 = get_sysparam_store_instance();
    iVar3 = get_sysparam_store_byte((uint8_t *)(uVar2),(uint32_t)(0x16));
    if (iVar3 != 0) {
      send_grid_data_in_blocks(param_1->field_0x30,*(uint32_t *)(iVar6 + 0x11c),iVar6 + 0x60);
    }
    pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar4,0xc,1);
    if (*(char *)(iVar6 + 0x3a) != '\0') {
      disp_chan_configure_sensor_window((uint32_t)(param_1->field_0x30), (int)(iVar6 + 0x60), (int)(iVar6 + 0x3c));
    }
    pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar4,0xc,2);
    if (*(char *)(iVar6 + 0x3b) != '\0') {
      iVar3 = param_1->field_0x2c;
      *piVar7 = iVar6 + 0xe4;
      forward_params_to_subroutine((int)(iVar3),(ushort *)(iVar6 + 0x120),(ushort *)(iVar6 + 0x3c),(int)(iVar6 + 0x80),(int)(*piVar7));
      *(uint16_t *)(iVar6 + 0x2170) = *(uint16_t *)(iVar6 + 0x128);
      *(uint16_t *)(iVar6 + 0x2172) = *(uint16_t *)(iVar6 + 0x12a);
      *(uint16_t *)(iVar6 + 0x2174) = *(uint16_t *)(iVar6 + 300);
      *(uint16_t *)(iVar6 + 0x2176) = *(uint16_t *)(iVar6 + 0x12e);
    }
    dispatch_ten_param_calls((int)(param_1->field_0x2c),(uint16_t *)(iVar6 + 0x2170));
    iVar3 = *(int *)*param_2;
    (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x600002,param_2[3]);
    pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar4,0xc,3);
    if (*(char *)(iVar6 + 0x39) != '\0') {
      update_state_dependent_params(param_1->field_0x28,iVar6 + 0x80,iVar6 + 0xe4,iVar6 + 0x120);
    }
    iVar3 = *(int *)*param_2;
    (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x600003,param_2[3]);
    sVar5 = call_kernel_with_zero_arg();
    __trap_set_timer_channel_value((int)sVar5,(int)frame_.sStack_a);
    pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar4,0xc,4);
    cVar1 = *(char *)(iVar6 + 0x38);
    while (cVar1 != '\0') {
      param_1->field_0x34 = false;
      build_and_send_struct((int)(param_1),(uint32_t *)(iVar6));
      cVar1 = param_1->field_0x34;
    }
    iVar3 = *(int *)*param_2;
    (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x600001,param_2[3]);
    pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar4,0xc,0);
  }
  return;
}

/* @k10d build_and_send_struct @ 0x104f396e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Copies a 0x40-byte structure from param_2 to the stack, sets specific fields, and
 *   passes it to a helper function.
 * summary:
 *   The function initializes a local stack buffer by copying 0x40 bytes from the pointer in
 *   param_2. It overwrites specific fields with constants (1, 0, 7) and then calls
 *   configure_sensor_readout_params_104f3de0 with a pointer to this stack buffer. It also
 *   calls eventflag_clr_flg and eventflag_wai_flg on a pointer derived from param_1,
 *   suggesting queue or object manipulation, and finally calls
 *   initialize_object_fields_104f4184.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) void build_and_send_struct(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    uint8_t uStack_4c;
    uint8_t uStack_4b;
    uint32_t uStack_48;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint32_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint8_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_58;
  uint32_t *puVar1;
  _cfg_58.uStack_4c = 1;
  _cfg_58.uStack_4b = 0;
  _cfg_58.uStack_2c = 0;
  _cfg_58.uStack_28 = 0;
  _cfg_58.uStack_24 = 0;
  _cfg_58.uStack_58 = *param_2;
  _cfg_58.uStack_54 = param_2[1];
  _cfg_58.uStack_50 = param_2[2];
  _cfg_58.uStack_48 = param_2[3];
  _cfg_58.uStack_42 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_58.uStack_40 = param_2[5];
  _cfg_58.uStack_3c = param_2[6];
  _cfg_58.uStack_38 = param_2[7];
  _cfg_58.uStack_34 = *(uint16_t *)(param_2 + 8);
  _cfg_58.uStack_32 = *(uint16_t *)((int)param_2 + 0x22);
  _cfg_58.uStack_30 = *(uint16_t *)(param_2 + 9);
  _cfg_58.uStack_44 = 7;
  _cfg_58.uStack_20 = *(uint8_t *)((int)param_2 + 0x26);
  _cfg_58.uStack_1e = *(uint16_t *)(param_2 + 10);
  _cfg_58.uStack_1c = *(uint16_t *)((int)param_2 + 0x2a);
  _cfg_58.uStack_18 = param_2[0xb];
  _cfg_58.uStack_14 = param_2[0xc];
  _cfg_58.uStack_10 = *(uint16_t *)(param_2 + 0xd);
  _cfg_58.uStack_e = *(uint16_t *)((int)param_2 + 0x36);
  puVar1 = (uint32_t *)(param_1 + 0x38);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_sensor_readout_ctrl_start_readout((PrimeSensorReadoutCtrl *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(uint32_t *)(&_cfg_58.uStack_58));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_58.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_sensor_readout_ctrl_stop_readout((PrimeSensorReadoutCtrl *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  return;
}

/* @k10d free_object_if_flag_set_104f3a8c @ 0x104f3a8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104f3a8c(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x14) = 0x105c3a14/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_104f3aae @ 0x104f3aae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104f3aae(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x24) = 0x105c3a24/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

