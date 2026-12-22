#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "mode_state_ctrl_107.h"
#include "serial_ch_b94_driver.h"
#include "svc_screen_base.h"
#include "irq_dispatcher.h"
#include "service_registry.h"
#include "ura1_menu_screen.h"
#include "ura3_menu_screen.h"
#include "lens_rom_editor.h"
#include "ura4_menu.h"
#include "img_color_lut_loader.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cmd03_param.h"
#include "cpucom_cam_ctrl.h"
#include "cpucom_status_ctx.h"
#include "cpucom_channel_mgr.h"
#include "mode_event_ops.h"

/* @k10d FUN_1051db2e @ 0x1051db2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 228 bytes)
 * unit: 277_ae_settings_manager (address-natural: after initialize_settings_block 0x1051da0c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_1051db2e(int param_1,int param_2,int param_3)

{
  if (param_3 == 0) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
    if ((0x1a7 < param_2) && (param_2 < 0x228)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
    if ((0x227 < param_2) && (param_2 < 0x2a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
  }
  else if (param_3 == 1) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0x54);
    }
    if ((0x1a7 < param_2) && (param_2 < 0x228)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
  }
  else if (param_3 == 2) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + 0x2c);
    }
    if ((0x227 < param_2) && (param_2 < 0x2a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
  }
  return 0;
}

/* @k10d branch_on_param_two_and_call_helpers @ 0x1051d3bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects between two pairs of function calls based on param_2 and sets a global flag.
 * summary:
 *   If param_2 is zero, it calls functions at 0x10440eb0 and 0x104411bc with the value at
 *   param_1+8, then sets DAT_0000044b to 0x1f. Otherwise, it calls 0x10440ec0 with no
 *   arguments and 0x104411cc with the value at param_1+8, then sets DAT_0000044b to 0x1c.
 *   The specific roles of the called functions and the global variable are unknown.
 * @end */

void branch_on_param_two_and_call_helpers(int param_1,int param_2)

{
  if (param_2 == 0) {
    serial_ch_b94_driver_rx_disable((SerialChB94Driver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 8)));
    serial_ch_b94_driver_ssr_clear_bit1((SerialChB94Driver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 8)));
    DAT_0000044b = 0x1f;
  }
  else {
    serial_ch_b94_driver_rx_enable((SerialChB94Driver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 8)));
    serial_ch_b94_driver_ssr_set_bit1((SerialChB94Driver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 8)));
    DAT_0000044b = 0x1c;
  }
  return;
}

/* @k10d call_subroutine_with_offset_field_1051d2c8 @ 0x1051d2c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte value at param_1+4 and passes it as the sole argument to
 *   branch_on_param_two_and_call_helpers.
 * summary:
 *   The function dereferences the second word of the object pointed to by param_1 and
 *   forwards it to the callee branch_on_param_two_and_call_helpers. No other operations,
 *   flags, or globals are touched. The role of the callee is unknown, so the subsystem
 *   cannot be determined.
 * @end */

void call_subroutine_with_offset_field_1051d2c8(int param_1, uint32_t param_2)
{
  branch_on_param_two_and_call_helpers(*(uint32_t *)(param_1 + 4), (uint32_t)param_2);
  return;
}

/* @k10d call_two_init_helpers_1051f242 @ 0x1051f242
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with the same object pointer as argument.
 * summary:
 *   This function takes a single pointer argument and passes it sequentially to
 *   svc_screen_clear_osd and svc_screen_disable_display. It is
 *   virtual method slot 4 of class cls_105d6e14. No other operations, memory accesses, or
 *   side effects are visible in the pseudocode.
 * @end */

void call_two_init_helpers_1051f242(cls_105d6e14 *param_1)

{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)param_1));
  return;
}

