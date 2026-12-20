/* @k10d build_and_write_param_struct @ 0x104e36da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Constructs a data structure from param_1 fields and writes it to param_2 via helper
 *   functions.
 * summary:
 *   The function checks if param_2 is null, then allocates a temporary object and calls a
 *   virtual method on param_1 (slot at offset 0x5c) to populate a buffer. It processes this
 *   buffer with sdfs_locked_stat, performs a byte-reversal or copy operation
 *   on the result, and writes the data to param_2 using copy_eight_bytes_1045c584 and
 *   free_heap_if_flag_set_1045c56c. It then calls another virtual method (slot at offset
 *   0x24) to populate a second buffer, and if successful, writes six additional fields to
 *   param_2 using a series of FUN_1045c5xx helpers. Finally, it cleans up the temporary
 *   object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"

/* WARNING: Type propagation algorithm not settling */

uint32_t build_and_write_param_struct(int param_1,uint16_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  /* stock frame offsets 0x42c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_42c[256];
    uint8_t pad_0_[787];
    uint8_t auStack_19[17];
  } frame_;
  struct {   /* stock frame layout: SP-0x32c .. SP-0x18 (0x314 bytes; init_0x2f4_byte_object fills +0x20..+0x314) */
    cls_105ab468 cStack_32c;  /* +0x00 */
    uint8_t auStack_30c[682];  /* +0x20 */
    uint16_t uStack_62;  /* +0x2ca */
    uint8_t _pad_2cc[1];  /* +0x2cc */
    byte bStack_5f;  /* +0x2cd */
    uint8_t _pad_2ce[1];  /* +0x2ce */
    uint8_t uStack_5d;  /* +0x2cf */
    uint8_t _pad_2d0[1];  /* +0x2d0 */
    byte bStack_5b;  /* +0x2d1 */
    uint8_t _pad_2d2[1];  /* +0x2d2 */
    byte bStack_59;  /* +0x2d3 */
    uint8_t _pad_2d4[1];  /* +0x2d4 */
    byte bStack_57;  /* +0x2d5 */
    uint8_t tail_[62];  /* +0x2d6..+0x313 */
  } _cfg_32c;
  if (param_2 == (uint16_t *)0x0) {
    uVar1 = 0;
  }
  else {
    sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_32c.cStack_32c));
    fill_byte_array(frame_.auStack_42c,0,0x100);
    (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].adj + param_1,frame_.auStack_42c);
    iVar2 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(*(void **)(param_1 + 8)), frame_.auStack_42c, &_cfg_32c.cStack_32c);
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      iVar2 = 8;
      do {
        iVar3 = iVar2 + -1;
        frame_.auStack_19[iVar2 + 8] = ((uint8_t *)&_cfg_32c.cStack_32c)[0x13 + iVar2];
        iVar2 = iVar3;
      } while (iVar3 != 0);
      iVar2 = 8;
      do {
        iVar3 = iVar2 + -1;
        frame_.auStack_19[iVar2] = frame_.auStack_19[iVar2 + 8];
        iVar2 = iVar3;
      } while (iVar3 != 0);
      copy_eight_bytes_1045c584(param_2,(uint16_t *)((int)frame_.auStack_19 + 1U));
      free_heap_if_flag_set_1045c56c((char *)((int)frame_.auStack_19 + 1U),2);
      uVar1 = 1;
    }
    init_0x2f4_byte_object(_cfg_32c.auStack_30c);
    iVar2 = (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[4].fn)
                      (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[4].adj + param_1,_cfg_32c.auStack_30c);
    if (iVar2 != 0) {
      store_second_word(param_2,_cfg_32c.uStack_62);
      set_clamped_byte_field(param_2,(uint)_cfg_32c.bStack_5f);
      clamp_and_store_byte_at_offset3(param_2,_cfg_32c.uStack_5d,0);
      store_capped_byte_at_offset(param_2,(uint)_cfg_32c.bStack_5b);
      store_clamped_byte_at_offset_6(param_2,(uint)_cfg_32c.bStack_59);
      store_clamped_byte_at_offset_7(param_2,(uint)_cfg_32c.bStack_57);
    }
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_32c.cStack_32c), 2);
  }
  return uVar1;
}
