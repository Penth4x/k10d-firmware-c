/* @k10d init_object_state_once @ 0x10414196
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes a struct's state fields and calls two setup functions if a flag at offset
 *   0x80 is zero.
 * summary:
 *   Checks if the byte at param_1 + 0x80 is zero; if so, sets it to 1 to prevent re-
 *   initialization. It populates a local stack structure with constants and values derived
 *   from param_1 + 0x4c, calls read_exposure_params_via_vtable, then calls
 *   init_three_buffer_pools with param_1 + 0x50. Finally, it writes a pointer to param_1 +
 *   0x40 into the object at param_1 + 0x50 and calls a function at 0x10514e52.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_object_state_once(int param_1)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    ushort uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_24;
  struct {
    ushort uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint32_t uStack_48;
    int iStack_44;
    uint8_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint32_t uStack_38;
  
  uint8_t tail_[4];
} _cfg_50;
  uintptr_t sp;
  struct {   /* stock frame layout: the callee reads past auStack_34 */
    uint8_t auStack_34[4];
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
  
  uint8_t tail_[4];
} _cfg_34;
  if (*(char *)(param_1 + 0x80) == '\0') {
    *(uint8_t *)(param_1 + 0x80) = 1;
    _cfg_50.iStack_44 = 8;
    _cfg_50.uStack_3e = 0x80;
    _cfg_50.uStack_50 = 0;
    _cfg_50.uStack_4e = 0;
    _cfg_50.uStack_4c = 0;
    _cfg_50.uStack_4a = 0;
    _cfg_50.uStack_48 = 0;
    _cfg_50.uStack_40 = 1;
    _cfg_50.uStack_3c = 0x20;
    _cfg_50.uStack_38 = 0;
    read_exposure_params_via_vtable(*(uint32_t *)(param_1 + 0x4c),&_cfg_50.uStack_50);
    _cfg_24.uStack_20 = 4;
    _cfg_24.uStack_1a = 0;
    _cfg_34.uStack_30 = 2;
    _cfg_34.uStack_2c = 3;
    _cfg_34.uStack_28 = 0;
    _cfg_34.auStack_34[0] = 0;
    _cfg_24.uStack_24 = _cfg_50.uStack_48;
    if (_cfg_50.iStack_44 == 8) {
      _cfg_24.uStack_20 = 4;
      _cfg_24.uStack_1a = (uint16_t)(((uint)_cfg_50.uStack_50 << 1) / 3);
    }
    else if (_cfg_50.iStack_44 == 0xc) {
      _cfg_24.uStack_20 = 3;
      _cfg_24.uStack_1a = (uint16_t)((int)(uint)_cfg_50.uStack_50 >> 1);
    }
    _cfg_24.uStack_1c = _cfg_50.uStack_50;
    _cfg_24.uStack_10 = _cfg_50.uStack_38;
    _cfg_24.uStack_18 = _cfg_50.uStack_4e;
    _cfg_24.uStack_16 = _cfg_50.uStack_3e;
    _cfg_24.uStack_14 = _cfg_50.uStack_3c;
    _cfg_24.uStack_c = _cfg_50.uStack_4c;
    _cfg_24.uStack_a = _cfg_50.uStack_4a;
    init_three_buffer_pools(*(int *)(param_1 + 0x50),_cfg_34.auStack_34,&_cfg_24.uStack_24);
    *(int *)(*(int *)(param_1 + 0x50) + 0x68) = param_1 + 0x40;
    FUN_10514e52((int)(*(uint32_t *)(param_1 + 0x50)), (uint8_t)(1));
  }
  return;
}
