/* @k10d gui_rle_icon_new_init @ 0x1048e37c
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b3ea0; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3ea0 (vtable 0x105b3ea0, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b3ea0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"

int gui_rle_icon_new_init(int param_1,void *param_2,uint32_t param_3,uint32_t param_4,
                      uint16_t param_5,uint8_t param_6,uint8_t param_7)

{
  void *pv_alloc_;
  uint8_t *puVar1;
  uint8_t *puVar2;
  uint8_t auStack_20 [8];
  
  puVar1 = auStack_20;
  puVar2 = auStack_20;
  if ((param_1 != 0) ||
     (pv_alloc_ = heap_alloc((void *)0x28), param_1 = (uintptr_t)pv_alloc_, puVar2 = puVar1, (uint16_t *)param_1 != (uint16_t *)0x0)) {
    puVar2[3] = param_6;
    puVar2[7] = param_7;
    gui_drawable_new_init((GuiDrawable *)(uintptr_t)((uint16_t *)param_1),(int)param_2,param_3,param_4,puVar2[3],puVar2[7]);
    *(void **)(param_1 + 0x20) = &DAT_105b3ea0/*ROM*/;
    *(uint16_t *)(param_1 + 0x24) = param_5;
  }
  return (int)(uint16_t *)param_1;
}