/* @k10d cls_105d6d68_delete @ 0x1051d346
 * name: verified (structural evidence: stores vtable 0x105d6d68 to *this; heap_free(this) under (param_2 & 1))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6d68 (vtable 0x105d6d68): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6d68 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6d68_delete(cls_105d6d68 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6d68 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105d6d68/*ROM*/;
    irq_source_slot_delete((IrqSourceSlot *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6d68_new @ 0x1051d2da
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d6d68; returns param_1)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6d68 (vtable 0x105d6d68, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d6d68; returns param_1
 * @end */

cls_1059e408 * cls_105d6d68_new(cls_105d6d68 *param_1)

{
  void *pvVar1;
  void *puVar2;
  
  if ((param_1 != (cls_105d6d68 *)0x0) ||
     (param_1 = (cls_105d6d68 *)heap_alloc((void *)0x10), (cls_1059e408 *)param_1 != (cls_1059e408 *)0x0)) {
    irq_source_slot_new((IrqSourceSlot *)param_1);
    ((cls_1059e408 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105d6d68/*ROM*/);
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
    param_1->field_0xc = (uintptr_t)((void *)0x0);
    pvVar1 = (void *)service_registry_get_instance();
    puVar2 = (void *)service_registry_lookup(pvVar1,0xb2);
    param_1->field_0x8 = (uintptr_t)(puVar2);
    (((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[3].fn)
              ((char*)puVar2 + ((vtbl_entry*)(*(int *)((char*)puVar2 + 8)))[3].adj + 8,param_1,0xb);
  }
  return (cls_1059e408 *)param_1;
}

/* @k10d cls_105d6e14_delete @ 0x1051f0e4
 * name: verified (structural evidence: stores vtable 0x105d6e14 to *this; heap_free(this) under (param_2 & 1))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6e14 (vtable 0x105d6e14): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6e14 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6e14_delete(cls_105d6e14 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6e14 *)0x0) {
    *(uint32_t *)&param_1->field_0x48 = (uint32_t)&DAT_105d6e14/*ROM*/;
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6e14_new @ 0x1051f09e
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105d6e14; returns param_1)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6e14 (vtable 0x105d6e14, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105d6e14; returns param_1
 * @end */

int cls_105d6e14_new(cls_105d6e14 *param_1)

{
  if ((param_1 != (cls_105d6e14 *)0x0) ||
     (param_1 = (cls_105d6e14 *)heap_alloc((void *)0x54), param_1 != (cls_105d6e14 *)0x0)) {
    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)param_1));
    param_1->field_0x48 = (uint32_t)&DAT_105d6e14/*ROM*/;
    param_1->field_0x4c = 0;
    param_1->field_0x50 = 0;
    param_1->field_0x44 = 2;
  }
  return (int)param_1;
}

/* @k10d dispatch_state_transition_1051f14e @ 0x1051f14e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

int dispatch_state_transition_1051f14e(cls_105d6e14 *param_1,int param_2,int *param_3, uint32_t param_4)
{
  int iVar1;
  int iVar2;
  
  if (param_2 != 2) {
    if (param_2 != 1) {
      return (int)param_1;
    }
    return 0;
  }
  iVar2 = param_1->field_0x44;
  iVar1 = svc_screen_key_repeat_14((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
  if (iVar1 == 0) {
    iVar1 = svc_screen_key_repeat_13((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
    if (iVar1 == 0) {
      iVar1 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x15);
      if (iVar1 == 0) {
        iVar1 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x17)
        ;
        if (iVar1 == 0) {
          return (int)param_1;
        }
        return 0;
      }
      if (iVar2 == 4) {
        iVar1 = lens_rom_editor_get_instance();
        return iVar1;
      }
      ura4_menu_set_exec_armed((Ura4MenuScreen *)(void *)param_1);
    }
    else {
      if (6 < iVar2) {
        iVar1 = (int)(uintptr_t)ura1_menu_get_instance();
        *(uint32_t *)(iVar1 + 0x44) = 2;
        return iVar1;
      }
      param_1->field_0x44 = iVar2 + 1;
    }
  }
  else {
    if (iVar2 < 3) {
      iVar1 = (int)(uintptr_t)ura3_menu_get_instance();
      *(uint32_t *)(iVar1 + 0x44) = 6;
      return iVar1;
    }
    param_1->field_0x44 = iVar2 + -1;
  }
  iVar1 = (uint32_t)(ura4_menu_render_and_exec((Ura4MenuScreen *)(void *)(param_1),(uint32_t)param_2,(uint32_t)param_3,(void *)(uint32_t)param_4));
  return iVar1;
}

/* @k10d dispatch_virtual_event_on_child @ 0x1051d37c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_virtual_event_on_child(cls_105d6d68 *param_1,int param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  
  if ((param_2 == 0xb) && (piVar2 = (int *)param_1->field_0xc, piVar2 != (int *)0x0)) {
    iVar4 = *piVar2;
    sVar1 = *(short *)(iVar4 + 0x18);
    uVar3 = serial_ch_b94_driver_read_data((const SerialChB94Driver *)(const void *)(uintptr_t)(param_1->field_0x8));
    (((vtbl_entry*)(iVar4))[3].fn)((void *)((int)sVar1 + (int)piVar2),0x118001,uVar3);
  }
  return 0;
}

/* @k10d empty_stub_1051d6a8 @ 0x1051d6a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 277_ae_settings_manager (address-natural: after read_bounded_array_element_1051d696 0x1051d696)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051d6a8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d get_or_create_singleton_1051f11c @ 0x1051f11c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_create_singleton_1051f11c(void)

{
  if (_DAT_8005a22c/*SDRAM*/ == 0) {
    _DAT_8005a22c/*SDRAM*/ = 1;
    cls_105d6e14_new((cls_105d6e14 *)0x8005a1d8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800133d0/*SDRAM*/);
  }
  return 0x8005a1d8/*SDRAM*/;
}

