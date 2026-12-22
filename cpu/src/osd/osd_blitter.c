/* OsdBlitter / OsdBase (cls_105b4094 + cls_105b40c4) — Unit 194 Batch 2 consolidation

 * 2D framebuffer blitter + base class + idle task

 * Assembled mechanically from single-function .c files (sorted by @k10d VA).

 * All @k10d headers, VAs, and stock bodies preserved verbatim.

 */


#include "frv_intrinsics.h"
#include "runtime_list_ops.h"

#include "globals.h"

#include "funcs.h"
#include "osd_layer_regs_driver.h"
#include "object_base.h"
#include "gpio_pin_driver.h"
#include "osd_display_driver.h"

#include "osd_triple_buffer.h"
#include "osd_event_mgr.h"
#include "osd_blitter.h"


/* @k10d osd_blitter_set_stride @ 0x10490064
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
void osd_blitter_set_stride(void *disp_ctx)

{
  osd_layer_write_global_alpha(*(uint32_t *)((char *)disp_ctx + 0x14),0xff00);
  return;
}



/* @k10d osd_blitter_configure_readout @ 0x1049007a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Configures sensor readout parameters and display state based on mode and sub-mode
 *   indices.
 * summary:
 *   The function initializes sensor-related state via osd_display_driver_disable and
 *   osd_display_driver_get_layer_a_fb, then dispatches to specific configuration routines
 *   (osd_display_driver_set_mode_lcd_alt, etc.) based on param_3. It then uses param_2 to select
 *   a specific sensor configuration profile, writing a series of values to memory addresses
 *   derived from a base pointer (likely SDRAM or sensor registers) via
 *   osd_blitter_fill_2d. Finally, it enables the display output using
 *   osd_display_driver_enable.
 * @end */
