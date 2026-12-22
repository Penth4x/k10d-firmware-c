/* @k10d process_sensor_readout_request_104c8f5e @ 0x104c8f5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 234_settings_menu_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "rtos_event_flag.h"
#include "gui_size.h"
#include "playback_image_catalog.h"
#include "aligned_pool_buf.h"
#include "config_mgr_ops.h"
#include "sensor_pipe_cmd_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool process_sensor_readout_request_104c8f5e(int param_1)

{
  char cVar4;
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  int extraout_r4;
  bool bVar5;
  bool bVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  int *piVar10;
  uint32_t auStack_260[5];
  struct {   /* stock frame layout: SP-0x22c .. SP-0x8 (0x224 bytes) */
    cls_105b9458 cStack_22c;  /* +0x00 */
    uint32_t auStack_18[2];  /* +0x214 */
    uint32_t auStack_10[2];  /* +0x21c */
  } _cfg_22c;
  
  piVar10 = (int *)auStack_260;
  cls_105b9458_new(&_cfg_22c.cStack_22c);
  copy_large_struct((uint32_t *)(*(int *)(param_1 + 0xbc) + 0x34),*(uint32_t **)(param_1 + 0xd8));
  *(uint32_t *)(*(int *)(param_1 + 0xbc) + 0x18) = 2;
  *(uint8_t *)(*(int *)(param_1 + 0xbc) + 0x210) = 0;
  cVar4 = cm_read_byte_at_offset_104c2842(*(void **)(param_1 + 0xd8),2);
  if (cVar4 == '\0') {
    *(uint32_t *)(param_1 + 0x214) = 0;
LAB_104c91d8:
    cls_105b9458_delete(&_cfg_22c.cStack_22c,2);
    return false;
  }
  uVar1 = cm_FUN_104c287e((int)(*(uint32_t *)(param_1 + 0xd8)), (int)(2));
  iVar2 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)&_cfg_22c.cStack_22c), uVar1);
  if (iVar2 == 0) {
    uVar1 = 3;
    if (_cfg_22c.cStack_22c.field_0x10 != 2) {
      uVar1 = 0;
    }
    *(uint32_t *)(param_1 + 0x214) = uVar1;
    goto LAB_104c91d8;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
  iVar2 = *(int *)(param_1 + 0x48);
  uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)&_cfg_22c.cStack_22c));
  uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(&_cfg_22c.cStack_22c)));
  uVar8 = *(uint32_t *)(*(int *)(param_1 + 0xd8) + 8);
  *piVar10 = uVar1;
  piVar10[1] = uVar8;
  extraout_r4 = playback_catalog_queue_op_param((PlaybackImageCatalog *)(uintptr_t)(iVar2),param_1 + 0x18,2,uVar3,*piVar10,piVar10[1]);
  bVar6 = false;
  if (extraout_r4 != 0) {
    _cfg_22c.auStack_10[1] = 0;
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&_cfg_22c.auStack_10[1]), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), _cfg_22c.auStack_10[1]);
    } while ((_cfg_22c.auStack_10[1] & 0xe000000) == 0);
    playback_catalog_finish_op((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    bVar6 = true;
    if (*(int *)(param_1 + 0x40) == 0) {
      bVar6 = false;
    }
  }
  if (!bVar6) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    iVar2 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    if ((iVar2 == 0) && (iVar2 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar2 != 0)
       ) {
      *(uint32_t *)(param_1 + 0x214) = 3;
    }
    goto LAB_104c91d8;
  }
  if (*(char *)(param_1 + 0x218) != '\0') {
    *(uint32_t *)(param_1 + 0x214) = 2;
    goto LAB_104c91d8;
  }
  gui_size_new_default((GuiSize *)(void *)_cfg_22c.auStack_18);
  (*(int *)&_cfg_22c.auStack_10[0]) = 1;
  uVar8 = *(uint32_t *)(param_1 + 0x4c);
  uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)&_cfg_22c.cStack_22c));
  uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(&_cfg_22c.cStack_22c)));
  *piVar10 = (int)(int *)&_cfg_22c.auStack_10[0];
  bVar5 = init_struct_and_call_two_helpers(uVar8,uVar3,uVar1,_cfg_22c.auStack_18,(uint32_t *)*piVar10);
  bVar6 = false;
  if (bVar5) {
    iVar2 = compute_buffer_size_and_init(*(void **)(param_1 + 0xbc),_cfg_22c.auStack_18,(*(int *)&_cfg_22c.auStack_10[0]));
    if (iVar2 == 0) {
      if (*(int *)(*(int *)(param_1 + 0xbc) + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      else {
        *(uint32_t *)(param_1 + 0x214) = 0;
      }
      gui_size_delete((GuiSize *)(void *)_cfg_22c.auStack_18, 2);
      goto LAB_104c91d8;
    }
    uVar7 = *(uint32_t *)(param_1 + 0x4c);
    uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)&_cfg_22c.cStack_22c));
    uVar8 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(&_cfg_22c.cStack_22c)));
    iVar2 = *(int *)(param_1 + 0xbc);
    uVar1 = *(uint32_t *)(iVar2 + 0x24);
    uVar9 = *(uint32_t *)(iVar2 + 0x28);
    *piVar10 = *(uint32_t *)(iVar2 + 0x20);
    piVar10[2] = uVar9;
    iVar2 = (*(int *)&_cfg_22c.auStack_10[0]);
    piVar10[1] = uVar1;
    piVar10[3] = iVar2;
    piVar10[4] = iVar2;
    bVar6 = build_and_send_command_packet_104c2df6(uVar7,uVar3,uVar8,_cfg_22c.auStack_18,*piVar10,piVar10[1],piVar10[2],piVar10[3],
                         piVar10[4]);
    if (bVar6) {
      if (*(char *)(param_1 + 0x218) != '\0') {
        *(uint32_t *)(param_1 + 0x214) = 2;
        bVar6 = false;
      }
      goto LAB_104c9268;
    }
  }
  *(uint32_t *)(param_1 + 0x214) = 0;
LAB_104c9268:
  *(bool *)(*(int *)(param_1 + 0xbc) + 0x210) = bVar6;
  gui_size_delete((GuiSize *)(void *)_cfg_22c.auStack_18, 2);
  cls_105b9458_delete(&_cfg_22c.cStack_22c,2);
  return bVar6;
}
