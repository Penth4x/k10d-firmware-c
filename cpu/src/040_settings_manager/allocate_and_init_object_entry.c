/* @k10d allocate_and_init_object_entry @ 0x1039c8d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an object entry, optionally initializes it, links it into a list, and calls a
 *   virtual method.
 * summary:
 *   The function calculates an offset based on param_5 and calls gui_factory_create_component to
 *   allocate or retrieve an object pointer. If param_7 is non-zero, it calls
 *   call_helper_and_set_flag_104b7726 to initialize the object at a specific offset. It
 *   then calls gui_container_add_child to link the new object into a structure
 *   pointed to by param_2. Finally, it invokes a virtual method (slot 2) on the object with
 *   param_6 as an argument and returns the object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "gui_container.h"

int allocate_and_init_object_entry(int param_1,int param_2,void *param_3,short param_4,int param_5,uint8_t param_6,
                int param_7,short param_8)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar2 = (void *)((param_5 + -1) * 0x18 + 0x18U & 0xffff);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_3),(void *)((param_4 + -1) * 0x18 + 0x20U & 0xffff),pvVar2);
  if (param_7 != 0) {
    gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar1),param_8 * 0x18, (uint32_t)param_7);
  }
  gui_container_add_child((void *)param_2,pvVar1,(void *)param_7,pvVar2);
  (((vtbl_entry*)(*(int *)((int)pvVar1 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar1 + 0xc) + 8) + (int)pvVar1,param_6);
  return (int)pvVar1;
}