/* WARNING: Instruction at (ram,0x10490128) overlaps instruction at (ram,0x10490126)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t osd_blitter_configure_readout(void *disp_ctx,int mode,int submode)

{
  uint32_t uVar1;
  bool bVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  uint8_t *puVar6;
  uint16_t *puVar6_h;
  /* stock frame offsets 0xa0..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_a0[2];
    uint8_t pad_0_[16];
    int iStack_88;
    int iStack_84;
    uint8_t pad_1_[8];
    int iStack_78;
    uint8_t pad_2_[56];
    int iStack_3c;
    uint8_t pad_3_[24];
    uint32_t uStack_20;
    uint8_t tail_[20];
  } frame_;
  puVar6 = (uint8_t *)frame_.auStack_a0;
  puVar6_h = (uint16_t *)frame_.auStack_a0;
  osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx));
  frame_.iStack_88 = osd_display_driver_get_layer_a_fb((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx));
  frame_.iStack_84 = frame_.iStack_88 + 0x4b000;
  iVar5 = frame_.iStack_88 + 0x5dc00;
  uVar1 = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx));
  frame_.uStack_20 = 1;
  if (submode == 0) {
    bVar2 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)((char *)disp_ctx + 0x1c)));
    if (bVar2) {
      osd_display_driver_set_mode_lcd((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),uVar1,frame_.iStack_88);
    }
    else {
      osd_display_driver_set_mode_ntsc((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),uVar1,frame_.iStack_88);
    }
  }
  else if (submode == 1) {
    osd_display_driver_set_mode_ntsc((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),uVar1,frame_.iStack_88);
  }
  else if (submode == 2) {
    osd_display_driver_set_mode_pal((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),uVar1,frame_.iStack_88);
  }
  else if (submode == 3) {
    osd_display_driver_set_mode_lcd((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),uVar1,frame_.iStack_88);
  }
  else if (submode == 4) {
    osd_display_driver_set_mode_lcd_alt((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),uVar1,frame_.iStack_88);
  }
  switch(mode) {
  case 0:
    frame_.iStack_3c = 1;
    iVar3 = 0;
    do {
      uVar1 = *(uint32_t *)(DAT_105b3f94/*ROM*/ + iVar3);
      puVar6[3] = (char)((uint)uVar1 >> 0x10);
      puVar6_h[3] = 0x50;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)((uint)uVar1 >> 8);
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)uVar1;
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,iVar5,puVar6[3],puVar6_h[3]);
      uVar1 = *(uint32_t *)(DAT_105b3f98/*ROM*/ + iVar3);
      puVar6[3] = (char)((uint)uVar1 >> 0x10);
      puVar6_h[3] = 0x50;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88 + 0x50,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)((uint)uVar1 >> 8);
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84 + 0x28,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)uVar1;
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,iVar5 + 0x28,puVar6[3],puVar6_h[3]);
      uVar1 = *(uint32_t *)(DAT_105b3f9c/*ROM*/ + iVar3);
      puVar6[3] = (char)((uint)uVar1 >> 0x10);
      puVar6_h[3] = 0x50;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88 + 0xa0,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)((uint)uVar1 >> 8);
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84 + 0x50,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)uVar1;
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,iVar5 + 0x50,puVar6[3],puVar6_h[3]);
      uVar1 = *(uint32_t *)(DAT_105b3fa0/*ROM*/ + iVar3);
      puVar6[3] = (char)((uint)uVar1 >> 0x10);
      puVar6_h[3] = 0x50;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88 + 0xf0,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)((uint)uVar1 >> 8);
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84 + 0x78,puVar6[3],puVar6_h[3]);
      puVar6[3] = (char)uVar1;
      puVar6_h[3] = 0x28;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,iVar5 + 0x78,puVar6[3],puVar6_h[3]);
      iVar5 = iVar5 + 0xa0;
      frame_.iStack_84 = frame_.iStack_84 + 0xa0;
      frame_.iStack_88 = frame_.iStack_88 + 0x140;
      iVar3 = iVar3 + 0x10;
      frame_.iStack_3c = frame_.iStack_3c + -1;
    } while (-1 < frame_.iStack_3c);
    goto LAB_1049076e;
  case 1:
    cVar4 = '\x1a';
    frame_.iStack_78 = 2;
    iVar5 = frame_.iStack_88 + 0x44;
    do {
      puVar6[3] = cVar4;
      puVar6_h[3] = 0x38;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,iVar5,puVar6[3],puVar6_h[3]);
      puVar6[3] = cVar4 + '\x1a';
      puVar6_h[3] = 0x38;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,iVar5 + 0x38,puVar6[3],puVar6_h[3]);
      puVar6[3] = cVar4 + '4';
      puVar6_h[3] = 0x38;
      osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,iVar5 + 0x70,puVar6[3],puVar6_h[3]);
      iVar5 = iVar5 + 0xa8;
      cVar4 = cVar4 + 'N';
      frame_.iStack_78 = frame_.iStack_78 + -1;
    } while (-1 < frame_.iStack_78);
    puVar6[3] = 0;
    puVar6_h[3] = 0x44;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xff;
    puVar6_h[3] = 0x44;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88 + 0x23c,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x80;
    iVar3 = 0x1e0;
    puVar6_h[3] = 0x1e0;
    goto LAB_1049075a;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
    iVar3 = (mode + -2) * 4;
    puVar6[3] = (char)((uint)*(uint32_t *)(DAT_105b3f94/*ROM*/ + iVar3) >> 0x10);
    puVar6_h[3] = 0x280;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
    puVar6[3] = (char)((uint)*(uint32_t *)(DAT_105b3f94/*ROM*/ + iVar3) >> 8);
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84,puVar6[3],puVar6_h[3]);
    puVar6[3] = (char)*(uint32_t *)(DAT_105b3f94/*ROM*/ + iVar3);
    puVar6_h[3] = 0x140;
    break;
  case 0xb:
    puVar6[3] = 0;
    puVar6_h[3] = 0x280;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x80;
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x80;
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,iVar5,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xff;
    puVar6_h[3] = 0x280;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0xf0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0;
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x32,frame_.iStack_88 + 0x1dba0,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xa9;
    puVar6_h[3] = 200;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x50,frame_.iStack_88 + 0x96dc,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x14;
    puVar6_h[3] = 200;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x50,frame_.iStack_88 + 0x352dc,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x4c;
    puVar6_h[3] = 0x48;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x50,frame_.iStack_88 + 0x1f408,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x96;
    puVar6_h[3] = 0x28;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x50,frame_.iStack_88 + 0x1f460,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x96;
    puVar6_h[3] = 0x28;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x50,frame_.iStack_88 + 0x1f5f8,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x1d;
    puVar6_h[3] = 0x48;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x50,frame_.iStack_88 + 0x1f630,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xff;
    puVar6_h[3] = 8;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x18,frame_.iStack_88 + 0x23b3c,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xff;
    puVar6_h[3] = 0x18;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,8,frame_.iStack_88 + 0x24f34,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x55;
    puVar6_h[3] = 0x24;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x52d04,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xff;
    puVar6_h[3] = 0x24;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x52e18,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x2c;
    puVar6_h[3] = 0x14;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x52d30,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x2c;
    puVar6_h[3] = 0x14;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x52dfc,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0xff;
    puVar6_h[3] = 0x24;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x65904,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x6b;
    puVar6_h[3] = 0x24;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x65a18,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x15;
    puVar6_h[3] = 0x14;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0x28,frame_.iStack_88 + 0x65930,puVar6[3],puVar6_h[3]);
    frame_.iStack_84 = frame_.iStack_88 + 0x659fc;
    puVar6[3] = 0x15;
    puVar6_h[3] = 0x14;
    iVar3 = 0x28;
    goto LAB_1049075a;
  case 0xc:
    puVar6[3] = 0xff;
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0;
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88 + 0x140,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x80;
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84,puVar6[3],puVar6_h[3]);
    puVar6[3] = 0x80;
    puVar6_h[3] = 0x140;
    break;
  case 0xd:
    puVar6[3] = (char)((uint)_DAT_105b3fb8/*ROM*/ >> 0x10);
    puVar6_h[3] = 0x280;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x280,0x1e0,frame_.iStack_88,puVar6[3],puVar6_h[3]);
    puVar6[3] = (char)((uint)_DAT_105b3fb8/*ROM*/ >> 8);
    puVar6_h[3] = 0x140;
    osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,0xf0,frame_.iStack_84,puVar6[3],puVar6_h[3]);
    puVar6[3] = (char)_DAT_105b3fb8/*ROM*/;
    puVar6_h[3] = 0x140;
    break;
  default:
    frame_.uStack_20 = 0;
    goto LAB_10490778;
  }
  iVar3 = 0xf0;
  frame_.iStack_84 = iVar5;
