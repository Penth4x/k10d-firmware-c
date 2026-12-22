/*
 * #222 ShootingModeCtxOps (45 shooting/mode context helpers from 102_/103_): clean Phase-A consolidation
 * Consolidated from 102_menu_param_access, 103_settings_ui_context (45 functions).
 * VA range: 0x104266ae..0x1042715e.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_mode_ctx_ops.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "object_base.h"
#include "event_flag_waiter.h"
#include "rtos_task.h"
#include "menu_state_iface.h"
#include "event_flag_sync_ops.h"

/* @k10d cls_1059e05c_new @ 0x104266ae
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e05c; returns param_1)
 * unit: 102_menu_param_access (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e05c (vtable 0x1059e05c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059e05c; returns param_1
 * @end */

cls_1059e05c * cls_1059e05c_new(cls_1059e05c *param_1)

{
  if ((param_1 != (cls_1059e05c *)0x0) ||
     (param_1 = (cls_1059e05c *)heap_alloc((void *)4), param_1 != (cls_1059e05c *)0x0)) {
    param_1->field_0x0 = (uint32_t)&DAT_1059e05c/*ROM*/;
  }
  return param_1;
}

/* @k10d virtual_destructor_free_104266ce @ 0x104266ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 102_menu_param_access (unit names are model-proposed)
 * purpose:
 *   Sets the object's vtable pointer to the class vtable and frees the heap block if the
 *   low bit of the flag is set.
 * summary:
 *   This is virtual slot 1 of cls_1059e05c, acting as a C++ deleting destructor. It writes
 *   the vtable address 0x1059e05c into the object header and calls heap_free on the object
 *   when param_2 & 1 is true. The object size is 0x4 bytes, so no additional member cleanup
 *   is performed.
 * @end */

void virtual_destructor_free_104266ce(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = (uint32_t)&DAT_1059e05c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d lookup_setting_value_by_two_ids @ 0x104266ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 102_menu_param_access (unit names are model-proposed)
 * @end */

uint32_t lookup_setting_value_by_two_ids(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  iVar1 = camera_settings_mgr_get_instance();
  pvVar3 = *(void **)(iVar1 + 8);
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar3));
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar3),0x52);
  iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar3),0x53);
  return *(uint32_t *)(DAT_1059dfcc/*ROM*/ + (2 - iVar2) * 4 + iVar1 * 0xc);
}

/* @k10d compute_setting_offset_value @ 0x10426740
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 102_menu_param_access (unit names are model-proposed)
 * @end */

int compute_setting_offset_value(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  iVar1 = camera_settings_mgr_get_instance();
  pvVar3 = *(void **)(iVar1 + 8);
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar3));
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar3),0x52);
  iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar3),0x53);
  return *(int *)(DAT_1059e014/*ROM*/ + (2 - iVar2) * 4 + iVar1 * 0xc) + -63000;
}

/* @k10d lookup_table_entry @ 0x10426798
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a 3x3 lookup table indexed by two clamped parameters.
 * summary:
 *   The function clamps param_3 to 0-2 and param_2 to 0-2 (inverting param_2's order) to
 *   form row/column indices. It then reads a 32-bit value from the table at DAT_1059dfcc
 *   using the formula offset = row*4 + col*0xc. No callees are invoked, and the specific
 *   meaning of the table data is not determinable from the code alone.
 * @end */

uint32_t lookup_table_entry(void *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_3 == 0) {
    iVar2 = 0;
  }
  else if (param_3 == 1) {
    iVar2 = 1;
  }
  else {
    iVar2 = 2;
  }
  if (param_2 == 0) {
    iVar1 = 2;
  }
  else if (param_2 == 1) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return *(uint32_t *)(DAT_1059dfcc/*ROM*/ + iVar1 * 4 + iVar2 * 0xc);
}

/* @k10d lookup_table_value_minus_offset @ 0x104267e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int lookup_table_value_minus_offset(void *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_3 == 0) {
    iVar2 = 0;
  }
  else if (param_3 == 1) {
    iVar2 = 1;
  }
  else {
    iVar2 = 2;
  }
  if (param_2 == 0) {
    iVar1 = 2;
  }
  else if (param_2 == 1) {
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return *(int *)(DAT_1059e014/*ROM*/ + iVar1 * 4 + iVar2 * 0xc) + -63000;
}

