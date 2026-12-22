/* ConsoleUartDriverOps (48 flat C console UART driver helpers) */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "display_channel_manager.h"
#include "console_uart_driver_ops.h"

/* @k10d FUN_103b6408 @ 0x103b6408
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 051_console_uart_driver (address-natural: after initialize_ui_menu_item 0x103b6176)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cuart_FUN_103b6408(int param_1)

{
  return *(char *)(param_1 + 0x57) == '\0';
}

/* @k10d FUN_103b8a7a @ 0x103b8a7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 051_console_uart_driver (address-natural: after copy_word_from_helper 0x103b8a54)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cuart_FUN_103b8a7a(int param_1,int param_2,uint32_t param_3)

{
  if (param_2 == 0x50001) {
    *(uint32_t *)(param_1 + 0x60) = param_3;
  }
  return 1;
}

/* @k10d build_object_tree_with_18_nodes @ 0x103b7782
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "shooting_mode_ctx_ops.h"
#include "shooting_ctrl_ops_a.h"
#include "shooting_ctrl_ops_b.h"

void cuart_build_object_tree_with_18_nodes(cls_1056ac8c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  
  param_1->field_0x4 = 1;
  pvVar1 = (void *)gui_factory_get_instance();
  gui_factory_register_info_table(pvVar1,(uint *)0x1056aed8/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0000,0,0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0001,0,0);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0002,0,0);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0003,(void *)0x20,(void *)0x78);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0004,(void *)0x20,(void *)0x78);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0005,(void *)0x20,(void *)0x78);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0006,(void *)0x20,(void *)0x78);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0007,(void *)0x20,(void *)0x78);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0008,(void *)0x20,(void *)0x78);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0009,(void *)0x20,(void *)0x78);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000a,(void *)0x20,(void *)0x78);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000b,(void *)0x20,(void *)0x78);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000c,(void *)0x20,(void *)0x90);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000e,(void *)0xb0,(void *)0xd8);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0010,(void *)0xb0,(void *)0x108);
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000f,(void *)0xb0,(void *)0xd8);
  pvVar18 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000d,(void *)0x20,(void *)0xa8);
  pvVar19 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0011,(void *)0x1b8,(void *)0x198);
  pvVar21 = (void *)0x198;
  pvVar1 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0012,(void *)0x200,(void *)(0x198));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar9),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar10),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar11),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar12),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar13),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar14),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar18),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar9),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar10),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar11),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar12),0x90,1);
  pvVar20 = (void *)0x1;
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar13),0x90,0x1);
  gui_container_add_child(pvVar4,pvVar18,pvVar20,pvVar21);
  gui_container_add_child(pvVar4,pvVar19,pvVar20,pvVar21);
  gui_container_add_child(pvVar4,pvVar1,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar5,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar6,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar7,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar8,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar9,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar10,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar11,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar12,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar13,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar14,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar4,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar17,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar15,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar16,pvVar20,pvVar21);
  gui_container_add_child(pvVar2,pvVar3,pvVar20,pvVar21);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)&param_1->field5_0x8,pvVar2);
  return;
}

/* @k10d call_single_helper_103b692e @ 0x103b692e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to invoke_virtual_slot_two_1039fd58 with no
 *   arguments and no local state manipulation. It acts as a thin wrapper or trampoline to
 *   the callee. No camera-specific behavior or side effects are visible in this function's
 *   own code.
 * @end */

void cuart_call_single_helper_103b692e(cls_10566724 *param_1,uint32_t param_2,uint32_t param_3)

{
  invoke_virtual_slot_two_1039fd58((cls_1056ac8c *)param_1,param_2,param_3);
  return;
}

/* @k10d call_single_helper_103b7eb8 @ 0x103b7eb8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to clear_struct_field_at_offset_8 with no
 *   arguments and no local state manipulation. It acts as a thin wrapper or trampoline to
 *   the callee. No camera-specific behavior or side effects are visible in this function's
 *   own code.
 * @end */

void cuart_call_single_helper_103b7eb8(cls_1056ac8c *param_1)

{
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return;
}

/* @k10d check_state_and_dispatch_event @ 0x103b7ec6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Checks a state field at offset 0x40 and either returns true, dispatches a virtual
 *   event, or calls a helper.
 * summary:
 *   Reads an integer from param_1 + 0x40. If the value is 3, 9, or 0x65, it returns 1. If
 *   the value is 100, it performs a virtual call via the vtable at param_1 + 0x2c (slot 2)
 *   with arguments 0x1120009 and 0, then returns 0. Otherwise, it calls
 *   toggle_object_state_flags with param_1 and 0, and returns 0.
 * @end */

uint32_t cuart_check_state_and_dispatch_event(cls_1056ac8c *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)&param_1->field_0x40;
  if (((iVar1 == 3) || (iVar1 == 9)) || (iVar1 == 0x65)) {
    uVar2 = 1;
  }
  else if (iVar1 == 100) {
    iVar1 = *(int *)param_1->field_0x2c;
    (((vtbl_entry*)(iVar1))[2].fn)
              ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120009,0);
    uVar2 = 0;
  }
  else {
    cuart_toggle_object_state_flags(param_1,0);
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d clear_flag_and_invoke_virtual_103b7586 @ 0x103b7586
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "ui_screen_base.h"

uint32_t cuart_clear_flag_and_invoke_virtual_103b7586(cls_10566724 *param_1,int param_2)

{
  int iVar1;
  
  if ((((param_1->field_0x54 != '\0') && (param_2 == 0x1160002)) &&
      (param_1->field_0x54 = 0, param_1->field_0x55 == '\0')) && (param_1->field_0x54 == '\0')) {
    iVar1 = menu_item_register((int)&param_1->field5_0x8,0x2030059);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
    iVar1 = menu_item_register((int)&param_1->field5_0x8,0x203005b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
  }
  return 0;
}

/* @k10d clear_flag_and_invoke_virtual_slot @ 0x103b693c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "ui_screen_base.h"

void cuart_clear_flag_and_invoke_virtual_slot(int param_1)

{
  int iVar1;
  
  if ((*(char *)(param_1 + 0x55) != '\0') &&
     (*(uint8_t *)(param_1 + 0x55) = 0, *(char *)(param_1 + 0x54) == '\0')) {
    iVar1 = menu_item_register(param_1 + 8,0x2030059);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
    iVar1 = menu_item_register(param_1 + 8,0x203005b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
  }
  return;
}

/* @k10d cls_10566724_delete @ 0x103b4f00
 * name: verified (structural evidence: stores vtable 0x10566724 to *this; heap_free(this) under (param_2 & 1))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10566724 (vtable 0x10566724): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10566724 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "object_base.h"
#include "menu_state_iface.h"
#include "ui_screen_base.h"

void cuart_cls_10566724_delete(cls_10566724 *param_1,uint param_2)

{
  if (param_1 != (cls_10566724 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x10566724/*ROM*/);
    *(uint32_t *)&param_1->field_0x40 = 0x105667c4/*ROM*/;
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    param_1->field_0x0 = (uintptr_t)((void *)0x105643d0/*ROM*/);
    ui_screen_delete((UiScreenBase *)(uintptr_t)(cls_105b4254 *)&param_1->field5_0x8,2);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_10566724_new @ 0x103b4e8e
 * name: verified (structural evidence: heap_alloc(0x60) when NULL; stores vtable 0x10566724; returns param_1)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10566724 (vtable 0x10566724, 0x60 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x60) when NULL; stores vtable 0x10566724; returns param_1
 * @end */

#include "object_base.h"
uint32_t * cuart_cls_10566724_new(cls_10566724 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x60), param_1 != (uint32_t *)0x0)) {
    cls_105643d0_new((void *)param_1);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x10)));
    *param_1 = 0x10566724/*ROM*/;
    param_1[0x10] = 0x105667c4/*ROM*/;
    initialize_lens_update_object((char *)(param_1 + 0x11),0x10);
    *(uint8_t *)(param_1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + 0x55) = 0;
    *(uint8_t *)((int)param_1 + 0x56) = 0;
    *(uint8_t *)((int)param_1 + 0x57) = 0;
    *(uint8_t *)(param_1 + 0x16) = 0;
    param_1[0x17] = 0;
  }
  return param_1;
}

