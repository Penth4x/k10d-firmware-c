/*
 * CaptureSeqOps (34 capture sequence/display helpers from 097_/098_/100_)
 * Consolidated from 097_display_spi_state, 098_settings_manager, 100_settings_ui_manager (34 functions).
 * VA range: 0x1040e732..0x10425f3a.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "capture_seq_ops.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"
#include "shooting_sensor_cfg_ops.h"
#include "irq_driver_base.h"
#include "prime_pipeline_clients.h"
#include "prime_ccd_dma_driver.h"
#include "ae_ev_offset_control_ops.h"
#include "playback_disp_state_ctrl.h"
#include "settings_buf_mgr_259.h"
#include "param_event_handler_101.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_container.h"

/* @k10d populate_sixteen_byte_fields @ 0x1040e732
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer, fills it via a helper, and copies its 16 bytes into 16 fixed struct
 *   fields.
 * summary:
 *   Checks a flag at offset 0x180; if set, clears it and allocates a buffer at offset 0x224
 *   sized by the value at offset 0x28. Calls read_twenty_byte_buffer to populate the
 *   buffer. On success, calls format_string_to_buffer_10545140 sixteen times to copy each
 *   byte from the buffer into consecutive 12-byte-aligned fields (offsets 0x181-0x217),
 *   then calls menu_item_register and gui_glyph_text_draw for each field, and finally invokes a
 *   virtual method with argument 1.
 * @end */

void populate_sixteen_byte_fields(int param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  int iVar1;
  uint32_t uVar2;
  void *pvVar3;
  
  if (*(char *)(param_1 + 0x180) != '\0') {
    *(uint8_t *)(param_1 + 0x180) = 0;
    iVar1 = return_0x10_stub_104f2ed6((uint32_t)(*(uint32_t *)(param_1 + 0x28)));
    uVar2 = heap_alloc_2(iVar1);
    *(uint32_t *)(param_1 + 0x224) = uVar2;
  }
  iVar1 = read_twenty_byte_buffer((int)(*(uint32_t *)(param_1 + 0x28)),(uint8_t *)(*(uint32_t *)(param_1 + 0x224)));
  if (iVar1 != 0) {
    format_string_to_buffer_10545140((byte *)(param_1 + 0x181),(char *)0x1059a4b4/*ROM*/,
                 (char *)(uint)**(byte **)(param_1 + 0x224),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x18b),(char *)0x1059a4c0/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 1),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x195),(char *)0x1059a4cc/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 2),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x19f),(char *)0x1059a4d8/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 3),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1a9),(char *)0x1059a4e4/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 4),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1b3),(char *)0x1059a4f0/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 5),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1bd),(char *)0x1059a4fc/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 6),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1c7),(char *)0x1059a508/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 7),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1d1),(char *)0x1059a514/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 8),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1db),(char *)0x1059a520/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 9),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1e5),(char *)0x1059a52c/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 10),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1ef),(char *)0x1059a538/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 0xb),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x1f9),(char *)0x1059a544/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 0xc),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x203),(char *)0x1059a550/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 0xd),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x20d),(char *)0x1059a55c/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 0xe),param_4);
    format_string_to_buffer_10545140((byte *)(param_1 + 0x217),(char *)0x1059a568/*ROM*/,
                 (char *)(uint)*(byte *)(*(int *)(param_1 + 0x224) + 0xf),param_4);
    iVar1 = param_1 + 8;
    pvVar3 = (void *)menu_item_register(iVar1,0x20d002e);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x181));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d002f);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x18b));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0030);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x195));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0031);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x19f));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0032);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1a9));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0033);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1b3));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0034);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1bd));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0035);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1c7));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0036);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1d1));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0037);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1db));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0038);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1e5));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d0039);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1ef));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d003a);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x1f9));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d003b);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x203));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d003c);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x20d));
    pvVar3 = (void *)menu_item_register(iVar1,0x20d003d);
    gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x217));
    iVar1 = menu_item_register(iVar1,0x20d002c);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  return;
}

/* @k10d populate_sixteen_ui_fields @ 0x1040eb4c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-entry buffer and populates 16 struct fields with values derived from
 *   that buffer and static strings.
 * summary:
 *   The function checks a flag at offset 0x22c; if set, it clears it and allocates a buffer
 *   of size 2*(*(param_1+0x28)) bytes, storing the pointer at offset 0x2d0. It then calls
 *   extract_sixteen_shorts_from_object to initialize the buffer. It proceeds to call
 *   format_string_to_buffer_10545140 sixteen times, copying 16-bit values from the
 *   allocated buffer into struct fields at offsets 0x22d through 0x2c3, using static string
 *   pointers as arguments. Finally, it iterates through these 16 fields, calling
 *   menu_item_register and gui_glyph_text_draw for each, and performs a virtual call on the last
 *   object.
 * @end */

void populate_sixteen_ui_fields(int param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  int iVar1;
  uint32_t uVar2;
  void *pvVar3;
  
  if (*(char *)(param_1 + 0x22c) != '\0') {
    *(uint8_t *)(param_1 + 0x22c) = 0;
    iVar1 = return_0x10_stub_104f30aa((uint32_t)(*(uint32_t *)(param_1 + 0x28)));
    uVar2 = heap_alloc_2(iVar1 << 1);
    *(uint32_t *)(param_1 + 0x2d0) = uVar2;
  }
  extract_sixteen_shorts_from_object((int)(*(uint32_t *)(param_1 + 0x28)),(uint16_t *)(*(uint32_t *)(param_1 + 0x2d0)));
  format_string_to_buffer_10545140((byte *)(param_1 + 0x22d),(char *)0x1059a574/*ROM*/,
               (char *)(uint)**(ushort **)(param_1 + 0x2d0),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x237),(char *)0x1059a57c/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 2),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x241),(char *)0x1059a584/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 4),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x24b),(char *)0x1059a58c/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 6),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x255),(char *)0x1059a594/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 8),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x25f),(char *)0x1059a59c/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 10),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x269),(char *)0x1059a5a4/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0xc),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x273),(char *)0x1059a5ac/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0xe),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x27d),(char *)0x1059a5b4/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x10),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x287),(char *)0x1059a5bc/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x12),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x291),(char *)0x1059a5c4/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x14),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x29b),(char *)0x1059a5cc/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x16),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2a5),(char *)0x1059a5d4/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x18),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2af),(char *)0x1059a5dc/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x1a),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2b9),(char *)0x1059a5e4/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x1c),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2c3),(char *)0x1059a5ec/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x2d0) + 0x1e),param_4);
  iVar1 = param_1 + 8;
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0044);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x22d));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0045);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x237));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0046);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x241));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0047);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x24b));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0048);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x255));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0049);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x25f));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d004a);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x269));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d004b);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x273));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d004c);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x27d));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d004d);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x287));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d004e);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x291));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d004f);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x29b));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0050);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x2a5));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0051);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x2af));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0052);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x2b9));
  pvVar3 = (void *)menu_item_register(iVar1,0x20d0053);
  gui_glyph_text_draw(pvVar3,(byte *)(param_1 + 0x2c3));
  iVar1 = menu_item_register(iVar1,0x20d003e);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  return;
}

/* @k10d build_and_register_menu_items @ 0x1040ef5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes four string fields in a struct by allocating a buffer, copying default
 *   values, and registering them.
 * summary:
 *   The function checks a flag at offset 0x2d8; if set, it clears it and allocates an
 *   8-byte buffer stored at 0x37c. It calls extract_four_short_fields with a pointer from
 *   0x28 and the new buffer. It then calls format_string_to_buffer_10545140 four times to
 *   copy default strings from 0x1059a5f4 into struct offsets 0x2d9, 0x2e3, 0x2ed, and
 *   0x2f7, using values from the allocated buffer. Finally, it calls menu_item_register and
 *   gui_glyph_text_draw four times to register these fields, and performs a virtual call on the last
 *   object.
 * @end */

void build_and_register_menu_items(int param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  uint32_t uVar1;
  void *pvVar2;
  int iVar3;
  
  if (*(char *)(param_1 + 0x2d8) != '\0') {
    *(uint8_t *)(param_1 + 0x2d8) = 0;
    uVar1 = heap_alloc_2(8);
    *(uint32_t *)(param_1 + 0x37c) = uVar1;
  }
  extract_four_short_fields((int)(*(uint32_t *)(param_1 + 0x28)),(uint16_t *)(*(uint32_t *)(param_1 + 0x37c)));
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2d9),(char *)0x1059a5f4/*ROM*/,
               (char *)(uint)**(ushort **)(param_1 + 0x37c),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2e3),(char *)0x1059a5fc/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x37c) + 2),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2ed),(char *)0x1059a604/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x37c) + 4),param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x2f7),(char *)0x1059a60c/*ROM*/,
               (char *)(uint)*(ushort *)(*(int *)(param_1 + 0x37c) + 6),param_4);
  iVar3 = param_1 + 8;
  pvVar2 = (void *)menu_item_register(iVar3,0x20d005a);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x2d9));
  pvVar2 = (void *)menu_item_register(iVar3,0x20d005b);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x2e3));
  pvVar2 = (void *)menu_item_register(iVar3,0x20d005c);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x2ed));
  pvVar2 = (void *)menu_item_register(iVar3,0x20d005d);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x2f7));
  iVar3 = menu_item_register(iVar3,0x20d0054);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 8),1);
  return;
}