LAB_1049075a:
  osd_blitter_fill_2d((uint32_t)disp_ctx,0x140,iVar3,frame_.iStack_84,puVar6[3],puVar6_h[3]);
LAB_1049076e:
  osd_display_driver_enable_layers((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx),0);
LAB_10490778:
  osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)((int)disp_ctx));
  return frame_.uStack_20;
}



/* @k10d osd_blitter_parse_stream @ 0x1049078e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Parses a null-terminated byte stream, resolving codes via lookup tables and writing
 *   data blocks via a helper.
 * summary:
 *   The function iterates through a null-terminated byte stream (param_2), interpreting
 *   bytes as either direct indices or multi-byte escape sequences. It uses lookup tables at
 *   0x10363130 and 0x10363134 to map character codes to memory offsets, then calls
 *   func_0x1049099e to write 0x18 or 0x30 byte blocks to a destination buffer (param_1).
 *   The param_10 argument selects between different character sets or modes (e.g., 8,
 *   9-13). The function returns early if an invalid byte (0xd) is encountered in certain
 *   contexts.
 * @end */
/* WARNING: Instruction at (ram,0x104907ba) overlaps instruction at (ram,0x104907b8)
    */

void osd_blitter_parse_stream(uint32_t param_1,byte *param_2,short param_3,short param_4,uint32_t param_5,
                 uint16_t param_6,uint16_t param_7,uint16_t param_8,uint16_t param_9,
                 byte param_10,uint8_t param_11,uint8_t param_12,uint8_t param_13)

