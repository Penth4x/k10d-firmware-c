/*
 * UiCtxOpsC (74 UI context helpers from 099_, VA 0x10422d4c..0x10424dfc)
 * Consolidated from 099_settings_menu_ui (74 functions).
 * VA range: 0x10422d4c..0x10424dfc.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_ctx_ops_c.h"
#include "runtime_list_ops.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "gui_item.h"
#include "img_proc_subsys_mgr.h"
#include "shooting_sensor_cfg_ops.h"
#include "gui_numeric.h"
#include "sys_param_mgr.h"
#include "capture_seq_ops.h"
#include "ui_ctx_ops_b.h"

/* @k10d FUN_10422d4c @ 0x10422d4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d4c(int param_1)

{
  return *(uint16_t *)(param_1 + 0xa2);
}

/* @k10d FUN_10422d52 @ 0x10422d52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d52(int param_1)

{
  return *(uint16_t *)(param_1 + 0xa4);
}

/* @k10d FUN_10422d58 @ 0x10422d58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d58(int param_1)

{
  return *(uint16_t *)(param_1 + 0xa6);
}

/* @k10d FUN_10422d5e @ 0x10422d5e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d5e(int param_1)

{
  return *(uint16_t *)(param_1 + 0xa8);
}

/* @k10d FUN_10422d64 @ 0x10422d64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d64(int param_1)

{
  return *(uint16_t *)(param_1 + 0xaa);
}

/* @k10d FUN_10422d6a @ 0x10422d6a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422d6a(int param_1)

{
  return *(uint8_t *)(param_1 + 0xac);
}

/* @k10d FUN_10422d70 @ 0x10422d70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint16_t FUN_10422d70(int param_1)

{
  return *(uint16_t *)(param_1 + 0xae);
}

/* @k10d FUN_10422d76 @ 0x10422d76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422d70 0x10422d70)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d76(int param_1)

{
  return *(uint16_t *)(param_1 + 0xb0);
}

/* @k10d FUN_10422d7c @ 0x10422d7c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d7c(int param_1)

{
  return *(uint16_t *)(param_1 + 0xb2);
}

/* @k10d FUN_10422d82 @ 0x10422d82
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d82(int param_1)

{
  return *(uint16_t *)(param_1 + 0xb4);
}

/* @k10d FUN_10422d88 @ 0x10422d88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d88(int param_1)

{
  return *(uint16_t *)(param_1 + 0xb6);
}

/* @k10d FUN_10422d8e @ 0x10422d8e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after FUN_10422bfc 0x10422bfc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d8e(int param_1)

{
  return *(uint16_t *)(param_1 + 0xb8);
}

/* @k10d FUN_10422d94 @ 0x10422d94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10422d94(int param_1)

{
  return *(uint8_t *)(param_1 + 0xba);
}

/* @k10d FUN_10422d9a @ 0x10422d9a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422d9a(int param_1)

{
  return *(uint16_t *)(param_1 + 0xbc);
}

/* @k10d FUN_10422da0 @ 0x10422da0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after destructor_free_if_flagged_10422ba6 0x10422ba6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10422da0(int param_1)

{
  return *(uint16_t *)(param_1 + 0xbe);
}

/* @k10d get_or_init_sram_object_10422da6 @ 0x10422da6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

void * get_or_init_sram_object_10422da6(void)

{
  if (iRam8001d104 == 0) {
    iRam8001d104 = 1;
    cls_1059dc64_new((cls_1059dc64 *)0x8001d0ec/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fbb4/*SDRAM*/);
  }
  return (void *)0x8001d0ec/*SDRAM*/;
}

/* @k10d init_child_objects_and_register @ 0x10422dd8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Initializes four child objects via a factory, configures them, and registers them with
 *   a parent container.
 * summary:
 *   The function calls gui_factory_register_info_table to initialize a base structure, then
 *   uses gui_factory_create_component to create four distinct child objects (IDs 0x1bd0001-0x1bd0005).
 *   It invokes virtual methods on two of these objects (slots 2) and calls configuration
 *   helpers call_helper_and_set_flag_104b7726 and call_helper_and_set_flag_104b7744 on a
 *   fourth. Finally, it registers all four children with a fifth object (ID 0x1bd0005)
 *   using gui_container_add_child and links the result to the parent object via
 *   ui_screen_set_event_ctx. This appears to be a setup routine for a subsystem
 *   with multiple components.
 * @end */

__attribute__((noinline, noipa)) void init_child_objects_and_register(cls_1059dc64 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10552640/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0003,(void *)0x1a0,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8) + (int)pvVar2,0);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0004,(void *)0x1e8,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8) + (int)pvVar3,0);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0002,(void *)0x20,(void *)0x60);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x90,1);
  pvVar6 = (void *)0x0;
  pvVar7 = (void *)0x0;
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0005,0x0,0x0);
  gui_container_add_child(pvVar5,pvVar1,pvVar6,pvVar7);
  gui_container_add_child(pvVar5,pvVar2,pvVar6,pvVar7);
  gui_container_add_child(pvVar5,pvVar3,pvVar6,pvVar7);
  gui_container_add_child(pvVar5,pvVar4,pvVar6,pvVar7);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar5));
  return;
}

/* @k10d set_field_and_call_helper_10422ef4 @ 0x10422ef4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Stores a 16-bit value into the object at offset 0xc and calls a helper with the object
 *   and zero.
 * summary:
 *   The function writes param_2 into the third 32-bit word (offset 0xc) of the object
 *   pointed to by param_1. It then calls check_mode_transition_validity with the object
 *   pointer and a zero argument. The role of the stored field and the helper's behavior are
 *   not determinable from the provided information.
 * @end */

__attribute__((noinline, noipa)) void set_field_and_call_helper_10422ef4(cls_1059dc64 *param_1,uint16_t param_2)

{
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}

/* @k10d call_single_helper_10422f08 @ 0x10422f08
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a thin wrapper that calls update_state_and_notify with no arguments
 *   and immediately returns. It is virtual method slot 7 of class cls_1059dc64. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

__attribute__((noinline, noipa)) void call_single_helper_10422f08(uint32_t param_x0, uint32_t param_x1)
{
  update_state_and_notify((uint32_t *)(uint32_t)param_x0,(uint32_t)param_x1);
  return;
}

/* @k10d dispatch_two_virtual_calls_by_setting @ 0x10422f16
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Selects one of two pairs of virtual method calls based on a setting value threshold.
 * summary:
 *   Checks if param_2 is 0x1bd0005. If so, reads setting 0xa9 via setting_get. If the value
 *   is less than 10, it performs two sequences of operations using stack buffer auStack_18;
 *   otherwise, it uses auStack_10. Each sequence involves calling menu_item_register,
 *   retrieving a pointer, calling alloc_two_word_pair_1045bc2e with specific arguments
 *   (0x1e8/0x198 or 0x230/0x198 for the first branch, 0x1b8/0x198 or 0x200/0x198 for the
 *   second), invoking a virtual method at offset 0x14, calling
 *   free_heap_block_if_flagged_1045bc54, and invoking another virtual method at offset 0xc.
 * @end */

