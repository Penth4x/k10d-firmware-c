#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "osd_blitter.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_camera_channel.h"
#include "cpucom_release_count.h"
#include "cpucom_status_channel.h"
#include "camera_model_info.h"
#include "event_ctx_subsys_mgr.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_at_pkt.h"

/* @k10d set_flag_on_event_10008 @ 0x1042e246
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * @end */

uint32_t set_flag_on_event_10008(int param_1,int param_2,int *param_3)

{
  if ((param_2 == 0x10008) && (*param_3 == 0)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 0x1);
  }
  return 0;
}

/* @k10d dispatch_mode_transition_request_1042e26c @ 0x1042e26c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Checks a state code and a flag byte to route a mode change request to a specific
 *   handler or return an error code.
 * summary:
 *   The function reads a flag byte from param_3 and queries a state via
 *   cpucom_status_ctx_get_field. If the state is 2 or 3, it branches based on the flag: 0
 *   triggers a check via settings_snap_get_word and a call to
 *   osd_blitter_configure_readout, while 1 updates fields in param_1, calls a virtual
 *   method on an object at param_1+0x10, and invokes twai_flg_obj. Other states or flags
 *   return specific error codes (0x81, 0x83, 0x84).
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_mode_transition_request_1042e26c(int param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x34))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    if (cVar1 == '\0') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      if (uVar5 < 0xe) {
        osd_blitter_configure_readout((void *)(uintptr_t)*(uint32_t *)(param_1 + 0xc),uVar5 & 0xffff,0);
        uVar4 = 0;
      }
      else {
        uVar4 = 0x83;
      }
    }
    else if (cVar1 == '\x01') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1);
      *(uint32_t *)(param_1 + 0x14) = 1;
      *(uint32_t *)(param_1 + 0x18) = 3;
      iVar3 = **(int **)(param_1 + 0x10);
      (((vtbl_entry*)(iVar3))[14].fn)
                ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[14].adj,param_1 + 8,0,
                 (uint32_t *)(param_1 + 0x14));
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      uVar4 = 0;
    }
    else {
      uVar4 = 0x81;
    }
  }
  else {
    uVar4 = 0x84;
  }
  return uVar4;
}

/* @k10d cls_1059ed0c_new @ 0x1042e352
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1059ed0c; returns param_1)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ed0c (vtable 0x1059ed0c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1059ed0c; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042e36c) overlaps instruction at (ram,0x1042e36a)
    */

uint32_t * cls_1059ed0c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0xff,0x13);
    *param_1 = 0x1059ed0c/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
  }
  return param_1;
}

/* @k10d cls_1059ed0c_delete @ 0x1042e398
 * name: verified (structural evidence: stores vtable 0x1059ed0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ed0c (vtable 0x1059ed0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ed0c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ed0c_delete(cls_1059ed0c *param_1, uint param_2)

{
  if (param_1 != (cls_1059ed0c *)0x0) {
    param_1->field_0x0 = 0x1059ed0c/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_three_fields_from_struct @ 0x1042e3ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * @end */

uint32_t copy_three_fields_from_struct(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 0x28);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d return_1_stub_1042e3fc @ 0x1042e3fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 110_io_control_driver (address-natural: after copy_three_fields_from_struct 0x1042e3ce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1042e3fc(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042e400 @ 0x1042e400
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 110_io_control_driver (address-natural: after return_1_stub_1042e3fc 0x1042e3fc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042e400(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_command_by_type_1042e402 @ 0x1042e402
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * @end */

uint32_t dispatch_command_by_type_1042e402(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  int *piVar6;
  uint32_t uVar7;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int aiStack_14[2];
    uint8_t pad_0_[2];
    ushort uStack_a;
  } frame_;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    switch(uVar1) {
    case 0:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      iVar3 = cpucom_cam_cmd_0x8a((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0xc)), (char)uVar7,(char)uVar4);
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 1:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      piVar6 = *(int **)(param_1 + 0xc);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x8b((CpucomCameraChannel *)(uintptr_t)(piVar6), uVar5 & 0xff);
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 2:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      piVar6 = *(int **)(param_1 + 0xc);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x8c((CpucomCameraChannel *)(uintptr_t)(piVar6), uVar5 & 0xff);
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 3:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      piVar6 = *(int **)(param_1 + 0xc);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x8d((CpucomCameraChannel *)(uintptr_t)(piVar6), (uint)(iVar3 != 0));
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 4:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      frame_.uStack_a = 0;
      uVar7 = *(uint32_t *)(param_1 + 0xc);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0xcb((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (int)(iVar3 != 0),(ushort *)(&frame_.uStack_a));
      uVar7 = 0;
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.uStack_a, 0);
      break;
    case 5:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      cpucom_release_count_new((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)frame_.aiStack_14));
      cpucom_status_get_pkt_r((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),frame_.aiStack_14);
      uVar7 = cpucom_release_count_get_value((CpucomReleaseCount *)(uintptr_t)(frame_.aiStack_14));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, 0);
      cpucom_release_count_delete((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)frame_.aiStack_14), 2);
      uVar7 = 0;
      break;
    default:
      uVar7 = 0x81;
    }
  }
  else {
    uVar7 = 0x84;
  }
  return uVar7;
}