{
  ushort uVar1;
  byte bVar2;
  byte *pbVar3;
  uint uVar4;
  short *psVar5;
  int iVar6;
  short sVar7;
  short *psVar8;
  int iStack_10;
  iStack_10 = 0;
  iVar6 = count_string_bytes((char *)param_2);
  if (iVar6 != 0) {
    psVar8 = (short *)0x0;
    uVar4 = (uint)param_10;
    if ((((uVar4 == 9) || (uVar4 == 10)) || (uVar4 == 0xb)) || ((uVar4 == 0xc || (uVar4 == 0xd)))) {
      iVar6 = (uVar4 - 9) * 0xc;
      iStack_10 = *(int *)(iVar6 + 0x1036313c/*ROM*/);
      psVar8 = *(short **)(iVar6 + 0x10363140/*ROM*/);
    }
    bVar2 = *param_2;
    sVar7 = param_3;
    while (bVar2 != 0) {
      bVar2 = *param_2;
      uVar4 = (uint)bVar2;
      if (((uVar4 < 0x80) || (0x9e < uVar4)) && (uVar4 < 0xe0)) {
        if (((uVar4 < 0x20) || (0x7e < uVar4)) && (uVar4 < 0xa0)) {
          if (uVar4 != 0xd) {
            return;
          }
          param_4 = param_4 + 0x30;
          param_2 = param_2 + 1;
          sVar7 = param_3;
        }
        else {
          if (uVar4 < 0xa0) {
            iVar6 = iRam10363130 + (uVar4 - 0x20) * 0x120;
          }
          else if (param_10 == 8) {
            iVar6 = iRam10363134 + (uVar4 - 0xa0) * 0x120;
          }
          else {
            iVar6 = iRam10363130 + (uVar4 - 0x40) * 0x120;
          }
          expand_2bit_pixel_data((void *)(param_1),(void *)(iVar6),(int)(0x18),(int)(0x30),
                                 (ushort)sVar7,(ushort)param_4,(int)param_5,param_6,param_7,
                                 param_8,param_9,(char)param_11,(char)param_12,(char)param_13);
          param_2 = param_2 + 1;
          sVar7 = sVar7 + 0x18;
        }
code_r0x10490954:
        bVar2 = *param_2;
      }
      else {
        pbVar3 = param_2 + 1;
        if ((psVar8 == (short *)0x0) || (*psVar8 == 0)) {
          param_2 = param_2 + 2;
          goto code_r0x10490954;
        }
        param_2 = param_2 + 2;
        psVar5 = psVar8;
        do {
          if (*(ushort *)psVar5 == (ushort)CONCAT11(bVar2,*pbVar3)) {
            uVar1 = psVar5[1];
            expand_2bit_pixel_data((void *)(param_1),(char *)((uint)uVar1 * 0x240 + iStack_10),(int)(0x30),(int)(0x30),
                                   (ushort)sVar7,(ushort)param_4,(int)param_5,param_6,param_7,
                                   param_8,param_9,(char)param_11,(char)param_12,(char)param_13);
            sVar7 = sVar7 + 0x30;
            goto code_r0x10490954;
          }
          psVar5 = psVar5 + 2;
        } while (*psVar5 != 0);
        bVar2 = *param_2;
      }
    }
  }
  return;
}



/* @k10d osd_blitter_fill_2d @ 0x1049096c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
void osd_blitter_fill_2d(uint32_t param_1,int param_2,int param_3,int param_4,uint8_t param_5,
                 ushort param_6)

{
  uint8_t *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  if (0 < param_3) {
    iVar3 = 0;
    do {
      puVar1 = (uint8_t *)(param_4 + iVar3);
      iVar2 = 0;
      if (param_6 != 0) {
        do {
          iVar2 = iVar2 + 1;
          *puVar1 = param_5;
          puVar1 = puVar1 + 1;
        } while (iVar2 < (int)(uint)param_6);
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + param_2;
    } while (iVar4 < param_3);
  }
  return;
}



/* @k10d osd_blitter_get_sensor @ 0x10490cfc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a lazily-initialized singleton object stored at 0x80048ee0.
 * summary:
 *   Checks the flag at 0x80048ee8; if zero, sets it to 1, calls cls_105b4094_new to
 *   construct an object at 0x80048ee0, and calls prepend_to_singly_linked_list with
 *   0x80010464. Returns the pointer 0x80048ee0. The specific subsystem (e.g., sensor) is
 *   not determinable from the provided callees or code alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t osd_blitter_get_sensor(void)

{
  if (_DAT_80048ee8/*SDRAM*/ == 0) {
    _DAT_80048ee8/*SDRAM*/ = 1;
    osd_blitter_new((OsdBlitter *)0x80048ee0/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80010464/*SDRAM*/);
  }
  return 0x80048ee0/*SDRAM*/;
}



/* @k10d osd_blitter_alloc_subobject @ 0x10490d2e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x38-byte object, constructs it, stores the pointer in param_1, and calls
 *   its virtual slot 3 with param_2.
 * summary:
 *   The function allocates 0x38 bytes via heap_alloc. If successful, it calls
 *   osd_display_driver_new to construct the object. It then stores the pointer at offset 4 of
 *   param_1 and invokes virtual slot 3 (offset 0x1c) of the new object, passing param_2 as
 *   the argument. The specific role of the constructed object is not determinable from the
 *   provided pseudocode and callees.
 * @end */
void osd_blitter_alloc_subobject(OsdBlitter *self,uint32_t arg)

