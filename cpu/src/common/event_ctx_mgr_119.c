#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_a.h"
#include "event_ctx_mgr_119.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "camera_settings_mgr.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_disp_channel.h"
#include "cpucom_status_ctx.h"
#include "shooting_mode_ctx_ops.h"

/* @k10d FUN_10433c70 @ 0x10433c70
 * unit: 119_event_context_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

uint32_t FUN_10433c70(void)

{
  return 1;
}

/* @k10d alloc_and_zero_small_struct_10433120 @ 0x10433120
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * @end */

void alloc_and_zero_small_struct_10433120(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d cls_1059f170_destructor @ 0x104330e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   C++ deleting destructor for cls_1059f170: stores the vtable pointer and frees the
 *   object if the flag bit is set.
 * summary:
 *   This is virtual slot 1 of class cls_1059f170, matching the Cfront deleting-destructor
 *   idiom. It writes the vtable address 0x1059f170 into the object header at offset 0x10,
 *   then calls heap_free on the object when param_2 bit 0 is set. The heap_free callee is
 *   the operator delete used by C++ deleting destructors, confirming the role.
 * @end */

void cls_1059f170_destructor(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(void **)((int)param_1 + 0x10) = &DAT_1059f170/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_1059f170_new @ 0x104330b2
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1059f170; returns param_1)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f170 (vtable 0x1059f170, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1059f170; returns param_1
 * @end */

void cls_1059f170_new(cls_1059f170 *param_1)

{
  if ((param_1 != (cls_1059f170 *)0x0) ||
     (param_1 = (cls_1059f170 *)heap_alloc((void *)0x14), param_1 != (cls_1059f170 *)0x0)) {
    param_1->field_0x10 = (uint32_t)&DAT_1059f170/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
  }
  return;
}

/* @k10d cls_1059f3b4_delete @ 0x10433a60
 * name: verified (structural evidence: stores vtable 0x1059f3b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f3b4 (vtable 0x1059f3b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f3b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f3b4_delete(cls_1059f3b4 *param_1, uint param_2)

{
  if (param_1 != (cls_1059f3b4 *)0x0) {
    param_1->field_0x0 = 0x1059f3b4/*ROM*/;
    param_1->field_0x4 = 0x1059f3f4/*ROM*/;
    param_1->field_0x8 = 0x1059f40c/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(((char *)param_1 + 0x48)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x38)), 2);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059f3b4_new @ 0x1043396a
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x1059f3b4; returns param_1)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f3b4 (vtable 0x1059f3b4, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x1059f3b4; returns param_1
 * @end */

uint32_t * cls_1059f3b4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)100), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(param_1 + 2)));
    *param_1 = 0x1059f3b4/*ROM*/;
    param_1[1] = 0x1059f3f4/*ROM*/;
    param_1[2] = 0x1059f40c/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    *(uint8_t *)(param_1 + 5) = 0;
    *(uint8_t *)((int)param_1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + 0x16) = 0;
    *(uint8_t *)((int)param_1 + 0x17) = 0;
    *(uint8_t *)(param_1 + 6) = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0xe)));
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(param_1 + 0x12)));
    *(uint8_t *)(param_1 + 0x14) = 0xff;
    param_1[0x17] = 0;
    param_1[0x18] = 0;
    *(uint8_t *)((int)param_1 + 0x51) = 0;
    *(uint8_t *)((int)param_1 + 0x52) = 0;
    *(uint8_t *)((int)param_1 + 0x53) = 0;
    *(uint8_t *)(param_1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + 0x55) = 0;
    *(uint8_t *)((int)param_1 + 0x56) = 0;
    *(uint8_t *)((int)param_1 + 0x57) = 0;
    *(uint8_t *)(param_1 + 0x16) = 0;
    *(uint8_t *)((int)param_1 + 0x59) = 0;
    *(uint8_t *)((int)param_1 + 0x5a) = 0;
  }
  return param_1;
}

/* @k10d copy_four_words_and_byte @ 0x10433108
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * @end */

void copy_four_words_and_byte(uint32_t *param_1,uint32_t *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  *(uint8_t *)(param_1 + 3) = *(uint8_t *)(param_2 + 3);
  return;
}

/* @k10d copy_sr_debug_flags_to_struct @ 0x10433c78
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads five boolean flags from an object and stores them into consecutive bytes of the
 *   caller's structure.
 * summary:
 *   The function retrieves a pointer via return_sram_address_10435ae4 and calls five
 *   accessor functions (debug_flag_reader_0x08, debug_flag_reader_0x0c,
 *   check_magic_at_offset_0xc, check_magic_at_offset_0x10, debug_flag_writer_0x18) to get
 *   boolean values. It writes these values to offsets 0x14 through 0x18 of the structure
 *   pointed to by param_1. It also calls nv_settings_subsystem_get_instance and nv_settings_mgr_get_module with a
 *   constant argument of 3, likely for logging or state management, but the specific
 *   subsystem (e.g., AE, AF) is not identifiable from the provided callees.
 * @end */

void copy_sr_debug_flags_to_struct(void *dest_struct)