/* @k10d populate_menu_item_strings @ 0x1040f0a8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Reads values from an object via getters, packs them with ROM descriptors, and registers
 *   each field entry.
 * summary:
 *   The function calls a series of getter functions (extract_byte_from_virtual_query,
 *   construct_and_call_with_param_104f3368, etc.) that read values from an object at
 *   param_1+0x28. It packs these values into local buffers and passes them to
 *   format_string_to_buffer_10545140 along with fixed ROM addresses (0x1059a618, etc.) and
 *   offsets within param_1 (0x385, 0x3ad, etc.). Finally, it calls menu_item_register and
 *   gui_glyph_text_draw for each offset, likely registering these fields with a system, and ends
 *   with a virtual call.
 * @end */

void populate_menu_item_strings(int param_1)

{
  struct {
    byte bStack_31;
    byte bStack_30;
    byte bStack_2f;
    byte bStack_2e;
    byte bStack_2d;
    byte bStack_2c;
    byte bStack_2b;
    byte bStack_2a;
    byte bStack_29;
    byte bStack_28;
    byte bStack_27;
    byte bStack_26;
    byte bStack_25;
    byte bStack_24;
    byte bStack_23;
    byte bStack_22;
    byte bStack_21;
    byte bStack_20;
    byte bStack_1f;
    byte bStack_1e;
    byte bStack_1d;
    byte bStack_1c;
    byte bStack_1b;
    byte bStack_1a;
    byte bStack_19;
    byte bStack_18;
    byte bStack_17;
    byte bStack_16;
    byte bStack_15;
    byte bStack_14;
    byte bStack_13;
    byte bStack_12;
    byte bStack_11;
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte bStack_a;
    byte bStack_9;
  } _cfg_31;
  uint uVar1;
  void *pvVar2;
  void *pvVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint32_t auStack_74 [4];
  puVar7 = (uint *)auStack_74;
  _cfg_31.bStack_31 = 0;
  _cfg_31.bStack_30 = 0;
  _cfg_31.bStack_2f = 0;
  _cfg_31.bStack_2e = 0;
  extract_byte_from_virtual_query(*(uint32_t *)(param_1 + 0x28),&_cfg_31.bStack_31);
  uVar5 = (uint)_cfg_31.bStack_2e;
  pvVar2 = (void *)(uint)_cfg_31.bStack_31;
  pvVar3 = (void *)(uint)_cfg_31.bStack_30;
  *puVar7 = (uint)_cfg_31.bStack_2f;
  puVar7[1] = uVar5;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x385),(char *)0x1059a618/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1]);
  _cfg_31.bStack_2d = 0;
  _cfg_31.bStack_2c = 0;
  _cfg_31.bStack_2b = 0;
  _cfg_31.bStack_2a = 0;
  _cfg_31.bStack_29 = 0;
  _cfg_31.bStack_28 = 0;
  _cfg_31.bStack_27 = 0;
  _cfg_31.bStack_26 = 0;
  _cfg_31.bStack_25 = 0;
  _cfg_31.bStack_24 = 0;
  _cfg_31.bStack_23 = 0;
  _cfg_31.bStack_22 = 0;
  _cfg_31.bStack_21 = 0;
  _cfg_31.bStack_20 = 0;
  _cfg_31.bStack_1f = 0;
  _cfg_31.bStack_1e = 0;
  construct_and_call_with_param_104f3368(*(int *)(param_1 + 0x28),&_cfg_31.bStack_2d);
  uVar1 = (uint)_cfg_31.bStack_2a;
  uVar5 = (uint)_cfg_31.bStack_29;
  uVar6 = (uint)_cfg_31.bStack_28;
  pvVar2 = (void *)(uint)_cfg_31.bStack_2d;
  pvVar3 = (void *)(uint)_cfg_31.bStack_2c;
  *puVar7 = (uint)_cfg_31.bStack_2b;
  puVar7[1] = uVar1;
  puVar7[2] = uVar5;
  puVar7[3] = uVar6;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x3ad),(char *)0x1059a64c/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1],puVar7[2],puVar7[3]);
  uVar1 = (uint)_cfg_31.bStack_24;
  uVar5 = (uint)_cfg_31.bStack_23;
  uVar6 = (uint)_cfg_31.bStack_22;
  pvVar2 = (void *)(uint)_cfg_31.bStack_27;
  pvVar3 = (void *)(uint)_cfg_31.bStack_26;
  *puVar7 = (uint)_cfg_31.bStack_25;
  puVar7[1] = uVar1;
  puVar7[2] = uVar5;
  puVar7[3] = uVar6;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x3d5),(char *)0x1059a678/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1],puVar7[2],puVar7[3]);
  uVar5 = (uint)_cfg_31.bStack_1e;
  pvVar2 = (void *)(uint)_cfg_31.bStack_21;
  pvVar3 = (void *)(uint)_cfg_31.bStack_20;
  *puVar7 = (uint)_cfg_31.bStack_1f;
  puVar7[1] = uVar5;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x3fd),(char *)0x1059a6a4/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1]);
  _cfg_31.bStack_1d = 0;
  _cfg_31.bStack_1c = 0;
  _cfg_31.bStack_1b = 0;
  _cfg_31.bStack_1a = 0;
  _cfg_31.bStack_19 = 0;
  _cfg_31.bStack_18 = 0;
  _cfg_31.bStack_17 = 0;
  _cfg_31.bStack_16 = 0;
  _cfg_31.bStack_15 = 0;
  _cfg_31.bStack_14 = 0;
  _cfg_31.bStack_13 = 0;
  _cfg_31.bStack_12 = 0;
  construct_and_call_with_param_104f33b0(*(int *)(param_1 + 0x28),&_cfg_31.bStack_1d);
  uVar1 = (uint)_cfg_31.bStack_1a;
  uVar5 = (uint)_cfg_31.bStack_19;
  uVar6 = (uint)_cfg_31.bStack_18;
  pvVar2 = (void *)(uint)_cfg_31.bStack_1d;
  pvVar3 = (void *)(uint)_cfg_31.bStack_1c;
  *puVar7 = (uint)_cfg_31.bStack_1b;
  puVar7[1] = uVar1;
  puVar7[2] = uVar5;
  puVar7[3] = uVar6;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x425),(char *)0x1059a6d0/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1],puVar7[2],puVar7[3]);
  uVar1 = (uint)_cfg_31.bStack_14;
  uVar5 = (uint)_cfg_31.bStack_13;
  uVar6 = (uint)_cfg_31.bStack_12;
  pvVar2 = (void *)(uint)_cfg_31.bStack_17;
  pvVar3 = (void *)(uint)_cfg_31.bStack_16;
  *puVar7 = (uint)_cfg_31.bStack_15;
  puVar7[1] = uVar1;
  puVar7[2] = uVar5;
  puVar7[3] = uVar6;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x44d),(char *)0x1059a6fc/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1],puVar7[2],puVar7[3]);
  query_object_via_temp_buffer_104f33f6(*(uint32_t *)(param_1 + 0x28));
  pvVar2 = (void *)query_object_via_temp_buffer_104f33f6(*(uint32_t *)(param_1 + 0x28));
  format_string_to_buffer_10545140((byte *)(param_1 + 0x475),(char *)0x1059a728/*ROM*/,pvVar2,pvVar3);
  pvVar2 = (void *)clamp_value_to_signed_byte(*(uint32_t *)(param_1 + 0x28));
  format_string_to_buffer_10545140((byte *)(param_1 + 0x49d),(char *)0x1059a734/*ROM*/,pvVar2,pvVar3);
  _cfg_31.bStack_11 = 0;
  _cfg_31.bStack_10 = 0;
  _cfg_31.bStack_f = 0;
  _cfg_31.bStack_e = 0;
  _cfg_31.bStack_d = 0;
  _cfg_31.bStack_c = 0;
  _cfg_31.bStack_b = 0;
  _cfg_31.bStack_a = 0;
  _cfg_31.bStack_9 = 0;
  call_two_helpers_on_stack_object(*(int *)(param_1 + 0x28),&_cfg_31.bStack_11);
  uVar1 = (uint)_cfg_31.bStack_e;
  uVar5 = (uint)_cfg_31.bStack_d;
  uVar6 = (uint)_cfg_31.bStack_c;
  pvVar2 = (void *)(uint)_cfg_31.bStack_11;
  pvVar3 = (void *)(uint)_cfg_31.bStack_10;
  *puVar7 = (uint)_cfg_31.bStack_f;
  puVar7[1] = uVar1;
  puVar7[2] = uVar5;
  puVar7[3] = uVar6;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x4c5),(char *)0x1059a750/*ROM*/,pvVar2,pvVar3,*puVar7,puVar7[1],puVar7[2],puVar7[3]);
  pvVar2 = (void *)(uint)_cfg_31.bStack_b;
  pvVar3 = (void *)(uint)_cfg_31.bStack_a;
  *puVar7 = (uint)_cfg_31.bStack_9;
  format_string_to_buffer_10545140((byte *)(param_1 + 0x4ed),(char *)0x1059a77c/*ROM*/,pvVar2,pvVar3,*puVar7);
  iVar4 = param_1 + 8;
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0060);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x385));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0061);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x3ad));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0062);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x3d5));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0063);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x3fd));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0064);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x425));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0065);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x44d));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0066);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x475));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0067);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x49d));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0068);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x4c5));
  pvVar2 = (void *)menu_item_register(iVar4,0x20d0069);
  gui_glyph_text_draw(pvVar2,(byte *)(param_1 + 0x4ed));
  iVar4 = menu_item_register(iVar4,0x20d005e);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 8),1);
  return;
}