/* @k10d cls_1056ac8c_delete @ 0x103b773e
 * name: verified (structural evidence: stores vtable 0x1056ac8c to *this; heap_free(this) under (param_2 & 1))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1056ac8c (vtable 0x1056ac8c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1056ac8c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "menu_state_iface.h"
#include "ui_screen_base.h"

void cuart_cls_1056ac8c_delete(cls_1056ac8c *param_1,uint param_2)

{
  if (param_1 != (cls_1056ac8c *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105643d0/*ROM*/;
    ui_screen_delete((UiScreenBase *)(uintptr_t)(cls_105b4254 *)&param_1->field5_0x8,2);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1056ac8c_new @ 0x103b76fe
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x1056ac8c; returns param_1)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1056ac8c (vtable 0x1056ac8c, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x1056ac8c; returns param_1
 * @end */

cls_105643d0 * cuart_cls_1056ac8c_new(cls_1056ac8c *param_1)

{
  if ((param_1 != (cls_1056ac8c *)0x0) ||
     (param_1 = (cls_1056ac8c *)heap_alloc((void *)0x48), (cls_105643d0 *)param_1 != (cls_105643d0 *)0x0)) {
    cls_105643d0_new((cls_105643d0 *)param_1);
    ((cls_105643d0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x1056ac8c/*ROM*/);
    *(uint32_t *)&((cls_105643d0 *)param_1)->field40_0x40 = 0x3;   /* stock: one word store */
    *(uint32_t *)&((cls_105643d0 *)param_1)->field44_0x44 = 0;
  }
  return (cls_105643d0 *)param_1;
}

/* @k10d cls_1056b154_delete @ 0x103b86f2
 * name: verified (structural evidence: stores vtable 0x1056b154 to *this; heap_free(this) under (param_2 & 1))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1056b154 (vtable 0x1056b154): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1056b154 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cuart_cls_1056b154_delete(cls_1056b154 *param_1,uint param_2)

{
  if (param_1 != (cls_1056b154 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1056b154/*ROM*/;
    *(uint32_t *)&param_1->field_0x4 = (uint32_t)&DAT_1056b1dc/*ROM*/;
    *(uint32_t *)&param_1->field_0x8 = (uint32_t)&DAT_1056b204/*ROM*/;
    cls_10559fc0_delete((cls_10559fc0 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1056b154_new @ 0x103b86aa
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x1056b154; returns param_1)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1056b154 (vtable 0x1056b154, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x1056b154; returns param_1
 * @end */

cls_1056b154 * cuart_cls_1056b154_new(cls_1056b154 *param_1)

{
  if ((param_1 != (cls_1056b154 *)0x0) ||
     (param_1 = (cls_1056b154 *)heap_alloc((void *)0x28), param_1 != (cls_1056b154 *)0x0)) {
    cls_10559fc0_new((cls_10559fc0 *)param_1);
    param_1->field_0x0 = (uint32_t)&DAT_1056b154/*ROM*/;
    param_1->field_0x4 = (uint32_t)&DAT_1056b1dc/*ROM*/;
    param_1->field_0x8 = (uint32_t)&DAT_1056b204/*ROM*/;
  }
  return param_1;
}

/* @k10d cls_10594c54_delete @ 0x103b898a
 * name: verified (structural evidence: stores vtable 0x10594c54 to *this; heap_free(this) under (param_2 & 1))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10594c54 (vtable 0x10594c54): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10594c54 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "rtos_event_flag.h"
#include "rtos_alarm.h"

/* WARNING: Struct "cls_1059e128": ignoring overlapping field "field_0x8" */

void cuart_cls_10594c54_delete(cls_10594c54 *param_1,uint param_2)

{
  if (param_1 != (cls_10594c54 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x10594c54/*ROM*/);
    param_1->field_0x4 = (uintptr_t)((void *)0x10594d24/*ROM*/);
    param_1->field_0x18 = (uintptr_t)((void *)0x10594d44/*ROM*/);
    param_1->field_0x2c = (uintptr_t)((void *)0x10594d74/*ROM*/);
    param_1->field_0x30 = (uintptr_t)((void *)0x10594d8c/*ROM*/);
    param_1->field_0x34 = (uintptr_t)((void *)0x10594dac/*ROM*/);
    param_1->field_0x44 = 0x10594dec/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x48), 2);
    rtos_alarm_delete((RtosAlarm *)(&param_1->field_0x40),0);
    cls_1059e128_delete((cls_1059e128 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_10594c54_new @ 0x103b88dc
 * name: verified (structural evidence: heap_alloc(0x6c) when NULL; stores vtable 0x10594c54; returns param_1)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10594c54 (vtable 0x10594c54, 0x6c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x6c) when NULL; stores vtable 0x10594c54; returns param_1
 * @end */
#include "rtos_event_flag.h"
#include "rtos_alarm.h"

/* WARNING: Struct "cls_1059e128": ignoring overlapping field "field_0x8" */

cls_1059e128 * cuart_cls_10594c54_new(cls_10594c54 *param_1)

{
  if ((param_1 != (cls_10594c54 *)0x0) || (param_1 = (cls_10594c54 *)heap_alloc((void *)0x6c), (cls_1059e128 *)param_1 != (cls_1059e128 *)0x0)) {
    cls_1059e128_new((cls_1059e128 *)param_1);
    rtos_alarm_new((RtosAlarm *)&((cls_1059e128 *)param_1)->field_0x40);
    ((cls_1059e128 *)param_1)->field_0x0 = (uintptr_t)((void *)0x10594c54/*ROM*/);
    ((cls_1059e128 *)param_1)->field_0x4 = (uintptr_t)((void *)0x10594d24/*ROM*/);
    ((cls_1059e128 *)param_1)->field_0x18 = (uintptr_t)((void *)0x10594d44/*ROM*/);
    ((cls_1059e128 *)param_1)->field_0x2c = (uintptr_t)((void *)0x10594d74/*ROM*/);
    ((cls_1059e128 *)param_1)->field_0x30 = (uintptr_t)((void *)0x10594d8c/*ROM*/);
    ((cls_1059e128 *)param_1)->field_0x34 = (uintptr_t)((void *)0x10594dac/*ROM*/);
    ((cls_1059e128 *)param_1)->field_0x44 = (uintptr_t)((void *)0x10594dec/*ROM*/);
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)&((cls_1059e128 *)param_1)->field_0x48));
    ((cls_1059e128 *)param_1)->field_0x50 = (uintptr_t)((void *)0x0);
    ((cls_1059e128 *)param_1)->field_0x54 = 0;
    ((cls_1059e128 *)param_1)->field_0x58 = 0;
    *(uint16_t *)&((cls_1059e128 *)param_1)->field_0x5c = 0;
    ((cls_1059e128 *)param_1)->field_0x60 = 0;
    ((cls_1059e128 *)param_1)->field46_0x64 = '\0';
    ((cls_1059e128 *)param_1)->field_0x65 = '\0';
    ((cls_1059e128 *)param_1)->field_0x68 = 0;
  }
  return (cls_1059e128 *)param_1;
}

/* @k10d copy_word_from_helper @ 0x103b8a54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Copies a 32-bit word from offset 0xc of a helper-returned pointer into offset 0x68 of
 *   the object.
 * summary:
 *   Calls camera_settings_mgr_get_instance to obtain a pointer, reads the dword at
 *   offset 0xc of that pointer, and stores it at offset 0x68 of the object passed in
 *   param_1. Returns 1 unconditionally. The role of camera_settings_mgr_get_instance
 *   and the meaning of the copied value are not determinable from the available
 *   information.
 * @end */
#include "camera_settings_mgr.h"

uint32_t cuart_copy_word_from_helper(cls_10594c54 *param_1)

{
  int iVar1;
  
  iVar1 = camera_settings_mgr_get_instance();
  param_1->field_0x68 = *(uint32_t *)(iVar1 + 0xc);
  return 1;
}

/* @k10d create_and_register_ten_objects @ 0x103b873c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x24, creates ten objects with sequential IDs, and
 *   registers each with a common handler.
 * summary:
 *   The function calls gui_factory_register_info_table to initialize a sub-object at offset
 *   0x24 of param_1. It then calls gui_factory_create_component ten times with sequential IDs
 *   (0x3180000-0x3180009) and varying size/offset parameters to create object handles. Each
 *   handle is passed to gui_container_add_child along with a fixed pointer and size
 *   0x198. Finally, it calls ui_screen_set_event_ctx to associate the first object
 *   with the main object.
 * @end */
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void cuart_create_and_register_ten_objects(cls_1056b154 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  uint8_t *puVar11;
  void *pvVar12;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1056b078/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180001,(void *)0xe0,(void *)0x78);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180002,(void *)0x128,(void *)0x78);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180003,(void *)0xe0,(void *)0xc0);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180004,(void *)0x170,(void *)0xc0);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180005,(void *)0x68,(void *)0xb4);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180006,(void *)0x110,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180007,(void *)0x1b8,(void *)0xb4);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180008,(void *)0x20,(void *)0x198);
  pvVar12 = (void *)0x198;
  puVar11 = (uint8_t *)0x80;
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3180009,(void *)0x80,(void *)0x198);
  gui_container_add_child(pvVar1,pvVar2,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar3,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar4,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar5,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar6,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar7,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar8,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar9,puVar11,pvVar12);
  gui_container_add_child(pvVar1,pvVar10,puVar11,pvVar12);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}

/* @k10d dispatch_event_if_flag_clear_103b68e6 @ 0x103b68e6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Checks a byte flag at offset 0x57 and dispatches an event via a virtual call or direct
 *   function call if the flag is zero.
 * summary:
 *   The function first checks if the byte at param_1 + 0x57 is zero. If so, and if param_2
 *   is 0x1a, it sets the flag to 1 and invokes a virtual method (slot 0x74/8) with
 *   arguments 0x1120004 and 0. It then unconditionally calls the function at 0x1039fe1a
 *   with the original parameters. The specific role of the event or subsystem is not
 *   determinable from the provided pseudocode and lack of named callees.
 * @end */

void cuart_dispatch_event_if_flag_clear_103b68e6(cls_10566724 *param_1,int param_2)

{
  if (param_1->field_0x57 == '\0') {
    if (param_2 == 0x1a) {
      param_1->field_0x57 = '\x01';
      (((vtbl_entry*)(param_1->field_0x0))[14].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x1120004,0);
    }
    empty_stub_1039fe1a((uint32_t)(param_1), (uint32_t)(param_2));
  }
  return;
}

/* @k10d dispatch_event_with_state_flag @ 0x103b67d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */

void cuart_dispatch_event_with_state_flag(cls_10566724 *param_1,uint param_2,uint32_t param_3)

{
  bool bVar1;
  uint32_t uVar2;
  int iVar3;
  
  dispatch_event_0x29_via_vtable((cls_105643d0 *)param_1,param_2,param_3);
  uVar2 = 0;
  if (param_1->field_0x57 != '\0') {
    return;
  }
  if (param_2 == 0xd) {
    if (((param_1->field_0x30 != 0x203000a) ||
        (iVar3 = check_setting_0xbb_is_one(param_1->field_0x28), iVar3 != 0)) &&
       ((param_1->field_0x56 == '\0' || (iVar3 = check_value_in_range_9_to_11(param_1->field_0x28), iVar3 == 0)))) {
      uVar2 = 0x1120009;
      goto LAB_103b68c6;
    }
LAB_103b68c0:
    bVar1 = true;
  }
  else if (param_2 < 0xe) {
    if (param_2 == 3) goto LAB_103b68c0;
    if (param_2 < 4) {
      if (param_2 == 0) goto LAB_103b684a;
      bVar1 = true;
    }
    else {
      if (param_2 == 7) goto LAB_103b68c0;
      if (param_2 == 9) goto LAB_103b684a;
      if (param_2 == 0xc) {
        iVar3 = *(uint32_t *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar3))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar3))[2].adj,0x1120066,0);
        bVar1 = true;
      }
      else {
        bVar1 = true;
      }
    }
  }
  else {
    if (param_2 != 0x1a) {
      if (param_2 < 0x1b) {
        if (param_2 == 0x11) {
          uVar2 = 0x1120001;
          bVar1 = false;
        }
        else {
          if ((param_2 == 0x18) || (param_2 == 0x19)) goto LAB_103b684a;
          bVar1 = true;
        }
        goto LAB_103b68c2;
      }
      if (((param_2 == 0x1b) || (param_2 == 0x1c)) || (param_2 != 0x2c)) goto LAB_103b68c0;
    }
LAB_103b684a:
    uVar2 = 0x1120004;
    bVar1 = false;
  }
LAB_103b68c2:
  if (bVar1) {
    return;
  }
LAB_103b68c6:
  param_1->field_0x57 = '\x01';
  (((vtbl_entry*)(param_1->field_0x0))[14].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,uVar2,0);
  return;
}

/* @k10d dispatch_event_with_status @ 0x103b69d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Checks a status via a helper and dispatches a virtual call with a success/failure flag.
 * summary:
 *   The function initializes a local stack structure and calls
 *   configure_pipeline_with_settings to check a status. Based on the return value, it
 *   either calls a virtual method with 0 (failure) or copies three fields from a pointer at
 *   param_1+0x3c into param_1+0x44..0x4c and calls the virtual method with 1 (success). It
 *   also manipulates an object at param_1+8 via ui_screen_request_sync_code4 and
 *   ui_screen_dispatch_state_update.
 * @end */
#include "gui_box.h"
#include "ui_screen_base.h"

void cuart_dispatch_event_with_status(int param_1,uint8_t param_2)