{
  uint32_t sr_driver;
  void *sram_obj;
  bool flag_val;
  uint8_t *dest;

  sr_driver = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(NvSettingsMgr **)(sr_driver + 4), 3);
  sram_obj = (void *)return_sram_address_10435ae4();
  dest = (uint8_t *)dest_struct;
  flag_val = debug_flag_reader_0x08(sram_obj);
  dest[0x14] = flag_val;
  flag_val = debug_flag_reader_0x0c(sram_obj);
  dest[0x15] = flag_val;
  flag_val = check_magic_at_offset_0xc(sram_obj);
  dest[0x16] = flag_val;
  flag_val = check_magic_at_offset_0x10(sram_obj);
  dest[0x17] = flag_val;
  flag_val = debug_flag_writer_0x18(sram_obj);
  dest[0x18] = flag_val;
  return;
}

/* @k10d empty_stub_10433bae @ 0x10433bae
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 119_event_context_manager (address-natural: after set_two_flags_on_object_field 0x10433b80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10433bae(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d free_heap_if_flag_set_10433146 @ 0x10433146
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10433146(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_1043315e @ 0x1043315e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1043315e(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059f274/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_object_from_global_states @ 0x10433ae2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Populates a 0x64-byte object structure by copying fields from three global state
 *   pointers and initializing two sub-structures.
 * summary:
 *   The function retrieves pointers from three global accessor functions
 *   (cpucom_channel_mgr_get_instance, camera_settings_mgr_get_instance,
 *   cpucom_cam_ctrl_mgr_instance) and copies specific 32-bit fields into the
 *   object at param_1. It also calls find_free_slot_in_array with a pointer field and an
 *   offset, and initializes sub-objects at offsets 0x38 and 0x48 using wait_flg_obj and
 *   forward_three_args_to_helper_10459d64. The return value is passed through from
 *   find_free_slot_in_array.
 * @end */

uint32_t init_object_from_global_states(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  void *pvVar3;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)((int)param_1 + 0x1c) = *(uint32_t *)(iVar1 + 8);
  *(uint32_t *)((int)param_1 + 0x20) = *(uint32_t *)(iVar1 + 0x10);
  *(uint32_t *)((int)param_1 + 0x24) = *(uint32_t *)(iVar1 + 0x20);
  pvVar3 = *(void **)(iVar1 + 0x18);
  *(void **)((int)param_1 + 0x2c) = pvVar3;
  *(uint32_t *)((int)param_1 + 0x30) = *(uint32_t *)(iVar1 + 0x1c);
  uVar2 = cpucom_disp_alloc_listener_slot(pvVar3,0,(int)param_1 + 8);
  iVar1 = camera_settings_mgr_get_instance();
  *(uint32_t *)((int)param_1 + 0xc) = *(uint32_t *)(iVar1 + 4);
  *(uint32_t *)((int)param_1 + 0x10) = *(uint32_t *)(iVar1 + 0x24);
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  *(uint32_t *)((int)param_1 + 0x28) = *(uint32_t *)(iVar1 + 4);
  *(uint32_t *)((int)param_1 + 0x34) = *(uint32_t *)(iVar1 + 8);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)((int)param_1 + 0x38)), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)((int)param_1 + 0x48)), 1, 0x1f);
  return uVar2;
}

/* @k10d return_1_stub_10433c74 @ 0x10433c74
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 119_event_context_manager (address-natural: after FUN_10433c70 0x10433c70)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10433c74(void)

{
  return 1;
}

/* @k10d set_two_flags_on_object_field @ 0x10433b80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 119_event_context_manager (unit names are model-proposed)
 * @end */

uint32_t set_two_flags_on_object_field(void *param_1)

{
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)((int)param_1 + 0x1c))), (int)(0xe),(uint)(1));
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)((int)param_1 + 0x1c))), (int)(2),(uint)(1));
  return 1;
}

/* @k10d startup_completion_to_flag @ 0x10433bb0
 * name: verified (structural evidence: decomp + emulator trace of startup)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Maps CPUCOM completion codes to bits of the startup flag word at obj+0x38: 010b0001->4,
 *   01040001->8, 010a0001->0x20, 0114000x->0x40.
 * summary:
 *   VERIFIED: decomp + emulator trace of startup
 * @end */

uint32_t startup_completion_to_flag(int param_1,int param_2)

{
  /* B-15 merged-case fix (d328): the decompiler folded all codes into one set_flg_obj(...,0x40).
   * Recovered per-code bit from the original disasm (0x10433bb0), matching this unit's header map. */
  uint32_t pat;
  if (param_2 == 0x1040001) {
    pat = 0x8;
  }
  else if (param_2 == 0x10a0001) {
    pat = 0x20;
  }
  else if (param_2 == 0x10b0001) {
    pat = 0x4;
  }
  else if ((param_2 == 0x1140001) || (param_2 == 0x1140002) || (param_2 == 0x1140003) ||
           (param_2 == 0x1140004) || (param_2 == 0x1140005) || (param_2 == 0x1140006) ||
           (param_2 == 0x1140007) || (param_2 == 0x1140008)) {
    pat = 0x40;
  }
  else {
    return 0;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x38)), pat);
  return 0;
}