/* @k10d populate_menu_with_eight_items @ 0x1040f44a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes eight consecutive data fields within a struct using static templates and
 *   registers them for display.
 * summary:
 *   The function zeroes a local 8-byte buffer and passes it to extract_eight_byte_record,
 *   likely to retrieve or initialize state. It then iterates through eight offsets (0x51d
 *   to 0x635) in the object pointed to by param_1, calling format_string_to_buffer_10545140
 *   with corresponding static string pointers (0x1059a79c to 0x1059a838) and the local
 *   buffer values. Following this, it calls menu_item_register eight times with param_1+8,
 *   passing the result to gui_glyph_text_draw along with the same field offsets, suggesting a
 *   registration or binding step. Finally, it performs a virtual call on the last object
 *   returned by menu_item_register with argument 1.
 * @end */

void populate_menu_with_eight_items(int param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  struct {
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte bStack_a;
    byte bStack_9;
  } _cfg_10;
  void *pvVar1;
  int iVar2;
  _cfg_10.bStack_10 = 0;
  _cfg_10.bStack_f = 0;
  _cfg_10.bStack_e = 0;
  _cfg_10.bStack_d = 0;
  _cfg_10.bStack_c = 0;
  _cfg_10.bStack_b = 0;
  _cfg_10.bStack_a = 0;
  _cfg_10.bStack_9 = 0;
  extract_eight_byte_record(*(uint32_t *)(param_1 + 0x28),&_cfg_10.bStack_10);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x51d),(char *)0x1059a79c/*ROM*/,(void *)(uint)_cfg_10.bStack_10,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x545),(char *)0x1059a7b8/*ROM*/,(void *)(uint)_cfg_10.bStack_f,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x56d),(char *)0x1059a7d0/*ROM*/,(void *)(uint)_cfg_10.bStack_e,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x595),(char *)0x1059a7ec/*ROM*/,(void *)(uint)_cfg_10.bStack_d,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x5bd),(char *)0x1059a7f8/*ROM*/,(void *)(uint)_cfg_10.bStack_c,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x5e5),(char *)0x1059a804/*ROM*/,(void *)(uint)_cfg_10.bStack_b,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x60d),(char *)0x1059a820/*ROM*/,(void *)(uint)_cfg_10.bStack_a,param_4);
  format_string_to_buffer_10545140((byte *)(param_1 + 0x635),(char *)0x1059a838/*ROM*/,(void *)(uint)_cfg_10.bStack_9,param_4);
  iVar2 = param_1 + 8;
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0072);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x51d));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0073);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x545));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0074);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x56d));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0075);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x595));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0076);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x5bd));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0077);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x5e5));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0078);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x60d));
  pvVar1 = (void *)menu_item_register(iVar2,0x20d0079);
  gui_glyph_text_draw(pvVar1,(byte *)(param_1 + 0x635));
  iVar2 = menu_item_register(iVar2,0x20d0070);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  return;
}