{
  struct {
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint32_t uStack_18;
    uint8_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  int iVar2;
  void *pvVar3;
  _cfg_1c.uStack_14 = 0;
  _cfg_1c.uStack_10 = 0;
  _cfg_1c.uStack_c = 0;
  _cfg_1c.uStack_1c = 0;
  _cfg_1c.uStack_18 = *(uint32_t *)(param_1 + 0x3c);
  pvVar3 = (void *)(param_1 + 8);
  _cfg_1c.uStack_1b = param_2;
  puVar1 = (uint32_t *)menu_item_register((int)pvVar3,0x2030005);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)pvVar3);
  ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)pvVar3,1);
  iVar2 = configure_pipeline_with_settings(*(uint32_t *)(param_1 + 0x38),&_cfg_1c.uStack_1c);
  if (iVar2 == 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)pvVar3,0);
    (((vtbl_entry*)(puVar1[3]))[1].fn)((int)*(short *)(puVar1[3] + 8) + (int)puVar1,0);
  }
  else {
    *(uint32_t *)(param_1 + 0x44) = *(uint32_t *)(*(int *)(param_1 + 0x3c) + 4);
    *(uint32_t *)(param_1 + 0x48) = *(uint32_t *)(*(int *)(param_1 + 0x3c) + 8);
    *(uint32_t *)(param_1 + 0x4c) = *(uint32_t *)(*(int *)(param_1 + 0x3c) + 0xc);
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)pvVar3,0);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)pvVar3);
    gui_box_set_fill_color((GuiBox *)(void *)(puVar1),0x44 + (uint32_t)param_1);
    (((vtbl_entry*)(puVar1[3]))[1].fn)((int)*(short *)(puVar1[3] + 8) + (int)puVar1,1);
  }
  return;
}

/* @k10d dispatch_mode_change_event_103b65d0 @ 0x103b65d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103b6622) overlaps instruction at (ram,0x103b6620)
    */

void cuart_dispatch_mode_change_event_103b65d0(cls_10566724 *param_1,uint32_t param_2)

{
  bool bVar1;
  uint32_t uVar_setting;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  
  if (param_1->field_0x57 != '\0') {
    return;
  }
  iVar4 = *(uint32_t *)(param_1->field_0x2c);
  (((vtbl_entry*)(iVar4))[2].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar4))[2].adj,0x1120065,0);
  bVar1 = false;
  param_1->field_0x30 = param_2;
  uVar3 = 0;
  switch(param_2) {
  case 0x203000a:
    uVar3 = 0;
    cuart_set_object_and_three_substates(param_1,0);
    bVar1 = true;
    break;
  case 0x203000b:
    uVar3 = 1;
    goto LAB_103b6736;
  case 0x203000c:
    uVar3 = 2;
    goto LAB_103b6736;
  case 0x203000d:
    uVar3 = 3;
    iVar4 = 0;
    goto LAB_103b66ae;
  case 0x203000e:
    uVar3 = get_setting_by_mode_flag_104f08ac(param_1->field_0x28);
    iVar4 = 1;
    goto LAB_103b66ae;
  case 0x203000f:
  case 0x2030014:
  case 0x2030015:
  case 0x2030016:
  case 0x203001a:
  case 0x203001b:
  case 0x203001c:
    break;
  case 0x2030010:
    uVar3 = 7;
    iVar4 = 0;
LAB_103b66ae:
    cuart_invoke_virtual_slot_two_103b70ce(param_1,iVar4);
    bVar1 = true;
    break;
  case 0x2030011:
    uVar3 = 8;
    goto LAB_103b6736;
  case 0x2030012:
    uVar3 = 9;
    if (param_1->field_0x56 != '\0') {
      iVar4 = menu_item_register((int)&param_1->field5_0x8,0x2030050);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),0);
    }
    cuart_set_object_and_three_substates(param_1,0);
    bVar1 = false;
    goto LAB_103b6764;
  case 0x2030013:
    cuart_set_object_and_three_substates(param_1,1);
    uVar3 = get_setting_by_mode_flag_104f0946(param_1->field_0x28);
    iVar4 = menu_item_register((int)&param_1->field5_0x8,0x2030033);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
LAB_103b6736:
    bVar1 = true;
    break;
  case 0x2030017:
    uVar3 = 4;
    set_setting_based_on_flag_104f0860(param_1->field_0x28,4);
    goto LAB_103b66a2;
  case 0x2030018:
    uVar3 = 5;
    set_setting_based_on_flag_104f0860(param_1->field_0x28,5);
    goto LAB_103b66a2;
  case 0x2030019:
    uVar3 = 6;
    set_setting_based_on_flag_104f0860(param_1->field_0x28,6);
LAB_103b66a2:
    cuart_invoke_virtual_slot_two_with_flags((int)param_1,(int)uVar3);
    bVar1 = false;
    goto LAB_103b6764;
  case 0x203001d:
    uVar3 = 0xc;
    uVar2 = 0xc;
    goto LAB_103b674a;
  case 0x203001e:
    uVar3 = 0xd;
    uVar2 = 0xd;
    goto LAB_103b674a;
  case 0x203001f:
    uVar3 = 0xe;
    uVar2 = 0xe;
LAB_103b674a:
    bVar1 = true;
    set_setting_by_index_check(param_1->field_0x28,uVar2);
    cuart_dispatch_virtual_slot_two_103b6fe0(param_1);
    break;
  default:
    uVar3 = 0;
  }
  bVar1 = !bVar1;
LAB_103b6764:
  if (!bVar1) {
    if ((*(char *)&param_1->field_0x58 == '\0') &&
       (iVar4 = *(int *)&param_1->field_0x5c + 1, *(int *)&param_1->field_0x5c = iVar4, iVar4 == 2))
    {
      *(uint8_t *)&param_1->field_0x58 = 1;
      ui_screen_process_pair_array();
    }
    set_setting_based_on_check(param_1->field_0x28,uVar3);
    uVar_setting = read_setting_by_index(param_1->field_0x28,uVar3);
    uVar2 = get_setting_by_index_and_mode(param_1->field_0x28,uVar3);
    set_mode_dependent_settings(param_1->field_0x28,uVar_setting,uVar2,uVar3);
    cuart_dispatch_viewfinder_update((int)param_1,uVar3);
  }
  return;
}

/* @k10d dispatch_mode_change_event_103b8432 @ 0x103b8432
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "ui_screen_base.h"

void cuart_dispatch_mode_change_event_103b8432(cls_1056ac8c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)&param_1->field_0x40;
  if (((iVar1 == 3) || (iVar1 == 9)) || (iVar1 == 0x65)) {
    iVar1 = get_setting_delay_ms_104f1820(param_1->field_0x28);
    if (iVar1 != 0) {
      (((vtbl_entry*)(param_1->field_0x0))[14].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x112000b,0);
    }
  }
  else if (((((iVar1 == 1) || (iVar1 == 2)) || ((iVar1 == 4 || ((iVar1 == 5 || (iVar1 == 8)))))) ||
           (iVar1 == 7)) || (iVar1 == 6)) {
    /* Bug #18: field_0x2c is a pointer to cls_10564150; load its vtable *(int *)(param_1->field_0x2c). */
    iVar1 = *(int *)(param_1->field_0x2c);
    (((vtbl_entry*)(iVar1))[2].fn)
              ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120065,0);
    iVar1 = ui_screen_init_sram_block();
    if (iVar1 == 0) {
      cuart_toggle_object_state_flags(param_1,1);
    }
  }
  return;
}

/* @k10d dispatch_mode_event_by_state @ 0x103b7f10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103b7f56) overlaps instruction at (ram,0x103b7f54)
    */

void cuart_dispatch_mode_event_by_state(cls_1056ac8c *param_1,uint param_2,uint32_t param_3)

{
  bool bVar1;
  uint32_t uVar2;
  int iVar3;
  void *puVar4;
  
  dispatch_event_0x29_via_vtable((cls_105643d0 *)param_1,param_2,param_3);
  uVar2 = 0;
  if (param_2 == 0xc) {
    iVar3 = *(int *)(param_1->field_0x2c);
    (((vtbl_entry*)(iVar3))[2].fn)
              ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar3))[2].adj,0x1120066,0);
  }
  iVar3 = *(int *)&param_1->field_0x40;
  if (((iVar3 != 3) && (iVar3 != 9)) && (iVar3 != 0x65)) {
    if ((iVar3 == 8 || iVar3 == 7) || iVar3 == 6) {
      iVar3 = ui_screen_init_sram_block();
      if (iVar3 != 0) {
        if (param_2 != 0x18) {
          if (param_2 < 0x19) {
            if (param_2 != 5) {
              if (param_2 < 6) {
                if ((param_2 != 0) && (param_2 != 1)) {
                  return;
                }
              }
              else if (((param_2 != 7) && (param_2 != 9)) && (param_2 != 0x12)) {
                return;
              }
            }
          }
          else if (param_2 != 0x26) {
            if (param_2 < 0x27) {
              if (((param_2 != 0x1b) && (param_2 != 0x1c)) && (param_2 != 0x25)) {
                return;
              }
            }
            else if ((param_2 != 0x27) && (param_2 != 0x28)) {
              if (param_2 != 0x2c) {
                return;
              }
              iVar3 = 0;
              goto code_r0x103b83b0;
            }
          }
        }
        iVar3 = *(int *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar3))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar3))[2].adj,0x1120065,0);
        return;
      }
      if (param_2 != 0x18) {
        if (param_2 < 0x19) {
          if (param_2 != 5) {
            if (param_2 < 6) {
              if ((param_2 != 0) && (param_2 != 1)) {
                return;
              }
            }
            else if (((param_2 != 7) && (param_2 != 9)) && (param_2 != 0x12)) {
              return;
            }
          }
        }
        else if (param_2 != 0x25) {
          if (param_2 < 0x26) {
            if ((param_2 != 0x1b) && (param_2 != 0x1c)) {
              return;
            }
          }
          else if (((param_2 != 0x26) && (param_2 != 0x27)) && (param_2 != 0x28)) {
            return;
          }
        }
      }
      iVar3 = 1;