/* WARNING: Instruction at (ram,0x10422f2e) overlaps instruction at (ram,0x10422f2c)
    */

__attribute__((noinline, noipa)) uint32_t dispatch_two_virtual_calls_by_setting(cls_1059dc64 *param_1,int param_2)

{
  short sVar1;
  int iVar2;
  void *uVar3;
  int iVar4;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  if (param_2 == 0x1bd0005) {
    iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa9);
    if (iVar2 < 10) {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1bd0003);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x1e8, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1bd0004);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x230, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    }
    else {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1bd0003);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x1b8, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1bd0004);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x200, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    }
  }
  return 0;
}

/* @k10d empty_stub_104230cc @ 0x104230cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104230cc(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104230ce @ 0x104230ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104230ce(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_104230d0 @ 0x104230d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104230d0(int param_1)

{
  *(uint8_t *)(param_1 + 0x15) = 0x65;
  return 0x65;
}

/* @k10d FUN_104230da @ 0x104230da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_104230da(int param_1)

{
  return *(uint8_t *)(param_1 + 0x16);
}

/* @k10d FUN_104230e0 @ 0x104230e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_two_virtual_calls_by_setting 0x10422f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104230e0(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x15) = param_2;
  return;
}

/* @k10d dispatch_on_value_0x11 @ 0x104230e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Checks if param_2 equals 0x11 and calls init_singleton_object_103cc008 if true.
 * summary:
 *   The function performs a simple comparison of the second argument against the constant
 *   0x11. If the condition is met, it invokes the callee init_singleton_object_103cc008.
 *   Otherwise, it returns immediately without side effects. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

__attribute__((noinline, noipa)) void dispatch_on_value_0x11(uint32_t param_1,int param_2)

{
  if (param_2 == 0x11) {
    init_singleton_object_103cc008();
  }
  return;
}

/* @k10d empty_stub_104230fa @ 0x104230fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_on_value_0x11 0x104230e6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104230fa(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104230fc @ 0x104230fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_on_value_0x11 0x104230e6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104230fc(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_1059dc64_new @ 0x104230fe
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1059dc64; returns param_1)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059dc64 (vtable 0x1059dc64, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1059dc64; returns param_1
 * @end */

__attribute__((noinline, noipa)) int cls_1059dc64_new(cls_1059dc64 *param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  
  if ((param_1 != (cls_1059dc64 *)0x0) ||
     (param_1 = (cls_1059dc64 *)heap_alloc((void *)0x18), param_1 != (cls_1059dc64 *)0x0)) {
    cls_105956e0_new((cls_105956e0 *)param_1);
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dc64/*ROM*/);
    param_1->field_0x14 = 0;
    param_1->field_0x15 = 0;
    param_1->field_0x16 = 0;
    (*pcRam1059dc78)((int)&param_1->field_0x0 + (int)sRam1059dc74);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj);
    init_child_objects_and_register(param_1,0,r6_in,r7_in);
  }
  return (int)param_1;
}

/* @k10d cls_1059dc64_delete @ 0x1042316c
 * name: verified (structural evidence: stores vtable 0x1059dc64 to *this; heap_free(this) under (param_2 & 1))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059dc64 (vtable 0x1059dc64): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059dc64 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059dc64_delete(cls_1059dc64 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059dc64 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dc64/*ROM*/);
    (*pcRam1059dc88)((int)&param_1->field_0x0 + (int)sRam1059dc84);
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

/* @k10d get_or_init_sram_object_104231ce @ 0x104231ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void * get_or_init_sram_object_104231ce(void)

{
  if (iRam8001d168 == 0) {
    iRam8001d168 = 1;
    cls_1059dd24_new((cls_1059dd24 *)0x8001d108/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fbc8/*SDRAM*/);
  }
  return (void *)0x8001d108/*SDRAM*/;
}

/* @k10d init_object_with_twenty_two_members @ 0x10423206
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Initializes an object by creating 22 member sub-objects and linking them into a
 *   container.
 * summary:
 *   The function calls gui_factory_create_component 22 times with sequential IDs (0x1bf0001-0x1bf001a)
 *   to create member objects. It then calls gui_container_add_child 22 times to add
 *   these members to a container object (pvVar24). It also performs virtual calls on some
 *   members and links two specific members (pvVar7 and pvVar10) using graph_link_nextprev.
 *   Finally, it calls ui_screen_set_event_ctx with the parent object and the
 *   container.
 * @end */

__attribute__((noinline, noipa)) void init_object_with_twenty_two_members(cls_1059dd24 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  void *iVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  void *pvVar22;
  void *pvVar23;
  void *pvVar24;
  void *pvVar25;
  void *pvVar26;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10556dd0/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0002,(void *)0x20,(void *)0x198);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0003,(void *)0x80,(void *)0x198);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0004,(void *)0x20,(void *)0x18);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0005,(void *)0x20,(void *)0x48);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0006,(void *)0x20,(void *)0x198);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0007,(void *)0x20,(void *)0x90);
  iVar8 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0008,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar7, iVar8);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0009,(void *)0x200,(void *)0x90);
  iVar8 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf000a,(void *)0x218,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar7, iVar8);
  iVar8 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf000b,(void *)0x1e8,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar7, iVar8);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf000c,(void *)0x20,(void *)0x150);
  iVar8 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf000d,(void *)0x20,(void *)0x150);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar8);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf000e,(void *)0x1b8,(void *)0x150);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf000f,(void *)0x134,(void *)0xf0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0010,(void *)0x38,(void *)0x120);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0011,(void *)0x14c,(void *)0x120);
  (((vtbl_entry*)(*(int *)((int)pvVar14 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar14 + 0xc) + 8) + (int)pvVar14,0);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0012,(void *)0x260,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar10, pvVar15);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0013,(void *)0x20,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar10, pvVar16);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0014,(void *)0x14c,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar10, pvVar16);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0015,(void *)0x194,(void *)0xf0);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0015,(void *)0x218,(void *)0x150);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0016,(void *)0x188,(void *)0x150);
  (((vtbl_entry*)(*(int *)((int)pvVar20 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar20 + 0xc) + 8) + (int)pvVar20,0);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0017,(void *)0x188,(void *)0x150);
  (((vtbl_entry*)(*(int *)((int)pvVar21 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar21 + 0xc) + 8) + (int)pvVar21,0);
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0018,(void *)0x104,(void *)0xf0);
  (((vtbl_entry*)(*(int *)((int)pvVar22 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar22 + 0xc) + 8) + (int)pvVar22,0);
  pvVar23 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf0019,(void *)0x104,(void *)0xf0);
  (((vtbl_entry*)(*(int *)((int)pvVar23 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar23 + 0xc) + 8) + (int)pvVar23,0);
  pvVar25 = (void *)0x0;
  pvVar26 = (void *)0x0;
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bf001a,0x0,0x0);
  gui_container_add_child(pvVar24,pvVar1,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar2,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar3,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar4,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar5,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar6,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar7,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar9,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar10,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar11,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar12,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar13,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar14,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar15,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar16,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar17,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar18,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar19,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar20,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar21,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar22,pvVar25,pvVar26);
  gui_container_add_child(pvVar24,pvVar23,pvVar25,pvVar26);
  graph_link_nextprev((GuiItem *)pvVar7,(int)pvVar10,0xf,pvVar26);
  graph_link_nextprev((GuiItem *)pvVar7,(int)pvVar10,0x10,pvVar26);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar7,0xf,pvVar26);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar7,0x10,pvVar26);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar24));
  return;
}