/* @k10d cls_1059bcc8_delete @ 0x1040f626
 * name: verified (structural evidence: stores vtable 0x1059bcc8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059bcc8 (vtable 0x1059bcc8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059bcc8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059bcc8_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x1059bcc8/*ROM*/;
    param_1->field_0x8 = 0x1059be38/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1040f668 @ 0x1040f668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1040f668(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x1059be60/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_struct_1040f68a @ 0x1040f68a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_1040f68a(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_heap_if_flagged_1040f6ae @ 0x1040f6ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_1040f6ae(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_three_field_struct @ 0x1040f6c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void init_three_field_struct(uint32_t *param_1,void *param_2,uint32_t param_3)

{
  param_1[1] = (uintptr_t)(param_2);
  param_1[2] = (uintptr_t)(param_2);
  *param_1 = param_3;
  return;
}

/* @k10d check_buffer_length_within_limit @ 0x1040f6d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

bool check_buffer_length_within_limit(int *param_1)

{
  return (uint)(param_1[1] + *param_1) <= (uint)param_1[2];
}

/* @k10d fetch_and_increment_pointer @ 0x1040f6e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint8_t fetch_and_increment_pointer(void *param_1)

{
  uint8_t uVar1;
  
  uVar1 = **(uint8_t **)((int)param_1 + 8);
  *(uint8_t **)((int)param_1 + 8) = *(uint8_t **)((int)param_1 + 8) + 1;
  return uVar1;
}

/* @k10d build_and_send_two_property_packets @ 0x10420132
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Populates two stack buffers with values from virtual object methods and param_3, then
 *   sends each via write_ten_mmio_registers.
 * summary:
 *   The function initializes a stack buffer, then populates it by calling virtual methods
 *   on an object pointed to by param_1+0x30. It retrieves various properties and copies
 *   data from param_3. Based on param_2, it selects different data fields and virtual
 *   calls. Finally, it calls write_ten_mmio_registers twice, passing pointers to the
 *   constructed buffers and other object fields (param_1+0x28, param_1+0xe4/0xe8).
 * @end */

void build_and_send_two_property_packets(void *param_1,int param_2,uint32_t *param_3)

{
  struct {
    uint8_t uStack_38;
    uint8_t uStack_37;
    uint8_t uStack_36;
    uint16_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint8_t uStack_20;
    uint8_t uStack_1f;
    uint8_t uStack_1e;
    uint16_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_38;
  int iVar1;
  _cfg_38.uStack_38 = 0;
  _cfg_38.uStack_37 = 0;
  _cfg_38.uStack_36 = 0;
  _cfg_38.uStack_34 = 0;
  _cfg_38.uStack_30 = 0;
  _cfg_38.uStack_2c = 0;
  _cfg_38.uStack_28 = 0;
  _cfg_38.uStack_26 = 0;
  _cfg_38.uStack_24 = 0;
  _cfg_38.uStack_22 = 0;
  _cfg_38.uStack_20 = 0;
  _cfg_38.uStack_1f = 0;
  _cfg_38.uStack_1e = 0;
  _cfg_38.uStack_1c = 0;
  _cfg_38.uStack_18 = 0;
  _cfg_38.uStack_14 = 0;
  _cfg_38.uStack_10 = 0;
  _cfg_38.uStack_e = 0;
  _cfg_38.uStack_c = 0;
  _cfg_38.uStack_a = 0;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_38 = (((vtbl_entry*)(iVar1))[72].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[72].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_37 = (((vtbl_entry*)(iVar1))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[8].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_36 = (((vtbl_entry*)(iVar1))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[9].adj);
  _cfg_38.uStack_34 = *(uint16_t *)(param_3 + 4);
  _cfg_38.uStack_30 = param_3[5];
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_28 = (((vtbl_entry*)(iVar1))[73].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[73].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_24 = (((vtbl_entry*)(iVar1))[77].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[77].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_22 = (((vtbl_entry*)(iVar1))[78].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[78].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_20 = (((vtbl_entry*)(iVar1))[72].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[72].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_1f = (((vtbl_entry*)(iVar1))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[8].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_1e = (((vtbl_entry*)(iVar1))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[9].adj);
  _cfg_38.uStack_1c = *(uint16_t *)(param_3 + 4);
  _cfg_38.uStack_18 = param_3[5];
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_10 = (((vtbl_entry*)(iVar1))[73].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[73].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_c = (((vtbl_entry*)(iVar1))[77].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[77].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_a = (((vtbl_entry*)(iVar1))[78].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[78].adj);
  if (param_2 == 0) {
    _cfg_38.uStack_2c = *param_3;
    _cfg_38.uStack_14 = param_3[1];
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_26 = (((vtbl_entry*)(iVar1))[75].fn)
                          ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar1 + 600));
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_e = (((vtbl_entry*)(iVar1))[75].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar1 + 600));
  }
  else if (param_2 == 1) {
    _cfg_38.uStack_2c = param_3[2];
    _cfg_38.uStack_14 = param_3[3];
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_26 = (((vtbl_entry*)(iVar1))[76].fn)
                          ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[76].adj);
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_e = (((vtbl_entry*)(iVar1))[76].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[76].adj);
  }
  write_ten_mmio_registers(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xe4),&_cfg_38.uStack_38)
  ;
  write_ten_mmio_registers(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xe8),&_cfg_38.uStack_20)
  ;
  return;
}

/* @k10d build_capture_status_packet_10420374 @ 0x10420374
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Populates a status structure with virtual property values and sends it via two channel
 *   calls.
 * summary:
 *   The function initializes a local stack buffer and fills it by invoking multiple virtual
 *   methods on an object pointer stored at param_1+0x30. It conditionally reads additional
 *   data from param_3 based on param_2 (0 or 1) and calls two additional virtual slots.
 *   Finally, it calls write_ten_mmio_registers twice, passing pointers to different fields
 *   of param_1 (0x28, 0xe4, 0xe8) and the populated stack buffer, likely to transmit the
 *   status data.
 * @end */

void build_capture_status_packet_10420374(void *param_1,int param_2,int param_3)

{
  struct {
    uint8_t uStack_38;
    uint8_t uStack_37;
    uint8_t uStack_36;
    uint16_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint8_t uStack_20;
    uint8_t uStack_1f;
    uint8_t uStack_1e;
    uint16_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_38;
  int iVar1;
  _cfg_38.uStack_38 = 0;
  _cfg_38.uStack_37 = 0;
  _cfg_38.uStack_36 = 0;
  _cfg_38.uStack_34 = 0;
  _cfg_38.uStack_30 = 0;
  _cfg_38.uStack_2c = 0;
  _cfg_38.uStack_28 = 0;
  _cfg_38.uStack_26 = 0;
  _cfg_38.uStack_24 = 0;
  _cfg_38.uStack_22 = 0;
  _cfg_38.uStack_20 = 0;
  _cfg_38.uStack_1f = 0;
  _cfg_38.uStack_1e = 0;
  _cfg_38.uStack_1c = 0;
  _cfg_38.uStack_18 = 0;
  _cfg_38.uStack_14 = 0;
  _cfg_38.uStack_10 = 0;
  _cfg_38.uStack_e = 0;
  _cfg_38.uStack_c = 0;
  _cfg_38.uStack_a = 0;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_38 = (((vtbl_entry*)(iVar1))[72].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[72].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_37 = (((vtbl_entry*)(iVar1))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[8].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_36 = (((vtbl_entry*)(iVar1))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[9].adj);
  _cfg_38.uStack_34 = 0;
  _cfg_38.uStack_30 = 0;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_28 = (((vtbl_entry*)(iVar1))[73].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[73].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_24 = (((vtbl_entry*)(iVar1))[77].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[77].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_22 = (((vtbl_entry*)(iVar1))[78].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[78].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_20 = (((vtbl_entry*)(iVar1))[72].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[72].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_1f = (((vtbl_entry*)(iVar1))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[8].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_1e = (((vtbl_entry*)(iVar1))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[9].adj);
  _cfg_38.uStack_1c = 0;
  _cfg_38.uStack_18 = 0;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_10 = (((vtbl_entry*)(iVar1))[73].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[73].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_c = (((vtbl_entry*)(iVar1))[77].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[77].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_38.uStack_a = (((vtbl_entry*)(iVar1))[78].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[78].adj);
  if (param_2 == 0) {
    _cfg_38.uStack_2c = *(uint32_t *)(param_3 + 0x4c);
    _cfg_38.uStack_14 = *(uint32_t *)(param_3 + 0x50);
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_26 = (((vtbl_entry*)(iVar1))[75].fn)
                          ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar1 + 600));
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_e = (((vtbl_entry*)(iVar1))[75].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar1 + 600));
  }
  else if (param_2 == 1) {
    _cfg_38.uStack_2c = *(uint32_t *)(param_3 + 0x54);
    _cfg_38.uStack_14 = *(uint32_t *)(param_3 + 0x58);
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_26 = (((vtbl_entry*)(iVar1))[76].fn)
                          ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[76].adj);
    iVar1 = **(int **)((int)param_1 + 0x30);
    _cfg_38.uStack_e = (((vtbl_entry*)(iVar1))[76].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[76].adj);
  }
  write_ten_mmio_registers(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xe4),&_cfg_38.uStack_38)
  ;
  write_ten_mmio_registers(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xe8),&_cfg_38.uStack_20)
  ;
  return;
}

/* @k10d query_four_virtual_properties @ 0x104205b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes four virtual methods on an object referenced by param_1 to collect property
 *   values into a local stack buffer.
 * summary:
 *   The function initializes a 16-byte local buffer to zero. It then performs four virtual
 *   calls (slots at offsets 0x224, 0x22c, 0x234, 0x23c) on the object pointed to by
 *   *(param_1 + 0x30), storing the 16-bit results into the first half of the buffer.
 *   Finally, it calls write_validated_params_to_rom_block twice, passing pointers from
 *   param_1 (offsets 0x28, 0xec, and 0xf0) and the populated buffer as arguments.
 * @end */

void query_four_virtual_properties(void *param_1)

{
  struct {
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint8_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_34;
  int iVar1;
  _cfg_34.uStack_34 = 0;
  _cfg_34.uStack_32 = 0;
  _cfg_34.uStack_30 = 0;
  _cfg_34.uStack_2e = 0;
  _cfg_34.uStack_2c = 0;
  _cfg_34.uStack_28 = 0;
  _cfg_34.uStack_24 = 0;
  _cfg_34.uStack_20 = 0;
  _cfg_34.uStack_1e = 0;
  _cfg_34.uStack_1c = 0;
  _cfg_34.uStack_18 = 0;
  _cfg_34.uStack_14 = 0;
  _cfg_34.uStack_10 = 0;
  _cfg_34.uStack_c = 0;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_34.uStack_34 = (((vtbl_entry*)(iVar1))[68].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[68].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_34.uStack_32 = (((vtbl_entry*)(iVar1))[69].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[69].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_34.uStack_30 = (((vtbl_entry*)(iVar1))[70].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[70].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_34.uStack_2e = (((vtbl_entry*)(iVar1))[71].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[71].adj);
  _cfg_34.uStack_2c = 0;
  _cfg_34.uStack_28 = 0;
  _cfg_34.uStack_24 = 0;
  _cfg_34.uStack_20 = 0;
  _cfg_34.uStack_1e = 0;
  write_validated_params_to_rom_block(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xec),&_cfg_34.uStack_34)
  ;
  write_validated_params_to_rom_block(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xf0),&_cfg_34.uStack_34)
  ;
  return;
}

/* @k10d init_capture_state_block @ 0x1042067e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Zeros a 10-byte region in a state struct and configures associated timer/flag fields
 *   based on a mode flag.
 * summary:
 *   The function clears bytes at offsets 0xa2-0xab of the object pointed to by param_1. It
 *   then calls aeev_set_irq_enable_bit and aeev_set_irq_mask_by_channel with specific negative
 *   constants and values (0x9800, 0x10, 0x405) using a pointer from offset 0x24, likely
 *   setting up timers or flags. It invokes two unknown functions at 0x104547c2 and
 *   0x104548be with pointers from offsets 0xec/0xf0 and flags from param_2/param_3.
 *   Finally, it calls reset_object_subsystem_handles with a value of 0x29 or 0x21 depending
 *   on the flag at param_2+0x5e.
 * @end */

void init_capture_state_block(void *param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  
  *(uint8_t *)((int)param_1 + 0xa2) = 0;
  *(uint8_t *)((int)param_1 + 0xa3) = 0;
  *(uint8_t *)((int)param_1 + 0xa4) = 0;
  *(uint8_t *)((int)param_1 + 0xa5) = 0;
  *(uint8_t *)((int)param_1 + 0xa6) = 0;
  *(uint8_t *)((int)param_1 + 0xa7) = 0;
  *(uint8_t *)((int)param_1 + 0xa8) = 0;
  *(uint8_t *)((int)param_1 + 0xa9) = 0;
  *(uint8_t *)((int)param_1 + 0xaa) = 0;
  *(uint8_t *)((int)param_1 + 0xab) = 0;
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffffd,0x9800);
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffffc,0x9800);
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffffb,0x9800);
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffffa,0x9800);
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffff5,0x10);
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffff4,0x10);
  if (*(char *)(param_2 + 0x5e) == '\0') {
    aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffff8,0x405);
    aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffff7,0x405);
  }
  else {
    aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffff8,0x405);
    aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffff7,0x405);
  }
  prime_ccd_ch_op_47c2((int *)(*(uint32_t *)((int)param_1 + 0xec)), (int)(*(uint8_t *)(param_2 + 0x5e)));
  prime_ccd_ch_op_47c2((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (int)(*(uint8_t *)(param_2 + 0x5e)));
  prime_ccd_ch_op_48be((int *)(*(uint32_t *)((int)param_1 + 0xec)), (int)(*(uint8_t *)((int)param_3 + 3)));
  prime_ccd_ch_op_48be((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (int)(*(uint8_t *)((int)param_3 + 3)));
  uVar1 = 0x29;
  if (*(char *)(param_2 + 0x5e) == '\0') {
    uVar1 = 0x21;
  }
  reset_object_subsystem_handles(*(uint32_t *)((int)param_1 + 0x28),uVar1);
  return;
}

/* @k10d configure_timer_channels @ 0x104207e6
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Configures multiple timer or interrupt channels by writing specific control values to a
 *   shared object.
 * summary:
 *   The function takes a pointer to a control structure and calls two helper functions
 *   (aeev_set_irq_enable_bit and aeev_set_irq_mask_by_channel) with a value from offset 0x24 of the
 *   structure. It passes various negative constants (likely timer periods or interrupt IDs)
 *   and mode flags (0x405, 0x9800, 0x10) to these helpers. It then invokes two other
 *   functions (0x104547c2 and 0x104548be) on pointers stored at offsets 0xec and 0xf0,
 *   likely to reset and enable specific hardware channels. Finally, it calls
 *   reset_object_subsystem_handles with a value from offset 0x28 and the constant 5.
 * @end */

void configure_timer_channels(void *param_1)

{
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffff8,0x405);
  aeev_set_irq_enable_bit(*(int *)((int)param_1 + 0x24),-0x7ffffff7,0x405);
  aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffffd,0x9800);
  aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffffc,0x9800);
  aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffffb,0x9800);
  aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffffa,0x9800);
  aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffff5,0x10);
  aeev_set_irq_mask_by_channel(*(int *)((int)param_1 + 0x24),-0x7ffffff4,0x10);
  prime_ccd_ch_op_47c2((int *)(*(uint32_t *)((int)param_1 + 0xec)), (int)(0));
  prime_ccd_ch_op_47c2((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (int)(0));
  prime_ccd_ch_op_48be((int *)(*(uint32_t *)((int)param_1 + 0xec)), (int)(1));
  prime_ccd_ch_op_48be((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (int)(1));
  reset_object_subsystem_handles(*(uint32_t *)((int)param_1 + 0x28),5);
  return;
}

/* @k10d release_capture_resources @ 0x104208e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void release_capture_resources(void *param_1)

{
  release_three_resource_groups(*(uint32_t *)((int)param_1 + 0x28));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xd4)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xd8)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xdc)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xe0)), (int)(0));
  return;
}

/* @k10d configure_sensor_readout_channels @ 0x10420934
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Configures four sensor readout channels with calculated offsets, gains, and timing
 *   parameters based on capture mode.
 * summary:
 *   The function calculates memory offsets using virtual calls for width/height and
 *   configures four channel handles (stored at param_1+0xd4..0xe0). It sets specific
 *   control values (0x8000/0x400 or 0xc000/0x600) via helper functions, applies gain/offset
 *   adjustments based on a mode flag, and writes final parameters from param_3 and param_4
 *   to the channels. Called during the capture sequence.
 * @end */

void configure_sensor_readout_channels(int param_1,int param_2,int *param_3,uint8_t *param_4,char param_5)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int *piVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = **(int **)(param_1 + 0x30);
  iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
  iVar9 = **(int **)(param_1 + 0x30);
  iVar9 = (((vtbl_entry*)(iVar9))[26].fn)
                    ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[26].adj);
  if (param_5 == '\0') {
    iVar7 = *param_3;
  }
  else {
    iVar7 = param_3[1];
  }
  iVar8 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 * iVar9 * 4 + iVar7));
  if (param_2 == 0) {
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0x8000));
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0x8000));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0x400));
    iVar8 = **(int **)(param_1 + 0x30);
    iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
    uVar1 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 + iVar7));
    iVar8 = **(int **)(param_1 + 0x30);
    iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[26].adj);
    uVar2 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 * (iVar9 * 4 + -3) + iVar7));
    iVar8 = **(int **)(param_1 + 0x30);
    iVar8 = (((vtbl_entry*)(iVar8))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[19].adj);
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[26].adj);
    uVar3 = playback_disp_align16((uint32_t)(param_1), (int)(iVar8 * (iVar9 * 4 + -4) + iVar7));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(iVar7));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(uVar1));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(uVar2));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xe0)), (uint)(uVar3));
    uVar2 = *(uint32_t *)(param_1 + 0xd4);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xdc);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xd8);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xe0);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    iVar8 = *(int *)(*(int *)(param_1 + 0x2c) + 4);
    iVar8 = (((vtbl_entry*)(iVar8))[38].fn)(*(int *)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar8))[38].adj);
    uVar1 = *(uint32_t *)(param_1 + 0xd4);
    piVar4 = *(int **)(param_1 + 0x30);
    if (iVar8 == 0) {
      sVar5 = (((vtbl_entry*)(*piVar4))[14].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar2 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar6 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar4))[14].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(uVar2));
      uVar2 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      iVar8 = (((vtbl_entry*)(iVar8))[14].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[14].adj);
      uVar6 = iVar8 + 2U & 0xffff;
    }
  }
  else {
    if (param_2 != 1) {
      return;
    }
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0xc000));
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0xc000));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xec)), (ushort)(0x200));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)(param_1 + 0xf0)), (ushort)(0x600));
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[19].adj);
    uVar1 = playback_disp_align16((uint32_t)(param_1), (int)(iVar9 + iVar8));
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[19].adj);
    iVar7 = **(int **)(param_1 + 0x30);
    iVar7 = (((vtbl_entry*)(iVar7))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar7))[26].adj);
    uVar2 = playback_disp_align16((uint32_t)(param_1), (int)(iVar9 * (iVar7 * 4 + -3) + iVar8));
    iVar9 = **(int **)(param_1 + 0x30);
    iVar9 = (((vtbl_entry*)(iVar9))[19].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar9))[19].adj);
    iVar7 = **(int **)(param_1 + 0x30);
    iVar7 = (((vtbl_entry*)(iVar7))[26].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar7))[26].adj);
    uVar3 = playback_disp_align16((uint32_t)(param_1), (int)(iVar9 * (iVar7 * 4 + -4) + iVar8));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(iVar8));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(uVar1));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(uVar2));
    prime_ccd_ch_reg_48_6a8e((int *)(*(uint32_t *)(param_1 + 0xe0)), (uint)(uVar3));
    uVar2 = *(uint32_t *)(param_1 + 0xd4);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar2 = *(uint32_t *)(param_1 + 0xdc);
    iVar8 = **(int **)(param_1 + 0x30);
    uVar1 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar2), (ushort)(uVar1));
    uVar1 = *(uint32_t *)(param_1 + 0xd8);
    iVar8 = **(int **)(param_1 + 0x30);
    sVar5 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar1), (ushort)(sVar5 + 2));
    uVar1 = *(uint32_t *)(param_1 + 0xe0);
    iVar8 = **(int **)(param_1 + 0x30);
    sVar5 = (((vtbl_entry*)(iVar8))[12].fn)
                      ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[12].adj);
    prime_ccd_ch_reg_44_6a70((int *)(uVar1), (ushort)(sVar5 + 2));
    iVar8 = *(int *)(*(int *)(param_1 + 0x2c) + 4);
    iVar8 = (((vtbl_entry*)(iVar8))[38].fn)(*(int *)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar8))[38].adj);
    if (iVar8 == 0) {
      uVar1 = *(uint32_t *)(param_1 + 0xd4);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar2 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar6 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
    }
    else {
      uVar2 = *(uint32_t *)(param_1 + 0xd4);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar2 = *(uint32_t *)(param_1 + 0xdc);
      iVar8 = **(int **)(param_1 + 0x30);
      uVar1 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar2), (ushort)(uVar1));
      uVar1 = *(uint32_t *)(param_1 + 0xd8);
      iVar8 = **(int **)(param_1 + 0x30);
      sVar5 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(sVar5 + 2));
      uVar1 = *(uint32_t *)(param_1 + 0xe0);
      iVar8 = **(int **)(param_1 + 0x30);
      iVar8 = (((vtbl_entry*)(iVar8))[15].fn)
                        ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar8))[15].adj);
      uVar6 = iVar8 + 2U & 0xffff;
    }
  }
  prime_ccd_ch_reg_42_6a52((int *)(uVar1), (ushort)(uVar6));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xd4)), (int)(*param_4));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xd8)), (int)(*param_4));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xdc)), (int)(*param_4));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)(param_1 + 0xe0)), (int)(*param_4));
  prime_ccd_ch_reg_68_6c10((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(param_3[2]));
  prime_ccd_ch_reg_6c_6c30((int *)(*(uint32_t *)(param_1 + 0xd4)), (uint)(param_3[3]));
  prime_ccd_ch_reg_68_6c10((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(param_3[2]));
  prime_ccd_ch_reg_6c_6c30((int *)(*(uint32_t *)(param_1 + 0xd8)), (uint)(param_3[3]));
  prime_ccd_ch_reg_68_6c10((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(param_3[2]));
  prime_ccd_ch_reg_6c_6c30((int *)(*(uint32_t *)(param_1 + 0xdc)), (uint)(param_3[3]));
  return;
}

/* @k10d configure_timer_channel_pair @ 0x10421066
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 098_settings_manager (unit names are model-proposed)
 * purpose:
 *   Configures two timer channels (offsets 0xec/0xf0) with mode and period values based on
 *   a 0/1 mode parameter.
 * summary:
 *   The function takes a structure pointer and a mode (0 or 1). For mode 0 it calls
 *   0x10454796 with 0x8000 and 0x10454692 with 0x400; for mode 1 it calls 0x10454796 with
 *   0xc000 and 0x10454692 with 0x600. It then calls 0x1045695c with 0 on four consecutive
 *   fields (0xd4-0xe0). The callees are not identified in the database, so the specific
 *   hardware subsystem (timer, PWM, or other) cannot be confirmed from the brief alone.
 * @end */

void configure_timer_channel_pair(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)((int)param_1 + 0xec)), (ushort)(0x8000));
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (ushort)(0x8000));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)((int)param_1 + 0xec)), (ushort)(0));
    uVar1 = 0x400;
  }
  else {
    if (param_2 != 1) {
      return;
    }
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)((int)param_1 + 0xec)), (ushort)(0xc000));
    prime_ccd_ch_op_4796((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (ushort)(0xc000));
    prime_ccd_ch_op_4692((int *)(*(uint32_t *)((int)param_1 + 0xec)), (ushort)(0x200));
    uVar1 = 0x600;
  }
  prime_ccd_ch_op_4692((int *)(*(uint32_t *)((int)param_1 + 0xf0)), (ushort)(uVar1));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xd4)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xd8)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xdc)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xe0)), (int)(0));
  return;
}