/* @k10d return_0x8000_stub_1042682e @ 0x1042682e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 103_settings_ui_context (address-natural: after lookup_table_value_minus_offset 0x104267e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x8000_stub_1042682e(uint32_t param_x0)

{
  return 0x8000;
}

/* @k10d return_0x2000_stub_10426834 @ 0x10426834
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 103_settings_ui_context (address-natural: after lookup_table_value_minus_offset 0x104267e0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x2000_stub_10426834(uint32_t param_x0)

{
  return 0x2000;
}

/* @k10d get_or_create_sram_object_1042683a @ 0x1042683a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * @end */

void * get_or_create_sram_object_1042683a(void)

{
  if (iRam8001d220 == 0) {
    iRam8001d220 = 1;
    cls_1059e078_new((cls_1059e078 *)0x8001d1fc/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fc18/*SDRAM*/);
  }
  return (void *)0x8001d1fc/*SDRAM*/;
}

/* @k10d init_class_1059e078_members @ 0x1042686c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Initializes the internal state of a cls_1059e078 object by creating and linking
 *   multiple sub-objects.
 * summary:
 *   The function takes a cls_1059e078 object (param_1) and initializes its internal
 *   structure. It calls gui_factory_register_info_table and then repeatedly calls
 *   gui_factory_create_component with specific IDs (0x1c10001-0x1c10014) to create or retrieve sub-
 *   objects. It links some of these sub-objects using
 *   gui_item_add_sub_item and graph_link_nextprev, and registers them
 *   with a manager object (pvVar15) via gui_container_add_child. Finally, it calls
 *   ui_screen_set_event_ctx with the parent object and the manager. The specific
 *   camera subsystem is not identifiable from the mechanical operations.
 * @end */

__attribute__((noinline, noipa)) void init_class_1059e078_members(cls_1059e078 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *iVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x105569c0/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10002,(void *)(0),(void *)0x48);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10003,(void *)(0),(void *)0x1dc);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10006,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10008,(void *)0x20,(void *)0x124);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10009,(void *)0x68,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c1000c,(void *)0x38,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10011,(void *)0x38,(void *)0x90);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c1000a,(void *)0x80,(void *)0x60);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c1000b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c1000d,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c1000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c1000f,(void *)0x80,(void *)0x90);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10012,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10013,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  pvVar16 = (void *)0x0;
  pvVar17 = (void *)0x0;
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c10014,0x0,0x0);
  gui_container_add_child(pvVar15,pvVar1,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar2,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar3,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar4,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar5,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar6,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar7,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar8,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar9,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar10,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar11,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar12,pvVar16,pvVar17);
  gui_container_add_child(pvVar15,pvVar14,pvVar16,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar14,0xf,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar14,0x10,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar12,0xf,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar12,0x10,pvVar17);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar15));
  return;
}

/* @k10d set_field_and_call_helper_10426b90 @ 0x10426b90
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Stores a 16-bit value at offset 0xc of the object and calls a helper with the object
 *   and zero.
 * summary:
 *   The function writes param_2 into the 4th 32-bit word (offset 0xc) of the object pointed
 *   to by param_1. It then calls check_mode_transition_validity, passing the object pointer
 *   and the constant 0. The callee's role is unknown, so the overall subsystem cannot be
 *   determined.
 * @end */

void set_field_and_call_helper_10426b90(cls_1059e078 *param_1,uint16_t param_2)

{
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}

/* @k10d call_single_helper_10426ba4 @ 0x10426ba4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 7) of class cls_1059e078. It contains no local
 *   logic other than calling update_state_and_notify. The role of the callee is unknown, so
 *   the specific subsystem behavior cannot be determined.
 * @end */

void call_single_helper_10426ba4(uint32_t param_x0, uint32_t param_x1)
{
  update_state_and_notify((uint32_t *)(uint32_t)param_x0,(uint32_t)param_x1);
  return;
}