/* @k10d set_field_and_call_helper_104236ec @ 0x104236ec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value into the object at offset 0xc and calls a helper with the object
 *   and zero.
 * summary:
 *   Stores param_2 into the 4th word (offset 0xc) of the object pointed to by param_1. Then
 *   calls check_mode_transition_validity with the object pointer and a zero argument. The
 *   function is virtual slot 6 of cls_1059dd24. The role of the stored field and the helper
 *   is not determinable from the available information.
 * @end */

__attribute__((noinline, noipa)) void set_field_and_call_helper_104236ec(cls_1059dd24 *param_1,uint16_t param_2)

{
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}

/* @k10d clear_flag_and_dispatch @ 0x10423700
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

void clear_flag_and_dispatch(cls_1059dd24 *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  uVar2 = *(uint32_t *)(iVar1 + 0x74);
  if (*(char *)&param_1->field_0x2a != '\0') {
    set_setting_and_dispatch(uVar2,param_1->field_0x20);
    write_value_to_struct_offset_104f2e56(uVar2,*(uint32_t *)&param_1->field_0x24);
    *(uint8_t *)&param_1->field_0x2a = 0;
  }
  update_state_and_notify((void *)param_1,param_2);
  return;
}

/* @k10d build_menu_with_three_items @ 0x10423750
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Executes a sequence of virtual method calls and helper functions on an object derived
 *   from cls_105956e0.
 * summary:
 *   The function retrieves a global pointer via get_or_create_singleton_object_104fb12e and
 *   accesses offset 0x74. It calls menu_item_register repeatedly to resolve an object
 *   pointer, then invokes virtual methods at offsets 0xc and 0xf4 of that object's vtable.
 *   It also calls gui_numeric_set_format with varying parameters and writes to local stack
 *   variables and the input parameter's memory. The specific camera subsystem is not
 *   identifiable from the provided callees or code structure.
 * @end */

__attribute__((noinline, noipa)) uint32_t build_menu_with_three_items(cls_1059dd24 *param_1)

{
  short sVar1;
  vfn_menu_rect_t pcVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_28[8];
    uint8_t pad_0_[22];
    short sStack_a;
  } frame_;
  iVar3 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  iVar3 = *(int *)(iVar3 + 0x74);
  frame_.sStack_a = 0;
  uVar4 = menu_item_register((int)param_1->field_0x0,0x1bf0009);
  uVar5 = get_setting_0xa0(iVar3);
  param_1->field_0x20 = (char)uVar5;
  frame_.sStack_a = (short)uVar5;
  gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.sStack_a),(uint8_t)(1),(uint8_t)(0));
  uVar4 = menu_item_register((int)param_1->field_0x0,0x1bf000f);
  iVar3 = query_object_via_temp_buffer_104f2e7a(iVar3);
  frame_.sStack_a = (short)iVar3;
  if (iVar3 < 1) {
    if (iVar3 < 0) {
      frame_.sStack_a = -frame_.sStack_a;
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0018);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0019);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
    else {
      frame_.sStack_a = 0;
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0019);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
      iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0018);
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
    }
  }
  else {
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0019);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
    iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0018);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  }
  gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.sStack_a),(uint8_t)(3),(uint8_t)(0));
  *(uint32_t *)&param_1->field_0x24 = 0;
  frame_.sStack_a = 0;
  iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0017);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0016);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),0);
  frame_.sStack_a = (short)*(uint32_t *)&param_1->field_0x24;
  uVar4 = menu_item_register((int)param_1->field_0x0,0x1bf000e);
  gui_numeric_set_format((GuiNumeric *)(uVar4),(uint16_t *)(&frame_.sStack_a),(uint8_t)(3),(uint8_t)(1));
  iVar3 = menu_item_register((int)param_1->field_0x0,0x1bf0011);
  pcVar2 = *(vfn_menu_rect_t *)(*(int *)(iVar3 + 0xc) + 0xf4);
  sVar1 = *(short *)(*(int *)(iVar3 + 0xc) + 0xf0);
  pcVar2(sVar1 + iVar3,2,0x14c,0x120,(uint16_t)(0x18),(uint16_t)(0x30));
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  *(uint8_t *)&param_1->field_0x2a = 0;
  return 0x1bf0007;
}

/* @k10d FUN_10423996 @ 0x10423996
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_10423996(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}

/* @k10d FUN_1042399c @ 0x1042399c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_1042399c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d FUN_104239a2 @ 0x104239a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104239a2(int param_1)

{
  *(uint8_t *)(param_1 + 0x28) = 0x68;
  return 0x68;
}

/* @k10d FUN_104239ac @ 0x104239ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_104239ac(int param_1)

{
  return *(uint8_t *)(param_1 + 0x29);
}

/* @k10d FUN_104239b2 @ 0x104239b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after build_menu_with_three_items 0x10423750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104239b2(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x28) = param_2;
  return;
}

/* @k10d process_apex_mode_change @ 0x104239b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Handles APEX mode transitions by updating exposure parameters and dispatching virtual
 *   calls for UI or sensor updates.
 * summary:
 *   The function initializes a static lookup table on first call and processes mode change
 *   events (param_1[5]). It adjusts exposure values (param_1[8] and param_1[9]) based on
 *   the new mode (e.g., 0xd/0xe for Tv/Av adjustments) and calls gui_numeric_set_format to send
 *   data. It also performs virtual calls via menu_item_register to update state, likely for
 *   the OSD or sensor controller, and sets specific flags in the object structure based on
 *   the mode ID.
 * @end */

/* WARNING: Instruction at (ram,0x10423b18) overlaps instruction at (ram,0x10423b16)
    */

__attribute__((noinline, noipa)) cls_1059dd24 * process_apex_mode_change(cls_1059dd24 *param_1,int param_2)