/* @k10d get_or_init_singleton_object_1051d40e @ 0x1051d40e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */

/* Lazy-init singleton: if the flag word at 0x8005a1d4 is still zero,
   set it to 1, construct the AE-settings object at 0x8005a164, and
   link the list node at 0x800133bc into the global list.
   Always returns the object pointer 0x8005a164. */
void * get_or_init_singleton_object_1051d40e(void)

{
  if (_DAT_8005a1d4 == 0) {
    _DAT_8005a1d4 = 1;
    ae_state_block_new((AeStateBlock *)0x8005a164);
    prepend_to_singly_linked_list((void *)0x800133bc);
  }
  return (void *)0x8005a164;
}

/* @k10d initialize_object_with_four_helpers_1051f21a @ 0x1051f21a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on the object pointer and returns the pointer.
 * summary:
 *   The function takes a single object pointer (param_1) and sequentially calls four
 *   callees: svc_screen_reset_repeat, svc_screen_enable_display,
 *   clear_flag_at_offset_0x50_1051f602, and dispatch_mode_transition_sequence, passing the
 *   pointer to each. It then returns the original pointer. This pattern is typical of an
 *   initialization or setup routine for an object, possibly a virtual method (slot 3) that
 *   configures internal state via these helpers. No specific camera subsystem behavior is
 *   evident from the pseudocode alone.
 * @end */

int initialize_object_with_four_helpers_1051f21a(cls_105d6e14 *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)
{
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  ura4_menu_clear_exec_armed((Ura4MenuScreen *)(void *)param_1);
  ura4_menu_render_and_exec((Ura4MenuScreen *)(void *)param_1, (uint32_t)param_2, (uint32_t)param_3, (void *)(uint32_t)param_4);
  return (int)param_1;
}

/* @k10d initialize_settings_block @ 0x1051da0c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a settings data structure by writing default values to its fields via
 *   helper functions.
 * summary:
 *   The function takes a pointer to a settings block (param_1) and initializes its
 *   contents. It calls copy_words_to_struct_offset_10428576 nine times to set specific
 *   fields (offsets 0xc through 0x4c) to values 0, 1, or 2, likely representing modes or
 *   states. It then calls copy_bytes_to_struct_offset_10428b80 three times to initialize
 *   larger blocks at offsets 0x54, 0xd4, and 0x154, each with a size of 0x80 bytes. The
 *   caller is power_off_save_settings, suggesting this prepares the settings structure
 *   before saving or during a reset.
 * @end */

void initialize_settings_block(int param_1)