/* @k10d populate_config_struct_from_object @ 0x1042112c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 098_settings_manager (unit names are model-proposed)
 * @end */

void populate_config_struct_from_object(cls_1059d1d8 *param_1,uint16_t *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint uVar7;
  short sVar8;
  uint16_t uVar9;
  int iVar10;
  
  iVar1 = *(int *)param_1->field_0x30;
  iVar3 = (((vtbl_entry*)(iVar1))[26].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar1))[26].adj);
  iVar3 = iVar3 * 2;
  iVar1 = *(int *)param_1->field_0x30;
  iVar1 = (((vtbl_entry*)(iVar1))[2].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = playback_disp_align16((uint32_t)(param_1), (int)((iVar1 * 3) / 2));
  if (param_3 == 0) {
    iVar10 = *(int *)param_1->field_0x54;
    iVar2 = *(int *)param_1->field_0x30;
    iVar2 = (((vtbl_entry*)(iVar2))[19].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar2))[19].adj);
    uVar4 = playback_disp_align16((uint32_t)(param_1), (int)(iVar2 * iVar3 + iVar10));
    iVar2 = *(int *)param_1->field_0x30;
    iVar2 = (((vtbl_entry*)(iVar2))[19].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar2))[19].adj);
    uVar5 = playback_disp_align16((uint32_t)(param_1), (int)(iVar3 * iVar2 * 2 + iVar10));
    iVar2 = *(int *)param_1->field_0x30;
    iVar2 = (((vtbl_entry*)(iVar2))[19].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar2))[19].adj);
    uVar6 = playback_disp_align16((uint32_t)(param_1), (int)(iVar3 * iVar2 * 3 + iVar10));
    *(int *)(param_2 + 2) = iVar10;
    *(uint32_t *)(param_2 + 4) = uVar4;
    *(uint32_t *)(param_2 + 6) = uVar6;
    *(uint32_t *)(param_2 + 8) = uVar5;
    iVar3 = *(int *)param_1->field_0x30;
    uVar7 = (((vtbl_entry*)(iVar3))[25].fn)((int)param_1->field_0x30 + (int)*(short *)(iVar3 + 200));
    *param_2 = (short)(uVar7 >> 1);
    iVar3 = *(int *)param_1->field_0x30;
    sVar8 = (((vtbl_entry*)(iVar3))[26].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar3))[26].adj);
    param_2[1] = sVar8 << 1;
    iVar3 = *(int *)param_1->field_0x30;
    uVar9 = (((vtbl_entry*)(iVar3))[2].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar3))[2].adj);
    param_2[0x12] = uVar9;
    *(uint32_t *)(param_2 + 0x18) = 0;
    *(int *)(param_2 + 0x1a) = iVar1 << 1;
    *(int *)(param_2 + 0x1c) = iVar1;
    *(int *)(param_2 + 0x1e) = iVar1 * 3;
    *(uint32_t *)(param_2 + 0x20) = 0;
    *(uint32_t *)(param_2 + 0x22) = 2;
    *(uint8_t *)(param_2 + 0x48) = 1;
    param_2[0x2c] = 0;
    param_2[0x2d] = 0;
    param_2[0x2e] = 0;
    param_2[0x2f] = 0;
    param_2[0x34] = 0x100;
    param_2[0x35] = 0x100;
    param_2[0x36] = 0x100;
    param_2[0x37] = 0x100;
    *(uint8_t *)(param_2 + 0x38) = 0x26;
    *(uint8_t *)((int)param_2 + 0x71) = 0x25;
    *(uint8_t *)(param_2 + 0x39) = 0x25;
    *(uint8_t *)((int)param_2 + 0x73) = 0xe;
    *(uint8_t *)((int)param_2 + 0x91) = 0;
    *(uint32_t *)(param_2 + 0x3a) = 0xfffff000;
    *(uint32_t *)(param_2 + 0x3c) = 0xffffffff;
    *(uint32_t *)(param_2 + 0x3e) = 0xfffffff0;
    *(uint32_t *)(param_2 + 0x40) = 0;
    *(uint32_t *)(param_2 + 0x42) = 0;
    *(uint8_t *)(param_2 + 0x44) = 0xfe;
    *(uint8_t *)(param_2 + 0x45) = 0xfe;
    *(uint8_t *)(param_2 + 0x46) = 0xfe;
    *(uint8_t *)(param_2 + 0x47) = 0xfe;
    *(uint8_t *)((int)param_2 + 0x89) = 1;
    *(uint8_t *)((int)param_2 + 0x8b) = 1;
    *(uint8_t *)((int)param_2 + 0x8d) = 1;
    iVar1 = 0x8f;
  }
  else {
    iVar10 = *(int *)(param_1->field_0x54 + 4);
    iVar2 = *(int *)param_1->field_0x30;
    iVar2 = (((vtbl_entry*)(iVar2))[19].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar2))[19].adj);
    uVar4 = playback_disp_align16((uint32_t)(param_1), (int)(iVar2 * iVar3 + iVar10));
    iVar2 = *(int *)param_1->field_0x30;
    iVar2 = (((vtbl_entry*)(iVar2))[19].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar2))[19].adj);
    uVar5 = playback_disp_align16((uint32_t)(param_1), (int)(iVar3 * iVar2 * 2 + iVar10));
    iVar2 = *(int *)param_1->field_0x30;
    iVar2 = (((vtbl_entry*)(iVar2))[19].fn)((int)param_1->field_0x30 + (int)((vtbl_entry*)(iVar2))[19].adj);
    uVar6 = playback_disp_align16((uint32_t)(param_1), (int)(iVar3 * iVar2 * 3 + iVar10));
    *(int *)(param_2 + 10) = iVar10;
    *(uint32_t *)(param_2 + 0xc) = uVar4;
    *(uint32_t *)(param_2 + 0xe) = uVar6;
    *(uint32_t *)(param_2 + 0x10) = uVar5;
    *(uint8_t *)((int)param_2 + 0x91) = 1;
    *(uint32_t *)(param_2 + 0x18) = 0;
    *(int *)(param_2 + 0x1a) = iVar1 << 1;
    *(int *)(param_2 + 0x1c) = iVar1;
    *(int *)(param_2 + 0x1e) = iVar1 * 3;
    *(uint32_t *)(param_2 + 0x20) = 0;
    *(uint32_t *)(param_2 + 0x22) = 2;
    iVar1 = 0x90;
  }
  *(uint8_t *)(iVar1 + (int)param_2) = 1;
  return;
}

