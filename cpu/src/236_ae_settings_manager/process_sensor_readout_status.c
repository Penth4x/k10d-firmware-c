/* @k10d process_sensor_readout_status @ 0x104ca8dc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks sensor readout status and updates a state field based on readout completion or
 *   error conditions.
 * summary:
 *   The function reads a status value from a pointer at offset 0x1e0 of the input object.
 *   If the status is zero, it clears the state field at 0x214. Otherwise, it performs a
 *   series of checks and calls helper functions (playback_catalog_read_entry_exif,
 *   aligned_pool_buf_alloc) to process the readout. It updates the state field at
 *   0x214 to 0, 3, or leaves it unchanged based on the results of these operations and the
 *   value at offset 0x10 of an intermediate object. It also calls
 *   playback_catalog_queue_op_param and playback_catalog_finish_op, which appear to manage
 *   sensor or AFE state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"
#include "aligned_pool_buf.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_sensor_readout_status(int param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint uVar5;
  int extraout_r4;
  uint32_t uVar6;
  uint32_t *puVar7;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_30[2];
    uint8_t pad_0_[28];
    uint uStack_c;
  } frame_;
  puVar7 = (uint32_t *)frame_.auStack_30;
  iVar1 = FUN_1052d626((int)(*(uint32_t *)(param_1 + 0x1e0)));
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    iVar1 = 0;
  }
  else {
    iVar2 = empty_stub_1052d61a((uint32_t)(*(uint32_t *)(param_1 + 0x1e0)));
    uVar6 = *(uint32_t *)(param_1 + 0x48);
    uVar3 = FUN_1052d626((int)(*(uint32_t *)(param_1 + 0x1e0)));
    iVar4 = playback_catalog_read_entry_exif((PlaybackImageCatalog *)(uintptr_t)(uVar6),uVar3,*(uint32_t *)(iVar2 + 8));
    iVar1 = 0;
    if (iVar4 != 0) {
      call_helper_with_offset_arg_1052d62e(*(uint32_t *)(param_1 + 0x1e0));
      iVar1 = FUN_1052d61c((int)(*(uint32_t *)(param_1 + 0x1e0)));
      uVar3 = FUN_104c287e((int)(iVar2), (int)(3));
      iVar4 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)(iVar1)),(int)(uVar3));
      if (iVar4 == 0) {
        uVar3 = 3;
        if (*(int *)(iVar1 + 0x10) != 2) {
          uVar3 = 0;
        }
        *(uint32_t *)(param_1 + 0x214) = uVar3;
        return 0;
      }
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
      iVar4 = *(int *)(param_1 + 0x48);
      uVar5 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(iVar1));
      uVar3 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(iVar1)));
      uVar6 = *(uint32_t *)(iVar2 + 8);
      *puVar7 = uVar3;
      puVar7[1] = uVar6;
      extraout_r4 = playback_catalog_queue_op_param((PlaybackImageCatalog *)(uintptr_t)(iVar4),param_1 + 0x18,3,uVar5,*puVar7,puVar7[1]);
      iVar1 = 0;
      if (extraout_r4 != 0) {
        frame_.uStack_c = 0;
        do {
          rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
          rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), frame_.uStack_c);
        } while ((frame_.uStack_c & 0xe000000) == 0);
        playback_catalog_finish_op((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
        iVar1 = 1;
        if (*(int *)(param_1 + 0x40) == 0) {
          iVar1 = 0;
        }
      }
    }
    if (iVar1 == 0) {
      *(uint32_t *)(param_1 + 0x214) = 0;
      iVar2 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
      if ((iVar2 == 0) &&
         (iVar2 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar2 != 0)) {
        *(uint32_t *)(param_1 + 0x214) = 3;
      }
    }
  }
  return iVar1;
}
