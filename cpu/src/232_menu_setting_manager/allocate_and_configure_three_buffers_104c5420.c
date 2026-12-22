/* @k10d allocate_and_configure_three_buffers_104c5420 @ 0x104c5420
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "aligned_pool_buf.h"
#include "config_mgr_ops.h"
#include "sensor_pipe_cmd_ops.h"

int allocate_and_configure_three_buffers_104c5420(int param_1,int param_2,void *param_3)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_24;
  uint32_t uVar1;
  cls_105b934c *pcVar2;
  cls_105b9458 *pcVar3;
  ushort uVar12;
  ushort uVar13;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint32_t uVar14;
  uint32_t *puVar15;
  uint32_t uVar16;
  uint *puVar17;
  uint32_t auStack_308[8];
  int iStack_2c0;
  uint8_t auStack_2a4 [48];
  struct {   /* stock frame layout: SP-0x274 .. SP-0x48 (cls_105b9458 starts at +0x18 = SP-0x25c) */
    uint8_t auStack_274 [40];  /* +0x00 .. +0x27 */
    int iStack_24c;            /* +0x28 .. +0x2b (SP-0x24c) */
    uint8_t _pad_248[8];       /* +0x2c .. +0x33 (SP-0x248..SP-0x241) */
    uint8_t uStack_240;        /* +0x34 (SP-0x240) */
    uint8_t uStack_23f;        /* +0x35 (SP-0x23f) */
    uint8_t uStack_23e;        /* +0x36 (SP-0x23e) */
    uint8_t uStack_23d;        /* +0x37 (SP-0x23d) */
    uint16_t auStack_23c[2];   /* +0x38 .. +0x3b (SP-0x23c) */
    uint32_t uStack_238;       /* +0x3c .. +0x3f (SP-0x238) */
    uint32_t uStack_234;       /* +0x40 .. +0x43 (SP-0x234) */
    uint32_t auStack_230 [122];/* +0x44 .. +0x22b (SP-0x230) */
  
  uint8_t tail_[8];
} _cfg_274;
  uint32_t auStack_48 [2];
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
  
  uint8_t tail_[2];
} _cfg_40;
  puVar17 = (uint *)auStack_308;
  uVar12 = cm_FUN_104c285c((int)(param_2 + 0x34), (int)(*(uint32_t *)(param_2 + 0x18)));
  uVar13 = cm_FUN_104c286c((int)(param_2 + 0x34), (int)(*(uint32_t *)(param_2 + 0x18)));
  *(uint8_t *)(param_1 + 0x219) = 0;
  aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)auStack_2a4));
  pcVar2 = (cls_105b934c *)(auStack_2a4 + 0x18);
  aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar2));
  aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)_cfg_274.auStack_274));
  iVar11 = (uint)uVar12 * (uint)uVar13;
  iVar4 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((void*)((cls_105b934c *)auStack_2a4)),iVar11);
  iVar5 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((void*)(pcVar2)),iVar11);
  iVar6 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((void*)((cls_105b934c *)_cfg_274.auStack_274)),iVar11);
  if (((iVar4 == 0) || (iVar5 == 0)) || (iVar6 == 0)) {
    if (iVar11 != 0) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)((int)param_3 + 0x210) = 0;
  }
  else {
    uVar16 = *(uint32_t *)(param_1 + 0x4c);
    uVar7 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(param_2));
    uVar8 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)auStack_2a4));
    uVar9 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar2));
    uVar10 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)_cfg_274.auStack_274));
    *puVar17 = uVar10;
    *(ushort *)((int)puVar17 + 6) = uVar12;
    *(ushort *)((int)puVar17 + 10) = uVar13;
    iStack_2c0 = send_three_config_words(uVar16,uVar7,uVar8,uVar9,*puVar17,*(short *)((int)puVar17 + 6),
                              *(uint16_t *)((int)puVar17 + 10));
    pcVar3 = (cls_105b9458 *)(_cfg_274.auStack_274 + 0x18);
    cls_105b9458_new(pcVar3);
    gui_size_new((GuiSize *)(void *)auStack_48, (uint)uVar12, (uint)uVar13);
    iVar11 = compute_buffer_size_and_init(pcVar3,auStack_48,1);
    if (iVar11 == 0) {
      if (_cfg_274.iStack_24c == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    else {
      if (iStack_2c0 != 0) {
        uVar14 = *(uint32_t *)(param_1 + 0x4c);
        uVar7 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)auStack_2a4));
        uVar8 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar2));
        uVar9 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)_cfg_274.auStack_274));
        uVar1 = _cfg_274.uStack_234;
        uVar16 = _cfg_274.uStack_238;
        *puVar17 = *(uint32_t *)&_cfg_274.auStack_23c[0];
        puVar17[1] = uVar16;
        puVar17[2] = uVar1;
        *(ushort *)((int)puVar17 + 0xe) = uVar12;
        *(ushort *)((int)puVar17 + 0x12) = uVar13;
        puVar17[5] = 0;
        puVar17[6] = 0;
        puVar17[7] = 0;
        iStack_2c0 = build_and_send_config_packet(uVar14,uVar7,uVar8,uVar9,*puVar17,puVar17[1],puVar17[2],
                                  *(ushort *)((int)puVar17 + 0xe),
                                  *(uint16_t *)((int)puVar17 + 0x12),puVar17[5],puVar17[6],
                                  puVar17[7]);
      }
      iVar11 = compute_buffer_size_and_init(param_3,auStack_48,2);
      if (iVar11 != 0) {
        _cfg_40.uStack_30 = 0;
        _cfg_40.uStack_2e = 0;
        _cfg_40.uStack_2c = 0;
        _cfg_40.uStack_2a = 0;
        _cfg_40.uStack_28 = 0;
        *(uint16_t*)((char*)&(_cfg_40.auStack_40[1])+0) = _cfg_274.auStack_23c[0];
        *(uint16_t*)((char*)&(_cfg_40.auStack_40[1])+2) = _cfg_274.auStack_23c[1];
        _cfg_40.auStack_40[2] = _cfg_274.uStack_238;
        _cfg_40.auStack_40[3] = _cfg_274.uStack_234;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+0) = _cfg_274.uStack_240;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+1) = _cfg_274.uStack_23f;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+2) = _cfg_274.uStack_23e;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+3) = _cfg_274.uStack_23d;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)_cfg_274.auStack_230);
        _cfg_40.uStack_2c = (short)uVar16;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)_cfg_274.auStack_230);
        _cfg_40.uStack_30 = (short)uVar16;
        uVar16 = gui_size_get_height((const GuiSize *)(const void *)_cfg_274.auStack_230);
        _cfg_40.uStack_2a = 0;
        _cfg_40.uStack_28 = 0;
        _cfg_24.uStack_14 = 0;
        _cfg_24.uStack_12 = 0;
        _cfg_24.uStack_10 = 0;
        _cfg_24.uStack_e = 0;
        _cfg_24.uStack_c = 0;
        _cfg_24.uStack_20 = *(uint32_t *)((int)param_3 + 0x20);
        _cfg_24.uStack_1c = *(uint32_t *)((int)param_3 + 0x24);
        _cfg_24.uStack_18 = *(uint32_t *)((int)param_3 + 0x28);
        _cfg_24.uStack_24 = *(uint32_t *)((int)param_3 + 0x1c);
        puVar15 = (uint32_t *)((int)param_3 + 0x2c);
        _cfg_40.uStack_2e = (short)uVar16;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
        _cfg_24.uStack_10 = (short)uVar16;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
        _cfg_24.uStack_14 = (short)uVar16;
        uVar16 = gui_size_get_height((const GuiSize *)(const void *)puVar15);
        _cfg_24.uStack_e = 0;
        _cfg_24.uStack_c = 0;
        _cfg_24.uStack_12 = (short)uVar16;
        if (iStack_2c0 != 0) {
          iStack_2c0 = build_and_send_two_param_blocks_104c319c(*(uint32_t *)(param_1 + 0x4c),_cfg_40.auStack_40,&_cfg_24.uStack_24);
        }
        gui_size_delete((GuiSize *)(void *)auStack_48, 2);
        cls_105b9458_delete(pcVar3,2);
        aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)_cfg_274.auStack_274),2);
        aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar2),2);
        aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)auStack_2a4),2);
        return iStack_2c0;
      }
      if (*(int *)((int)param_3 + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    *(uint8_t *)((int)param_3 + 0x210) = 0;
    gui_size_delete((GuiSize *)(void *)auStack_48, 2);
    cls_105b9458_delete(pcVar3,2);
  }
  aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)_cfg_274.auStack_274),2);
  aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar2),2);
  aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)auStack_2a4),2);
  return 0;
}
