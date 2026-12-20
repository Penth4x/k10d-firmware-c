/* @k10d gui_bevel_rect_new_init @ 0x1048dbfc
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105b3e68; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3e68 (vtable 0x105b3e68, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105b3e68; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_filled_rect.h"

int gui_bevel_rect_new_init(int param_1,void *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5,uint32_t param_6,uint32_t param_7,byte param_8,byte param_9)

{
  void *pv_alloc_;
  uint8_t *puVar1;
  uint8_t *puVar2;
  uint8_t auStack_2c [20];
  
  puVar1 = auStack_2c;
  puVar2 = auStack_2c;
  if ((param_1 != 0) || (pv_alloc_ = heap_alloc((void *)0x2c), param_1 = (uintptr_t)pv_alloc_, puVar2 = puVar1, param_1 != 0)) {
    *(ushort *)(puVar2 + 2) = (ushort)param_8;
    *(ushort *)(puVar2 + 6) = (ushort)param_9;
    *(uint16_t *)(puVar2 + 10) = 7;
    puVar2[0xf] = 1;
    puVar2[0x13] = 0;
    gui_filled_rect_new_init((GuiFilledRect *)(uintptr_t)(param_1),param_2,param_3,param_4,*(uint16_t *)(puVar2 + 2),
                       *(uint16_t *)(puVar2 + 6),*(uint16_t *)(puVar2 + 10),puVar2[0xf],
                       puVar2[0x13]);
    *(void **)(param_1 + 0x20) = &DAT_105b3e68/*ROM*/;
  }
  return param_1;
}