{
  short sVar1;
  uint16_t uVar2;
  char cVar3;
  vfn_menu_rect_t pcVar4;
  uint32_t uVar5;
  int iVar6;
  cls_1059dd24 *pcVar7;
  int iVar8;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_20[8];
    uint8_t pad_0_[14];
    ushort uStack_a;
  } frame_;
  img_proc_subsys_mgr_get_instance();
  if (iRam8001d16c == 0) {
    iRam8001d16c = 1;
    uRam8001d134 = 0x38;
    uRam8001d136 = 0x4e;
    uRam8001d138 = 100;
    uRam8001d13a = 0x7a;
    uRam8001d13c = 0x90;
    uRam8001d13e = 0xa6;
    uRam8001d140 = 0xbc;
    uRam8001d142 = 0xd2;
    uRam8001d144 = 0xe8;
    uRam8001d146 = 0xfe;
    uRam8001d148 = 0x114;
    uRam8001d14a = 0x12a;
    uRam8001d14c = 0x14c;
    uRam8001d14e = 0x156;
    uRam8001d150 = 0x16c;
    uRam8001d152 = 0x182;
    uRam8001d154 = 0x198;
    uRam8001d156 = 0x1ae;
    uRam8001d158 = 0x1c4;
    uRam8001d15a = 0x1da;
    uRam8001d15c = 0x1f0;
    uRam8001d15e = 0x206;
    uRam8001d160 = 0x21c;
    uRam8001d162 = 0x232;
    uRam8001d164 = 0x248;
  }
  *(int *)&param_1->field_0x14 = param_2;
  frame_.uStack_a = 0;
  if (param_1->field_0x18 != 0x1bf0007) goto LAB_10423b02;
  if (*(int *)&param_1->field_0x14 == 0xd) {
    if ((byte)param_1->field_0x20 < 3) {
      param_1->field_0x20 = param_1->field_0x20 + 1;
    }
    else {
      cVar3 = '\0';
LAB_10423ad8:
      param_1->field_0x20 = cVar3;
    }
  }
  else if (*(int *)&param_1->field_0x14 == 0xe) {
    if (param_1->field_0x20 == '\0') {
      cVar3 = '\x03';
    }
    else {
      cVar3 = param_1->field_0x20 + -1;
    }
    goto LAB_10423ad8;
  }
  uVar5 = menu_item_register((int)param_1->field_0x0,0x1bf0009);
  frame_.uStack_a = (ushort)(byte)param_1->field_0x20;
  gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.uStack_a),(uint8_t)(1),(uint8_t)(0));
LAB_10423b02:
  if (param_1->field_0x18 == 0x1bf000c) {
    if (*(int *)&param_1->field_0x14 == 0xd) {
      if (*(int *)&param_1->field_0x24 < 0x78) {
        *(int *)&param_1->field_0x24 = *(int *)&param_1->field_0x24 + 10;
      }
      else {
        *(uint32_t *)&param_1->field_0x24 = 0x78;
      }
    }
    else if (*(int *)&param_1->field_0x14 == 0xe) {
      if (*(int *)&param_1->field_0x24 < -0x77) {
        *(uint32_t *)&param_1->field_0x24 = 0xffffff88;
      }
      else {
        *(int *)&param_1->field_0x24 = *(int *)&param_1->field_0x24 + -10;
      }
    }
    if (*(int *)&param_1->field_0x24 < 0) {
      iVar6 = menu_item_register((int)param_1->field_0x0,0x1bf0017);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      frame_.uStack_a = -(short)*(uint32_t *)&param_1->field_0x24;
    }
    else if (*(int *)&param_1->field_0x24 < 1) {
      iVar6 = menu_item_register((int)param_1->field_0x0,0x1bf0016);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
      iVar6 = menu_item_register((int)param_1->field_0x0,0x1bf0017);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),0);
    }
    else {
      iVar6 = menu_item_register((int)param_1->field_0x0,0x1bf0016);
      (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
      frame_.uStack_a = (ushort)*(uint32_t *)&param_1->field_0x24;
    }
    iVar8 = 0;
    uVar5 = menu_item_register((int)param_1->field_0x0,0x1bf000e);
    gui_numeric_set_format((GuiNumeric *)(uVar5),(uint16_t *)(&frame_.uStack_a),(uint8_t)(3),(uint8_t)(1));
    iVar6 = 0;
    do {
      if ((int)*(short *)(iVar6 + 0x1059dcf0/*ROM*/) == *(int *)&param_1->field_0x24) {
        iVar6 = menu_item_register((int)param_1->field_0x0,0x1bf0011);
        uVar2 = *(uint16_t *)(iVar8 * 2 + -0x7ffe2ecc);
        pcVar4 = *(vfn_menu_rect_t *)(*(int *)(iVar6 + 0xc) + 0xf4);
        sVar1 = *(short *)(*(int *)(iVar6 + 0xc) + 0xf0);
        pcVar4(sVar1 + iVar6,2,uVar2,0x120,(uint16_t)(0x18),(uint16_t)(0x30));
        (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 8),1);
        break;
      }
      iVar6 = iVar6 + 2;
      iVar8 = iVar8 + 1;
    } while (iVar6 < 0x32);
  }
  pcVar7 = param_1;
  if (*(int *)&param_1->field_0x14 == 0x11) {
    *(uint8_t *)&param_1->field_0x2a = 1;
    param_1->field_0x29 = 'P';
    pcVar7 = (cls_1059dd24 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0xc) {
    pcVar7 = (cls_1059dd24 *)get_or_init_sram_object_104248cc();
  }
  iVar6 = *(int *)&param_1->field_0x14;
  if ((((iVar6 == 7) || (iVar6 == 0)) || (iVar6 == 1)) || (iVar6 == 3)) {
    param_1->field_0x29 = -0x74;
    pcVar7 = (cls_1059dd24 *)0x0;
  }
  if ((*(int *)&param_1->field_0x14 == 0x19) || (*(int *)&param_1->field_0x14 == 9)) {
    param_1->field_0x29 = 'P';
    pcVar7 = (cls_1059dd24 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x18) {
    param_1->field_0x29 = -0x4c;
    pcVar7 = (cls_1059dd24 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x2c) {
    param_1->field_0x29 = -0x74;
    pcVar7 = (cls_1059dd24 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 10) {
    param_1->field_0x29 = -0x38;
    pcVar7 = (cls_1059dd24 *)0x0;
  }
  return pcVar7;
}

/* @k10d empty_stub_10423d3c @ 0x10423d3c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after process_apex_mode_change 0x104239b8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_10423d3c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10423d3e @ 0x10423d3e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after process_apex_mode_change 0x104239b8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_10423d3e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_1059dd24_new @ 0x10423d40
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x1059dd24; returns param_1)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059dd24 (vtable 0x1059dd24, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x1059dd24; returns param_1
 * @end */

__attribute__((noinline, noipa)) int cls_1059dd24_new(cls_1059dd24 *param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  
  if ((param_1 != (cls_1059dd24 *)0x0) ||
     (param_1 = (cls_1059dd24 *)heap_alloc((void *)0x2c), param_1 != (cls_1059dd24 *)0x0)) {
    cls_105956e0_new((cls_105956e0 *)param_1);
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dd24/*ROM*/);
    *(uint32_t *)&param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    *(uint32_t *)&param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x29 = '\0';
    *(uint8_t *)&param_1->field_0x2a = 0;
    (*pcRam1059dd38)((int)&param_1->field_0x0 + (int)sRam1059dd34);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj);
    init_object_with_twenty_two_members(param_1,0,r6_in,r7_in);
  }
  return (int)param_1;
}

/* @k10d cls_1059dd24_delete @ 0x10423dca
 * name: verified (structural evidence: stores vtable 0x1059dd24 to *this; heap_free(this) under (param_2 & 1))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059dd24 (vtable 0x1059dd24): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059dd24 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059dd24_delete(cls_1059dd24 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059dd24 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x1059dd24/*ROM*/);
    (*pcRam1059dd48)((int)&param_1->field_0x0 + (int)sRam1059dd44);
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

