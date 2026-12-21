/* @k10d create_seven_channel_handles @ 0x1039a1fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Creates seven channel handles on an object, stores them at fixed offsets, and performs
 *   a one-time configuration on the first.
 * summary:
 *   The function initializes a base object via forward_call_via_offset_0x20 and obtains a
 *   context pointer via call_subroutine_with_offset_0x20. It then creates seven handles
 *   using allocate_and_init_2d_buffer_1039c664 and allocate_and_init_object_entry with
 *   distinct identifiers (0x50a0001-0x50a0007), storing the results in the object structure
 *   at offsets 0x24 through 0x3c. It performs a virtual call on the first handle,
 *   calculates dimensions using return_first_word_1045c514/1045c51e, and calls
 *   invoke_virtual_slot_two_1039ca9a on all created handles before cleanup.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void create_seven_channel_handles(cls_10563750 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  short sVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  /* stock frame offsets 0x54..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_54[4];
    uint8_t pad_0_[24];
    uint32_t* puStack_2c;
    uint8_t auStack_28[8];
  } frame_;
  struct {   /* stock frame layout: SP-0x20 .. SP-0x8 (0x18 bytes) */
    uint32_t uStack_20;  /* +0x00 */
    uint32_t auStack_1c[5];  /* +0x04 */
  } _cfg_20;
  
  piVar7 = (int *)frame_.auStack_54;
  forward_call_via_offset_0x20(param_1,(uint *)0x10561920/*ROM*/,param_3,param_4);
  pvVar2 = (void *)call_subroutine_with_offset_0x20((int)param_1,(void *)0x50a0000);
  *piVar7 = 1;
  iVar3 = allocate_and_init_2d_buffer_1039c664((int)param_1,(int)pvVar2,(void *)0x50a0001,1,*piVar7);
  *(int *)&param_1->field_0x3c = iVar3;
  *piVar7 = 9;
  *(uint8_t *)((int)piVar7 + 7) = 1;
  piVar7[2] = 1;
  piVar7[3] = 0x18;
  iVar3 = allocate_and_init_object_entry((int)param_1,(int)pvVar2,(void *)0x50a0002,1,*piVar7,
                       *(uint8_t *)((int)piVar7 + 7),piVar7[2],*(short *)((int)piVar7 + 0xe));
  param_1->field_0x24 = iVar3;
  *piVar7 = 9;
  *(uint8_t *)((int)piVar7 + 7) = 1;
  piVar7[2] = 1;
  piVar7[3] = 0x18;
  iVar3 = allocate_and_init_object_entry((int)param_1,(int)pvVar2,(void *)0x50a0003,1,*piVar7,
                       *(uint8_t *)((int)piVar7 + 7),piVar7[2],*(short *)((int)piVar7 + 0xe));
  param_1->field_0x28 = iVar3;
  *piVar7 = 9;
  *(uint8_t *)((int)piVar7 + 7) = 1;
  piVar7[2] = 1;
  piVar7[3] = 0x18;
  iVar3 = allocate_and_init_object_entry((int)param_1,(int)pvVar2,(void *)0x50a0004,1,*piVar7,
                       *(uint8_t *)((int)piVar7 + 7),piVar7[2],*(short *)((int)piVar7 + 0xe));
  param_1->field_0x2c = iVar3;
  *piVar7 = 9;
  *(uint8_t *)((int)piVar7 + 7) = 1;
  piVar7[2] = 1;
  piVar7[3] = 0x18;
  iVar3 = allocate_and_init_object_entry((int)param_1,(int)pvVar2,(void *)0x50a0005,1,*piVar7,
                       *(uint8_t *)((int)piVar7 + 7),piVar7[2],*(short *)((int)piVar7 + 0xe));
  param_1->field_0x30 = iVar3;
  *piVar7 = 9;
  *(uint8_t *)((int)piVar7 + 7) = 1;
  piVar7[2] = 1;
  piVar7[3] = 0x18;
  iVar3 = allocate_and_init_object_entry((int)param_1,(int)pvVar2,(void *)0x50a0006,1,*piVar7,
                       *(uint8_t *)((int)piVar7 + 7),piVar7[2],*(short *)((int)piVar7 + 0xe));
  *(int *)&param_1->field_0x34 = iVar3;
  *piVar7 = 8;
  iVar3 = allocate_and_init_2d_buffer_1039c664((int)param_1,(int)pvVar2,(void *)0x50a0007,0xb,*piVar7);
  *(int *)&param_1->field_0x38 = iVar3;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (&_cfg_20.uStack_20,iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj);
  frame_.puStack_2c = _cfg_20.auStack_1c + 1;
  iVar3 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_20.uStack_20);
  iVar4 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_20.uStack_20);
  gui_point_new((GuiPoint *)(void *)frame_.puStack_2c, (0x240U - iVar3 >> 1) + 0x20, (0x1b0U - iVar4 >> 1) + 0x18);
  iVar5 = *(int *)&param_1->field_0x38;
  iVar4 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar3 = 8;
  do {
    iVar6 = iVar3 + -4;
    *(uint32_t *)(frame_.auStack_28 + iVar3 + -4) = *(uint32_t *)((int)_cfg_20.auStack_1c + iVar3);
    iVar3 = iVar6;
  } while (iVar6 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(iVar5 + sVar1,frame_.auStack_28);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
  invoke_virtual_slot_two_1039ca9a(param_1,param_1->field_0x24,0);
  invoke_virtual_slot_two_1039ca9a(param_1,param_1->field_0x28,0);
  invoke_virtual_slot_two_1039ca9a(param_1,param_1->field_0x2c,0);
  invoke_virtual_slot_two_1039ca9a(param_1,param_1->field_0x30,0);
  invoke_virtual_slot_two_1039ca9a(param_1,*(int *)&param_1->field_0x34,0);
  invoke_virtual_slot_two_1039ca9a(param_1,*(int *)&param_1->field_0x38,0);
  invoke_virtual_slot_two_1039ca9a(param_1,*(int *)&param_1->field_0x3c,0);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar2);
  gui_point_delete((GuiPoint *)(void *)frame_.puStack_2c, 2);
  gui_size_delete((GuiSize *)(void *)&_cfg_20.uStack_20, 2);
  return;
}
