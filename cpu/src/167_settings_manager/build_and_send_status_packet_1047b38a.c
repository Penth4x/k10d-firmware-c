/* @k10d build_and_send_status_packet_1047b38a @ 0x1047b38a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a 2-byte status packet from object flags and sends it via a helper function.
 * summary:
 *   The function checks a condition via fat_drive_desc_is_ready. If true, it retrieves a
 *   sub-object pointer and initializes a local structure (_cfg_18.uStack_18) using
 *   init_small_struct_or_alloc. It then populates the structure with boolean flags derived
 *   from calls to settings_getter with various IDs (0xc2, 0x9c, 0xa3, 0x3d) and values from
 *   the sub-object. Finally, it calls free_if_flag_set_1051d1de to transmit the 2-byte
 *   packet.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "capture_state_mgr_276.h"
#include "mode_state_ctrl_107.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_a.h"
#include "settings_core_ops_d.h"

void build_and_send_status_packet_1047b38a(int param_1)

{
  struct {
    uint8_t uStack_18;
    uint8_t uStack_17;
    int iStack_14;
    uint8_t uStack_10;
    uint8_t uStack_f;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_18;
  int iVar1;
  char cVar2;
  int iVar3;
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar3 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    init_small_struct_or_alloc(&_cfg_18.uStack_18);
    _cfg_18.iStack_14 = iVar3 + 0x124;
    _cfg_18.uStack_e = *(uint16_t *)(iVar3 + 300);
    _cfg_18.uStack_c = *(uint16_t *)(iVar3 + 0x12e);
    iVar1 = *(int *)(iVar3 + 0x120);
    if (iVar1 != 0) {
      if (*(int *)(iVar3 + 4) == 0) {
        _cfg_18.uStack_f = 1;
      }
      else if (*(int *)(iVar3 + 4) == 1) {
        _cfg_18.uStack_f = 0;
      }
      else {
        cVar2 = settings_getter(iVar1,0xc2);
        _cfg_18.uStack_f = 1;
        if (cVar2 != '\0') {
          _cfg_18.uStack_f = 0;
        }
      }
      cVar2 = settings_getter(iVar1,0x9c);
      _cfg_18.uStack_18 = cVar2 == '\x01';
      cVar2 = settings_getter(iVar1,0xa3);
      _cfg_18.uStack_17 = cVar2 != '\x02';
      cVar2 = settings_getter(iVar1,0x3d);
      _cfg_18.uStack_10 = cVar2 == '\0';
      /* stock passes the ADDRESS of the record (r6 = r11 = fp-16, mov r11,r6 in the delay slot at 0x1047b452):
       * process_event_and_update_state reads its flags through it (update_object_state_field: +8) */
      iVar1 = increment_two_counters_on_nonzero_check(*(int *)(param_1 + 0x50),iVar3,(uint32_t)(uintptr_t)&_cfg_18.uStack_18);
      if (iVar1 == 0) {
        *(uint32_t *)(param_1 + 0x34) = 1;
      }
      else {
        *(uint32_t *)(param_1 + 0x34) = 0;
        iVar1 = FUN_10477ffe((uint32_t)(*(uint32_t *)(param_1 + 0x50)), (short *)(iVar3 + 8));
        if (iVar1 != 0) {
          *(uint8_t *)(param_1 + 0x80) = 0;
        }
      }
    }
    free_if_flag_set_1051d1de(&_cfg_18.uStack_18,2);
  }
  return;
}