/* @k10d compute_scaled_value @ 0x10421410
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 098_settings_manager (unit names are model-proposed)
 * @end */

uint compute_scaled_value(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  iVar1 = (((vtbl_entry*)(iVar1))[41].fn)
                    (*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar1))[41].adj);
  return (uint)(*(int *)((int)param_1 + 0x9c) * iVar1) / 10;
}

/* @k10d dispatch_four_virtual_queries @ 0x10421488
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 098_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes four virtual methods on an object and logs their results to a debug stream.
 * summary:
 *   The function performs four sequential virtual calls using method pointers stored at
 *   offsets 0xe4, 0xe4, 0xec, and 0xec within a sub-object. It passes a stack-allocated
 *   structure as an output parameter to each call. After each call, if a debug flag is set,
 *   it writes a header string and the four returned values to a logging interface via
 *   helper functions.
 * @end */

void dispatch_four_virtual_queries(int param_1)

{
  struct {
    ushort uStack_10;
    ushort uStack_e;
    ushort uStack_c;
    ushort uStack_a;
  } _cfg_10;
  short sVar1;
  int iVar2;
  int iVar3;
  code *pcVar4;
  _cfg_10.uStack_10 = 0;
  _cfg_10.uStack_e = 0;
  _cfg_10.uStack_c = 0;
  _cfg_10.uStack_a = 0;
  iVar2 = *(int *)(*(int *)(param_1 + 0x2c) + 4);
  /* Stock (0x104214c2/ca): st r11,@r15 and stb r9,@(7,r15) pass 5th (&uStack_a) and 6th (1) stack args. */
  (((vtbl_entry*)(iVar2))[28].fn)
            (*(int *)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[28].adj,&_cfg_10.uStack_10,&_cfg_10.uStack_e,&_cfg_10.uStack_c,
             &_cfg_10.uStack_a,1);
  if (*(char *)(*(int *)(param_1 + 0xf4) + 0x40) != '\0') {
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d428/*ROM*/,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_10,1,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_e,1,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_c,1,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_a,1,0);
    append_newline_to_buffer(*(int *)(param_1 + 0xf4),0);
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d43c/*ROM*/,0);
    if ((_cfg_10.uStack_e & 0x200) == 0) {
      iVar2 = 0x1059d454/*ROM*/;
    }
    else {
      iVar2 = 0x1059d44c/*ROM*/;
    }
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),iVar2,0);
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d458/*ROM*/,0);
    if ((_cfg_10.uStack_e & 0x400) == 0) {
      iVar2 = 0x1059d470/*ROM*/;
    }
    else {
      iVar2 = 0x1059d468/*ROM*/;
    }
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),iVar2,0);
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d474/*ROM*/,0);
    if ((_cfg_10.uStack_c & 0x10) == 0) {
      append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d490/*ROM*/,0);
    }
    else {
      append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d488/*ROM*/,0);
    }
  }
  iVar2 = *(int *)(param_1 + 0x2c);
  iVar3 = *(int *)(iVar2 + 4);
  sVar1 = *(short *)(iVar3 + 0xe0);
  pcVar4 = *(code **)(iVar3 + 0xe4);
  /* Stock (0x1042161a/22, 0x10421808/10): passes 5th (&uStack_a) and 6th (0) stack args. */
  (*pcVar4)(iVar2 + sVar1,&_cfg_10.uStack_10,&_cfg_10.uStack_e,&_cfg_10.uStack_c,&_cfg_10.uStack_a,0);
  if (*(char *)(*(int *)(param_1 + 0xf4) + 0x40) != '\0') {
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d494/*ROM*/,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_10,1,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_e,1,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_c,1,0);
    parse_and_store_buffered_records(*(int *)(param_1 + 0xf4),(void *)(uint)_cfg_10.uStack_a,1,0);
    append_newline_to_buffer(*(int *)(param_1 + 0xf4),0);
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d4a8/*ROM*/,0);
    if ((_cfg_10.uStack_e & 0x200) == 0) {
      iVar2 = 0x1059d4c0/*ROM*/;
    }
    else {
      iVar2 = 0x1059d4b8/*ROM*/;
    }
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),iVar2,0);
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d4c4/*ROM*/,0);
    if ((_cfg_10.uStack_e & 0x400) == 0) {
      iVar2 = 0x1059d4dc/*ROM*/;
    }
    else {
      iVar2 = 0x1059d4d4/*ROM*/;
    }
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),iVar2,0);
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d4e0/*ROM*/,0);
    if ((_cfg_10.uStack_c & 0x10) == 0) {
      append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d4fc/*ROM*/,0);
    }
    else {
      append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d4f4/*ROM*/,0);
    }
  }
  iVar2 = *(int *)(param_1 + 0x2c);
  iVar3 = *(int *)(iVar2 + 4);
  sVar1 = *(short *)(iVar3 + 0xe8);
  pcVar4 = *(code **)(iVar3 + 0xec);
  /* Stock (0x10421772/78): passes 5th (&uStack_a) and 6th (1) stack args. */
  (*pcVar4)(iVar2 + sVar1,&_cfg_10.uStack_10,&_cfg_10.uStack_e,&_cfg_10.uStack_c,&_cfg_10.uStack_a,1);
  if (*(char *)(*(int *)(param_1 + 0xf4) + 0x40) != '\0') {
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d500/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_10),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_e),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_c),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_a),(int)(1),(void *)(0));
    append_newline_to_buffer(*(int *)(param_1 + 0xf4),0);
  }
  iVar2 = *(int *)(param_1 + 0x2c);
  iVar3 = *(int *)(iVar2 + 4);
  sVar1 = *(short *)(iVar3 + 0xe8);
  pcVar4 = *(code **)(iVar3 + 0xec);
  /* Stock (0x1042161a/22, 0x10421808/10): passes 5th (&uStack_a) and 6th (0) stack args. */
  (*pcVar4)(iVar2 + sVar1,&_cfg_10.uStack_10,&_cfg_10.uStack_e,&_cfg_10.uStack_c,&_cfg_10.uStack_a,0);
  if (*(char *)(*(int *)(param_1 + 0xf4) + 0x40) != '\0') {
    append_bytes_to_ring_buffer(*(int *)(param_1 + 0xf4),0x1059d50c/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_10),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_e),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_c),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)(param_1 + 0xf4)),(void *)(uintptr_t)(_cfg_10.uStack_a),(int)(1),(void *)(0));
    append_newline_to_buffer(*(int *)(param_1 + 0xf4),0);
  }
  return;
}