code_r0x103b83b0:
      cuart_toggle_object_state_flags(param_1,iVar3);
      return;
    }
    if (iVar3 != 1) {
      if ((iVar3 != 2 && iVar3 != 4) && iVar3 != 5) {
        if (iVar3 != 100) {
          return;
        }
        if (param_2 != 0x13) {
          if (param_2 < 0x14) {
            if (param_2 != 3) {
              if (param_2 < 4) {
                if ((param_2 != 0) && (param_2 != 1)) {
                  return;
                }
              }
              else if (((param_2 != 7) && (param_2 != 9)) && (param_2 != 0x11)) {
                return;
              }
            }
          }
          else if (param_2 != 0x1a) {
            if (param_2 < 0x1b) {
              if ((param_2 != 0x18) && (param_2 != 0x19)) {
                return;
              }
            }
            else if (((param_2 != 0x1b) && (param_2 != 0x1c)) && (param_2 != 0x2c)) {
              return;
            }
          }
        }
        (((vtbl_entry*)(param_1->field_0x0))[14].fn)
                  ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x1120009,0 );
        return;
      }
      iVar3 = ui_screen_init_sram_block();
      if (iVar3 != 0) {
        if (param_2 != 0x18) {
          if (param_2 < 0x19) {
            if (param_2 != 5) {
              if (param_2 < 6) {
                if ((param_2 != 0) && (param_2 != 1)) {
                  return;
                }
              }
              else if (((param_2 != 7) && (param_2 != 9)) && (param_2 != 0x12)) {
                return;
              }
            }
          }
          else if (param_2 != 0x26) {
            if (param_2 < 0x27) {
              if (((param_2 != 0x1b) && (param_2 != 0x1c)) && (param_2 != 0x25)) {
                return;
              }
            }
            else if ((param_2 != 0x27) && (param_2 != 0x28)) {
              if (param_2 != 0x2c) {
                return;
              }
              iVar3 = 0;
              goto code_r0x103b83b0;
            }
          }
        }
        iVar3 = *(int *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar3))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar3))[2].adj,0x1120065,0);
        return;
      }
      if (param_2 != 0x18) {
        if (param_2 < 0x19) {
          if (param_2 != 5) {
            if (param_2 < 6) {
              if ((param_2 != 0) && (param_2 != 1)) {
                return;
              }
            }
            else if (((param_2 != 7) && (param_2 != 9)) && (param_2 != 0x12)) {
              return;
            }
          }
        }
        else if (param_2 != 0x25) {
          if (param_2 < 0x26) {
            if ((param_2 != 0x1b) && (param_2 != 0x1c)) {
              return;
            }
          }
          else if (((param_2 != 0x26) && (param_2 != 0x27)) && (param_2 != 0x28)) {
            return;
          }
        }
      }
      iVar3 = 1;
      goto code_r0x103b83b0;
    }
    iVar3 = ui_screen_init_sram_block();
    if (iVar3 == 0) {
      if (param_2 == 0x18) {
        uVar2 = 0x1120001;
        bVar1 = false;
        goto code_r0x103b8268;
      }
      if (param_2 < 0x19) {
        if (param_2 != 5) {
          if (param_2 < 6) {
            if ((param_2 != 0) && (param_2 != 1)) {
              bVar1 = true;
              goto code_r0x103b8268;
            }
          }
          else if (param_2 != 7) {
            if (param_2 == 9) {
              uVar2 = 0x112000c;
              bVar1 = false;
              goto code_r0x103b8268;
            }
            if (param_2 != 0x12) {
              bVar1 = true;
              goto code_r0x103b8268;
            }
          }
        }
      }
      else if (param_2 != 0x25) {
        if (param_2 < 0x26) {
          if ((param_2 != 0x1b) && (param_2 != 0x1c)) {
            bVar1 = true;
            goto code_r0x103b8268;
          }
        }
        else if (((param_2 != 0x26) && (param_2 != 0x27)) && (param_2 != 0x28)) {
          bVar1 = true;
          goto code_r0x103b8268;
        }
      }
      cuart_toggle_object_state_flags(param_1,1);
      bVar1 = true;
      goto code_r0x103b8268;
    }
    if (param_2 == 0x18) {
      uVar2 = 0x1120001;
      bVar1 = false;
      goto code_r0x103b8268;
    }
    if (param_2 < 0x19) {
      if (param_2 != 5) {
        if (param_2 < 6) {
          if ((param_2 != 0) && (param_2 != 1)) {
            bVar1 = true;
            goto code_r0x103b8268;
          }
        }
        else if (param_2 != 7) {
          if (param_2 == 9) {
            uVar2 = 0x112000c;
            bVar1 = false;
            goto code_r0x103b8268;
          }
          if (param_2 != 0x12) {
            bVar1 = true;
            goto code_r0x103b8268;
          }
        }
      }
    }
    else if (param_2 != 0x26) {
      if (param_2 < 0x27) {
        if (((param_2 != 0x1b) && (param_2 != 0x1c)) && (param_2 != 0x25)) {
          bVar1 = true;
          goto code_r0x103b8268;
        }
      }
      else if ((param_2 != 0x27) && (param_2 != 0x28)) {
        if (param_2 == 0x2c) {
          cuart_toggle_object_state_flags(param_1,0);
          bVar1 = true;
        }
        else {
          bVar1 = true;
        }
        goto code_r0x103b8268;
      }
    }
    iVar3 = *(int *)(param_1->field_0x2c);
    (((vtbl_entry*)(iVar3))[2].fn)
              ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar3))[2].adj,0x1120065,0);
    bVar1 = true;
code_r0x103b8268:
    if (bVar1) {
      return;
    }
    (((vtbl_entry*)(param_1->field_0x0))[14].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,uVar2,0);
    return;
  }
  if (param_2 == 9) {
    uVar2 = 0x112000c;
    bVar1 = false;
  }
  else if (param_2 < 10) {
    if (((param_2 == 0) || (param_2 == 1)) || (param_2 == 7)) {
LAB_103b7f9e:
      uVar2 = 0x1120004;
      puVar4 = (void *)(param_1->field_0x0);
      goto LAB_103b7fb6;
    }
    bVar1 = true;
  }
  else if (param_2 == 0x18) {
    uVar2 = 0x1120001;
    bVar1 = false;
  }
  else {
    if (((param_2 == 0x1b) || (param_2 == 0x1c)) || (param_2 == 0x2c)) goto LAB_103b7f9e;
    bVar1 = true;
  }
  if (bVar1) {
    return;
  }
  puVar4 = (void *)(param_1->field_0x0);
LAB_103b7fb6:
  (((vtbl_entry*)(puVar4))[14].fn)((int)&param_1->field_0x0 + (int)((vtbl_entry*)(puVar4))[14].adj,uVar2,0);
  return;
}

/* @k10d dispatch_state_event_by_id_103b84ce @ 0x103b84ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */

void cuart_dispatch_state_event_by_id_103b84ce(cls_1056ac8c *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)&param_1->field_0x40;
  if (((iVar1 == 3) || (iVar1 == 9)) || (iVar1 == 0x65)) {
    if (param_2 == 0x1a) {
      (((vtbl_entry*)(param_1->field_0x0))[14].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x1120004,0);
    }
  }
  else if (iVar1 == 1) {
    if (param_2 == 0x1a) {
      cuart_toggle_object_state_flags(param_1,0);
    }
  }
  else if ((iVar1 == 100) && (param_2 == 0x1a)) {
    (((vtbl_entry*)(param_1->field_0x0))[14].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x1120009,0);
  }
  return;
}

/* @k10d dispatch_state_transition_103b6492 @ 0x103b6492
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Maps current internal state to a next state ID based on input event code and object
 *   field at offset 0x28.
 * summary:
 *   The function acts as a state machine dispatcher. It checks the input parameter
 *   (param_2) against specific event codes (0x2030000, 0x2030001, 0x2030003). For each, it
 *   reads a value from the object at offset 0x28 via helper functions
 *   (get_setting_by_mode_flag_104f07f4, get_setting_by_mode_flag_104f08ac,
 *   get_setting_by_mode_flag_104f0946) and uses a switch/if-else chain to determine a
 *   return value (next state ID). It also calls side-effect functions
 *   (invoke_virtual_slot_two_103b70ce, set_object_and_three_substates,
 *   invoke_virtual_slot_two_with_flags) in specific branches. The return value is 0 if no
 *   transition is defined.
 * @end */

uint32_t cuart_dispatch_state_transition_103b6492(cls_10566724 *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if (param_2 == 0x2030000) {
    uVar1 = get_setting_by_mode_flag_104f07f4(param_1->field_0x28);
    switch(uVar1) {
    case 0:
      uVar3 = 0x203000a;
      break;
    case 1:
      uVar3 = 0x203000b;
      break;
    case 2:
      uVar3 = 0x203000c;
      break;
    case 3:
      uVar3 = 0x203000d;
      break;
    case 4:
    case 5:
    case 6:
      cuart_invoke_virtual_slot_two_103b70ce(param_1,1);
      uVar3 = 0x2030001;
      break;
    case 7:
      uVar3 = 0x2030010;
      break;
    case 8:
      uVar3 = 0x2030011;
      break;
    case 9:
    case 10:
    case 0xb:
      uVar3 = 0x2030012;
      break;
    case 0xc:
    case 0xd:
    case 0xe:
      cuart_set_object_and_three_substates(param_1,1);
      uVar3 = 0x2030003;
    default:
      break;
    }
    iVar2 = get_setting_by_mode_flag_104f08ac(param_1->field_0x28);
    cuart_invoke_virtual_slot_two_with_flags((int)param_1,iVar2);
  }
  else if (param_2 == 0x2030001) {
    iVar2 = get_setting_by_mode_flag_104f08ac(param_1->field_0x28);
    if (iVar2 == 4) {
      uVar3 = 0x2030017;
    }
    else if (iVar2 == 5) {
      uVar3 = 0x2030018;
    }
    else if (iVar2 == 6) {
      uVar3 = 0x2030019;
    }
    else {
      uVar3 = 0;
    }
  }
  else if (param_2 == 0x2030003) {
    iVar2 = get_setting_by_mode_flag_104f0946(param_1->field_0x28);
    if (iVar2 == 0xc) {
      uVar3 = 0x203001d;
    }
    else if (iVar2 == 0xd) {
      uVar3 = 0x203001e;
    }
    else if (iVar2 == 0xe) {
      uVar3 = 0x203001f;
    }
    else {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d dispatch_viewfinder_update @ 0x103b6b38
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Updates viewfinder display state by invoking virtual methods on objects retrieved from
 *   a linked list.
 * summary:
 *   The function retrieves multiple object pointers via menu_item_register and calls
 *   virtual methods on them to update display state. It branches based on param_2 and a
 *   status check, passing different arguments (0, 1, 2, or 6) to the virtual calls. It also
 *   calculates a value using alloc_two_word_pair_1045bc2e and passes it to another virtual
 *   method, suggesting it is updating a graphical element or status indicator in the
 *   viewfinder.
 * @end */
#include "gui_point.h"
#include "ui_screen_base.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cuart_dispatch_viewfinder_update(int param_1,uint param_2)

{
  short sVar1;
  int iVar_setting;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  void *uVar6;
  int iVar7;
  uint32_t auStack_10 [2];
  
  iVar_setting = (int)read_setting_by_index(*(int *)(param_1 + 0x28),param_2);
  iVar2 = get_setting_by_index_and_mode(*(int *)(param_1 + 0x28),param_2);
  iVar7 = param_1 + 8;
  iVar3 = menu_item_register(iVar7,0x2030056);
  iVar4 = menu_item_register(iVar7,0x2030057);
  if ((param_2 == 0) && (iVar5 = check_setting_0xbb_is_one(*(uint32_t *)(param_1 + 0x28)), iVar5 == 0)) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,0);
    iVar2 = menu_item_register(iVar7,0x2030046);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,0);
    iVar2 = menu_item_register(iVar7,0x2030055);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  }
  else {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
    iVar7 = menu_item_register(iVar7,0x2030055);
    (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
    iVar7 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar7 + 0x10);
    uVar6 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, (500 - ((int)(uint)_DAT_1056a468/*ROM*/ >> 1)) + ((iVar2 + -7) * 100) / 10 & 0xffff, (0x114 - ((int)(uint)_DAT_1056a468/*ROM*/ >> 1)) - ((iVar_setting + -7) * 100) / 10 & 0xffff);
    (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar3,uVar6);
    gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
    if ((iVar2 == 7) && (iVar_setting == 7)) {
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)
                (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,2);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,0);
    }
    else {
      (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)
                (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,6);
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_event_with_flag @ 0x103b644e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Conditionally calls a helper based on a flag, then invokes a virtual method on an
 *   object pointer.
 * summary:
 *   Checks if the byte at offset 4 of the object is non-zero. If so, it calls
 *   get_setting_by_mode_flag_104f07f4 with the pointer at offset 0x28 and passes the result
 *   to dispatch_event_with_status. It then dereferences the pointer at offset 0x2c to get a
 *   vtable, and calls the virtual method at slot 2 (offset 0x14) with arguments 0x1120064
 *   and 0.
 * @end */

void cuart_dispatch_virtual_event_with_flag(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 4) != '\0') {
    uVar1 = get_setting_by_mode_flag_104f07f4(*(int *)(param_1 + 0x28));
    cuart_dispatch_event_with_status(param_1,uVar1);
  }
  iVar2 = **(int **)(param_1 + 0x2c);
  (((vtbl_entry*)(iVar2))[2].fn)
            ((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[2].adj,0x1120064,0);
  return;
}