/* @k10d get_or_init_sram_object_10423e2c @ 0x10423e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_or_init_sram_object_10423e2c(uint32_t param_x0)

{
  if (iRam8001d1a8 == 0) {
    iRam8001d1a8 = 1;
    cls_1059ddb0_new((cls_1059ddb0 *)0x8001d170/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fbdc/*SDRAM*/);
  }
  return 0x8001d170/*SDRAM*/;
}

/* @k10d build_object_hierarchy_10423e64 @ 0x10423e64
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Instantiates a set of objects via a factory, links them into a tree, and registers them
 *   with a container.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with incrementing IDs
 *   (0x1be0001-0x1be001e) to create multiple object instances. It uses
 *   gui_item_add_sub_item and graph_link_nextprev to establish
 *   relationships between these objects, and gui_container_add_child to register them
 *   with a container object (pvVar16). Finally, it calls ui_screen_set_event_ctx to
 *   attach the constructed structure to the parent object passed in param_1.
 * @end */

__attribute__((noinline, noipa)) void build_object_hierarchy_10423e64(cls_1059ddb0 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *iVar6;
  void *pvVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10556b64/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0002,(void *)0x20,(void *)0x198);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0003,(void *)0x80,(void *)0x198);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0004,(void *)0x20,(void *)0x18);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0005,(void *)0x20,(void *)0x60);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0006,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar5, iVar6);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0007,(void *)0x200,(void *)0x60);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0008,(void *)0x218,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar5, iVar6);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0009,(void *)0x1e8,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar5, iVar6);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be000a,(void *)0x20,(void *)0x90);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be000b,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar8, iVar6);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be000c,(void *)0x200,(void *)0x90);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be000d,(void *)0x218,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar8, iVar6);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be000e,(void *)0x1e8,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar8, iVar6);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be000f,(void *)0x20,(void *)0xc0);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0010,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar6);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0011,(void *)0x200,(void *)0xc0);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0012,(void *)0x218,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar6);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0013,(void *)0x1e8,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar6);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0014,(void *)0x20,(void *)0xf0);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0015,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar6);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0016,(void *)0x200,(void *)0xf0);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0017,(void *)0x218,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar6);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0018,(void *)0x1e8,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar6);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be0019,(void *)0x20,(void *)0x120);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be001a,(void *)0x20,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar6);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be001b,(void *)0x200,(void *)0x120);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be001c,(void *)0x218,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar6);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be001d,(void *)0x1e8,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar6);
  pvVar17 = (void *)0x0;
  pvVar18 = (void *)0x0;
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1be001e,0x0,0x0);
  gui_container_add_child(pvVar16,pvVar1,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar2,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar3,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar4,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar5,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar7,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar8,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar9,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar10,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar11,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar12,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar13,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar14,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar15,pvVar17,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar5,(int)pvVar8,0xf,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar5,(int)pvVar14,0x10,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar8,(int)pvVar10,0xf,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar8,(int)pvVar5,0x10,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar12,0xf,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar8,0x10,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar14,0xf,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar10,0x10,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar5,0xf,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar12,0x10,pvVar18);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar16));
  return;
}

/* @k10d set_field_and_call_helper_10424356 @ 0x10424356
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value into the object at offset 0xc and calls a helper with the object
 *   and zero.
 * summary:
 *   Stores param_2 into the 4th word (offset 0xc) of the object pointed to by param_1. Then
 *   calls check_mode_transition_validity with the object pointer and a zero argument. The
 *   callee's role is unknown, so the broader subsystem cannot be determined.
 * @end */

__attribute__((noinline, noipa)) void set_field_and_call_helper_10424356(cls_1059ddb0 *param_1,uint16_t param_2)

{
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}

/* @k10d call_single_helper_1042436a @ 0x1042436a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a thin wrapper that calls update_state_and_notify with no arguments
 *   and immediately returns. It is virtual method slot 7 of class cls_1059ddb0. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

__attribute__((noinline, noipa)) void call_single_helper_1042436a(uint32_t param_x0, uint32_t param_x1)
{
  update_state_and_notify((uint32_t *)(uint32_t)param_x0,(uint32_t)param_x1);
  return;
}

/* @k10d init_five_message_slots @ 0x10424378
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Creates five message objects and stores their handles in consecutive struct fields.
 * summary:
 *   The function iterates over indices 0 through 4. For each index, it calls
 *   get_sysparam_store_instance to obtain a base handle, then calls
 *   read_sysparam_store_entry with that handle and the index to create a specific resource.
 *   The resulting handle is stored in param_1[8+index]. It then calls menu_item_register
 *   with the first field of param_1 and gui_numeric_set_format to register or associate the newly
 *   created handle. The function returns the constant 0x1be0005.
 * @end */

__attribute__((noinline, noipa)) uint32_t init_five_message_slots(cls_1059ddb0 *param_1)