/* @k10d cls_1059ed94_new @ 0x1042e612
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x1059ed94; returns param_1)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ed94 (vtable 0x1059ed94, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x1059ed94; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042e62c) overlaps instruction at (ram,0x1042e62a)
    */

uint32_t * cls_1059ed94_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,4,5);
    *param_1 = 0x1059ed94/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return param_1;
}

/* @k10d cls_1059ed94_delete @ 0x1042e654
 * name: verified (structural evidence: stores vtable 0x1059ed94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ed94 (vtable 0x1059ed94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ed94 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ed94_delete(cls_1059ed94 *param_1, uint param_2)

{
  if (param_1 != (cls_1059ed94 *)0x0) {
    param_1->field_0x0 = 0x1059ed94/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_word_from_global_1042e68a @ 0x1042e68a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Copies a 32-bit value from offset 8 of a global object into offset 0xc of the caller-
 *   provided structure.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer to a global or static
 *   object. Reads the 32-bit word at offset 8 of that object and writes it to offset 0xc of
 *   the structure pointed to by param_1. Returns 1 unconditionally. The specific subsystem
 *   or meaning of the copied value is not determinable from the pseudocode alone.
 * @end */

uint32_t copy_word_from_global_1042e68a(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 8);
  return 1;
}

/* @k10d return_1_stub_1042e6a8 @ 0x1042e6a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 110_io_control_driver (address-natural: after copy_word_from_global_1042e68a 0x1042e68a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1042e6a8(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042e6ac @ 0x1042e6ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 110_io_control_driver (address-natural: after return_1_stub_1042e6a8 0x1042e6a8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042e6ac(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_mode_and_dispatch_1042e6ae @ 0x1042e6ae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Queries a state value from an object field and conditionally calls a handler or returns
 *   a default code.
 * summary:
 *   The function reads a pointer from offset 0xc of the object in param_1 and passes it to
 *   cpucom_status_ctx_get_field with argument 1. If the returned integer is 2 or 3, it
 *   calls invoke_virtual_slot_3_1042e726 with the original parameters; otherwise, it
 *   returns the constant 0x84. The specific subsystem is not identifiable from the
 *   available information.
 * @end */

uint32_t check_mode_and_dispatch_1042e6ae(int param_1,uint32_t param_2,uint32_t param_3)

{
  bool bVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0xc))), 1);
  bVar1 = false;
  if ((iVar2 == 2) || (iVar2 == 3)) {
    bVar1 = true;
  }
  if (bVar1) {
    uVar3 = invoke_virtual_slot_3_1042e726(param_1,param_2,param_3);
  }
  else {
    uVar3 = 0x84;
  }
  return uVar3;
}

/* @k10d check_state_and_dispatch_1042e6ea @ 0x1042e6ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Queries a state value from an object field and conditionally calls a handler or returns
 *   a default code.
 * summary:
 *   The function reads a 4-byte value at offset 0xc of the object pointed to by param_1 and
 *   passes it to cpucom_status_ctx_get_field with a constant argument of 1. If the returned
 *   integer is 2 or 3, it calls invoke_virtual_slot_3_1042e726 with the original
 *   parameters; otherwise, it returns the constant 0x84. The specific subsystem is not
 *   identifiable from the available information.
 * @end */

uint32_t check_state_and_dispatch_1042e6ea(int param_1,uint32_t param_2,uint32_t param_3)

