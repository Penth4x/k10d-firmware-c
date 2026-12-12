/* @k10d FUN_1050f814 @ 0x1050f814
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 196 bytes)
 * unit: 271_test_mode_manager (address-natural: after populate_exposure_params_and_log 0x1050f332)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050f814(int param_1)

{
  uintptr_t sp;
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_c;
    uint32_t uStack_8;
  } frame_;
  *(ushort *)(param_1 + 0x11c) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x58) ^ 0xffff) + 1;
  *(ushort *)(param_1 + 0x11e) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x5a) ^ 0xffff) + 1;
  *(ushort *)(param_1 + 0x120) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x5c) ^ 0xffff) + 1;
  *(ushort *)(param_1 + 0x122) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x5e) ^ 0xffff) + 1;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2178) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217a) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217c) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217e) = 0;
  *(uint16_t *)(param_1 + 0x624) = 0;
  *(uint16_t *)(param_1 + 0x626) = 0;
  *(uint16_t *)(param_1 + 0x628) = 0;
  *(uint16_t *)(param_1 + 0x62a) = 0;
  *(uint32_t *)(param_1 + 0x650) = *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0x48);
  __trap_call_kernel_service_with_param(&frame_.uStack_c);
  *(uint32_t *)(param_1 + 0x6b0) = frame_.uStack_c;
  *(uint32_t *)(param_1 + 0x6b4) = frame_.uStack_8;
  return;
}