/* @k10d dispatch_virtual_slot_two_103b6fe0 @ 0x103b6fe0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a virtual object and invokes its slot 2 method with argument 0, then
 *   conditionally invokes it again with argument 1 based on a helper return value.
 * summary:
 *   The function calls menu_item_register to obtain a virtual object pointer and invokes
 *   virtual slot 2 (offset 0xc) with argument 0 twice. It then calls
 *   get_setting_by_mode_index_104f0e20; if the result is 0x58, it invokes slot 2 with
 *   argument 1. Otherwise, it calls select_and_copy_rodata_entry to get a pointer and
 *   passes it to gui_glyph_text_draw before invoking slot 2 with argument 1. The specific subsystem
 *   is not identifiable from the provided callees.
 * @end */
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void cuart_dispatch_virtual_slot_two_103b6fe0(void *param_1)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  void *pvVar4;
  int iVar5;
  
  iVar1 = get_setting_by_mode_flag_104f0946(*(int *)((int)param_1 + 0x28));
  iVar5 = (int)param_1 + 8;
  iVar2 = menu_item_register(iVar5,0x2030015);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(iVar5,0x2030016);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar1 = get_setting_by_mode_index_104f0e20(*(int *)((int)param_1 + 0x28),iVar1);
  if (iVar1 == 0x58) {
    iVar1 = menu_item_register(iVar5,0x2030016);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  else {
    pbVar3 = (byte *)select_and_copy_rodata_entry(*(uint32_t *)((int)param_1 + 0x28),iVar1,(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    pvVar4 = (void *)menu_item_register(iVar5,0x2030015);
    gui_glyph_text_draw(pvVar4,pbVar3);
    iVar1 = menu_item_register(iVar5,0x2030015);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  return;
}

/* @k10d empty_noop_stub_103b88d2 @ 0x103b88d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */

void cuart_empty_noop_stub_103b88d2(void)

{
  return;
}

/* @k10d empty_stub_103b67d0 @ 0x103b67d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 051_console_uart_driver (address-natural: after dispatch_mode_change_event_103b65d0 0x103b65d0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cuart_empty_stub_103b67d0(void)

{
  return;
}

/* @k10d empty_stub_103b842c @ 0x103b842c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 051_console_uart_driver (address-natural: after dispatch_mode_event_by_state 0x103b7f10)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cuart_empty_stub_103b842c(void)

{
  return;
}

/* @k10d empty_stub_103b8a74 @ 0x103b8a74
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 051_console_uart_driver (address-natural: after copy_word_from_helper 0x103b8a54)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cuart_empty_stub_103b8a74(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d init_object_and_call_helpers @ 0x103b6416
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "ui_screen_base.h"

void cuart_init_object_and_call_helpers(cls_10566724 *param_1)

{
  param_1->field_0x54 = 0;
  param_1->field_0x55 = '\0';
  ui_screen_clear_pair_array((int)&param_1->field5_0x8);
  ui_screen_process_pair_array();
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return;
}

/* @k10d init_object_subfields_103b8a18 @ 0x103b8a18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Initializes three sub-fields of an object by calling three helper functions on offsets
 *   0x1c, 0x48, and 0x40.
 * summary:
 *   The function takes a pointer to an object and calls rtos_task_alloc_and_create on the
 *   field at offset 0x1c with parameters 0x10, 0x2000, and 4. It then calls wait_flg_obj on
 *   the field at offset 0x48 with a zero argument, and finally calls rtos_alarm_create
 *   on the field at offset 0x40. It returns 1. The specific roles of the callees are
 *   unknown, but the pattern suggests initialization or configuration of object members.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "rtos_alarm.h"

uint32_t cuart_init_object_subfields_103b8a18(cls_10594c54 *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0x10,0x2000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x48), 0);
  rtos_alarm_create((RtosAlarm *)(&param_1->field_0x40));
  return 1;
}

/* @k10d initialize_ui_menu_item @ 0x103b6176
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure by clearing fields, setting up internal pointers, and
 *   configuring state based on a flag parameter.
 * summary:
 *   The function clears specific byte offsets in the object pointed to by param_1 and
 *   initializes a sub-structure at offset 0x10. It calls several unnamed helper functions
 *   (set_object_and_three_substates, dispatch_virtual_slot_two_103b6fe0, etc.) to set up
 *   internal state. It extracts bits from param_2 to set boolean flags at offsets 0x55 and
 *   0x56, and uses virtual calls to configure additional state based on these flags and the
 *   result of get_field_at_offset_0x28.
 * @end */
#include "ui_screen_base.h"

void cuart_initialize_ui_menu_item(cls_10566724 *param_1,uint param_2)

{
  int iVar1;
  uint32_t *puVar2;
  
  param_1->field_0x57 = '\0';
  iVar1 = get_or_create_singleton_object_1050b118();
  *(uint8_t **)(iVar1 + 0x58) = (uint8_t *)&param_1->field_0x40;
  if (param_1->field_0x4 == '\0') {
    (((vtbl_entry*)(param_1->field_0x0))[8].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[8].adj,0);
  }
  *(uint8_t *)&param_1->field_0x58 = 0;
  *(uint32_t *)&param_1->field_0x5c = 0;
  puVar2 = &param_1->field5_0x8;
  ui_screen_remove_table_entry(puVar2,0x10);
  ui_screen_remove_table_entry(puVar2,0xf);
  ui_screen_remove_table_entry(puVar2,0xd);
  ui_screen_remove_table_entry(puVar2,0xe);
  cuart_set_object_and_three_substates(param_1,0);
  cuart_dispatch_virtual_slot_two_103b6fe0(param_1);
  cuart_invoke_virtual_slot_two_103b70ce(param_1,0);
  cuart_render_dual_viewport_panels(param_1);
  iVar1 = get_or_create_singleton_object_1050b118();
  iVar1 = get_field_at_offset_0x28(iVar1);
  param_1->field_0x54 = iVar1 != 0;
  param_1->field_0x55 = (param_2 & 1) != 0;
  param_1->field_0x56 = (param_2 & 0x10) != 0;
  ui_screen_upsert_key_value(puVar2,0,1);
  ui_screen_upsert_key_value(puVar2,0xd,2);
  ui_screen_upsert_key_value(puVar2,0xe,2);
  ui_screen_upsert_key_value(puVar2,0xf,2);
  ui_screen_upsert_key_value(puVar2,0x10,2);
  if ((param_1->field_0x54 == '\0') && (param_1->field_0x55 == '\0')) {
    iVar1 = menu_item_register((int)puVar2,0x203005b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
    iVar1 = menu_item_register((int)puVar2,0x2030059);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,1);
  }
  else {
    iVar1 = menu_item_register((int)puVar2,0x203005b);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,0);
    iVar1 = menu_item_register((int)puVar2,0x2030059);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[14].adj,0);
  }
  if (((param_2 & 2) == 0) || ((param_2 & 8) == 0)) {
    iVar1 = menu_item_register((int)puVar2,0x2030005);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  }
  else {
    iVar1 = menu_item_register((int)&param_1->field5_0x8,0x2030005);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  iVar1 = *(uint32_t *)(param_1->field_0x2c);
  (((vtbl_entry*)(iVar1))[2].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120075,0);
  ui_screen_dispatch_event((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar2,param_1);
  ui_screen_request_sync_set_active((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar2);
  ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)puVar2,1);
  ui_screen_request_sync_pair_a((UiScreenBase *)(uintptr_t)puVar2,0);
  iVar1 = *(uint32_t *)(param_1->field_0x2c);
  (((vtbl_entry*)(iVar1))[2].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120064,0);
  return;
}

/* @k10d instantiate_object_graph @ 0x103b4f64
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Creates a large object graph from a base handle, linking nodes and setting pairwise
 *   properties.
 * summary:
 *   The function initializes a header in param_1, then calls gui_factory_create_component ~90 times with
 *   IDs in the 0x2030000 range to create child objects. It links these objects using
 *   gui_container_add_child (parent-child) and
 *   gui_item_add_sub_item/graph_link_nextprev (pairwise configuration),
 *   and sets specific states via call_helper_and_set_flag_104b7726. Finally, it attaches
 *   the root object to param_1 and invokes virtual methods on several top-level nodes.
 * @end */
#include "gui_text_label_widget.h"
#include "gui_box.h"
#include "gui_decorator.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void cuart_instantiate_object_graph(cls_10566724 *param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  short sVar100;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  uint32_t *puVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  void *pvVar22;
  void *pvVar23;
  void *pvVar24;
  void *pvVar25;
  void *pvVar26;
  void *pvVar27;
  void *pvVar28;
  void *pvVar29;
  void *pvVar30;
  uint32_t uVar31;
  void *pvVar32;
  void *pvVar33;
  void *pvVar34;
  void *pvVar35;
  void *pvVar36;
  void *pvVar37;
  void *pvVar38;
  void *pvVar39;
  void *pvVar40;
  uint32_t uVar41;
  uint32_t uVar42;
  void *pvVar43;
  void *pvVar44;
  void *pvVar45;
  void *pvVar46;
  void *pvVar47;
  void *pvVar48;
  void *pvVar49;
  void *pvVar50;
  void *pvVar51;
  void *pvVar52;
  void *iVar53;
  void *iVar54;
  void *iVar55;
  void *iVar56;
  void *iVar57;
  void *iVar58;
  void *iVar59;
  void *pvVar60;
  void *pvVar61;
  void *pvVar62;
  void *pvVar63;
  void *pvVar64;
  void *pvVar65;
  void *pvVar66;
  void *pvVar67;
  void *pvVar68;
  void *pvVar69;
  void *pvVar70;
  void *pvVar71;
  void *pvVar72;
  void *pvVar73;
  void *pvVar74;
  void *pvVar75;
  void *iVar76;
  void *iVar77;
  void *iVar78;
  void *iVar79;
  void *iVar80;
  void *iVar81;
  void *iVar82;
  void *iVar83;
  void *iVar84;
  void *iVar85;
  void *iVar86;
  void *iVar87;
  void *iVar88;
  void *iVar89;
  void *iVar90;
  void *iVar91;
  void *iVar92;
  void *iVar93;
  void *pvVar94;
  void *pvVar95;
  void *pvVar96;
  void *pvVar97;
  void *pvVar98;
  void *pvVar99;
  short sVar101;
  uint uVar102;
  uint uVar103;
  void *pvVar104;
  void *pvVar105;
  short sVar106;
  short sVar107;
  
  param_1->field_0x4 = 1;
  sVar1 = 0xa0 - sRam1056a46a;
  sVar2 = 0xb8 - sRam1056a46a;
  sVar3 = 0x18 - sRam1056a46a;
  sVar4 = 0x48 - sRam1056a46a;
  sVar5 = 0x78 - sRam1056a46a;
  sVar6 = 0xa8 - sRam1056a46a;
  sVar7 = 0x108 - sRam1056a46a;
  sVar106 = 0x20 - sRam1056a46a;
  sVar9 = 0xd8 - sRam1056a46a;
  sVar8 = 0x138 - sRam1056a46a;
  sVar10 = 0x168 - sRam1056a46a;
  sVar100 = 0x198 - sRam1056a46a;
  sVar107 = sRam1056a46a + 0x80;
  uVar102 = (uint)(ushort)(sRam1056a46a + 0x100);
  sVar101 = sRam1056a46a + 0x98;
  sVar11 = sRam1056a46a + 0x130;
  *(uint32_t *)&param_1->field_0x44 = *(uint32_t *)(param_1->field_0x3c + 4);
  *(uint32_t *)&param_1->field_0x48 = *(uint32_t *)(param_1->field_0x3c + 8);
  *(uint32_t *)&param_1->field_0x4c = *(uint32_t *)(param_1->field_0x3c + 0xc);
  param_1->field_0x50 = 0x280;
  param_1->field_0x52 = 0x1e0;
  uVar103 = uVar102;
  pvVar12 = (void *)gui_factory_get_instance();
  gui_factory_register_info_table((void *)(pvVar12),(uint *)0x1056a46c/*ROM*/,(void *)(uVar103),(void *)(param_4));
  pvVar13 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030000,0,0);
  pvVar14 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030001,0,0);
  pvVar15 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030002,0,0);
  pvVar16 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030003,0,0);
  pvVar17 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030004,0,0);
  puVar18 = (uint32_t *)gui_factory_create_component(pvVar12,(void *)0x2030005,0,0);
  pvVar19 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030006,(void *)0x20,(void *)0x18);
  pvVar20 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030007,(void *)0x80,(void *)0x198);
  pvVar21 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030008,(void *)0xa0,(void *)0xa8);
  pvVar22 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030009,(void *)0xb8,(void *)0x138);
  pvVar23 = (void *)gui_factory_create_component(pvVar12,(void *)0x203000a,(void *)0x20,(void *)0x18);
  pvVar24 = (void *)gui_factory_create_component(pvVar12,(void *)0x203000b,(void *)0x20,(void *)0x48);
  pvVar25 = (void *)gui_factory_create_component(pvVar12,(void *)0x203000c,(void *)0x20,(void *)0x78);
  pvVar26 = (void *)gui_factory_create_component(pvVar12,(void *)0x203000d,(void *)0x20,(void *)0xa8);
  pvVar27 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030010,(void *)0x20,(void *)0x108);
  pvVar28 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030011,(void *)0x20,(void *)0x138);
  pvVar29 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030012,(void *)0x20,(void *)0x168);
  pvVar30 = (void *)gui_factory_create_component(pvVar12,(void *)0x203000e,0,0);
  uVar31 = (uintptr_t)(gui_factory_create_component(pvVar12,(void *)0x203000f,(void *)0x20,(void *)0xd8));
  gui_decorator_set_wrapped(pvVar30,uVar31);
  pvVar32 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030013,0,0);
  uVar31 = (uintptr_t)(gui_factory_create_component(pvVar12,(void *)0x2030014,(void *)0x20,(void *)0x198));
  gui_decorator_set_wrapped(pvVar32,uVar31);
  pvVar33 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030015,(void *)0x20,(void *)0x198);
  pvVar34 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030016,(void *)0x20,(void *)0x198);
  pvVar35 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030017,(void *)0xa0,(void *)0xa8);
  pvVar36 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030018,(void *)0xa0,(void *)0xd8);
  pvVar37 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030019,(void *)0xa0,(void *)0x108);
  pvVar38 = (void *)gui_factory_create_component(pvVar12,(void *)0x203001a,(void *)0x20,(void *)0xd8);
  pvVar39 = (void *)gui_factory_create_component(pvVar12,(void *)0x203001b,(void *)0x20,(void *)0xd8);
  pvVar40 = (void *)gui_factory_create_component(pvVar12,(void *)0x203001c,(void *)0x20,(void *)0xd8);
  uVar31 = (uintptr_t)(gui_factory_create_component(pvVar12,(void *)0x2030020,0,0));
  uVar41 = (uintptr_t)(gui_factory_create_component(pvVar12,(void *)0x2030021,0,0));
  uVar42 = (uintptr_t)(gui_factory_create_component(pvVar12,(void *)0x2030022,0,0));
  pvVar43 = (void *)gui_factory_create_component(pvVar12,(void *)0x203001d,0,0);
  pvVar44 = (void *)gui_factory_create_component(pvVar12,(void *)0x203001e,0,0);
  pvVar45 = (void *)gui_factory_create_component(pvVar12,(void *)0x203001f,0,0);
  gui_decorator_set_wrapped(pvVar43,uVar31);
  gui_decorator_set_wrapped(pvVar44,uVar41);
  gui_decorator_set_wrapped(pvVar45,uVar42);
  pvVar46 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030023,(void *)0xb8,(void *)0x138);
  pvVar47 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030024,(void *)0xb8,(void *)0x168);
  pvVar48 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030025,(void *)0xb8,(void *)0x198);
  pvVar49 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030026,(void *)0xb8,(void *)0x138);
  pvVar50 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030027,(void *)0xb8,(void *)0x168);
  pvVar51 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030028,(void *)0xb8,(void *)0x198);
  pvVar52 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030034,(void *)0xe0,(void *)0x18);
  iVar53 = gui_factory_create_component(pvVar12,(void *)0x2030029,(void *)0xe0,(void *)0x48);
  iVar54 = gui_factory_create_component(pvVar12,(void *)0x203002a,(void *)0xe0,(void *)0x48);
  iVar55 = gui_factory_create_component(pvVar12,(void *)0x203002b,(void *)0xe0,(void *)0x48);
  iVar56 = gui_factory_create_component(pvVar12,(void *)0x203002c,(void *)0xe0,(void *)0x48);
  iVar57 = gui_factory_create_component(pvVar12,(void *)0x2030030,(void *)0xe0,(void *)0x48);
  iVar58 = gui_factory_create_component(pvVar12,(void *)0x2030031,(void *)0xe0,(void *)0x48);
  iVar59 = gui_factory_create_component(pvVar12,(void *)0x2030032,(void *)0xe0,(void *)0x48);
  pvVar60 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030033,(void *)0xe0,(void *)0x48);
  pvVar61 = (void *)gui_factory_create_component(pvVar12,(void *)0x203002d,(void *)0xe0,(void *)0x48);
  pvVar62 = (void *)gui_factory_create_component(pvVar12,(void *)0x203002e,(void *)0xe0,(void *)0x48);
  pvVar63 = (void *)gui_factory_create_component(pvVar12,(void *)0x203002f,(void *)0xe0,(void *)0x48);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar52),0x180,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar53)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar54)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar55)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar56)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar57)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar58)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar59)),(uint16_t)(0x180),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar60),0x180,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar61),0x180,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar62),0x180,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar63),0x180,1);
  pvVar64 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030036,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar3));
  pvVar65 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030037,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar4));
  pvVar66 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030038,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar5));
  pvVar67 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030039,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar6));
  pvVar68 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203003a,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar9));
  pvVar69 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203003c,(void *)(intptr_t)(sVar1),(void *)(intptr_t)(sVar6));
  pvVar70 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203003d,(void *)(intptr_t)(sVar1),(void *)(intptr_t)(sVar9));
  pvVar71 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203003e,(void *)(intptr_t)(sVar1),(void *)(intptr_t)(sVar7));
  pvVar72 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203003f,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar7));
  pvVar73 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030040,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar8));
  pvVar74 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030041,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar10));
  pvVar75 = (void *)gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030042,(void *)(intptr_t)(sVar106),(void *)(intptr_t)(sVar100));
  iVar76 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030043,(void *)(intptr_t)(sVar2),(void *)(intptr_t)(sVar8));
  iVar77 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030044,(void *)(intptr_t)(sVar2),(void *)(intptr_t)(sVar10));
  iVar78 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030045,(void *)(intptr_t)(sVar2),(void *)(intptr_t)(sVar100));
  iVar79 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030046,(void *)(intptr_t)(sVar107),(void *)0x18);
  iVar80 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030047,(void *)(intptr_t)(sVar107),(void *)0x48);
  iVar81 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030048,(void *)(intptr_t)(sVar107),(void *)0x78);
  iVar82 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030049,(void *)(intptr_t)(sVar107),(void *)0xa8);
  iVar83 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203004a,(void *)(intptr_t)(sVar107),(void *)0xd8);
  iVar84 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203004b,(void *)(uVar102),(void *)0xa8);
  iVar85 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203004c,(void *)(uVar102),(void *)0xd8);
  iVar86 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203004d,(void *)(uVar102),(void *)0x108);
  iVar87 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203004e,(void *)(intptr_t)(sVar107),(void *)0x108);
  iVar88 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x203004f,(void *)(intptr_t)(sVar107),(void *)0x138);
  iVar89 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030050,(void *)(intptr_t)(sVar107),(void *)0x168);
  iVar90 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030051,(void *)(intptr_t)(sVar101),(void *)0x198);
  iVar91 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030052,(void *)(intptr_t)(sVar11),(void *)0x138);
  iVar92 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030053,(void *)(intptr_t)(sVar11),(void *)0x168);
  iVar93 = gui_factory_create_component((GuiComponentFactory *)(pvVar12),(void *)0x2030054,(void *)(intptr_t)(sVar11),(void *)0x198);
  pvVar94 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030055,(void *)0x1a0,(void *)0xc0);
  pvVar95 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030056,0,0);
  pvVar96 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030057,(void *)0x158,(void *)0x138);
  pvVar97 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030058,0,0);
  pvVar98 = (void *)gui_factory_create_component(pvVar12,(void *)0x203005a,(void *)0x20,(void *)0x198);
  pvVar99 = (void *)gui_factory_create_component(pvVar12,(void *)0x2030059,0,0);
  uVar31 = (uintptr_t)(gui_factory_create_component(pvVar12,(void *)0x203005b,(void *)0x158,(void *)0x168));
  pvVar104 = (void *)0x0;
  pvVar105 = (void *)0x0;
  pvVar12 = (void *)gui_factory_create_component(pvVar12,(void *)0x203005c,0x0,0x0);
  gui_decorator_set_wrapped(pvVar12,uVar31);
  gui_container_add_child(pvVar14,pvVar35,pvVar104,pvVar105);
  gui_container_add_child(pvVar14,pvVar36,pvVar104,pvVar105);
  gui_container_add_child(pvVar14,pvVar37,pvVar104,pvVar105);
  gui_container_add_child(pvVar14,pvVar69,pvVar104,pvVar105);
  gui_container_add_child(pvVar14,pvVar70,pvVar104,pvVar105);
  gui_container_add_child(pvVar14,pvVar71,pvVar104,pvVar105);
  gui_container_add_child(pvVar14,pvVar21,pvVar104,pvVar105);
  gui_container_add_child(pvVar15,pvVar38,pvVar104,pvVar105);
  gui_container_add_child(pvVar15,pvVar39,pvVar104,pvVar105);
  gui_container_add_child(pvVar15,pvVar40,pvVar104,pvVar105);
  gui_container_add_child(pvVar16,pvVar43,pvVar104,pvVar105);
  gui_container_add_child(pvVar16,pvVar44,pvVar104,pvVar105);
  gui_container_add_child(pvVar16,pvVar45,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar22,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar60,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar46,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar47,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar48,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar49,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar50,pvVar104,pvVar105);
  gui_container_add_child(pvVar17,pvVar51,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar33,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar34,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar61,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar62,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar63,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar14,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar15,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar17,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar16,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,puVar18,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar23,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar24,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar25,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar26,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar30,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar27,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar28,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar29,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar32,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar52,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar97,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar98,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar99,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar12,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar60,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar19,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar20,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar64,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar65,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar66,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar67,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar68,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar72,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar73,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar74,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar75,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar94,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar95,pvVar104,pvVar105);
  gui_container_add_child(pvVar13,pvVar96,pvVar104,pvVar105);
  gui_item_add_sub_item((GuiItem *)pvVar23, iVar53);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar54);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar55);
  gui_item_add_sub_item((GuiItem *)pvVar26, iVar56);
  gui_item_add_sub_item((GuiItem *)pvVar35, pvVar61);
  gui_item_add_sub_item((GuiItem *)pvVar36, pvVar62);
  gui_item_add_sub_item((GuiItem *)pvVar37, pvVar63);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar57);
  gui_item_add_sub_item((GuiItem *)pvVar28, iVar58);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar59);
  gui_item_add_sub_item((GuiItem *)pvVar23, pvVar64);
  gui_item_add_sub_item((GuiItem *)pvVar24, pvVar65);
  gui_item_add_sub_item((GuiItem *)pvVar25, pvVar66);
  gui_item_add_sub_item((GuiItem *)pvVar26, pvVar67);
  gui_item_add_sub_item((GuiItem *)pvVar30, pvVar68);
  gui_item_add_sub_item((GuiItem *)pvVar35, pvVar69);
  gui_item_add_sub_item((GuiItem *)pvVar36, pvVar70);
  gui_item_add_sub_item((GuiItem *)pvVar37, pvVar71);
  gui_item_add_sub_item((GuiItem *)pvVar27, pvVar72);
  gui_item_add_sub_item((GuiItem *)pvVar28, pvVar73);
  gui_item_add_sub_item((GuiItem *)pvVar29, pvVar74);
  gui_item_add_sub_item((GuiItem *)pvVar32, pvVar75);
  gui_item_add_sub_item((GuiItem *)pvVar43, iVar76);
  gui_item_add_sub_item((GuiItem *)pvVar44, iVar77);
  gui_item_add_sub_item((GuiItem *)pvVar45, iVar78);
  gui_item_add_sub_item((GuiItem *)pvVar23, iVar79);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar80);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar81);
  gui_item_add_sub_item((GuiItem *)pvVar26, iVar82);
  gui_item_add_sub_item((GuiItem *)pvVar30, iVar83);
  gui_item_add_sub_item((GuiItem *)pvVar35, iVar84);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar85);
  gui_item_add_sub_item((GuiItem *)pvVar37, iVar86);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar87);
  gui_item_add_sub_item((GuiItem *)pvVar28, iVar88);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar89);
  gui_item_add_sub_item((GuiItem *)pvVar32, iVar90);
  gui_item_add_sub_item((GuiItem *)pvVar43, iVar91);
  gui_item_add_sub_item((GuiItem *)pvVar44, iVar92);
  gui_item_add_sub_item((GuiItem *)pvVar45, iVar93);
  graph_link_nextprev((GuiItem *)pvVar23,(int)pvVar24,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar23,(int)pvVar24,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar23,(int)pvVar32,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar25,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar25,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar23,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar26,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar26,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar24,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar26,(int)pvVar30,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar26,(int)pvVar30,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar26,(int)pvVar25,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar30,(int)pvVar27,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar30,(int)pvVar27,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar30,(int)pvVar26,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar28,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar28,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar30,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar29,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar29,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar27,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar32,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar32,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar28,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar23,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar23,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar35,(int)pvVar36,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar35,(int)pvVar37,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar37,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar35,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar35,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar36,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar30,(int)pvVar14,0xd,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar30,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar35,(int)pvVar30,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar30,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar30,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar43,(int)pvVar44,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar43,(int)pvVar45,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar44,(int)pvVar45,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar44,(int)pvVar43,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar45,(int)pvVar43,0xf,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar45,(int)pvVar44,0x10,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar16,0xd,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar32,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar43,(int)pvVar32,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar44,(int)pvVar32,0xe,pvVar105);
  graph_link_nextprev((GuiItem *)pvVar45,(int)pvVar32,0xe,pvVar105);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)&param_1->field5_0x8,pvVar13);
  gui_box_set_fill_color((GuiBox *)(void *)(puVar18),(uint)&param_1->field_0x44);
  (((vtbl_entry*)(puVar18[3]))[1].fn)((int)*(short *)(puVar18[3] + 8) + (int)puVar18,0);
  (((vtbl_entry*)(*(int *)((int)pvVar15 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar15 + 0xc) + 8) + (int)pvVar15,0);
  (((vtbl_entry*)(*(int *)((int)pvVar17 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar17 + 0xc) + 8) + (int)pvVar17,0);
  (((vtbl_entry*)(*(int *)((int)pvVar33 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar33 + 0xc) + 8) + (int)pvVar33,0);
  (((vtbl_entry*)(*(int *)((int)pvVar34 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar34 + 0xc) + 8) + (int)pvVar34,0);
  return;
}

/* @k10d invoke_virtual_slot_two_103b70ce @ 0x103b70ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 of an object derived from param_1, then conditionally re-invokes
 *   it with zero or one based on a state field.
 * summary:
 *   The function resolves an object via menu_item_register(param_1+8) and invokes virtual
 *   slot 2 (offset 0xc in the vtable) with param_2. If param_2 is non-zero, it repeats the
 *   call six times with argument 0, then checks
 *   get_setting_by_mode_flag_104f08ac(param_1+0x28); if the result is 4, 5, or 6, it makes
 *   one final call with argument 1. The callees menu_item_register and
 *   get_setting_by_mode_flag_104f08ac are unnamed, so the specific subsystem is not
 *   determinable from the code alone.
 * @end */
#include "ui_screen_base.h"

void cuart_invoke_virtual_slot_two_103b70ce(void *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (int)param_1 + 8;
  iVar1 = menu_item_register(iVar2,0x2030001);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_2);
  if (param_2 != 0) {
    iVar1 = menu_item_register(iVar2,0x203003c);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(iVar2,0x203003d);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(iVar2,0x203003e);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(iVar2,0x203002d);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(iVar2,0x203002e);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = menu_item_register(iVar2,0x203002f);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
    iVar1 = get_setting_by_mode_flag_104f08ac(*(uint32_t *)((int)param_1 + 0x28));
    if (iVar1 == 4) {
      iVar1 = menu_item_register(iVar2,0x203002d);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    else if (iVar1 == 5) {
      iVar1 = menu_item_register(iVar2,0x203002e);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    else if (iVar1 == 6) {
      iVar1 = menu_item_register(iVar2,0x203002f);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_two_with_flags @ 0x103b6aba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Resolves an object from a container and calls its virtual slot 2 twice with arguments 0
 *   and 1.
 * summary:
 *   The function calls menu_item_register with param_1 + 8 to obtain an object pointer
 *   iVar1. It then performs a Cfront-style virtual call to slot 2 (offset 0xc) of the
 *   object's vtable, passing the adjusted this pointer and the integer 0. It repeats the
 *   resolution and virtual call with the integer 1. The specific role of menu_item_register
 *   and the target object is unknown, so the operation is described mechanically as a
 *   double virtual dispatch.
 * @end */
#include "ui_screen_base.h"

void cuart_invoke_virtual_slot_two_with_flags(int param_1, int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = menu_item_register(param_1 + 8,0x2030002);
  uVar2 = 0;
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  if (param_2 == 4) {
    uVar2 = 0x203001a;
  }
  else if (param_2 == 5) {
    uVar2 = 0x203001b;
  }
  else if (param_2 == 6) {
    uVar2 = 0x203001c;
  }
  iVar1 = menu_item_register(param_1 + 8,uVar2);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  return;
}

/* @k10d register_menu_item_if_enabled_103b69aa @ 0x103b69aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Returns a value from gui_component_is_visible if a byte at offset 4 of the input struct is
 *   non-zero, otherwise returns 0.
 * summary:
 *   Checks the byte at param_1 + 4. If it is non-zero, it calls menu_item_register with
 *   param_1 + 8 as an argument, then calls gui_component_is_visible and returns its result. If
 *   the byte is zero, it returns 0 without calling the other functions. The specific roles
 *   of the callees are unknown, so the function acts as a conditional gate for retrieving a
 *   value.
 * @end */
#include "gui_component.h"
#include "ui_screen_base.h"

uint32_t cuart_register_menu_item_if_enabled_103b69aa(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (*(char *)(param_1 + 4) != '\0') {
    uVar1 = gui_component_is_visible((GuiComponent *)(uintptr_t)menu_item_register(param_1 + 8,0x2030005));
  }
  return uVar1;
}

/* @k10d register_menu_item_with_label_103b85e0 @ 0x103b85e0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Copies a 20-byte header, initializes an object via a helper, and releases three
 *   references.
 * summary:
 *   The function copies 20 bytes from 0x1056ad23 to the stack. It calls
 *   format_string_to_buffer_10545140 with parameters derived from param_1+0x44. It then
 *   calls menu_item_register three times with param_1+8, passing the first result to
 *   gui_glyph_text_draw. Finally, it performs three virtual calls (slot 2) on the objects returned
 *   by menu_item_register, likely releasing references or decrementing counts.
 * @end */
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void cuart_register_menu_item_with_label_103b85e0(void *param_1)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  byte abStack_1c [20];
  
  iVar2 = 0x14;
  do {
    iVar3 = iVar2 + -1;
    abStack_1c[iVar3] = *(uint8_t *)(iVar2 + 0x1056ad23/*ROM*/);
    iVar2 = iVar3;
  } while (iVar3 != 0);
  format_string_to_buffer_10545140(abStack_1c,&DAT_1056ad38/*ROM*/,(char *)(*(uint *)((int)param_1 + 0x44) >> 0x10),
               (char *)(*(uint *)((int)param_1 + 0x44) & 0xffff));
  iVar3 = (int)param_1 + 8;
  pvVar1 = (void *)menu_item_register(iVar3,0x20c0010);
  gui_glyph_text_draw(pvVar1,abStack_1c);
  (((vtbl_entry*)(*(int *)((int)pvVar1 + 0xc)))[1].fn)
            ((int)pvVar1 + (int)*(short *)(*(int *)((int)pvVar1 + 0xc) + 8),1);
  iVar2 = menu_item_register(iVar3,0x20c000e);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  iVar2 = menu_item_register(iVar3,0x20c000f);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  return;
}

/* @k10d render_dual_viewport_panels @ 0x103b7272
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Builds and submits two sets of 2D graphics primitives (rectangles and text) to two
 *   separate display contexts.
 * summary:
 *   The function retrieves two object pointers via menu_item_register and uses virtual
 *   calls to populate local buffers with drawing commands (likely text or shapes) from each
 *   object. It then calculates dimensions using return_first_word_1045c514 and submits the
 *   resulting primitives to the display pipeline via alloc_two_word_pair_1045bc2e and
 *   free_heap_block_if_flagged_1045bc54, followed by cleanup calls to
 *   free_heap_if_flagged_1045c402. The structure suggests updating two distinct UI regions
 *   or viewports, possibly for a split-screen or dual-status display.
 * @end */
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void cuart_render_dual_viewport_panels(void *param_1)

{
  short sVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  /* stock frame offsets 0x5c..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* puStack_5c;
    uint8_t auStack_58[4];
    uint32_t auStack_54[11];
  } frame_;
  struct {   /* stock frame layout: SP-0x28 .. SP-0x8 (0x20 bytes) */
    uint32_t uStack_28;  /* +0x00 */
    uint32_t auStack_24[5];  /* +0x04 */
    uint8_t auStack_10[8];  /* +0x18 */
  } _cfg_28;
  
  iVar3 = (int)param_1 + 8;
  iVar4 = menu_item_register(iVar3,0x2030058);
  iVar5 = menu_item_register(iVar3,0x203005a);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (_cfg_28.auStack_10,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)((int)frame_.auStack_54 + iVar6) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 0x10);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].fn)
            (_cfg_28.auStack_10,((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].adj + iVar5);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)((int)frame_.auStack_54 + iVar6 + 8) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 0x10);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  puVar2 = frame_.auStack_54 + 3;
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
  frame_.puStack_5c = frame_.auStack_54 + 1;
  iVar7 = gui_size_get_width((const GuiSize *)(const void *)frame_.puStack_5c);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 5), (0x260 - iVar6) - iVar7, 0x198);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 7), 0x260 - iVar6, 0x198);
  iVar7 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar7 + 0x10);
  iVar6 = 8;
  do {
    iVar8 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)frame_.auStack_54 + iVar6 + 0x10);
    iVar6 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar4,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  iVar4 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)frame_.auStack_54 + iVar6 + 0x18);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar5,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  iVar4 = menu_item_register(iVar3,0x2030059);
  iVar5 = menu_item_register(iVar3,0x203005b);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (frame_.auStack_54 + 9,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].fn)
            (&_cfg_28.uStack_28,((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].adj + iVar5);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
  iVar3 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_54 + 9));
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), (0x260 - iVar6) - iVar3, 0x168);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 3), 0x260 - iVar6, 0x168);
  iVar3 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar3 + 0x10);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(iVar4 + sVar1,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  iVar3 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar3 + 0x10);
  iVar6 = 8;
  do {
    iVar4 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 8);
    iVar6 = iVar4;
  } while (iVar4 != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar5,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), 2);
  gui_size_delete((GuiSize *)(void *)&_cfg_28.uStack_28, 2);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.auStack_54 + 9), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 7), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 5), 2);
  gui_size_delete((GuiSize *)(void *)puVar2, 2);
  gui_size_delete((GuiSize *)(void *)frame_.puStack_5c, 2);
  return;
}