{
  bool bVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0xc))), (int)(1));
  bVar1 = false;
  if ((iVar2 == 2) || (iVar2 == 3)) {
    bVar1 = true;
  }
  if (bVar1) {
    uVar3 = invoke_virtual_slot_3_1042e726(param_1,param_2,param_3);
  }
  else {
    uVar3 = 0x84;
  }
  return uVar3;
}

/* @k10d invoke_virtual_slot_3_1042e726 @ 0x1042e726
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 3 of the object stored at offset 8 of param_1, returning 0x81 if the
 *   pointer is null.
 * summary:
 *   The function dereferences param_1 + 8 to obtain an object pointer. If the pointer is
 *   null, it returns the constant 0x81. Otherwise, it performs a Cfront-style virtual call
 *   to slot 3 (offset 0x1c) of the object's vtable, passing the this-adjusted object
 *   pointer as the first argument. The return value of the virtual call is returned to the
 *   caller.
 * @end */

uint32_t invoke_virtual_slot_3_1042e726(int param_1, uint32_t param_x1, uint32_t param_x2)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 == (int *)0x0) {
    uVar2 = 0x81;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,param_x1,param_x2);
  }
  return uVar2;
}

/* @k10d cls_1059eec4_new @ 0x1042e74c
 * name: verified (structural evidence: heap_alloc(0x7c) when NULL; stores vtable 0x1059eec4; returns param_1)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059eec4 (vtable 0x1059eec4, 0x7c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x7c) when NULL; stores vtable 0x1059eec4; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1042e766) overlaps instruction at (ram,0x1042e764)
    */

uint32_t * cls_1059eec4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x7c), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,0,1);
    *param_1 = 0x1059eec4/*ROM*/;
    init_64_byte_struct(param_1 + 2);
    camera_model_info_new((int)(param_1 + 0x12));
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
    param_1[0x18] = 0;
    param_1[0x19] = 0;
    param_1[0x1a] = 0;
    param_1[0x1b] = 0;
    param_1[0x1c] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x1d)));
  }
  return param_1;
}

/* @k10d cls_1059eec4_delete @ 0x1042e7d2
 * name: verified (structural evidence: stores vtable 0x1059eec4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059eec4 (vtable 0x1059eec4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059eec4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059eec4_delete(cls_1059eec4 *param_1, uint param_2)

{
  if (param_1 != (cls_1059eec4 *)0x0) {
    param_1->field_0x0 = 0x1059eec4/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x74)), 2);
    camera_model_info_delete(((char *)param_1 + 0x48),2);
    free_heap_if_flagged_1042f144(((char *)param_1 + 0x8),2);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_state_from_source @ 0x1042e832
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Copies six 32-bit fields from a source structure into param_1 and zeroes a trailing
 *   field.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a source pointer, then copies
 *   words at offsets 0x1c, 0x20, 8, 0x24, and 0x10 into param_1 at offsets 0x60, 0x64,
 *   0x68, 0x6c, and 0x70 respectively. Calls wait_flg_obj to zero the 4 bytes at
 *   param_1+0x74. Returns 1. The specific subsystem role is not determinable from the
 *   pseudocode alone.
 * @end */

uint32_t copy_state_from_source(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x60) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 100) = *(uint32_t *)(iVar1 + 0x20);
  *(uint32_t *)(param_1 + 0x68) = *(uint32_t *)(iVar1 + 8);
  *(uint32_t *)(param_1 + 0x6c) = *(uint32_t *)(iVar1 + 0x24);
  *(uint32_t *)(param_1 + 0x70) = *(uint32_t *)(iVar1 + 0x10);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(param_1 + 0x74)), 0);
  return 1;
}

