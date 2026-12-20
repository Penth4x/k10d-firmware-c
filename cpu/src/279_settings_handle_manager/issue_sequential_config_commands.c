/* @k10d issue_sequential_config_commands @ 0x10520bc6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Issues a sequence of configuration commands via gui_histogram_base_draw_bar based
 *   on object state and a dynamic list.
 * summary:
 *   The function checks a flag at offset 4 of the object. If set, it calls
 *   gui_histogram_base_draw_bar multiple times with fixed offsets and parameters. It
 *   then iterates over a list pointed to by offset 0x12, adjusting parameters based on bit
 *   flags in the list items, and issues further commands for each item. The specific
 *   subsystem (display, sensor, etc.) is not identifiable from the code or callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_histogram_base.h"

void issue_sequential_config_commands(cls_105d71e4 *param_1)

{
  short sVar1;
  uint16_t uVar2;
  byte bVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  byte *pbVar7;
  int iVar8;
  uint16_t *puVar9_h;
  uint32_t auStackY_24[2];   /* grown: written through an alias up to +8 */
  
  
  puVar9_h = (uint16_t *)auStackY_24;
  if (param_1->field_0x4 != 0) {
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)param_1->field_0x0,(uint)(ushort)param_1->field_0x2,
                 0x120,0x78,0);
    sVar1 = param_1->field_0x0;
    uVar6 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 0xe;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x48),(uint)uVar6,0x48,
                 puVar9_h[1],puVar9_h[3]);
    sVar1 = param_1->field_0x0;
    uVar6 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 0xe;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0xd8),(uint)uVar6,0x48,
                 puVar9_h[1],puVar9_h[3]);
    uVar6 = param_1->field_0x0;
    uVar5 = param_1->field_0x2;
    puVar9_h[1] = 2;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)uVar5,0x120,puVar9_h[1],
                 puVar9_h[3]);
    sVar1 = param_1->field_0x2;
    uVar6 = param_1->field_0x0;
    puVar9_h[1] = 2;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)(ushort)(sVar1 + 0x76),0x120,
                 puVar9_h[1],puVar9_h[3]);
    uVar6 = param_1->field_0x0;
    uVar5 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)uVar5,2,puVar9_h[1],
                 puVar9_h[3]);
    sVar1 = param_1->field_0x0;
    uVar6 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x11e),(uint)uVar6,2,
                 puVar9_h[1],puVar9_h[3]);
    uVar4 = (uint)*(ushort *)((int)*(uint32_t **)&param_1->field_0x24 + 6);
    pbVar7 = (byte *)**(uint32_t **)&param_1->field_0x24;
    iVar8 = 0;
    uVar6 = param_1->field_0x0 + 4;
    if (uVar4 != 0) {
      do {
        bVar3 = *pbVar7;
        uVar5 = (ushort)bVar3;
        pbVar7 = pbVar7 + 1;
        if ((bVar3 & 1) != 0) {
          uVar5 = uVar5 + 1;
        }
        sVar1 = param_1->field_0x2;
        uVar2 = param_1->field_0x2c;
        puVar9_h[1] = uVar5;
        puVar9_h[3] = uVar2;
        gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)(ushort)((sVar1 - uVar5) + 0x74),2,
                     puVar9_h[1],puVar9_h[3]);
        uVar6 = uVar6 + 1;
        iVar8 = iVar8 + 1;
      } while (iVar8 < (int)uVar4);
    }
  }
  return;
}
