/* @k10d process_sensor_readout_request_104c50e4 @ 0x104c50e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Validates and dispatches a sensor readout command, handling initialization or data
 *   transfer based on state.
 * summary:
 *   The function checks a status flag via cm_read_byte_at_offset_104c2842. If valid, it
 *   processes the request using aligned_pool_buf_alloc. Depending on the state at
 *   param_1+0x50, it either initializes a buffer (calling
 *   playback_catalog_queue_op_param and looping with eventflag_wai_flg) or performs a
 *   data transfer (calling playback_catalog_queue_op_0). It sets a flag at param_1+0x219 and
 *   returns a status code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"
#include "aligned_pool_buf.h"
#include "config_mgr_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_sensor_readout_request_104c50e4(int param_1,void *param_2)

{
  char cVar4;
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  int extraout_r4;
  int iVar5;
  uint32_t uVar6;
  uint32_t *puVar7;
  /* stock frame offsets 0x3c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[2];
    uint8_t pad_0_[40];
    uint uStack_c;
  } frame_;
  puVar7 = (uint32_t *)frame_.auStack_3c;
  iVar5 = *(int *)((int)param_2 + 0x18);
  *(uint8_t *)(param_1 + 0x219) = 0;
  cVar4 = cm_read_byte_at_offset_104c2842((char *)((int)param_2 + 0x34),iVar5);
  if (cVar4 == '\0') {
    *(uint8_t *)((int)param_2 + 0x210) = 0;
    iVar5 = 0;
  }
  else {
    uVar1 = cm_FUN_104c287e((int)((void *)((int)param_2 + 0x34)), (int)(iVar5));
    iVar2 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)(param_2),uVar1);
    if (iVar2 == 0) {
      if (*(int *)((int)param_2 + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      *(uint8_t *)((int)param_2 + 0x210) = 0;
      iVar5 = 0;
    }
    else {
      if (*(int *)(param_1 + 0x50) == 0) {
        rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
        iVar2 = *(int *)(param_1 + 0x48);
        uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_2));
        uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(param_2)));
        uVar6 = *(uint32_t *)((int)param_2 + 0x3c);
        *puVar7 = uVar1;
        puVar7[1] = uVar6;
        extraout_r4 = playback_catalog_queue_op_param((PlaybackImageCatalog *)(uintptr_t)(iVar2),param_1 + 0x18,iVar5,uVar3,*puVar7,puVar7[1]);
        iVar5 = 0;
        if (extraout_r4 != 0) {
          frame_.uStack_c = 0;
          do {
            rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
            rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), frame_.uStack_c);
          } while ((frame_.uStack_c & 0xe000000) == 0);
          playback_catalog_finish_op((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
          if (*(int *)(param_1 + 0x40) == 0) {
            iVar5 = 0;
          }
          else {
            iVar5 = 1;
          }
        }
      }
      else {
        iVar2 = *(int *)(param_1 + 0x48);
        uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_2));
        uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(param_2)));
        *puVar7 = *(uint32_t *)((int)param_2 + 0x3c);
        iVar5 = playback_catalog_queue_op_0((PlaybackImageCatalog *)(uintptr_t)(iVar2),iVar5,uVar3,uVar1,*puVar7);
      }
      if (((iVar5 == 0) && (iVar2 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48))), iVar2 == 0)) &&
         (iVar2 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar2 != 0)) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      *(char *)((int)param_2 + 0x210) = (char)iVar5;
    }
  }
  return iVar5;
}