/* @k10d return_1_stub_1042e87e @ 0x1042e87e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 110_io_control_driver (address-natural: after copy_state_from_source 0x1042e832)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1042e87e(uint32_t param_x0, uint32_t param_x1)

{
  return 1;
}

/* @k10d empty_stub_1042e882 @ 0x1042e882
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 110_io_control_driver (address-natural: after return_1_stub_1042e87e 0x1042e87e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042e882(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_mode_transition_request_1042e884 @ 0x1042e884
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_mode_transition_request_1042e884(uint32_t *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  ushort uVar10;
  uint uVar5;
  uint32_t *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint32_t uVar11;
  /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    cls_105a6f84 aiStack_1c;
    uint8_t auStack_10[8];
  } frame_;
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (((!bVar2) && (cVar1 != '\0')) && (cVar1 != '\x01')) {
    return 0x84;
  }
  switch(cVar1) {
  case '\0':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
    iVar7 = *(int *)(iVar3 + 4);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    puVar6 = param_1 + 0x1d;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
    iVar3 = mode_ctrl_execute_action(iVar7,(int)puVar6,1,iVar3 != 0);
    if (iVar3 == 0) {
      return 0x82;
    }
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar6), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    return 0;
  case '\x01':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
    puVar6 = (uint32_t *)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    build_status_word_from_flags((int)param_1,puVar6);
    break;
  case '\x02':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    copy_twelve_words((int)(param_1 + 2),iVar3);
    break;
  case '\x03':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 1) {
      invert_twelve_words_in_place((int)(param_1 + 2));
    }
    else if (iVar3 == 2) {
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      mask_fourteen_words_with_mask((int)(param_1 + 2),uVar4);
    }
    else if (iVar3 == 3) {
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      set_bits_in_four_structs((int)(param_1 + 2),uVar4);
    }
    else if (iVar3 == 4) {
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      add_scalar_to_four_ints((int)(param_1 + 2),iVar3);
    }
    else if (iVar3 == 5) {
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      subtract_scalar_from_four_ints((int)(param_1 + 2),iVar3);
    }
    iVar3 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    copy_48_bytes((int)(param_1 + 2),iVar3);
    break;
  case '\x04':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    puVar6 = param_1 + 0x12;
    uVar11 = camera_model_info_get_hw_rev((uint32_t)(puVar6));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    uVar4 = camera_model_info_get_rom_field_20((uint32_t)(puVar6));
    uVar5 = camera_model_info_get_model_id((uint32_t)(puVar6));
    uVar5 = uVar5 & 0xffff;
    iVar3 = 1;
    goto LAB_1042ead0;
  case '\x05':
    return 0x81;
  case '\x06':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    uVar10 = camera_model_info_get_fw_major();
    uVar5 = camera_model_info_get_fw_minor((uint32_t)(param_1 + 0x12));
    iVar3 = 0;
    uVar4 = (uint)uVar10;
LAB_1042ead0:
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar4 << 0x10 | uVar5, iVar3);
    break;
  case '\a':
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(&frame_.aiStack_1c));
    cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(param_1[0x18]),&frame_.aiStack_1c);
    uVar11 = cpucom_pkt_n_get_u32_0((CpucomPktN *)(uintptr_t)(&frame_.aiStack_1c));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar11, 0);
    cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(&frame_.aiStack_1c), 2);
    return 0;
  case '\b':
    puVar6 = (uint32_t *)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    iVar3 = serialize_object_fields_to_buffer((int)param_1,puVar6);
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), iVar3);
    break;
  case '\t':
    iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(2));
    iVar7 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(0xd));
    iVar8 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(0x15));
    cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1[0x1a])), (int)(0xb));
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)frame_.auStack_10));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(param_1[0x18]),frame_.auStack_10);
    iVar9 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)frame_.auStack_10), 0);
    if (((((iVar9 == 7) || (iVar9 == 8)) || ((iVar9 == 9 || ((iVar9 == 10 || (iVar9 == 0xb)))))) ||
        (iVar9 == 0xc)) || (((iVar3 == 1 || (iVar7 == 1)) || (iVar8 == 1)))) {
      uVar11 = 0x82;
    }
    else {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = (int)(uintptr_t)event_ctx_subsys_mgr_get_instance();
      iVar7 = *(int *)(iVar3 + 4);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      if (iVar3 == 1) {
        iVar3 = 4;
      }
      else if (iVar3 == 2) {
        iVar3 = 2;
      }
      else if (iVar3 == 3) {
        iVar3 = 1;
      }
      else {
        if (iVar3 != 4) {
          uVar11 = 0x83;
          goto LAB_1042eca0;
        }
        iVar3 = 0;
      }
      puVar6 = param_1 + 0x1d;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 2);
      iVar3 = dispatch_mode_transition_10430fa2(iVar7,(int)puVar6,2,iVar3);
      if (iVar3 == 0) {
        uVar11 = 0x82;
      }
      else {
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar6), 2, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
        uVar11 = 0;
      }
    }
LAB_1042eca0:
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)frame_.auStack_10), 2);
    return uVar11;
  default:
    return 0x81;
  }
  return 0;
}