/* @k10d get_setting_based_id @ 0x10426bb2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Returns a specific ID from a pair based on a setting value comparison.
 * summary:
 *   Checks if param_2 matches 0x1c10014. If so, it reads a setting (0xc1) from the object's
 *   field at offset 8. It compares this value against two global bytes (bRam1059e074 and
 *   bRam1059e075) to select an index (0, 1, or default 0xff). It then returns the
 *   corresponding value from a local array {0x1c1000a, 0x1c1000f}.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_based_id(cls_1059e078 *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint32_t auStack_10 [2];
  
  uVar1 = 0;
  if (param_2 == 0x1c10014) {
    auStack_10[0] = 0x1c1000a;
    auStack_10[1] = 0x1c1000f;
    uVar3 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xc1);
    iVar2 = 0xff;
    if (bRam1059e074 == uVar3) {
      iVar2 = 0;
    }
    if (bRam1059e075 == uVar3) {
      iVar2 = 1;
    }
    if (iVar2 != 0xff) { uVar1 = auStack_10[iVar2]; }
  }
  return uVar1;
}

/* @k10d FUN_10426c10 @ 0x10426c10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 103_settings_ui_context (address-natural: after get_setting_based_id 0x10426bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10426c10(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}

/* @k10d FUN_10426c16 @ 0x10426c16
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 103_settings_ui_context (address-natural: after get_setting_based_id 0x10426bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10426c16(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d FUN_10426c1c @ 0x10426c1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 103_settings_ui_context (address-natural: after get_setting_based_id 0x10426bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10426c1c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x66;
  return 0x66;
}

/* @k10d FUN_10426c26 @ 0x10426c26
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 103_settings_ui_context (address-natural: after get_setting_based_id 0x10426bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10426c26(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}

/* @k10d FUN_10426c2c @ 0x10426c2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 103_settings_ui_context (address-natural: after get_setting_based_id 0x10426bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10426c2c(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}

/* @k10d apply_mode_dependent_setting_10426c32 @ 0x10426c32
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Stores a mode value in a struct and conditionally updates a setting based on mode and
 *   sub-state.
 * summary:
 *   Writes param_2 to offset 0x14 of the object pointed to by param_1. Depending on the
 *   value at 0x14 and the value at 0x18, it calls setting_set with ID 0xc1 and a value from
 *   bRam1059e074 or bRam1059e075. It also sets a byte at offset 0x22 to various constants
 *   (0x8c, 0x50, 0xb4, 200) based on the mode value. Returns 0 or the result of
 *   get_or_init_sram_object_103c63a0.
 * @end */

/* WARNING: Instruction at (ram,0x10426d32) overlaps instruction at (ram,0x10426d30)
    */

__attribute__((noinline, noipa)) cls_1059e078 * apply_mode_dependent_setting_10426c32(cls_1059e078 *param_1,int param_2)

{
  int iVar1;
  cls_1059e078 *pcVar2;
  
  *(int *)&param_1->field_0x14 = param_2;
  pcVar2 = param_1;
  if (param_2 == 0xc) {
    pcVar2 = (cls_1059e078 *)get_or_init_sram_object_103c63a0();
  }
  if ((*(int *)&param_1->field_0x14 == 0xe) || (*(int *)&param_1->field_0x14 == 0x11)) {
    if (param_1->field_0x18 == 0x1c1000a) {
      setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xc1,(uint)bRam1059e074);
      pcVar2 = (cls_1059e078 *)get_or_init_sram_object_103c63a0();
    }
    if (param_1->field_0x18 == 0x1c1000f) {
      setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xc1,(uint)bRam1059e075);
      pcVar2 = (cls_1059e078 *)get_or_init_sram_object_103c63a0();
    }
  }
  iVar1 = *(int *)&param_1->field_0x14;
  if (((iVar1 == 7) || (iVar1 == 0)) || (iVar1 == 1)) {
    if (param_1->field_0x18 == 0x1c1000a) {
      setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xc1,(uint)bRam1059e074);
    }
    if (param_1->field_0x18 == 0x1c1000f) {
      setting_set((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xc1,(uint)bRam1059e075);
    }
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059e078 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 3) {
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059e078 *)0x0;
  }
  if ((*(int *)&param_1->field_0x14 == 0x19) || (*(int *)&param_1->field_0x14 == 9)) {
    param_1->field_0x22 = 0x50;
    pcVar2 = (cls_1059e078 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x18) {
    param_1->field_0x22 = 0xb4;
    pcVar2 = (cls_1059e078 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x2c) {
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059e078 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 10) {
    param_1->field_0x22 = 200;
    pcVar2 = (cls_1059e078 *)0x0;
  }
  return pcVar2;
}

/* @k10d empty_stub_10426d74 @ 0x10426d74
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after apply_mode_dependent_setting_10426c32 0x10426c32)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10426d74(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10426d76 @ 0x10426d76
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after apply_mode_dependent_setting_10426c32 0x10426c32)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10426d76(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_1059e078_new @ 0x10426d78
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x1059e078; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e078 (vtable 0x1059e078, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x1059e078; returns param_1
 * @end */

__attribute__((noinline, noipa)) int cls_1059e078_new(cls_1059e078 *param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  
  if ((param_1 != (cls_1059e078 *)0x0) ||
     (param_1 = (cls_1059e078 *)heap_alloc((void *)0x24), param_1 != (cls_1059e078 *)0x0)) {
    cls_105956e0_new((cls_105956e0 *)param_1);
    param_1->field_0x10 = (uintptr_t)((void *)0x1059e078/*ROM*/);
    *(uint32_t *)&param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x21 = 0;
    param_1->field_0x22 = 0;
    (*pcRam1059e08c)((int)&param_1->field_0x0 + (int)sRam1059e088);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj);
    init_class_1059e078_members(param_1,0,r6_in,r7_in);
  }
  return (int)param_1;
}