{
  int *piVar1;
  
  piVar1 = (int *)heap_alloc((void *)0x38);
  self->child = (void *)piVar1;
  if (piVar1 != (int *)0x0) {
    osd_display_driver_new((OsdDisplayDriver *)(uintptr_t)(piVar1));
    (((vtbl_entry*)(*piVar1))[3].fn)
              ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),arg);
  }
  return;
}



/* @k10d osd_blitter_invalidate @ 0x10490d72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
uint32_t osd_blitter_invalidate(OsdBlitter *self)

{
  int iVar1;
  
  iVar1 = *(int *)self->child;
  (((vtbl_entry*)(iVar1))[4].fn)
            ((void *)((int)self->child + (int)((vtbl_entry*)(iVar1))[4].adj),0);
  return 1;
}



/* @k10d osd_blitter_release_child @ 0x10490d90
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Releases the object pointer stored at offset 4 by calling its virtual slot 1 with
 *   argument 3, then nulls the pointer.
 * summary:
 *   Reads the pointer at param_1+4. If non-null, performs a virtual call to slot 1 (offset
 *   0xc) of that object, passing a this-adjusted pointer and the constant 3. Finally,
 *   writes 0 to param_1+4 to clear the reference. This is a standard C++ member cleanup or
 *   release pattern.
 * @end */
void osd_blitter_release_child(OsdBlitter *self)

{
  int *piVar1;
  
  piVar1 = (int *)self->child;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  self->child = (void *)0x0;
  return;
}



/* @k10d osd_blitter_new @ 0x10490dbc
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b4094; returns param_1)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4094 (vtable 0x105b4094, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b4094; returns param_1
 * @end */
OsdBlitter * osd_blitter_new(OsdBlitter *obj)

{
  if ((obj != (OsdBlitter *)0x0) ||
     (obj = (OsdBlitter *)heap_alloc((void *)8), (OsdBlitter *)obj != (OsdBlitter *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)obj));
    obj->vtable = (const vtbl_entry *)&DAT_105b4094/*ROM*/;
    obj->child = (void *)0x0;
  }
  return obj;
}



/* @k10d osd_blitter_delete @ 0x10490df6
 * name: verified (structural evidence: stores vtable 0x105b4094 to *this; heap_free(this) under (param_2 & 1))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4094 (vtable 0x105b4094): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4094 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void osd_blitter_delete(OsdBlitter *self,uint flags)

{
  int *piVar1;
  
  if (self != (OsdBlitter *)0x0) {
    self->vtable = (const vtbl_entry *)&DAT_105b4094/*ROM*/;
    piVar1 = (int *)self->child;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
    object_base_delete((ObjectBase *)(void *)((uint32_t *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}



/* @k10d osd_idle_task_noop @ 0x10491510
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
uint32_t osd_idle_task_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}



/* @k10d osd_idle_task @ 0x10491512
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed idle_task_infinite_loop)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Spins in an infinite loop with no operations, serving as a parked or idle task.
 * summary:
 *   The function consists solely of a do-while loop that repeats indefinitely without
 *   executing any instructions. It has no callees and performs no memory or register
 *   operations. This pattern is typical for an idle task or a halt state in an RTOS where
 *   the CPU waits for interrupts.
 * @end */
void osd_idle_task(void)

{
  __halt();
}



/* @k10d osd_base_new @ 0x10491514
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b40c4; returns param_1)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b40c4 (vtable 0x105b40c4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b40c4; returns param_1
 * @end */
void osd_base_new(OsdBase *obj)

{
  if ((obj != (OsdBase *)0x0) ||
     (obj = (OsdBase *)heap_alloc((void *)4), obj != (OsdBase *)0x0)) {
    obj->vtable = (const vtbl_entry *)&DAT_105b40c4/*ROM*/;
  }
  return;
}



/* @k10d osd_base_delete @ 0x10491534
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to a base class and frees the heap block if the low
 *   bit of the flag parameter is set.
 * summary:
 *   This function is virtual slot 1 of class cls_105b40c4. It writes the address 0x105b40c4
 *   (the class's own vtable) into the first word of the object, effectively resetting the
 *   vtable pointer. If param_2 has bit 0 set, it calls heap_free to deallocate the object.
 *   It is called by deleting destructors of other classes to clean up this base/member.
 * @end */
void osd_base_delete(OsdBase *self, uint flags)

{
  if ((self != (OsdBase *)0x0) && (self->vtable = (const vtbl_entry *)&DAT_105b40c4/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}