/* @k10d return_1_stub_103b8a76 @ 0x103b8a76
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 051_console_uart_driver (address-natural: after copy_word_from_helper 0x103b8a54)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cuart_return_1_stub_103b8a76(void)

{
  return 1;
}

/* @k10d return_1_stub_103b8a8a @ 0x103b8a8a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 051_console_uart_driver (address-natural: after copy_word_from_helper 0x103b8a54)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cuart_return_1_stub_103b8a8a(void)

{
  return 1;
}

/* @k10d set_object_and_three_substates @ 0x103b6dbe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Sets a virtual state on an object and three sub-objects based on a mode parameter.
 * summary:
 *   The function retrieves an object from param_1+8 via menu_item_register and calls its
 *   virtual slot 2 to set a state to 0, then to param_2. If param_2 is non-zero, it
 *   processes three sub-objects (indices 0xc, 0xd, 0xe) from param_1+0x28. For each, it
 *   checks a property via get_setting_by_mode_index_104f0e20; if the value is 0x58, it sets
 *   the sub-state to 1, otherwise it retrieves data via select_and_copy_rodata_entry,
 *   passes it to gui_glyph_text_draw, and sets the state to 1. Finally, it sets the main object's
 *   state to 1.
 * @end */
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void cuart_set_object_and_three_substates(void *param_1,int param_2)

