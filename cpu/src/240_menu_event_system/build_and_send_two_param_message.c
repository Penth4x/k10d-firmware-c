/* @k10d build_and_send_two_param_message @ 0x104cf5d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Constructs a message from two or four parameters and dispatches it to a target object.
 * summary:
 *   The function allocates a temporary object (cls_105a6f84), retrieves a context pointer
 *   via cpucom_channel_mgr_get_instance, and populates the object with values from
 *   cpucom_pkt_n_get_byte0/932 (and 96e/98c if param_2 is non-zero). It then
 *   formats these values into a buffer using format_string_to_buffer_10545140 with a mode-
 *   dependent string pointer, retrieves a target object from param_1+0x38, and sends the
 *   buffer to it via gui_glyph_text_draw and a virtual call. The temporary object is deleted at the
 *   end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void build_and_send_two_param_message(int param_1,int param_2)

{
  int iVar1;
  void *pvVar2;
  void *pvVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  byte abStack_64 [80];
  cls_105a6f84 cStack_14;
  cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(&cStack_14));
  iVar1 = cpucom_channel_mgr_get_instance();
  cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(*(int *)(iVar1 + 0x1c)),&cStack_14);
  if (param_2 == 0) {
    pvVar2 = (void *)cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pvVar3 = (void *)cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    format_string_to_buffer_10545140(abStack_64,(char *)0x105b9828/*ROM*/,pvVar2,pvVar3);
  }
  else {
    pvVar2 = (void *)cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pvVar3 = (void *)cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    uVar4 = cpucom_pkt_n_get_byte2((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    uVar5 = cpucom_pkt_n_get_byte3((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    format_string_to_buffer_10545140(abStack_64,(char *)0x105b980c/*ROM*/,pvVar2,pvVar3,uVar4,uVar5);
  }
  pvVar2 = (void *)menu_item_register(*(int *)(param_1 + 0x38),0x4000002);
  gui_glyph_text_draw(pvVar2,abStack_64);
  (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
            ((int)pvVar2 + (int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8),1);
  cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(&cStack_14), 2);
  return;
}