{
  uint32_t uVar1;
  uint16_t uStack_a;
  
  uStack_a = 0;
  uVar1 = get_sysparam_store_instance();
  uVar1 = read_sysparam_store_entry(uVar1,0);
  *(uint32_t *)&param_1->field_0x20 = uVar1;
  uVar1 = menu_item_register((int)param_1->field_0x0,0x1be0007);
  uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x20;
  gui_numeric_set_format((GuiNumeric *)(uVar1),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  uVar1 = get_sysparam_store_instance();
  uVar1 = read_sysparam_store_entry(uVar1,1);
  *(uint32_t *)&param_1->field_0x24 = uVar1;
  uVar1 = menu_item_register((int)param_1->field_0x0,0x1be000c);
  uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x24;
  gui_numeric_set_format((GuiNumeric *)(uVar1),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  uVar1 = get_sysparam_store_instance();
  uVar1 = read_sysparam_store_entry(uVar1,2);
  *(uint32_t *)&param_1->field_0x28 = uVar1;
  uVar1 = menu_item_register((int)param_1->field_0x0,0x1be0011);
  uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x28;
  gui_numeric_set_format((GuiNumeric *)(uVar1),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  uVar1 = get_sysparam_store_instance();
  uVar1 = read_sysparam_store_entry(uVar1,3);
  *(uint32_t *)&param_1->field_0x2c = uVar1;
  uVar1 = menu_item_register((int)param_1->field_0x0,0x1be0016);
  uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x2c;
  gui_numeric_set_format((GuiNumeric *)(uVar1),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  uVar1 = get_sysparam_store_instance();
  uVar1 = read_sysparam_store_entry(uVar1,4);
  *(uint32_t *)&param_1->field_0x30 = uVar1;
  uVar1 = menu_item_register((int)param_1->field_0x0,0x1be001b);
  uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x30;
  gui_numeric_set_format((GuiNumeric *)(uVar1),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  return 0x1be0005;
}

/* @k10d FUN_104244b8 @ 0x104244b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_104244b8(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}

/* @k10d FUN_104244be @ 0x104244be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_104244be(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d FUN_104244c4 @ 0x104244c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104244c4(int param_1)

{
  *(uint8_t *)(param_1 + 0x34) = 0x67;
  return 0x67;
}

/* @k10d FUN_104244ce @ 0x104244ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_104244ce(int param_1)

{
  return *(uint8_t *)(param_1 + 0x35);
}

/* @k10d FUN_104244d4 @ 0x104244d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after init_five_message_slots 0x10424378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104244d4(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x34) = param_2;
  return;
}

/* @k10d update_five_cyclic_counters @ 0x104244da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Increments or decrements five 0-4 cyclic counters in a struct based on event codes and
 *   dispatches the new values.
 * summary:
 *   The function stores param_2 into the struct at offset 0x14. It then checks the struct's
 *   type field (offset 0x18) against five specific values (0x1be0005, 0x1be000a, 0x1be000f,
 *   0x1be0014, 0x1be0019). For each matching type, it adjusts a corresponding counter
 *   (offsets 0x20, 0x24, 0x28, 0x2c, 0x30) by +1 or -1 (wrapping 0-4) if param_2 is 0xd or
 *   0xe, and calls gui_numeric_set_format with the result. Finally, it dispatches based on the
 *   stored event code: if 0x11, it calls set_sysparam_store_entry five times with the
 *   counter values; if 0xc, it calls get_or_init_sram_object_104248cc; otherwise it sets a
 *   byte at offset 0x35 to a value determined by the event code.
 * @end */

/* WARNING: Instruction at (ram,0x1042478e) overlaps instruction at (ram,0x1042478c)
    */

__attribute__((noinline, noipa)) cls_1059ddb0 * update_five_cyclic_counters(cls_1059ddb0 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  cls_1059ddb0 *pcVar3;
  uint16_t uStack_a;
  
  uStack_a = 0;
  *(int *)&param_1->field_0x14 = param_2;
  if (param_1->field_0x18 == 0x1be0005) {
    if (param_2 == 0xd) {
      if (*(int *)&param_1->field_0x20 < 4) {
        iVar1 = *(int *)&param_1->field_0x20 + 1;
      }
      else {
        iVar1 = 0;
      }
LAB_10424520:
      *(int *)&param_1->field_0x20 = iVar1;
    }
    else if (param_2 == 0xe) {
      if (*(int *)&param_1->field_0x20 < 1) {
        iVar1 = 4;
      }
      else {
        iVar1 = *(int *)&param_1->field_0x20 + -1;
      }
      goto LAB_10424520;
    }
    uVar2 = menu_item_register((int)param_1->field_0x0,0x1be0007);
    uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x20;
    gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  }
  if (param_1->field_0x18 == 0x1be000a) {
    if (*(int *)&param_1->field_0x14 == 0xd) {
      if (*(int *)&param_1->field_0x24 < 4) {
        iVar1 = *(int *)&param_1->field_0x24 + 1;
      }
      else {
        iVar1 = 0;
      }
LAB_10424582:
      *(int *)&param_1->field_0x24 = iVar1;
    }
    else if (*(int *)&param_1->field_0x14 == 0xe) {
      if (*(int *)&param_1->field_0x24 < 1) {
        iVar1 = 4;
      }
      else {
        iVar1 = *(int *)&param_1->field_0x24 + -1;
      }
      goto LAB_10424582;
    }
    uVar2 = menu_item_register((int)param_1->field_0x0,0x1be000c);
    uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x24;
    gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  }
  if (param_1->field_0x18 == 0x1be000f) {
    if (*(int *)&param_1->field_0x14 == 0xd) {
      if (*(int *)&param_1->field_0x28 < 4) {
        iVar1 = *(int *)&param_1->field_0x28 + 1;
      }
      else {
        iVar1 = 0;
      }
LAB_104245e4:
      *(int *)&param_1->field_0x28 = iVar1;
    }
    else if (*(int *)&param_1->field_0x14 == 0xe) {
      if (*(int *)&param_1->field_0x28 < 1) {
        iVar1 = 4;
      }
      else {
        iVar1 = *(int *)&param_1->field_0x28 + -1;
      }
      goto LAB_104245e4;
    }
    uVar2 = menu_item_register((int)param_1->field_0x0,0x1be0011);
    uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x28;
    gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  }
  if (param_1->field_0x18 == 0x1be0014) {
    if (*(int *)&param_1->field_0x14 == 0xd) {
      if (*(int *)&param_1->field_0x2c < 4) {
        iVar1 = *(int *)&param_1->field_0x2c + 1;
      }
      else {
        iVar1 = 0;
      }
LAB_10424646:
      *(int *)&param_1->field_0x2c = iVar1;
    }
    else if (*(int *)&param_1->field_0x14 == 0xe) {
      if (*(int *)&param_1->field_0x2c < 1) {
        iVar1 = 4;
      }
      else {
        iVar1 = *(int *)&param_1->field_0x2c + -1;
      }
      goto LAB_10424646;
    }
    uVar2 = menu_item_register((int)param_1->field_0x0,0x1be0016);
    uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x2c;
    gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
  }
  if (param_1->field_0x18 != 0x1be0019) goto LAB_104246d4;
  if (*(int *)&param_1->field_0x14 == 0xd) {
    if (*(int *)&param_1->field_0x30 < 4) {
      iVar1 = *(int *)&param_1->field_0x30 + 1;
    }
    else {
      iVar1 = 0;
    }
LAB_104246a8:
    *(int *)&param_1->field_0x30 = iVar1;
  }
  else if (*(int *)&param_1->field_0x14 == 0xe) {
    if (*(int *)&param_1->field_0x30 < 1) {
      iVar1 = 4;
    }
    else {
      iVar1 = *(int *)&param_1->field_0x30 + -1;
    }
    goto LAB_104246a8;
  }
  uVar2 = menu_item_register((int)param_1->field_0x0,0x1be001b);
  uStack_a = (uint16_t)*(uint32_t *)&param_1->field_0x30;
  gui_numeric_set_format((GuiNumeric *)(uVar2),(uint16_t *)(&uStack_a),(uint8_t)(1),(uint8_t)(0));
LAB_104246d4:
  pcVar3 = param_1;
  if (*(int *)&param_1->field_0x14 == 0x11) {
    uVar2 = get_sysparam_store_instance();
    set_sysparam_store_entry(uVar2,0,*(uint32_t *)&param_1->field_0x20);
    uVar2 = get_sysparam_store_instance();
    set_sysparam_store_entry(uVar2,1,*(uint32_t *)&param_1->field_0x24);
    uVar2 = get_sysparam_store_instance();
    set_sysparam_store_entry(uVar2,2,*(uint32_t *)&param_1->field_0x28);
    uVar2 = get_sysparam_store_instance();
    set_sysparam_store_entry(uVar2,3,*(uint32_t *)&param_1->field_0x2c);
    uVar2 = get_sysparam_store_instance();
    set_sysparam_store_entry(uVar2,4,*(uint32_t *)&param_1->field_0x30);
    param_1->field_0x35 = 0x50;
    pcVar3 = (cls_1059ddb0 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0xc) {
    pcVar3 = (cls_1059ddb0 *)get_or_init_sram_object_104248cc();
  }
  iVar1 = *(int *)&param_1->field_0x14;
  if ((((iVar1 == 7) || (iVar1 == 0)) || (iVar1 == 1)) || (iVar1 == 3)) {
    param_1->field_0x35 = 0x8c;
    pcVar3 = (cls_1059ddb0 *)0x0;
  }
  if ((*(int *)&param_1->field_0x14 == 0x19) || (*(int *)&param_1->field_0x14 == 9)) {
    param_1->field_0x35 = 0x50;
    pcVar3 = (cls_1059ddb0 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x18) {
    param_1->field_0x35 = 0xb4;
    pcVar3 = (cls_1059ddb0 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x2c) {
    param_1->field_0x35 = 0x8c;
    pcVar3 = (cls_1059ddb0 *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 10) {
    param_1->field_0x35 = 200;
    pcVar3 = (cls_1059ddb0 *)0x0;
  }
  return pcVar3;
}

/* @k10d empty_stub_104247d4 @ 0x104247d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after update_five_cyclic_counters 0x104244da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104247d4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104247d6 @ 0x104247d6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after update_five_cyclic_counters 0x104244da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_104247d6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_1059ddb0_new @ 0x104247d8
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x1059ddb0; returns param_1)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ddb0 (vtable 0x1059ddb0, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x1059ddb0; returns param_1
 * @end */

__attribute__((noinline, noipa)) int cls_1059ddb0_new(cls_1059ddb0 *param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  
  if ((param_1 != (cls_1059ddb0 *)0x0) ||
     (param_1 = (cls_1059ddb0 *)heap_alloc((void *)0x38), param_1 != (cls_1059ddb0 *)0x0)) {
    cls_105956e0_new((cls_105956e0 *)param_1);
    param_1->field_0x10 = (uintptr_t)((void *)0x1059ddb0/*ROM*/);
    *(uint32_t *)&param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    *(uint32_t *)&param_1->field_0x20 = 0;
    *(uint32_t *)&param_1->field_0x24 = 0;
    *(uint32_t *)&param_1->field_0x28 = 0;
    *(uint32_t *)&param_1->field_0x2c = 0;
    *(uint32_t *)&param_1->field_0x30 = 0;
    param_1->field_0x34 = 0;
    param_1->field_0x35 = 0;
    (*pcRam1059ddc4)((int)&param_1->field_0x0 + (int)sRam1059ddc0);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj);
    build_object_hierarchy_10423e64(param_1,0,r6_in,r7_in);
  }
  return (int)param_1;
}

/* @k10d cls_1059ddb0_delete @ 0x1042486a
 * name: verified (structural evidence: stores vtable 0x1059ddb0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ddb0 (vtable 0x1059ddb0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ddb0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ddb0_delete(cls_1059ddb0 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059ddb0 *)0x0) {
    param_1->field_0x10 = (uintptr_t)((void *)0x1059ddb0/*ROM*/);
    (*pcRam1059ddd4)((int)&param_1->field_0x0 + (int)sRam1059ddd0);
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

/* @k10d get_or_init_sram_object_104248cc @ 0x104248cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) void * get_or_init_sram_object_104248cc(void)

{
  if (_DAT_8001d1d0/*SDRAM*/ == 0) {
    _DAT_8001d1d0/*SDRAM*/ = 1;
    cls_1059de3c_new((cls_1059de3c *)0x8001d1ac/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fbf0/*SDRAM*/);
  }
  return (void *)0x8001d1ac/*SDRAM*/;
}

/* @k10d build_linked_object_list_104248fe @ 0x104248fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Allocates a sequence of objects by ID and links them into a doubly-linked list.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x10e0001-0x10e0012)
 *   and varying size/offset parameters to create objects. It then uses
 *   gui_item_add_sub_item and graph_link_nextprev to establish forward
 *   and backward links between these objects, forming a list structure. Finally, it
 *   registers the objects with a container via gui_container_add_child and associates
 *   the list head with the class instance via ui_screen_set_event_ctx.
 * @end */

__attribute__((noinline, noipa)) void build_linked_object_list_104248fe(cls_1059de3c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_1054b33c/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0001,(void *)0x20,(void *)0x198);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0002,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0003,(void *)(0),(void *)0x44);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0004,(void *)(0),(void *)0x196);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0005,(void *)(0),(void *)0x44);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0006,(void *)0x80,(void *)0x198);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0008,(void *)200,(void *)0x18);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0009,(void *)0x20,(void *)0x60);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000a,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar9, iVar10);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000b,(void *)0x248,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar9, iVar10);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000c,(void *)0x20,(void *)0x90);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000d,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar10);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000e,(void *)0x248,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar10);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000f,(void *)0x20,(void *)0xc0);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0010,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar10);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0011,(void *)0x248,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar10);
  pvVar14 = (void *)0x0;
  pvVar15 = (void *)0x0;
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0012,0x0,0x0);
  gui_container_add_child(pvVar13,pvVar1,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar2,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar3,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar4,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar5,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar6,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar7,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar8,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar9,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar11,pvVar14,pvVar15);
  gui_container_add_child(pvVar13,pvVar12,pvVar14,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar9,(int)pvVar11,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar9,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar12,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar11,0x10,pvVar15);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar13));
  return;
}