{
  uint32_t stk_frame[5];   /* frame slots Ghidra left untyped (stack0xffffffec..) */
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)((uint8_t *)stk_frame + 0x0);
  copy_words_to_struct_offset_10428576(*(int *)(param_1 + 8),0,param_1 + 0xc,4,0);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 0;
  copy_words_to_struct_offset_10428576(iVar1,1,param_1 + 0x14,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 0;
  copy_words_to_struct_offset_10428576(iVar1,2,param_1 + 0x1c,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 1;
  copy_words_to_struct_offset_10428576(iVar1,0,param_1 + 0x24,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 1;
  copy_words_to_struct_offset_10428576(iVar1,1,param_1 + 0x2c,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 1;
  copy_words_to_struct_offset_10428576(iVar1,2,param_1 + 0x34,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 2;
  copy_words_to_struct_offset_10428576(iVar1,0,param_1 + 0x3c,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 2;
  copy_words_to_struct_offset_10428576(iVar1,1,param_1 + 0x44,4,*piVar2);
  iVar1 = *(int *)(param_1 + 8);
  *piVar2 = 2;
  copy_words_to_struct_offset_10428576(iVar1,2,param_1 + 0x4c,4,*piVar2);
  copy_bytes_to_struct_offset_10428b80(*(int *)(param_1 + 8),(char *)(param_1 + 0x54),0x80,0);
  copy_bytes_to_struct_offset_10428b80(*(int *)(param_1 + 8),(char *)(param_1 + 0xd4),0x80,1);
  copy_bytes_to_struct_offset_10428b80(*(int *)(param_1 + 8),(char *)(param_1 + 0x154),0x80,2);
  return;
}

/* @k10d read_bounded_array_element_1051d696 @ 0x1051d696
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 4-byte element at index param_2 of the array pointed to by param_1, or 0 if
 *   the index is out of bounds.
 * summary:
 *   The function performs a bounds check on param_2 against the constant 0x1a (26). If the
 *   index is valid, it calculates the byte offset (param_2 * 4) and reads the 32-bit value
 *   from the memory location param_1 + offset. If the index is invalid, it returns 0. There
 *   are no callees, and the specific data structure or subsystem is not identifiable from
 *   the code alone.
 * @end */

uint32_t read_bounded_array_element_1051d696(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x1a) {
    uVar1 = *(uint32_t *)((int)param_1 + param_2 * 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d update_camera_state_flags @ 0x1051d440
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a new value to a state array index and triggers subsystem updates for specific
 *   indices.
 * summary:
 *   The function checks if the value at param_1 + param_2*4 differs from param_3 and
 *   updates it if so. For index 0x19, it extracts a byte and short from param_3, updates
 *   fields at offsets 0x68 and 0x6a, and calls a series of functions (0x104bb1da,
 *   0x104bb1e4, etc.) to configure a subsystem. For index 0, it calls
 *   cpucom_status_ctx_set_field with flags 0x15 and 8 based on bits in param_3. For index 0x18,
 *   it calls cpucom_status_ctx_set_field with flags 0x17, 0xd, 0xc, and 0xb based on bits in
 *   param_3. The specific subsystems are not identified by the callees.
 * @end */

/* WARNING: Instruction at (ram,0x1051d458) overlaps instruction at (ram,0x1051d456)
    */

void update_camera_state_flags(void *state_obj, int entry_idx, uint new_val)

{
  uint packed_field;
  int singleton;
  uint32_t sub_flag;
  bool bit_is_clear;
  uint8_t cfg_buf[10];

  if ((entry_idx < 0x1a) && (*(uint *)((int)state_obj + entry_idx * 4) != new_val)) {
    *(uint *)((int)state_obj + entry_idx * 4) = new_val;
    if (entry_idx == 0x19) {
      /* bits 16-30 of new_val: 15-bit packed field, clamped to 200 */
      packed_field = (new_val & 0x7fff0000) >> 0x10;
      if (packed_field < 0xc9) {
        packed_field = packed_field & 0xff;
      }
      else {
        packed_field = 200;
      }
      if ((*(byte *)((int)state_obj + 0x6a) != packed_field) ||
         ((uint)*(ushort *)((int)state_obj + 0x68) != (new_val & 0xffff))) {
        *(char *)((int)state_obj + 0x6a) = (char)packed_field;
        *(short *)((int)state_obj + 0x68) = (short)new_val;
        cpucom_cmd03_param_new((CpucomCmd03Param *)(uintptr_t)((uint16_t *)cfg_buf));
        cpucom_cmd03_param_set_val00((CpucomCmd03Param *)(uintptr_t)((uint16_t *)(cfg_buf)), (uint16_t)(*(uint16_t *)((int)state_obj + 0x68)));
        sub_flag = 2;
        if ((new_val & 0x80000000) == 0) {
          sub_flag = 1;
        }
        cpucom_cmd03_param_set_bits_0_1((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(sub_flag));
        cpucom_cmd03_param_set_bit_2((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(0));
        cpucom_cmd03_param_set_bits_3_4((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(1));
        cpucom_cmd03_param_set_bit_5((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(1));
        cpucom_cmd03_param_set_bits_6_7((CpucomCmd03Param *)(uintptr_t)((int)(cfg_buf)), (uint8_t)(2));
        singleton = cpucom_cam_ctrl_mgr_instance();
        cpucom_cam_ctrl_config_cmd03((CpucomCamCtrl *)(uintptr_t)(*(int *)(singleton + 4)),
                                                 (uint)*(byte *)((int)state_obj + 0x6a),
                                                 cfg_buf, 0);
        cpucom_cmd03_param_delete((CpucomCmd03Param *)(uintptr_t)(cfg_buf), 2);
      }
    }
    if (entry_idx == 0) {
      bit_is_clear = (new_val & 2) == 0;
      singleton = cpucom_channel_mgr_get_instance();
    
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0x15, (uint)(!bit_is_clear));
      if ((new_val & 4) == 0) {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 8, 0);
      }
      else {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 8, 1);
      }
    }
    if (entry_idx == 0x18) {
      if ((new_val & 3) == 3) {
        singleton = cpucom_channel_mgr_get_instance();
        sub_flag = 2;
      }
      else if ((new_val & 1) == 0) {
        singleton = cpucom_channel_mgr_get_instance();
        sub_flag = 0;
      }
      else {
        singleton = cpucom_channel_mgr_get_instance();
        sub_flag = 1;
      }
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0x17, (uint)sub_flag);
      bit_is_clear = (new_val & 4) == 0;
      singleton = cpucom_channel_mgr_get_instance();
    
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xd, (uint)(!bit_is_clear));
      bit_is_clear = (new_val & 8) == 0;
      singleton = cpucom_channel_mgr_get_instance();
    
      cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xc, (uint)(!bit_is_clear));
      if ((new_val & 0x10) == 0) {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xb, 0);
      }
      else {
        singleton = cpucom_channel_mgr_get_instance();
        cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(singleton + 8))), 0xb, 1);
      }
    }
  }
  return;
}

/* @k10d write_per_entry_buffer_blocks @ 0x1051d992
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes three 4-byte fields and one 0x80-byte block from a per-entry region into a
 *   destination buffer.
 * summary:
 *   The function computes a per-entry offset (param_2 * 0x18) within param_1 and calls
 *   copy_structured_field_array three times with indices 0, 1, and 2 to copy 4-byte values
 *   from offsets +0xc, +0x14, and +0x1c of the entry into the destination pointed to by
 *   *(param_1+8). It then calls copy_rgb_triplets_from_struct to copy a 0x80-byte block
 *   from param_1+0x54+param_2*0x80. The callees are unnamed, so the specific data semantics
 *   (e.g., camera subsystem) cannot be determined.
 * @end */

void write_per_entry_buffer_blocks(int param_1,int param_2)

{
  uint32_t stk_frame[5];   /* frame slots Ghidra left untyped (stack0xffffffec..) */
  void *pvVar1;
  void *pvVar2;
  int *piVar3;
  
  piVar3 = (int *)((uint8_t *)stk_frame + 0x0);
  pvVar2 = (void *)(param_1 + 0xc + param_2 * 0x18);
  copy_structured_field_array(*(void **)(param_1 + 8),0,pvVar2,4,param_2);
  pvVar1 = *(void **)(param_1 + 8);
  *piVar3 = param_2;
  copy_structured_field_array(pvVar1,1,(char *)((int)pvVar2 + 8),4,*piVar3);
  pvVar1 = *(void **)(param_1 + 8);
  *piVar3 = param_2;
  copy_structured_field_array(pvVar1,2,(char *)((int)pvVar2 + 0x10),4,*piVar3);
  copy_rgb_triplets_from_struct(*(void **)(param_1 + 8),(char *)(param_1 + 0x54 + param_2 * 0x80),0x80,param_2);
  return;
}