/* @k10d cls_1059e078_delete @ 0x10426df4
 * name: verified (structural evidence: stores vtable 0x1059e078 to *this; heap_free(this) under (param_2 & 1))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e078 (vtable 0x1059e078): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e078 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e078_delete(cls_1059e078 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059e078 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x1059e078/*ROM*/);
    (*pcRam1059e09c)((int)&param_1->field_0x0 + (int)sRam1059e098);
    piVar1 = (int *)((uintptr_t)(param_1->field_0x0));
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    reset_vtable_and_free_if_flagged_103c71c8(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059e100_new @ 0x10426e56
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e100; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e100 (vtable 0x1059e100, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059e100; returns param_1
 * @end */

__attribute__((noinline, noipa)) void cls_1059e100_new(uint32_t *obj_ptr)

{
  if ((obj_ptr != 0) ||
     (obj_ptr = (uint32_t *)heap_alloc((void *)4), obj_ptr != 0)) {
    *obj_ptr = (uint32_t)&DAT_1059e100/*ROM*/;
  }
  return;
}

/* @k10d reset_vtable_and_free_if_owned_10426e76 @ 0x10426e76
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to its class vtable and frees the heap block if the
 *   ownership flag is set.
 * summary:
 *   This is the deleting destructor (virtual slot 1) for class cls_1059e100. It writes the
 *   class vtable address (0x1059e100) into the object header, then calls heap_free on the
 *   object if bit 0 of param_2 is set. It is invoked by the deleting destructors of several
 *   derived classes (e.g. cls_1059e128, cls_1059efac) as part of their base-class teardown.
 * @end */

__attribute__((noinline, noipa)) void reset_vtable_and_free_if_owned_10426e76(cls_1059e100 *param_1, uint param_2)

{
  if ((param_1 != (cls_1059e100 *)0x0) && (param_1->field_0x0 = (uint32_t)&DAT_1059e100/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_1059e128_new @ 0x10426e96
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x1059e128; returns param_1)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e128 (vtable 0x1059e128, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x1059e128; returns param_1
 * @end */

uint32_t * cls_1059e128_new(void *obj)

{
  uint32_t *arr;

  if ((obj != (void *)0x0) ||
     (obj = heap_alloc((void *)0x40), obj != (void *)0x0)) {
    arr = (uint32_t *)obj;
    cls_1059e100_new(obj);
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(arr + 1)));
    event_flag_waiter_new((EventFlagWaiter *)(void *)((cls_1059e3b0 *)(arr + 2)));
    rtos_task_new((RtosTask *)(arr + 7));
    ui_event_iface_base_new((UiEventIfaceBase *)(void *)((cls_1059e490 *)(arr + 0xc)));
    menu_state_iface_new((MenuStateInterface *)(arr + 0xd));
    arr[0]  = (uint32_t)&DAT_1059e128/*ROM*/;
    arr[1]  = (uint32_t)&DAT_1059e1c0/*ROM*/;
    arr[6]  = (uint32_t)&DAT_1059e1e0/*ROM*/;
    arr[0xb]= (uint32_t)&DAT_1059e210/*ROM*/;
    arr[0xc]= (uint32_t)&DAT_1059e228/*ROM*/;
    arr[0xd]= (uint32_t)&DAT_1059e248/*ROM*/;
    arr[0xe]= 0;
    arr[0xf]= 0;
  }
  return obj;
}

/* @k10d cls_1059e128_delete @ 0x10426f42
 * name: verified (structural evidence: stores vtable 0x1059e128 to *this; heap_free(this) under (param_2 & 1))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e128 (vtable 0x1059e128): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e128 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_1059e128": ignoring overlapping field "field_0x8" */

void cls_1059e128_delete(cls_1059e128 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e128 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059e128/*ROM*/);
    param_1->field_0x4 = (uintptr_t)(&DAT_1059e1c0/*ROM*/);
    param_1->field_0x18 = (uintptr_t)(&DAT_1059e1e0/*ROM*/);
    param_1->field_0x2c = (uintptr_t)(&DAT_1059e210/*ROM*/);
    param_1->field_0x30 = (uintptr_t)(&DAT_1059e228/*ROM*/);
    param_1->field_0x34 = (uintptr_t)(&DAT_1059e248/*ROM*/);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    ui_event_iface_base_delete((UiEventIfaceBase *)(void *)(&param_1->base_1059e490), 0);
    rtos_task_delete((RtosTask *)(&param_1->field_0x1c),0);
    event_flag_waiter_delete((EventFlagWaiter *)(void *)((cls_1059e3b0 *)((uint8_t *)&param_1->field_0x4 + 0x4)), 0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d set_pointer_if_null @ 0x10426ff0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool set_pointer_if_null(void *obj, void *value)

{
  void **field_0x38 = (void **)((int)obj + 0x38);
  bool was_null;

  was_null = *field_0x38 == 0;
  if (was_null) {
    *field_0x38 = value;
  }
  return was_null;
}

/* @k10d return_1_stub_10427004 @ 0x10427004
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 103_settings_ui_context (address-natural: after set_pointer_if_null 0x10426ff0)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10427004(void)

{
  return 1;
}

/* @k10d invoke_virtual_method_on_object_10427008 @ 0x10427008
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105bb314": ignoring overlapping field "field_0x8" */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_method_on_object_10427008(cls_105bb314 *param_1,uint32_t param_2)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  
  piVar1 = (int *)param_1->field_0x3c;
  uVar3 = 0;
  if ((piVar1 != (int *)0x0) &&
     (iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),param_2), iVar2 != 0))
  {
    iVar2 = *(int *)param_1->field_0x3c;
    uVar3 = (((vtbl_entry*)(iVar2))[3].fn)
                      ((void *)((int)param_1->field_0x3c + (int)((vtbl_entry*)(iVar2))[3].adj),
                       param_2);
  }
  return uVar3;
}

/* @k10d return_1_stub_10427052 @ 0x10427052
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 103_settings_ui_context (address-natural: after invoke_virtual_method_on_object_10427008 0x10427008)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10427052(void)

{
  return 1;
}

/* @k10d invoke_virtual_method_on_object_10427056 @ 0x10427056
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored at offset 0x38 of param_1 if the object is
 *   non-null and a preliminary virtual check passes.
 * summary:
 *   The function retrieves a pointer from param_1 + 0x38. It performs a virtual call to
 *   slot 2 (offset 0x14) on that object, passing the object itself (adjusted by the this-
 *   pointer at offset 0x10). If this call returns non-zero, it performs a second virtual
 *   call to slot 3 (offset 0x1c) on the same object, passing param_2 and param_3. The
 *   result of the second call is returned, or 0 if the first check failed or the object was
 *   null. No specific camera subsystem behavior is evident from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_method_on_object_10427056(int param_1,uint32_t param_2,uint32_t param_3)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  
  piVar1 = *(int **)(param_1 + 0x38);
  uVar3 = 0;
  if ((piVar1 != (int *)0x0) &&
     (iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3),
     iVar2 != 0)) {
    iVar2 = **(int **)(param_1 + 0x38);
    uVar3 = (((vtbl_entry*)(iVar2))[3].fn)
                      ((int)*(int **)(param_1 + 0x38) + (int)((vtbl_entry*)(iVar2))[3].adj,param_2,
                       param_3);
  }
  return uVar3;
}

/* @k10d call_helper_with_0x50000 @ 0x104270a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Calls invoke_virtual_method_on_object_10427056 with param_1, the constant 0x50000, and
 *   param_2.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   invoke_virtual_method_on_object_10427056, inserting the constant 0x50000 as the second
 *   argument. It performs no other operations or side effects. The role of
 *   invoke_virtual_method_on_object_10427056 is unknown, so the specific subsystem cannot
 *   be determined.
 * @end */

uint32_t call_helper_with_0x50000(uint32_t param_1,uint32_t param_2)

{
  return invoke_virtual_method_on_object_10427056(param_1,0x50000,param_2);
}

/* @k10d loop_virtual_ops_on_object @ 0x104270b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Performs an infinite loop of virtual method calls and helper function invocations on an
 *   object.
 * summary:
 *   The function enters an infinite loop that repeatedly calls virtual methods on the
 *   object passed in param_1 (slots at offsets 0x4c, 0x54, 0x60, and 0x5c) and invokes four
 *   helper functions (efs_set_flag_at_offset_eight_10427ba8, efs_init_object_with_two_ids_10427bba,
 *   efs_set_flag_at_offset_eight_10427c02, efs_check_and_clear_event_flag) on a derived pointer. It
 *   includes a nested while loop that waits for efs_check_and_clear_event_flag to return a non-
 *   zero value, calling a virtual method in between. The specific camera subsystem is not
 *   identifiable from the provided pseudocode and unknown callees.
 * @end */

/* WARNING: Struct "cls_105bb314": ignoring overlapping field "field_0x8" */

__attribute__((noinline, noipa)) void loop_virtual_ops_on_object(cls_105bb314 *param_1)

{
  int iVar1;
  void **ppuVar2;
  
  (((vtbl_entry*)(param_1->field_0x0))[9].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[9].adj,0);
  ppuVar2 = (void **)&((uint32_t *)&(param_1->field_0x4))[1];
  efs_set_flag_at_offset_eight_10427ba8(ppuVar2);
  do {
    efs_init_object_with_two_ids_10427bba(ppuVar2);
    (((vtbl_entry*)(param_1->field_0x0))[10].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[10].adj,0);
    efs_set_flag_at_offset_eight_10427c02(ppuVar2);
    iVar1 = efs_check_and_clear_event_flag(ppuVar2);
    while (iVar1 == 0) {
      (((vtbl_entry*)(param_1->field_0x0))[12].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[12].adj,0);
      iVar1 = efs_check_and_clear_event_flag(ppuVar2);
    }
    (((vtbl_entry*)(param_1->field_0x0))[11].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[11].adj,0);
  } while( true );
}

/* @k10d empty_stub_10427148 @ 0x10427148
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10427148(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1042714a @ 0x1042714a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042714a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1042714c @ 0x1042714c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042714c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1042714e @ 0x1042714e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042714e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_10427150 @ 0x10427150
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10427150(void)

{
  return 0;
}

/* @k10d empty_stub_10427154 @ 0x10427154
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10427154(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10427156 @ 0x10427156
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10427156(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10427158 @ 0x10427158
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10427158(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1042715a @ 0x1042715a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042715a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1042715c @ 0x1042715c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 103_settings_ui_context (address-natural: after loop_virtual_ops_on_object 0x104270b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1042715c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_object_reference_and_check_flags @ 0x1042715e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * purpose:
 *   Stores or clears an object pointer at offset 0x3c and returns a boolean based on
 *   virtual method calls.
 * summary:
 *   The function manages a pointer stored at offset 0x3c of the object in param_1. If
 *   param_2 is NULL, it clears the pointer and calls virtual slots 6 and 4 on the
 *   previously stored object to compute a return value. If param_2 is non-NULL, it stores
 *   param_2 at offset 0x3c and calls virtual slots 4 and 5 on param_2 to compute the return
 *   value. The return value is derived from the bitwise AND of the results of these virtual
 *   calls.
 * @end */

bool set_object_reference_and_check_flags(uint param_1,int *param_2)

{
  uint uVar1;
  byte bVar2;
  int *piVar3;
  bool bVar4;
  
  if (param_2 == (int *)0x0) {
    piVar3 = *(int **)(param_1 + 0x3c);
    *(uint32_t *)(param_1 + 0x3c) = 0;
    uVar1 = (((vtbl_entry*)(*piVar3))[6].fn)((int)((vtbl_entry*)(*piVar3))[6].adj + (int)piVar3);
    bVar2 = (((vtbl_entry*)(*piVar3))[4].fn)((int)((vtbl_entry*)(*piVar3))[4].adj + (int)piVar3,0);
    bVar4 = true;
    if ((bVar2 & (uVar1 & 1) != 0) == 0) {
      bVar4 = false;
    }
  }
  else {
    uVar1 = (((vtbl_entry*)(*param_2))[4].fn)
                      ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 0x34);
    bVar2 = (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,0x0);
    bVar4 = (bVar2 & (uVar1 & 1) != 0) != 0;
    *(int **)(param_1 + 0x3c) = param_2;
  }
  return bVar4;
}