/* @k10d set_field_and_call_helper_10424bde @ 0x10424bde
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Stores a 16-bit value at offset 0xc of the object and calls a helper with the object
 *   and zero.
 * summary:
 *   The function writes param_2 into the 4th word (offset 0xc) of the object pointed to by
 *   param_1. It then calls check_mode_transition_validity, passing the object pointer and
 *   the constant 0. The function is virtual slot 6 of class cls_1059de3c. The role of the
 *   stored field and the helper's behavior are not determinable from the provided
 *   information.
 * @end */

__attribute__((noinline, noipa)) void set_field_and_call_helper_10424bde(cls_1059de3c *param_1,uint16_t param_2)

{
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}

/* @k10d call_single_helper_10424bf2 @ 0x10424bf2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 7) of class cls_1059de3c. It contains no local
 *   logic other than calling update_state_and_notify. The role of the callee is unknown, so
 *   the specific subsystem behavior cannot be determined.
 * @end */

__attribute__((noinline, noipa)) void call_single_helper_10424bf2(uint32_t param_x0, uint32_t param_x1)
{
  update_state_and_notify((uint32_t *)(uint32_t)param_x0,(uint32_t)param_x1);
  return;
}

/* @k10d FUN_10424c00 @ 0x10424c00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10424c00(int param_1)

{
  char cVar1;
  uint32_t uVar2;
  
  cVar1 = *(char *)(param_1 + 0x21);
  if (((cVar1 == '\f') || (cVar1 == 'g')) || (cVar1 == '\b')) {
    uVar2 = 0x10e0009;
  }
  else if (cVar1 == 'h') {
    uVar2 = 0x10e000c;
  }
  else {
    uVar2 = 0x10e000f;
  }
  return uVar2;
}

/* @k10d FUN_10424c30 @ 0x10424c30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_10424c30(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}

/* @k10d FUN_10424c36 @ 0x10424c36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void FUN_10424c36(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d FUN_10424c3c @ 0x10424c3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10424c3c(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0;
  if (*(int *)(param_1 + 0x18) == 0x10e0009) {
    *(uint8_t *)(param_1 + 0x21) = 0x1c;
  }
  else if (*(int *)(param_1 + 0x18) == 0x10e000f) {
    *(uint8_t *)(param_1 + 0x21) = 0x1d;
  }
  return *(uint8_t *)(param_1 + 0x21);
}

/* @k10d FUN_10424c6e @ 0x10424c6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10424c6e(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}

/* @k10d FUN_10424c74 @ 0x10424c74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 099_settings_menu_ui (address-natural: after call_single_helper_10424bf2 0x10424bf2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10424c74(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}

/* @k10d dispatch_mode_transition_10424c7a @ 0x10424c7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10424d24) overlaps instruction at (ram,0x10424d22)
    */