/* @k10d cls_1059de3c_delete @ 0x10424e78
 * name: verified (structural evidence: stores vtable 0x1059de3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 100_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059de3c (vtable 0x1059de3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059de3c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059de3c_delete(cls_1059de3c *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_1059de3c *)0x0) {
    param_1->field_0x10 = (uintptr_t)(&DAT_1059de3c/*ROM*/);
    (*pcRam1059de60)((int)&param_1->field_0x0 + (int)sRam1059de5c);
    piVar1 = (int *)((uintptr_t)(param_1->field_0x0));
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    reset_vtable_and_free_if_flagged_103c71c8(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d get_or_create_sram_object_10424eda @ 0x10424eda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 100_settings_ui_manager (unit names are model-proposed)
 * @end */

void * get_or_create_sram_object_10424eda(void)

{
  if (iRam8001d1f8 == 0) {
    iRam8001d1f8 = 1;
    cls_1059dec8_new((cls_1059dec8 *)0x8001d1d4/*SDRAM*/,__frv_reg_unset(5),(void *)__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8000fc04/*SDRAM*/);
  }
  return (void *)0x8001d1d4/*SDRAM*/;
}

/* @k10d build_circular_node_list @ 0x10424f12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 100_settings_ui_manager (unit names are model-proposed)
 * @end */

void build_circular_node_list(cls_1059dec8 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *iVar6;
  void *iVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  void *pvVar22;
  void *pvVar23;
  void *pvVar24;
  void *pvVar25;
  void *pvVar26;
  void *pvVar27;
  void *pvVar28;
  void *pvVar29;
  void *pvVar30;
  void *pvVar31;
  void *pvVar32;
  void *pvVar33;
  void *pvVar34;
  void *pvVar35;
  void *pvVar36;
  void *pvVar37;
  void *pvVar38;
  void *pvVar39;
  void *pvVar40;
  void *pvVar41;
  void *pvVar42;
  void *pvVar43;
  void *pvVar44;
  void *pvVar45;
  void *pvVar46;
  void *pvVar47;
  void *pvVar48;
  void *pvVar49;
  void *pvVar50;
  void *pvVar51;
  void *pvVar52;
  void *pvVar53;
  void *pvVar54;
  void *pvVar55;
  void *pvVar56;
  void *pvVar57;
  void *pvVar58;
  void *pvVar59;
  void *pvVar60;
  void *pvVar61;
  void *pvVar62;
  void *pvVar63;
  void *pvVar64;
  void *pvVar65;
  void *pvVar66;
  void *pvVar67;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10556fec/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00002,(void *)0x20,(void *)0x18);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00003,(void *)0x20,(void *)0x48);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00004,(void *)0x20,(void *)0x198);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00005,(void *)0x20,(void *)0xc0);
  iVar6 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00006,(void *)0x248,(void *)0xc0);
  iVar7 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00007,(void *)8,(void *)0xc0);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00008,(void *)0x20,(void *)0xc0);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00009,(void *)0x20,(void *)0xc0);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0000a,(void *)0x20,(void *)0xc0);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0000b,(void *)0x20,(void *)0xc0);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0000c,(void *)0x20,(void *)0xc0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0000d,(void *)0x20,(void *)0xc0);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0000e,(void *)0x20,(void *)0xc0);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0000f,(void *)0x20,(void *)0xc0);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00010,(void *)0x20,(void *)0xc0);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00011,(void *)0x20,(void *)0xc0);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00012,(void *)0x20,(void *)0xc0);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00013,(void *)0x20,(void *)0xc0);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00014,(void *)0x20,(void *)0xc0);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00015,(void *)0x20,(void *)0xc0);
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00016,(void *)0x20,(void *)0xc0);
  pvVar23 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00017,(void *)0x20,(void *)0xc0);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00018,(void *)0x20,(void *)0xc0);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00019,(void *)0x20,(void *)0xc0);
  pvVar26 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0001a,(void *)0x20,(void *)0xc0);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0001b,(void *)0x20,(void *)0xc0);
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0001c,(void *)0x20,(void *)0xc0);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0001d,(void *)0x20,(void *)0xc0);
  pvVar30 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0001e,(void *)0x20,(void *)0xc0);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0001f,(void *)0x20,(void *)0xc0);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00020,(void *)0x20,(void *)0xc0);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00021,(void *)0x20,(void *)0xc0);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00022,(void *)0x20,(void *)0xc0);
  pvVar35 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00023,(void *)0x20,(void *)0xc0);
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00024,(void *)0x20,(void *)0xc0);
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00025,(void *)0x20,(void *)0xc0);
  pvVar38 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00026,(void *)0x20,(void *)0xc0);
  pvVar39 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00027,(void *)0x20,(void *)0xc0);
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00028,(void *)0x20,(void *)0xc0);
  pvVar41 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00029,(void *)0x20,(void *)0xc0);
  pvVar42 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0002a,(void *)0x20,(void *)0xc0);
  pvVar43 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0002b,(void *)0x20,(void *)0xc0);
  pvVar44 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0002c,(void *)0x20,(void *)0xc0);
  pvVar45 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0002d,(void *)0x20,(void *)0xc0);
  pvVar46 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0002e,(void *)0x20,(void *)0xc0);
  pvVar47 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0002f,(void *)0x20,(void *)0xc0);
  pvVar48 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00030,(void *)0x20,(void *)0xc0);
  pvVar49 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00031,(void *)0x20,(void *)0xc0);
  pvVar50 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00032,(void *)0x20,(void *)0xc0);
  pvVar51 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00033,(void *)0x20,(void *)0xc0);
  pvVar52 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00034,(void *)0x20,(void *)0xc0);
  pvVar53 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00035,(void *)0x20,(void *)0xc0);
  pvVar54 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00036,(void *)0x20,(void *)0xc0);
  pvVar55 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00037,(void *)0x20,(void *)0xc0);
  pvVar56 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00038,(void *)0x20,(void *)0xc0);
  pvVar57 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00039,(void *)0x20,(void *)0xc0);
  pvVar58 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0003a,(void *)0x20,(void *)0xc0);
  pvVar59 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0003b,(void *)0x20,(void *)0xc0);
  pvVar60 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0003c,(void *)0x20,(void *)0xc0);
  pvVar61 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0003d,(void *)0x20,(void *)0xc0);
  pvVar62 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0003e,(void *)0x20,(void *)0xc0);
  pvVar63 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c0003f,(void *)0x20,(void *)0xc0);
  pvVar64 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00040,(void *)0x20,(void *)0xc0);
  pvVar66 = (void *)0x20;
  pvVar67 = (void *)0xc0;
  pvVar65 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00041,(void *)0x20,(void *)0xc0);
  gui_container_add_child(pvVar5,pvVar8,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar9,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar10,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar11,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar12,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar13,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar14,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar15,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar16,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar17,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar18,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar19,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar20,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar21,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar22,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar23,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar24,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar25,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar26,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar27,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar28,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar29,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar30,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar31,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar32,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar33,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar34,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar35,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar36,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar37,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar38,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar39,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar40,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar41,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar42,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar43,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar44,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar45,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar46,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar47,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar48,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar49,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar50,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar51,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar52,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar53,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar54,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar55,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar56,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar57,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar58,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar59,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar60,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar61,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar62,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar63,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar64,pvVar66,pvVar67);
  gui_container_add_child(pvVar5,pvVar65,pvVar66,pvVar67);
  gui_item_add_sub_item((GuiItem *)pvVar5, iVar7);
  gui_item_add_sub_item((GuiItem *)pvVar5, iVar6);
  graph_link_nextprev((GuiItem *)pvVar8,(int)pvVar9,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar8,(int)pvVar64,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar9,(int)pvVar10,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar9,(int)pvVar8,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar11,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar9,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar12,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar10,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar13,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar11,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar14,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar12,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar15,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar13,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar16,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar14,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar17,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar15,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar18,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar16,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar19,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar17,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar20,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar18,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar20,(int)pvVar21,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar20,(int)pvVar19,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar22,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar20,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar22,(int)pvVar23,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar22,(int)pvVar21,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar23,(int)pvVar24,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar23,(int)pvVar22,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar25,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar23,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar26,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar24,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar26,(int)pvVar27,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar26,(int)pvVar25,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar28,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar26,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar29,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar27,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar30,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar28,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar30,(int)pvVar31,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar30,(int)pvVar29,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar32,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar30,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar33,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar31,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar34,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar32,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar35,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar33,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar35,(int)pvVar36,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar35,(int)pvVar34,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar37,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar35,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar38,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar36,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar39,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar37,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar39,(int)pvVar40,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar39,(int)pvVar38,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar40,(int)pvVar41,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar40,(int)pvVar39,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar41,(int)pvVar42,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar41,(int)pvVar40,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar42,(int)pvVar43,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar42,(int)pvVar41,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar43,(int)pvVar44,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar43,(int)pvVar42,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar44,(int)pvVar45,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar44,(int)pvVar43,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar45,(int)pvVar46,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar45,(int)pvVar44,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar46,(int)pvVar47,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar46,(int)pvVar45,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar47,(int)pvVar48,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar47,(int)pvVar46,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar48,(int)pvVar49,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar48,(int)pvVar47,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar49,(int)pvVar50,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar49,(int)pvVar48,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar50,(int)pvVar51,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar50,(int)pvVar49,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar51,(int)pvVar52,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar51,(int)pvVar50,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar52,(int)pvVar53,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar52,(int)pvVar51,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar53,(int)pvVar54,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar53,(int)pvVar52,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar54,(int)pvVar55,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar54,(int)pvVar53,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar55,(int)pvVar56,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar55,(int)pvVar54,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar56,(int)pvVar57,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar56,(int)pvVar55,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar57,(int)pvVar58,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar57,(int)pvVar56,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar58,(int)pvVar59,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar58,(int)pvVar57,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar59,(int)pvVar60,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar59,(int)pvVar58,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar60,(int)pvVar61,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar60,(int)pvVar59,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar61,(int)pvVar62,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar61,(int)pvVar60,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar62,(int)pvVar63,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar62,(int)pvVar61,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar63,(int)pvVar64,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar63,(int)pvVar62,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar64,(int)pvVar65,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar64,(int)pvVar63,0xe,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar65,(int)pvVar8,0xd,pvVar67);
  graph_link_nextprev((GuiItem *)pvVar65,(int)pvVar64,0xe,pvVar67);
  pvVar9 = (void *)0x0;
  pvVar10 = (void *)0x0;
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1c00042,0x0,0x0);
  gui_container_add_child(pvVar8,pvVar1,pvVar9,pvVar10);
  gui_container_add_child(pvVar8,pvVar2,pvVar9,pvVar10);
  gui_container_add_child(pvVar8,pvVar3,pvVar9,pvVar10);
  gui_container_add_child(pvVar8,pvVar4,pvVar9,pvVar10);
  gui_container_add_child(pvVar8,pvVar5,pvVar9,pvVar10);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar8));
  return;
}

