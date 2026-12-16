/* @k10d screen_mgr_render @ 0x1046b82a
 * name: verified (structural evidence: d313: decompile; injected 'A' payload bytes appear at obj+0x1c in an SDRAM snapshot)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Status-LCD render: copy the 9/0x17/0x45-byte status blocks from the settings manager,
 *   build per-byte segment masks (current/on/off/toggle at obj+0x1c/+0x2b/+0x3a/+0x49) and
 *   hand them to the registered sinks.
 * summary:
 *   VERIFIED: d313: decompile; injected 'A' payload bytes appear at obj+0x1c in an SDRAM
 *   snapshot
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x1046b92e) overlaps instruction at (ram,0x1046b92c)
    */

void screen_mgr_render(int param_1)

{
  bool bVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint8_t uVar10;
  int iVar9;
  int iVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  int iVar15;
  int iVar16;
  uintptr_t sp;
  int *piVar17;
  /* stock frame offsets 0x74..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_74[1];
    uint8_t pad_0_[80];
    byte abStack_20[9];
    byte abStack_17[9];
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte auStack_a[2];
  } frame_;
  piVar17 = (int *)frame_.auStack_74;
  piVar14 = (int *)(param_1 + 0xbc);
  iVar16 = 9;
  do {
    iVar16 = iVar16 + -1;
    *(uint8_t *)(iVar16 + param_1 + 0xd0) = *(uint8_t *)(iVar16 + param_1 + 0xc0);
  } while (iVar16 != 0);
  copy_nine_bytes_to_buffer(*(int *)(param_1 + 0xb8),piVar14);
  iVar16 = 0x17;
  do {
    iVar16 = iVar16 + -1;
    *(uint8_t *)(iVar16 + param_1 + 0xfc) = *(uint8_t *)(iVar16 + param_1 + 0xe0);
  } while (iVar16 != 0);
  copy_status_block_bytes(*(int *)(param_1 + 0xb8),(char *)(param_1 + 0xdc));
  iVar16 = 0x45;
  do {
    iVar16 = iVar16 + -1;
    *(uint8_t *)(iVar16 + param_1 + 0x164) = *(uint8_t *)(iVar16 + param_1 + 0x118);
  } while (iVar16 != 0);
  copy_0x45_byte_block(*(int *)(param_1 + 0xb8),(char *)(param_1 + 0x114));
  (((vtbl_entry*)(*piVar14))[4].fn)((int)((vtbl_entry*)(*piVar14))[4].adj + (int)piVar14,frame_.abStack_20);
  (((vtbl_entry*)(*(int *)(param_1 + 0xcc)))[4].fn)
            ((int)piVar14 + ((vtbl_entry*)(*(int *)(param_1 + 0xcc)))[4].adj + 0x10,frame_.abStack_17);
  iVar2 = 0;
  iVar16 = 9;
  do {
    if ((((iVar2 == iRam105a69b4) || (iVar2 == iRam105a69bc)) || (iVar2 == iRam105a68a4)) ||
       (iVar2 == iRam105a68ac)) {
      *(uint8_t *)(iVar2 + param_1 + 0x1c) = frame_.abStack_20[iVar2];
      *(uint8_t *)(iVar2 + param_1 + 0x2b) = 0;
      *(uint8_t *)(iVar2 + param_1 + 0x3a) = 0;
      *(uint8_t *)(param_1 + 0x49 + iVar2) = frame_.abStack_20[iVar2] ^ frame_.abStack_17[iVar2];
    }
    else {
      *(uint8_t *)(param_1 + 0x1c + iVar2) = frame_.abStack_20[iVar2];
      *(byte *)(param_1 + 0x2b + iVar2) = (frame_.abStack_20[iVar2] ^ 0xff) & frame_.abStack_17[iVar2];
      *(byte *)(param_1 + 0x3a + iVar2) = (frame_.abStack_17[iVar2] ^ 0xff) & frame_.abStack_20[iVar2];
      *(uint8_t *)(param_1 + 0x49 + iVar2) = frame_.abStack_20[iVar2] ^ frame_.abStack_17[iVar2];
    }
    iVar2 = iVar2 + 1;
    iVar11 = iVar16 + -1;
    bVar1 = 0 < iVar16;
    iVar16 = iVar11;
  } while (bVar1 && iVar11 != 0);
  uVar8 = resolve_status_segment_mask(param_1,*(uint8_t *)(param_1 + 0x1c + iRam105a6934));
  piVar14 = (int *)status_item_location(0x2b);
  iVar2 = *piVar14;
  iVar16 = gpio_input_item_2b(param_1);
  if (iVar16 == 0) {
    bVar3 = 0xff;
  }
  else {
    iVar16 = status_item_location(0x2b);
    bVar3 = *(byte *)(iVar16 + 4) ^ 0xff;
  }
  iVar16 = gpio_input_item_2c(param_1);
  if (iVar16 != 0) {
    iVar16 = status_item_location(0x2c);
    bVar3 = (*(byte *)(iVar16 + 4) ^ 0xff) & bVar3;
  }
  iVar16 = gpio_input_item_2d(param_1);
  if (iVar16 != 0) {
    iVar16 = status_item_location(0x2d);
    bVar3 = (*(byte *)(iVar16 + 4) ^ 0xff) & bVar3;
  }
  iVar16 = param_1 + 0x2b;
  iVar15 = param_1 + 0x1c;
  *(byte *)(iVar16 + iVar2) = (bVar3 ^ 0xff) & *(byte *)(iVar2 + iVar15);
  iVar12 = param_1 + 0x3a;
  *(byte *)(iVar2 + iVar12) = (*(byte *)(iVar2 + iVar15) ^ 0xff) & bVar3;
  iVar11 = param_1 + 0x49;
  *(byte *)(iVar2 + iVar11) = *(byte *)(iVar2 + iVar15) ^ bVar3;
  *(byte *)(iVar15 + iVar2) = bVar3;
  piVar14 = (int *)status_item_location(0x2e);
  iVar13 = *piVar14;
  piVar14 = (int *)status_item_location(0x2f);
  iVar2 = *piVar14;
  if (*(byte *)(iVar15 + iVar13) == uVar8) {
    *(uint8_t *)(iVar11 + iVar13) = 0;
    *(uint8_t *)(iVar11 + iVar2) = 0;
  }
  else {
    *(uint8_t *)(iVar11 + iVar13) = uRam105a6938;
    *(uint8_t *)(iVar11 + iVar2) = 0xff;
  }
  *(char *)(iVar13 + iVar15) = (char)uVar8;
  *(uint8_t *)(iVar13 + iVar16) = 0;
  *(uint8_t *)(iVar13 + iVar12) = 0;
  uVar10 = map_segment_index_to_code(param_1,uVar8);
  *(uint8_t *)(iVar2 + iVar15) = uVar10;
  *(uint8_t *)(iVar2 + iVar16) = 0;
  *(uint8_t *)(iVar2 + iVar12) = 0;
  iVar2 = *(int *)(param_1 + 0xdc);
  frame_.bStack_e = (((vtbl_entry*)(iVar2))[2].fn)((int)((vtbl_entry*)(iVar2))[2].adj + param_1 + 0xdc,0);
  piVar14 = (int *)(param_1 + 0x114);
  frame_.bStack_c = (((vtbl_entry*)(*piVar14))[2].fn)((int)((vtbl_entry*)(*piVar14))[2].adj + (int)piVar14,1);
  frame_.auStack_a[0] = (((vtbl_entry*)(*piVar14))[2].fn)((int)((vtbl_entry*)(*piVar14))[2].adj + (int)piVar14,5);
  iVar2 = *(int *)(param_1 + 0xf8);
  frame_.bStack_d = (((vtbl_entry*)(iVar2))[2].fn)(param_1 + 0xf8 + (int)((vtbl_entry*)(iVar2))[2].adj,0);
  piVar14 = (int *)(param_1 + 0x160);
  frame_.bStack_b = (((vtbl_entry*)(*piVar14))[2].fn)((int)((vtbl_entry*)(*piVar14))[2].adj + (int)piVar14,1);
  frame_.auStack_a[1] = (((vtbl_entry*)(*piVar14))[2].fn)((int)piVar14 + (int)((vtbl_entry*)(*piVar14))[2].adj,5);
  piVar14 = (int *)status_item_location(0x30);
  iVar2 = *piVar14;
  *(byte *)(iVar2 + iVar15) = frame_.bStack_e;
  *(uint8_t *)(iVar2 + iVar16) = 0;
  *(uint8_t *)(iVar2 + iVar12) = 0;
  *(byte *)(iVar2 + iVar11) = frame_.bStack_e ^ frame_.bStack_d;
  piVar14 = (int *)status_item_location(0x31);
  iVar2 = *piVar14;
  *(byte *)(iVar2 + iVar15) = frame_.bStack_c;
  *(uint8_t *)(iVar2 + iVar16) = 0;
  *(uint8_t *)(iVar2 + iVar12) = 0;
  *(byte *)(iVar2 + iVar11) = frame_.bStack_c ^ frame_.bStack_b;
  piVar14 = (int *)status_item_location(0x32);
  iVar13 = *piVar14;
  iVar2 = status_item_location(0x32);
  bVar3 = *(byte *)(iVar2 + 4);
  *(byte *)(iVar13 + iVar15) = frame_.auStack_a[0];
  *(byte *)(iVar13 + iVar16) = (frame_.auStack_a[0] ^ bVar3) &frame_.auStack_a[1];
  *(byte *)(iVar13 + iVar12) = (bVar3 ^ frame_.auStack_a[1]) &frame_.auStack_a[0];
  *(byte *)(iVar13 + iVar11) = frame_.auStack_a[0] ^ frame_.auStack_a[1];
  if (*(char *)(param_1 + 0x74) != '\0') {
    iVar2 = 0;
    iVar13 = 2;
    do {
      iVar9 = param_1 + 0x2b;
      *(uint8_t *)(iVar2 + iVar9) = 0;
      iVar6 = param_1 + 0x3a;
      *(uint8_t *)(iVar2 + iVar6) = 0;
      iVar7 = param_1 + 0x49;
      *(uint8_t *)(iVar2 + iVar7) = 0;
      iVar4 = iVar2 + 1;
      *(uint8_t *)(iVar4 + iVar9) = 0;
      *(uint8_t *)(iVar4 + iVar6) = 0;
      *(uint8_t *)(iVar4 + iVar7) = 0;
      iVar4 = iVar2 + 2;
      *(uint8_t *)(iVar4 + iVar9) = 0;
      *(uint8_t *)(iVar4 + iVar6) = 0;
      *(uint8_t *)(iVar4 + iVar7) = 0;
      iVar4 = iVar2 + 3;
      *(uint8_t *)(iVar4 + iVar9) = 0;
      *(uint8_t *)(iVar4 + iVar6) = 0;
      *(uint8_t *)(iVar4 + iVar7) = 0;
      iVar4 = iVar2 + 4;
      *(uint8_t *)(iVar4 + iVar9) = 0;
      *(uint8_t *)(iVar4 + iVar6) = 0;
      *(uint8_t *)(iVar4 + iVar7) = 0;
      iVar13 = iVar13 + -1;
      iVar2 = iVar2 + 5;
    } while (-1 < iVar13);
    *(uint8_t *)(param_1 + 0x74) = 0;
  }
  *piVar17 = iVar11;
  call_render_callback_with_lock(param_1,iVar15,iVar16,iVar12,*piVar17);
  return;
}