__attribute__((noinline, noipa)) cls_1059de3c * dispatch_mode_transition_10424c7a(cls_1059de3c *param_1,int param_2)

{
  int iVar1;
  cls_1059de3c *pcVar2;
  
  *(int *)&param_1->field_0x14 = param_2;
  pcVar2 = param_1;
  if (param_2 == 0x27) {
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xb0);
    if (iVar1 == 0) {
      pcVar2 = (cls_1059de3c *)initialize_singleton_object_103d4044();
    }
    else {
      pcVar2 = (cls_1059de3c *)get_or_init_sram_object_103c0f94();
    }
  }
  if (*(int *)&param_1->field_0x14 == 0x28) {
    pcVar2 = (cls_1059de3c *)get_or_init_singleton_object_103c74d0();
  }
  if (*(int *)&param_1->field_0x14 == 0x25) {
    pcVar2 = (cls_1059de3c *)get_or_init_singleton_object_103c8200();
    param_1->field_0x18 = 0x10e000c;
  }
  if (*(int *)&param_1->field_0x14 == 0x26) {
    pcVar2 = (cls_1059de3c *)init_singleton_object_103cc008();
    param_1->field_0x18 = 0x10e000c;
  }
  iVar1 = *(int *)&param_1->field_0x14;
  if ((((iVar1 == 7) || (iVar1 == 0)) || (iVar1 == 1)) || (iVar1 == 3)) {
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059de3c *)0x0;
  }
  if ((*(int *)&param_1->field_0x14 == 0x19) || (*(int *)&param_1->field_0x14 == 9)) {
    param_1->field_0x22 = 0x50;
    pcVar2 = (cls_1059de3c *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x18) {
    param_1->field_0x22 = 0xb4;
    pcVar2 = (cls_1059de3c *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 0x2c) {
    param_1->field_0x22 = 0x8c;
    pcVar2 = (cls_1059de3c *)0x0;
  }
  if (*(int *)&param_1->field_0x14 == 10) {
    param_1->field_0x22 = 200;
    pcVar2 = (cls_1059de3c *)0x0;
  }
  if (param_1->field_0x18 == 0x10e0009) {
    if (*(int *)&param_1->field_0x14 == 0x10) {
      pcVar2 = (cls_1059de3c *)init_singleton_object_103cc008();
    }
    else if (*(int *)&param_1->field_0x14 == 0xd) {
      pcVar2 = (cls_1059de3c *)get_or_init_sram_object_10423e2c((uint32_t)(pcVar2));
    }
  }
  if ((param_1->field_0x18 == 0x10e000c) && (*(int *)&param_1->field_0x14 == 0xd)) {
    pcVar2 = (cls_1059de3c *)get_or_init_sram_object_104231ce();
  }
  if (param_1->field_0x18 == 0x10e000f) {
    if (*(int *)&param_1->field_0x14 == 0xf) {
      pcVar2 = (cls_1059de3c *)get_or_init_singleton_object_103c8200();
    }
    else if (*(int *)&param_1->field_0x14 == 0xd) {
      pcVar2 = (cls_1059de3c *)get_or_create_sram_object_10424eda();
    }
  }
  if ((*(int *)&param_1->field_0x14 == 0xc) || (*(int *)&param_1->field_0x14 == 0x11)) {
    param_1->field_0x22 = 0x50;
    pcVar2 = (cls_1059de3c *)0x0;
  }
  return pcVar2;
}

/* @k10d empty_stub_10424df8 @ 0x10424df8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_mode_transition_10424c7a 0x10424c7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_10424df8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10424dfa @ 0x10424dfa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 099_settings_menu_ui (address-natural: after dispatch_mode_transition_10424c7a 0x10424c7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_10424dfa(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_1059de3c_new @ 0x10424dfc
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x1059de3c; returns param_1)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059de3c (vtable 0x1059de3c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x1059de3c; returns param_1
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) int cls_1059de3c_new(cls_1059de3c *param_1,uint32_t param_2,void *r6_in,void *r7_in)

{
  
  if ((param_1 != (cls_1059de3c *)0x0) ||
     (param_1 = (cls_1059de3c *)heap_alloc((void *)0x24), param_1 != (cls_1059de3c *)0x0)) {
    cls_105956e0_new((cls_105956e0 *)param_1);
    param_1->field_0x10 = (uintptr_t)(&DAT_1059de3c/*ROM*/);
    *(uint32_t *)&param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x21 = 0;
    param_1->field_0x22 = 0;
    (*_DAT_1059de50/*ROM*/)((int)&param_1->field_0x0 + (int)_DAT_1059de4c/*ROM*/);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj);
    build_linked_object_list_104248fe(param_1,0,r6_in,r7_in);
  }
  return (int)param_1;
}

