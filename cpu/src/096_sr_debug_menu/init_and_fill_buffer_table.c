/* @k10d init_and_fill_buffer_table @ 0x1040de84
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer if uninitialized, then populates a table of 15 entries by copying
 *   5-byte chunks with computed offsets.
 * summary:
 *   The function checks a flag at param_1+0x54. If set, it calls get_field_from_context
 *   four times to validate parameters and allocates a buffer via heap_alloc_2, storing the
 *   pointer at param_1+0x178. If not set, it calls forward_three_arg_call, performs a
 *   virtual call, and then loops 3 times to fill a structure at param_1+0x60. Each
 *   iteration processes 5 bytes from the allocated buffer, computing 16-bit values from a
 *   lookup table at param_1+0x5c and calling format_string_to_buffer_10545140 to write
 *   results to specific offsets. Finally, it calls gui_glyph_text_draw 15 times with pointers to the
 *   filled structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"
#include "shooting_sensor_cfg_ops.h"

/* WARNING: Instruction at (ram,0x1040e49c) overlaps instruction at (ram,0x1040e49a)
    */

void init_and_fill_buffer_table(int param_1)

{
  byte bVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  void *pvVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  /* stock frame offsets 0x38..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_38[1];
    uint8_t pad_0_[28];
    int iStack_18;
    uint8_t pad_1_[10];
    ushort uStack_a;
  } frame_;
  piVar13 = (int *)frame_.auStack_38;
  if (*(char *)(param_1 + 0x54) == '\0') {
    iVar7 = forward_three_arg_call(*(int *)(param_1 + 0x28),*(ushort *)(param_1 + 0x56) + 0x3c000,
                         *(uint16_t *)(param_1 + 0x58),*(void **)(param_1 + 0x178));
    if (iVar7 != 0) {
      iVar9 = param_1 + 8;
      iVar7 = menu_item_register(iVar9,0x20d0003);
      (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),0);
      switch(*(uint8_t *)(*(int *)(param_1 + 0x178) + (uint)*(ushort *)(param_1 + 0x5e))) {
      case 1:
        iVar7 = menu_item_register(iVar9,0x20d0018);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 2:
        iVar7 = menu_item_register(iVar9,0x20d0019);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 3:
        iVar7 = menu_item_register(iVar9,0x20d001a);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 4:
        iVar7 = menu_item_register(iVar9,0x20d001b);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 5:
        iVar7 = menu_item_register(iVar9,0x20d001c);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 6:
        iVar7 = menu_item_register(iVar9,0x20d001d);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 7:
        iVar7 = menu_item_register(iVar9,0x20d001e);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 8:
        iVar7 = menu_item_register(iVar9,0x20d001f);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 9:
        iVar7 = menu_item_register(iVar9,0x20d0020);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 10:
        iVar7 = menu_item_register(iVar9,0x20d0021);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0xb:
        iVar7 = menu_item_register(iVar9,0x20d0022);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0xc:
        iVar7 = menu_item_register(iVar9,0x20d0023);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0xd:
        iVar7 = menu_item_register(iVar9,0x20d0024);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0xe:
        iVar7 = menu_item_register(iVar9,0x20d0025);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0xf:
        iVar7 = menu_item_register(iVar9,0x20d0026);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0x10:
        iVar7 = menu_item_register(iVar9,0x20d0027);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0x11:
        iVar7 = menu_item_register(iVar9,0x20d0028);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0x12:
        iVar7 = menu_item_register(iVar9,0x20d0029);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0x13:
        iVar7 = menu_item_register(iVar9,0x20d002a);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      case 0x14:
        iVar7 = menu_item_register(iVar9,0x20d002b);
        (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
        break;
      default:
      }
      pvVar10 = (void *)0x0;
      frame_.iStack_18 = 3;
      iVar11 = 0;
      iVar7 = 1;
      iVar9 = 0;
      do {
        iVar8 = param_1 + 0x60;
        iVar12 = *(int *)(param_1 + 0x178);
        bVar1 = *(byte *)(iVar12 + iVar7);
        iVar2 = (uint)*(ushort *)(param_1 + 0x5c) + iVar9;
        *piVar13 = (uint)*(byte *)(iVar2 + iVar12) * 0x100 + (uint)*(byte *)(iVar12 + iVar2 + 1);
        format_string_to_buffer_10545140((uint8_t *)(iVar8 + iVar11),&DAT_1059a4a0/*ROM*/,pvVar10,(void *)(uint)bVar1,*piVar13);
        iVar12 = *(int *)(param_1 + 0x178);
        bVar1 = *(byte *)(iVar12 + iVar7 + 1);
        iVar2 = (uint)*(ushort *)(param_1 + 0x5c) + iVar9 + 2;
        *piVar13 = (uint)*(byte *)(iVar2 + iVar12) * 0x100 + (uint)*(byte *)(iVar12 + iVar2 + 1);
        format_string_to_buffer_10545140((uint8_t *)(iVar8 + iVar11 + 0xe),&DAT_1059a4a0/*ROM*/,(char *)((int)pvVar10 + 1),
                     (void *)(uint)bVar1,*piVar13);
        iVar12 = *(int *)(param_1 + 0x178);
        bVar1 = *(byte *)(iVar12 + iVar7 + 2);
        iVar2 = (uint)*(ushort *)(param_1 + 0x5c) + iVar9 + 4;
        *piVar13 = (uint)*(byte *)(iVar2 + iVar12) * 0x100 + (uint)*(byte *)(iVar12 + iVar2 + 1);
        format_string_to_buffer_10545140((uint8_t *)(iVar8 + iVar11 + 0x1c),&DAT_1059a4a0/*ROM*/,(char *)((int)pvVar10 + 2),
                     (void *)(uint)bVar1,*piVar13);
        iVar12 = *(int *)(param_1 + 0x178);
        bVar1 = *(byte *)(iVar12 + iVar7 + 3);
        iVar2 = (uint)*(ushort *)(param_1 + 0x5c) + iVar9 + 6;
        *piVar13 = (uint)*(byte *)(iVar2 + iVar12) * 0x100 + (uint)*(byte *)(iVar12 + iVar2 + 1);
        format_string_to_buffer_10545140((uint8_t *)(iVar8 + iVar11 + 0x2a),&DAT_1059a4a0/*ROM*/,(char *)((int)pvVar10 + 3),
                     (void *)(uint)bVar1,*piVar13);
        iVar12 = *(int *)(param_1 + 0x178);
        bVar1 = *(byte *)(iVar12 + iVar7 + 4);
        iVar2 = (uint)*(ushort *)(param_1 + 0x5c) + iVar9 + 8;
        *piVar13 = (uint)*(byte *)(iVar2 + iVar12) * 0x100 + (uint)*(byte *)(iVar12 + iVar2 + 1);
        format_string_to_buffer_10545140((uint8_t *)(iVar8 + iVar11 + 0x38),&DAT_1059a4a0/*ROM*/,(char *)((int)pvVar10 + 4),
                     (void *)(uint)bVar1,*piVar13);
        pvVar10 = (void *)((int)pvVar10 + 5);
        iVar9 = iVar9 + 10;
        iVar7 = iVar7 + 5;
        iVar11 = iVar11 + 0x46;
        frame_.iStack_18 = frame_.iStack_18 + -1;
      } while (-1 < frame_.iStack_18);
      iVar9 = param_1 + 8;
      iVar7 = menu_item_register(iVar9,0x20d0002);
      (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0004);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x60));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0005);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x6e));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0006);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x7c));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0007);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x8a));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0008);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x98));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0009);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xa6));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d000a);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xb4));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d000b);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xc2));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d000c);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xd0));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d000d);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xde));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d000e);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xec));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d000f);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0xfa));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0010);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x108));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0011);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x116));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0012);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x124));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0013);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x132));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0014);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x140));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0015);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x14e));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0016);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x15c));
      pvVar10 = (void *)menu_item_register(iVar9,0x20d0017);
      gui_glyph_text_draw(pvVar10,(byte *)(param_1 + 0x16a));
    }
  }
  else {
    frame_.uStack_a = 0;
    uVar3 = get_field_from_context(*(uint32_t *)(param_1 + 0x28),(char *)(param_1 + 0x56));
    uVar4 = get_field_from_context(*(uint32_t *)(param_1 + 0x28),(char *)(param_1 + 0x58));
    uVar5 = get_field_from_context(*(uint32_t *)(param_1 + 0x28),(char *)(param_1 + 0x5a));
    uVar6 = get_field_from_context(*(uint32_t *)(param_1 + 0x28),&frame_.uStack_a);
    if (((((char)uVar3 != '\0') && ((char)uVar4 != '\0')) && ((char)uVar5 != '\0')) &&
       ((char)uVar6 != '\0')) {
      *(uint8_t *)(param_1 + 0x54) = 0;
      uVar3 = heap_alloc_2((uint)*(ushort *)(param_1 + 0x58));
      *(uint32_t *)(param_1 + 0x178) = uVar3;
      *(ushort *)(param_1 + 0x5c) = frame_.uStack_a >> 8;
      *(ushort *)(param_1 + 0x5e) = frame_.uStack_a & 0xff;
    }
  }
  return;
}