/* @k10d set_field_and_call_helper_10425ed6 @ 0x10425ed6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 100_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value into the object at offset 0xc and calls a helper with the object
 *   and zero.
 * summary:
 *   Stores param_2 into the 4th word (offset 0xc) of the object pointed to by param_1. Then
 *   calls check_mode_transition_validity with the object pointer and a zero argument. The
 *   function is virtual slot 6 of cls_1059dec8. The role of the stored field and the helper
 *   is not determinable from the provided information.
 * @end */

void set_field_and_call_helper_10425ed6(cls_1059dec8 *param_1,uint16_t param_2)

{
  param_1->field_0xc = param_2;
  check_mode_transition_validity(&param_1->field_0x0,0);
  return;
}

/* @k10d call_single_helper_10425eea @ 0x10425eea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 100_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 7) of class cls_1059dec8. It contains no local
 *   logic other than calling update_state_and_notify. The role of the callee is unknown, so
 *   the specific subsystem behavior cannot be determined.
 * @end */

__attribute__((noinline, noipa)) void call_single_helper_10425eea(uint32_t param_x0, uint32_t param_x1)
{
  update_state_and_notify((uint32_t *)(uint32_t)param_x0,(uint32_t)param_x1);
  return;
}

/* @k10d FUN_10425ef8 @ 0x10425ef8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10425ef8(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0x1c00042) {
    uVar1 = 0x1c00005;
  }
  else if (param_2 == 0x1c00005) {
    uVar1 = 0x1c00008;
  }
  return uVar1;
}

/* @k10d FUN_10425f1e @ 0x10425f1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10425f1e(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x18) = param_2;
  return;
}

/* @k10d FUN_10425f24 @ 0x10425f24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10425f24(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d FUN_10425f2a @ 0x10425f2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10425f2a(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x69;
  return 0x69;
}

/* @k10d FUN_10425f34 @ 0x10425f34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10425f34(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}

/* @k10d FUN_10425f3a @ 0x10425f3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 100_settings_ui_manager (address-natural: after call_single_helper_10425eea 0x10425eea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10425f3a(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}