{
  int iVar1;
  byte *pbVar2;
  void *pvVar3;
  int iVar4;
  
  iVar4 = (int)param_1 + 8;
  iVar1 = menu_item_register(iVar4,0x2030004);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  iVar1 = menu_item_register(iVar4,0x2030033);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),param_2);
  if (param_2 != 0) {
    iVar1 = get_setting_by_mode_index_104f0e20(*(int *)((int)param_1 + 0x28),0xc);
    if (iVar1 == 0x58) {
      iVar1 = menu_item_register(iVar4,0x2030026);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    else {
      pbVar2 = (byte *)select_and_copy_rodata_entry(*(uint32_t *)((int)param_1 + 0x28),iVar1,(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
      pvVar3 = (void *)menu_item_register(iVar4,0x2030023);
      gui_glyph_text_draw(pvVar3,pbVar2);
      iVar1 = menu_item_register(iVar4,0x2030023);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    iVar1 = get_setting_by_mode_index_104f0e20(*(int *)((int)param_1 + 0x28),0xd);
    if (iVar1 == 0x58) {
      iVar1 = menu_item_register(iVar4,0x2030027);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    else {
      pbVar2 = (byte *)select_and_copy_rodata_entry(*(uint32_t *)((int)param_1 + 0x28),iVar1,(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
      pvVar3 = (void *)menu_item_register(iVar4,0x2030024);
      gui_glyph_text_draw(pvVar3,pbVar2);
      iVar1 = menu_item_register(iVar4,0x2030024);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    iVar1 = get_setting_by_mode_index_104f0e20(*(int *)((int)param_1 + 0x28),0xe);
    if (iVar1 == 0x58) {
      iVar1 = menu_item_register(iVar4,0x2030028);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    else {
      pbVar2 = (byte *)select_and_copy_rodata_entry(*(uint32_t *)((int)param_1 + 0x28),iVar1,(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
      pvVar3 = (void *)menu_item_register(iVar4,0x2030025);
      gui_glyph_text_draw(pvVar3,pbVar2);
      iVar1 = menu_item_register(iVar4,0x2030025);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
    }
    iVar1 = menu_item_register(iVar4,0x2030009);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  return;
}

/* @k10d show_status_message @ 0x103b7b72
 * name: traced (first_boot: its one call, param_2 = 3, shows "No card in the camera")
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Shows status message screen param_2 (1..10, 100, 0x65): sets the message object's display
 *   timeout (param_1[0xd] = 15000, 60000 for some messages), selects the message's item
 *   0x20c0000 + k through menu_item_register and makes it visible via its vtable slot 1.
 *   Stock calls it from t28 (dispatch_state_transition_1039ed80) when the camera finds no card;
 *   the screen is then drawn by t2 through ui_screen_request_sync_set_active / ui_request_dispatch.
 * @end */
#include "ui_screen_base.h"
#include "console_uart.h"

/* WARNING: Instruction at (ram,0x103b7bea) overlaps instruction at (ram,0x103b7be8)
    */

void cuart_show_status_message(cls_1056ac8c *param_1,int param_2)

{
  int iVar1;
  uint32_t *puVar2;
  
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  if (param_1->field_0x4 == '\0') {
    (((vtbl_entry*)(param_1->field_0x0))[8].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[8].adj,0);
  }
  puVar2 = &param_1->field5_0x8;
  param_1->field_0x34 = 15000;
  iVar1 = menu_item_register((int)puVar2,0x20c0001);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  if (param_2 - 1U < 0x65) {
    *(int *)&param_1->field_0x40 = param_2;
    switch(param_2) {
    case 1:
      iVar1 = menu_item_register((int)puVar2,0x20c0003);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 2:
      iVar1 = menu_item_register((int)puVar2,0x20c0004);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 3:
      iVar1 = menu_item_register((int)puVar2,0x20c0005);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 4:
      iVar1 = menu_item_register((int)puVar2,0x20c0006);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 5:
      iVar1 = menu_item_register((int)puVar2,0x20c0007);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 6:
      iVar1 = menu_item_register((int)puVar2,0x20c0008);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 7:
      iVar1 = menu_item_register((int)puVar2,0x20c0009);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 8:
      iVar1 = menu_item_register((int)puVar2,0x20c000a);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 9:
      iVar1 = menu_item_register((int)puVar2,0x20c000b);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 10:
      iVar1 = menu_item_register((int)puVar2,0x20c000c);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 100:
      param_1->field_0x34 = 60000;
      iVar1 = menu_item_register((int)puVar2,0x20c0002);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 0x65:
      cuart_register_menu_item_with_label_103b85e0(param_1);
    default:
code_r0x103b7de0:
    }
    ui_screen_dispatch_event((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar2,param_1);
    ui_screen_request_sync_set_active((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar2);
    ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)puVar2,1);
    if (param_2 == 10) {
      iVar1 = *(int *)(param_1->field_0x2c);
      (((vtbl_entry*)(iVar1))[2].fn)
                ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120069,2);
      iVar1 = query_object_property_via_temp_104f2570(param_1->field_0x28);
      if (iVar1 == 0) {
        wait_for_flag_then_cleanup(param_1->field_0x38);
        iVar1 = *(int *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar1))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x112006b,0);
      }
      else {
        iVar1 = *(int *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar1))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x112006d,0);
      }
      iVar1 = *(int *)(param_1->field_0x2c);
      (((vtbl_entry*)(iVar1))[2].fn)
                ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120069,0);
      (((vtbl_entry*)(param_1->field_0x0))[14].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x1120004,0);
    }
    return;
  }
  *(int *)&param_1->field_0x40 = param_2;
  goto code_r0x103b7de0;
}

/* @k10d store_pointer_at_offset_0x44 @ 0x103b85da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */

void cuart_store_pointer_at_offset_0x44(int param_1,void *param_2)

{
  *(void **)(param_1 + 0x44) = param_2;
  return;
}

/* @k10d toggle_object_state_flags @ 0x103b8546
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */

void cuart_toggle_object_state_flags(void *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = *(int **)((int)param_1 + 0x2c);
  if (param_2 == 0) {
    (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0x1120067,0);
    iVar2 = **(int **)((int)param_1 + 0x2c);
    (((vtbl_entry*)(iVar2))[2].fn)
              ((int)*(int **)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[2].adj,0x1120072,1);
  }
  else {
    (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0x1120067,1);
    iVar2 = **(int **)((int)param_1 + 0x2c);
    (((vtbl_entry*)(iVar2))[2].fn)
              ((int)*(int **)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[2].adj,0x1120072,0);
    iVar2 = **(int **)((int)param_1 + 0x2c);
    (((vtbl_entry*)(iVar2))[2].fn)
              ((int)*(int **)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[2].adj,0x1120065,0);
  }
  return;
}
