/*
 * StateBufOpsA (57 state/buffer object helpers from 252_, VA 0x104e32f6..0x104e44ae)
 * Consolidated from 252_factory_diagnostic_screen (57 functions).
 * VA range: 0x104e32f6..0x104e44ae.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_buf_ops_a.h"
#include "settings_pair_mgr.h"
#include "calendar_date.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "settings_handle_mgr.h"
#include "event_queue_mgr_285.h"
#include "sr_calibration.h"
#include "dcf_file_info_base.h"
#include "exif_photo_info.h"
#include "dcf_ext_registry.h"
#include "rtos_heap_pool.h"
#include "sys_buf_state_ops_b.h"
#include "event_node_ops_a.h"

/* @k10d cls_105bfd6c_new @ 0x104e32f6
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105bfd6c; returns param_1)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bfd6c (vtable 0x105bfd6c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105bfd6c; returns param_1
 * @end */

cls_105bde1c * cls_105bfd6c_new(cls_105bfd6c *param_1)

{
  if ((param_1 != (cls_105bfd6c *)0x0) ||
     (param_1 = (cls_105bfd6c *)heap_alloc((void *)0x24), param_1 != (cls_105bfd6c *)0x0)) {
    cls_105bde1c_new((cls_105bde1c *)param_1);
    ((cls_105bde1c *)param_1)->field_0x8 = (uintptr_t)((void *)0x105bfd6c/*ROM*/);
  }
  return (cls_105bde1c *)param_1;
}

/* @k10d cls_105bfd6c_delete @ 0x104e332c
 * name: verified (structural evidence: stores vtable 0x105bfd6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bfd6c (vtable 0x105bfd6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bfd6c to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105bfd6c_delete(cls_105bfd6c *param_1,uint param_2)

{
  if (param_1 != (cls_105bfd6c *)0x0) {
    param_1->field_0x8 = (uintptr_t)((void *)0x105bfd6c/*ROM*/);
    cls_105bde1c_delete((cls_105bde1c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_104e3364 @ 0x104e3364
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after cls_105bfd6c_delete 0x104e332c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e3364(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  *(uint32_t *)(param_1 + 0x20) = 1;
  *(uint16_t *)(param_1 + 0xc) = 0x4002;
  return;
}

/* @k10d cls_105c0074_new @ 0x104e337a
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105c0074; returns param_1)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c0074 (vtable 0x105c0074, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105c0074; returns param_1
 * @end */

__attribute__((noinline, noipa)) void cls_105c0074_new(cls_105c0074 *param_1)

{
  if ((param_1 != (cls_105c0074 *)0x0) ||
     (param_1 = (cls_105c0074 *)heap_alloc((void *)0x1c), param_1 != (cls_105c0074 *)0x0)) {
    param_1->field_0x18 = 0x105c0074/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x16 = 1;
    param_1->field_0x17 = 0;
  }
  return;
}

/* @k10d reset_vtable_and_free_if_flagged_104e33c2 @ 0x104e33c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to 0x105c0074 and frees the heap block if the low
 *   bit of param_2 is set.
 * summary:
 *   This function is virtual method slot 1 of class cls_105c0074, acting as a destructor or
 *   cleanup routine. It writes the vtable address 0x105c0074 to offset 0x18 of the object,
 *   which is outside the stated 0x1c byte object size, suggesting it may be modifying a
 *   base class or adjacent structure. If the least significant bit of param_2 is set, it
 *   calls heap_free to release the object memory.
 * @end */

__attribute__((noinline, noipa)) void reset_vtable_and_free_if_flagged_104e33c2(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(uint32_t *)((int)param_1 + 0x18) = 0x105c0074/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_104e33e4 @ 0x104e33e4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after reset_vtable_and_free_if_flagged_104e33c2 0x104e33c2)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e33e4(void)

{
  return 0;
}

/* @k10d return_0_stub_104e33e8 @ 0x104e33e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after reset_vtable_and_free_if_flagged_104e33c2 0x104e33c2)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e33e8(void)

{
  return 0;
}

/* @k10d parse_and_store_exposure_params @ 0x104e33ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104e345c) overlaps instruction at (ram,0x104e345a)
    */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t parse_and_store_exposure_params(cls_105c1150 *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint16_t uVar3;
  byte bVar4;
  uint32_t uVar5;
  int iVar6;
  uint8_t *puVar7;
  /* stock frame offsets 0x16c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_16c[16];
    uint8_t pad_0_[28];
    uint8_t auStack_140[255];
    char acStack_41[20];
    uint8_t auStack_2d[13];
    uint16_t auStack_20[3];
    uint8_t pad_1_[1];
    uint8_t auStack_19[17];
  } frame_;
  puVar7 = frame_.auStack_16c;
  fill_byte_array(frame_.auStack_140,0,0x100);
  (((vtbl_entry*)(param_1->field_0x18))[11].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x18))[11].adj,frame_.auStack_140);
  uVar1 = (int)frame_.acStack_41 + 1;
  sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)uVar1));
  iVar2 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)((char*)(param_1) ->field_0x8), frame_.auStack_140, (void *)uVar1);
  if (iVar2 == 0) {
    uVar5 = 0;
  }
  else {
    puVar7[3] = 0;
    puVar7[7] = 0;
    puVar7[0xb] = 0;
    puVar7[0xf] = 0;
    calendar_date_new(frame_.auStack_20,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar7[3],puVar7[7],puVar7[0xb],puVar7[0xf]);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -1;
      frame_.auStack_19[iVar2 + 8] = *(uint8_t *)((int)frame_.auStack_20 + iVar2 + -0xd);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -1;
      frame_.auStack_19[iVar2] = frame_.auStack_19[iVar2 + 8];
      iVar2 = iVar6;
    } while (iVar6 != 0);
    calendar_date_copy(frame_.auStack_20,(uint16_t *)((int)frame_.auStack_19 + 1U));
    calendar_date_delete((char *)((int)frame_.auStack_19 + 1U),2);
    uVar3 = read_first_word_1045c66c(frame_.auStack_20);
    *(uint16_t *)(param_2 + 0x2aa) = uVar3;
    bVar4 = read_byte_at_offset_two(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2ac) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_three(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2ae) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_5(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2b0) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_six(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2b2) = (ushort)bVar4;
    bVar4 = read_byte_at_offset_seven(frame_.auStack_20);
    *(ushort *)(param_2 + 0x2b4) = (ushort)bVar4;
    iVar2 = *(int *)(param_1->field_0x10 + 0x18);
    iVar2 = (((vtbl_entry*)(iVar2))[10].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar2))[10].adj);
    if (iVar2 == 100) {
      *(uint32_t *)(param_2 + 0x2e0) = 0;
    }
    else {
      *(int *)(param_2 + 0x2e0) = iVar2;
    }
    iVar2 = count_string_bytes((char *)((int)frame_.acStack_41 + 1U));
    iVar2 = iVar2 + 1;
    iVar6 = *(int *)(param_2 + 0x224);
    while (iVar2 != 0) {
      iVar2 = iVar2 + -1;
      *(char *)(iVar2 + iVar6) = *(char *)((int)frame_.acStack_41 + 1U + iVar2);
    }
    uVar5 = (((vtbl_entry*)(param_1->field_0x18))[12].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x18))[12].adj,
                       frame_.auStack_140,uVar1,param_2);
    calendar_date_delete(frame_.auStack_20,2);
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)uVar1), 2);
  return uVar5;
}

/* @k10d get_next_index_from_object @ 0x104e35ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

int get_next_index_from_object(cls_105c1150 *param_1)

{
  int iVar1;
  
  iVar1 = param_1->field_0x10;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[11].fn)
                      (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[11].adj + iVar1);
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

/* @k10d copy_bytes_from_buffer_104e35e2 @ 0x104e35e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void copy_bytes_from_buffer_104e35e2(cls_105c1150 *param_1,int param_2)

{
  int iVar1;
  int iStack_c;
  
  iStack_c = 0;
  iVar1 = copy_and_clamp_byte_value((int *)param_1->field_0x4,&iStack_c);
  while (iVar1 != 0) {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + iStack_c);
  }
  return;
}

/* @k10d FUN_104e3618 @ 0x104e3618
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after copy_bytes_from_buffer_104e35e2 0x104e35e2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e3618(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d call_subroutine_on_field @ 0x104e361e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Calls a single subroutine with the value at offset 4 of the input pointer and returns
 *   1.
 * summary:
 *   The function dereferences param_1 + 4 and passes that 32-bit value as the sole argument
 *   to append_char_to_buffer. It then unconditionally returns the constant 1 in r4. No
 *   other memory is read or written, and no camera-specific MMIO or subsystem behavior is
 *   visible in this function itself.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_subroutine_on_field(cls_105c1150 *param_1, uint32_t param_2)
{
  append_char_to_buffer((int *)(param_1->field_0x4),(char *)(uint32_t)param_2);
  return 1;
}

/* @k10d FUN_104e3632 @ 0x104e3632
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after call_subroutine_on_field 0x104e361e)
 * purpose:
 *   Reached from the candidate only through 4 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e3632(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x16) != '\0') && (*(char *)(param_1 + 0x17) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_104e364c @ 0x104e364c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after call_subroutine_on_field 0x104e361e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e364c(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d build_buffer_with_virtual_prefix @ 0x104e3650
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

int build_buffer_with_virtual_prefix(cls_105c0074 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iStack_c;
  
  iStack_c = 0;
  iVar1 = param_1->field_0x10;
  if (iVar1 == 0) {
    iVar2 = copy_and_clamp_byte_value((void*)(param_1->field_0x4),&iStack_c);
    iVar1 = iVar2;
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + iStack_c);
    }
  }
  else {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[11].fn)
                      (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[11].adj + iVar1,param_2);
    iVar3 = copy_and_clamp_byte_value((void*)(param_1->field_0x4),&iStack_c);
    *(uint8_t *)(param_2 + iVar2) = 0x5c;
    iVar1 = iVar3;
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_2 + iVar2 + 1) = *(uint8_t *)(iVar1 + iStack_c);
    }
    iVar2 = iVar3 + 1 + iVar2;
  }
  return iVar2;
}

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

/* WARNING: Type propagation algorithm not settling */

__attribute__((noinline, noipa)) uint32_t build_and_write_param_struct(int param_1,uint16_t *param_2)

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
      calendar_date_copy(param_2,(uint16_t *)((int)frame_.auStack_19 + 1U));
      calendar_date_delete((char *)((int)frame_.auStack_19 + 1U),2);
      uVar1 = 1;
    }
    init_0x2f4_byte_object(_cfg_32c.auStack_30c);
    iVar2 = (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[4].fn)
                      (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[4].adj + param_1,_cfg_32c.auStack_30c);
    if (iVar2 != 0) {
      calendar_date_set_year(param_2,_cfg_32c.uStack_62);
      calendar_date_set_month(param_2,(uint)_cfg_32c.bStack_5f);
      calendar_date_set_day(param_2,_cfg_32c.uStack_5d,0);
      calendar_date_set_hour(param_2,(uint)_cfg_32c.bStack_5b);
      calendar_date_set_minute(param_2,(uint)_cfg_32c.bStack_59);
      calendar_date_set_second(param_2,(uint)_cfg_32c.bStack_57);
    }
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_32c.cStack_32c), 2);
  }
  return uVar1;
}

/* @k10d FUN_104e384c @ 0x104e384c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after build_and_write_param_struct 0x104e36da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_104e384c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return 1;
}

/* @k10d return_0_stub_104e3854 @ 0x104e3854
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after FUN_104e384c 0x104e384c)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e3854(void)

{
  return 0;
}

/* @k10d FUN_104e3858 @ 0x104e3858
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after build_and_write_param_struct 0x104e36da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_104e3858(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x16) != '\0') && (*(char *)(param_1 + 0x17) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d return_0_stub_104e3872 @ 0x104e3872
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after FUN_104e3858 0x104e3858)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e3872(void)

{
  return 0;
}

/* @k10d toggle_object_flag_bit @ 0x104e3876
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Reads a flag byte from an object, optionally clears or sets bit 0 based on param_2, and
 *   writes it back.
 * summary:
 *   The function initializes a 256-byte buffer, invokes a virtual method on the object at
 *   param_1 (slot 11) to populate the buffer, then calls sdfs_locked_get_attr to read a
 *   status byte into local_9. If the read succeeds, it modifies bit 0 of local_9 based on
 *   param_2 (clear if 0, set if 1) and writes the result back via
 *   sdfs_locked_set_attr. The specific subsystem is not identifiable from
 *   the provided callees.
 * @end */

__attribute__((noinline, noipa)) int toggle_object_flag_bit(int param_1,int param_2)

{
  int iVar1;
  uint8_t auStack_10c [259];
  byte local_9;
  
  fill_byte_array(auStack_10c,0,0x100);
  (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].adj + param_1,auStack_10c);
  local_9 = 0;
  iVar1 = sdfs_locked_get_attr((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 8)), auStack_10c, &local_9);
  if (iVar1 != 0) {
    if (param_2 == 0) {
      local_9 = local_9 & 0xfe;
    }
    else if (param_2 == 1) {
      local_9 = local_9 | 1;
    }
    sdfs_locked_set_attr((SdFsLocked *)(uintptr_t)(*(int *)(param_1 + 8)), auStack_10c, (uint)local_9);
  }
  return iVar1;
}

/* @k10d empty_stub_104e3902 @ 0x104e3902
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after toggle_object_flag_bit 0x104e3876)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e3902(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_104e3904 @ 0x104e3904
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after toggle_object_flag_bit 0x104e3876)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e3904(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d FUN_104e390a @ 0x104e390a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after toggle_object_flag_bit 0x104e3876)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e390a(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d construct_cls_105c03c8_object @ 0x104e390e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105c03c8 object by allocating memory if needed and initializing base
 *   class and fields.
 * summary:
 *   If param_1 is NULL, it calls allocate_system_heap_block(0x2c) to allocate 44 bytes. It
 *   then calls cls_105c0074_new to initialize the base class. It sets the vtable pointer at
 *   offset 0x18 to 0x105c03c8 and initializes fields at offsets 0x1c through 0x28 to
 *   0xffffffff, 0, 0, and 0 respectively. Returns the object pointer.
 * @end */

int construct_cls_105c03c8_object(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)allocate_system_heap_block((void *)0x2c), (cls_105c0074 *)param_1 != (cls_105c0074 *)0x0)) {
    cls_105c0074_new((cls_105c0074 *)param_1);
    ((cls_105c0074 *)param_1)->field_0x18 = 0x105c03c8/*ROM*/;
    *(uint32_t *)((int)param_1 + 0x1c) = 0xffffffff;
    *(uint32_t *)((int)param_1 + 0x20) = 0;
    *(uint32_t *)((int)param_1 + 0x24) = 0;
    *(uint32_t *)((int)param_1 + 0x28) = 0;
  }
  return (int)(cls_105c0074 *)param_1;
}

/* @k10d init_object_with_vtable_and_flags @ 0x104e3954
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting its vtable pointer and conditionally calling setup
 *   routines.
 * summary:
 *   The function checks if param_1 is non-null. It writes the vtable address 0x105c03c8 to
 *   offset 0x18 of the object. If the integer at offset 4 is non-zero, it calls
 *   release_heap_block_104e6378. It then calls reset_vtable_and_free_if_flagged_104e33c2
 *   with the object and 0. If the least significant bit of param_2 is set, it calls
 *   release_heap_block_104e400a with the object.
 * @end */

__attribute__((noinline, noipa)) void init_object_with_vtable_and_flags(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)((int)param_1 + 0x18) = 0x105c03c8/*ROM*/;
    if (*(int *)((int)param_1 + 4) != 0) {
      release_heap_block_104e6378(*(void **)((int)param_1 + 4));
    }
    reset_vtable_and_free_if_flagged_104e33c2(param_1,0);
    if ((param_2 & 1) != 0) {
      release_heap_block_104e400a(param_1);
    }
  }
  return;
}

/* @k10d FUN_104e3996 @ 0x104e3996
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after init_object_with_vtable_and_flags 0x104e3954)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e3996(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  *(uint32_t *)(param_1 + 0x28) = param_3;
  *(uint32_t *)(param_1 + 0x20) = param_4;
  *(uint32_t *)(param_1 + 0x24) = param_5;
  return;
}

/* @k10d write_object_id_and_string @ 0x104e39ae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Writes a 0x5c marker byte to a buffer, then appends a string via a virtual call on a
 *   related object.
 * summary:
 *   The function dereferences a pointer chain from param_1 to obtain an object pointer and
 *   calls a virtual method (slot at offset 0x5c) to retrieve an offset value. It writes the
 *   constant 0x5c to the destination buffer at that offset. It then calls a virtual method
 *   (slot at offset 0x34) on a second object (from param_1+0x18) to write data to the
 *   buffer immediately following the marker. The return value is the sum of the initial
 *   offset, the length returned by the second call, and 1.
 * @end */

int write_object_id_and_string(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 0x18);
  iVar2 = (((vtbl_entry*)(iVar2))[11].fn)(*(int *)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[11].adj,param_2);
  *(uint8_t *)(param_2 + iVar2) = 0x5c;
  iVar1 = (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[6].fn)
                    (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[6].adj + param_1,param_2 + iVar2 + 1);
  return iVar2 + iVar1 + 1;
}

/* @k10d check_virtual_slot_two_match @ 0x104e39fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t check_virtual_slot_two_match(int param_1,uint32_t param_2,uint param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 0x18);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    (*(int *)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,param_2,0);
  uVar1 = 0;
  if ((iVar2 != 0) && (uVar1 = 1, *(ushort *)(param_1 + 0x14) != param_3)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d FUN_104e3a34 @ 0x104e3a34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after check_virtual_slot_two_match 0x104e39fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e3a34(uint32_t *param_1)

{
  uint32_t uVar1;
  
  if (param_1[7] == 0) {
    uVar1 = *param_1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d process_sensor_readout_request_104e3a44 @ 0x104e3a44
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Handles a sensor readout command by invoking a virtual method and populating a result
 *   structure with status and data pointers.
 * summary:
 *   The function first copies a flag and a 32-bit value from the input parameter (param_3)
 *   to the output structure (param_4). It then checks a state pointer (param_1) against a
 *   global RAM address. If the state is not the specific global, it calls
 *   call_helper_with_offset_104e3d26 and select_mode_flag_by_param to prepare a context. It
 *   invokes a virtual method (slot 5) on an object pointed to by param_1[2] with the input
 *   data. If successful, it allocates temporary objects, calls
 *   get_or_init_sram_object_1052b524 and initialize_twai_semaphore, and then extracts
 *   multiple fields (pointers and shorts) from the result object using
 *   exif_image_rec_get_subimage and exif_image_rec_get_subimage_size to fill the output
 *   structure at offsets 0x2c8 through 0x2dc. It also conditionally copies six 16-bit
 *   values from a buffer using read_first_word_1045c66c and related functions. Finally, it
 *   cleans up the temporary objects and calls another virtual method (slot 6) on the
 *   original object.
 * @end */

/* WARNING: Instruction at (ram,0x104e3ad4) overlaps instruction at (ram,0x104e3ad2)
    */

__attribute__((noinline, noipa)) uint32_t process_sensor_readout_request_104e3a44(int *param_1,uint32_t param_2,int param_3,int param_4)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint16_t uVar4;
  byte bVar5;
  uint8_t *puVar6;
  struct {   /* stock frame layout: SP-0x2e4 .. SP-0x8 (0x2dc bytes) */
    cls_105b572c cStack_2e4;  /* +0x00 */
    cls_105aae34 cStack_12c;  /* +0x1b8 */
    uint32_t uStack_c;  /* +0x2d8 */
  } _cfg_2e4;
  
  *(ushort *)(param_4 + 0x2be) = (ushort)((*(byte *)(param_3 + 0xd) & 1) != 0);
  *(uint32_t *)(param_4 + 0x2c0) = *(uint32_t *)(param_3 + 0x10);
  *(uint16_t *)(param_4 + 0x2e4) = 0;
  if (*param_1 == iRam80010b74) {
    *(uint16_t *)(param_4 + 700) = 0x3006;
  }
  else {
    iVar1 = call_helper_with_offset_104e3d26(param_1,param_3);
    param_1[7] = iVar1;
    uVar2 = select_mode_flag_by_param(param_1,iVar1);
    if (iVar1 == 0) {
      *(short *)(param_4 + 700) = (short)uVar2;
      _cfg_2e4.uStack_c = 0;
      iVar1 = *(int *)param_1[2];
      iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                        (param_1[2] + (int)((vtbl_entry*)(iVar1))[5].adj,param_2,1,&_cfg_2e4.uStack_c);
      if (iVar1 == 0) {
        uVar2 = 0;
      }
      else {
        exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&_cfg_2e4.cStack_2e4));
        _cfg_2e4.cStack_2e4.field_0x4 = 0xffffffff;
        _cfg_2e4.cStack_2e4.field_0xc = param_1[8];
        _cfg_2e4.cStack_2e4.field_0x10 = param_1[9];
        dcf_file_info_base_new((DcfFileInfoBase *)&_cfg_2e4.cStack_12c);
        _cfg_2e4.cStack_12c.field_0x4 = 0;
        _cfg_2e4.cStack_12c.field_0x0 = _cfg_2e4.uStack_c;
        if (param_1[2] == 0) {
          _cfg_2e4.cStack_12c.field_0x10 = 0;
        }
        else {
          _cfg_2e4.cStack_12c.field_0x10 = param_1[2] + 4;
        }
        _cfg_2e4.cStack_12c.field_0x14 = *(uint32_t *)(param_3 + 0x10);
        _cfg_2e4.cStack_2e4.field_0x0 = (uint32_t)(&_cfg_2e4.cStack_12c);
        uVar2 = get_or_init_sram_object_1052b524();
        iVar1 = *(int *)param_1[10];
        (((vtbl_entry*)(iVar1))[7].fn)(param_1[10] + (int)((vtbl_entry*)(iVar1))[7].adj,uVar2,&_cfg_2e4.cStack_2e4);
        iVar1 = initialize_twai_semaphore(uVar2);
        if (iVar1 == 0) {
          uVar2 = exif_image_rec_get_subimage_size((ExifImageRecord *)&_cfg_2e4.cStack_2e4,0);
          *(uint32_t *)(param_4 + 0x2c8) = uVar2;
          uVar2 = select_mode_flag_by_param(param_1,0);
          *(short *)(param_4 + 0x2c4) = (short)uVar2;
          puVar3 = (uint32_t *)exif_image_rec_get_subimage((ExifImageRecord *)&_cfg_2e4.cStack_2e4,0);
          *(uint32_t *)(param_4 + 0x2cc) = *puVar3;
          iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)&_cfg_2e4.cStack_2e4,0);
          *(uint32_t *)(param_4 + 0x2d0) = *(uint32_t *)(iVar1 + 4);
          puVar3 = (uint32_t *)exif_image_rec_get_subimage((ExifImageRecord *)&_cfg_2e4.cStack_2e4,2);
          *(uint32_t *)(param_4 + 0x2d4) = *puVar3;
          iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)&_cfg_2e4.cStack_2e4,2);
          *(uint32_t *)(param_4 + 0x2d8) = *(uint32_t *)(iVar1 + 4);
          iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)&_cfg_2e4.cStack_2e4,2);
          *(uint *)(param_4 + 0x2dc) = (uint)*(ushort *)(iVar1 + 0x24);
          if ((*(uint32_t *)((char *)&_cfg_2e4.cStack_2e4 + 0x1a4) != 0) &&
             (puVar6 = (uint8_t *)&_cfg_2e4.cStack_2e4.field_0x1a8, puVar6 != (uint8_t *)0x0)) {
            uVar4 = read_first_word_1045c66c((void*)(puVar6));
            *(uint16_t *)(param_4 + 0x2aa) = uVar4;
            bVar5 = read_byte_at_offset_two(puVar6);
            *(ushort *)(param_4 + 0x2ac) = (ushort)bVar5;
            bVar5 = read_byte_at_offset_three(puVar6);
            *(ushort *)(param_4 + 0x2ae) = (ushort)bVar5;
            bVar5 = read_byte_at_offset_5(puVar6);
            *(ushort *)(param_4 + 0x2b0) = (ushort)bVar5;
            bVar5 = read_byte_at_offset_six(puVar6);
            *(ushort *)(param_4 + 0x2b2) = (ushort)bVar5;
            bVar5 = read_byte_at_offset_seven(puVar6);
            *(ushort *)(param_4 + 0x2b4) = (ushort)bVar5;
          }
          uVar2 = 1;
        }
        else {
          uVar2 = 0;
        }
        dcf_file_info_base_delete((DcfFileInfoBase *)&_cfg_2e4.cStack_12c,2);
        exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&_cfg_2e4.cStack_2e4),2);
      }
      if (param_1[2] != 0) {
        iVar1 = *(int *)param_1[2];
        (((vtbl_entry*)(iVar1))[6].fn)(param_1[2] + (int)((vtbl_entry*)(iVar1))[6].adj,_cfg_2e4.uStack_c);
      }
      return uVar2;
    }
    *(short *)(param_4 + 700) = (short)uVar2;
  }
  return 1;
}

/* @k10d return_1_stub_104e3d1a @ 0x104e3d1a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after process_sensor_readout_request_104e3a44 0x104e3a44)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104e3d1a(void)

{
  return 1;
}

/* @k10d call_helper_with_offset_104e3d26 @ 0x104e3d26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper with a pointer from another helper and an offset of param_2
 *   plus 9.
 * summary:
 *   The function retrieves a pointer by calling dcf_ext_registry_get_instance. It then
 *   passes that pointer and the value (param_2 + 9) cast to a pointer to
 *   dcf_ext_registry_find_by_ext. The return value of dcf_ext_registry_find_by_ext is
 *   returned directly. The specific roles of the callees are unknown, so the mechanical
 *   behavior is a simple wrapper around these two calls.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_helper_with_offset_104e3d26(void *param_1,int param_2)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)dcf_ext_registry_get_instance();
  uVar2 = dcf_ext_registry_find_by_ext((DcfExtRegistry *)pvVar1,(char *)(param_2 + 9));
  return uVar2;
}

/* @k10d store_result_at_offset_0x1c @ 0x104e3d46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t store_result_at_offset_0x1c(int param_1,void *param_2)

{
  uint32_t uVar1;
  
  uVar1 = call_helper_with_offset_104e3d26((void *)param_1,(int)param_2);
  *(uint32_t *)(param_1 + 0x1c) = uVar1;
  return 1;
}

/* @k10d dispatch_three_virtual_ops @ 0x104e3d5a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Performs three sequential virtual method calls on an object, passing a zeroed buffer
 *   and intermediate results.
 * summary:
 *   The function initializes a 256-byte stack buffer to zero using fill_byte_array. It then
 *   calls a virtual method at offset 0x5c on an object pointed to by param_1+0x18.
 *   Following this, it executes a loop that performs three distinct virtual calls on the
 *   object at param_1+8 (slots at 0x2c, 0x4c, and 0x3c), passing the buffer and parameters
 *   param_2, param_3, and param_4. The loop terminates early if any call returns a value
 *   other than 1. Finally, it calls a virtual method at offset 0x34 and returns the result
 *   of the last loop iteration.
 * @end */

int dispatch_three_virtual_ops(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x10c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_10c[256];
    uint32_t uStack_c;
  } frame_;
  fill_byte_array(frame_.auStack_10c,0,0x100);
  (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].adj + param_1,frame_.auStack_10c);
  frame_.uStack_c = 0;
  iVar1 = 0;
  iVar2 = 1;
  do {
    if (iVar1 == 0) {
      iVar2 = **(int **)(param_1 + 8);
      iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                        ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[5].adj,frame_.auStack_10c,1,
                         &frame_.uStack_c);
    }
    else if (iVar1 == 1) {
      iVar2 = **(int **)(param_1 + 8);
      iVar2 = (((vtbl_entry*)(iVar2))[9].fn)
                        ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[9].adj,frame_.uStack_c,
                         param_2,0);
    }
    else if (iVar1 == 2) {
      iVar2 = **(int **)(param_1 + 8);
      iVar2 = (((vtbl_entry*)(iVar2))[7].fn)
                        ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[7].adj,frame_.uStack_c,
                         param_3,param_4);
    }
    iVar1 = iVar1 + 1;
  } while ((iVar1 < 3) && (iVar2 == 1));
  iVar1 = **(int **)(param_1 + 8);
  (((vtbl_entry*)(iVar1))[6].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[6].adj,frame_.uStack_c);
  return iVar2;
}

/* @k10d dispatch_virtual_method_chain_104e3e50 @ 0x104e3e50
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of virtual methods on an object, passing a buffer and intermediate
 *   results.
 * summary:
 *   The function initializes a 256-byte stack buffer using fill_byte_array. It then calls a
 *   virtual method (slot 11) on the object pointed to by param_1+0x18. Subsequently, it
 *   performs a chain of virtual calls on the object at param_1+8 (slots 5, 9, 7, and 6),
 *   passing the buffer and results from previous calls. The final return value is the
 *   result of the last virtual call or zero.
 * @end */

uint32_t dispatch_virtual_method_chain_104e3e50(int param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  /* stock frame offsets 0x10c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_10c[256];
    uint32_t uStack_c;
  } frame_;
  fill_byte_array(frame_.auStack_10c,0,0x100);
  (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[11].adj + param_1,frame_.auStack_10c);
  frame_.uStack_c = 0;
  iVar2 = **(int **)(param_1 + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[5].adj,frame_.auStack_10c,1,
                     &frame_.uStack_c);
  uVar1 = 0;
  if (iVar2 != 0) {
    iVar2 = parse_structured_data_block(param_1,frame_.uStack_c);
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      iVar3 = **(int **)(param_1 + 8);
      iVar2 = (((vtbl_entry*)(iVar3))[9].fn)
                        ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar3))[9].adj,frame_.uStack_c,
                         param_2 + iVar2,0);
      uVar1 = 0;
      if (iVar2 != 0) {
        iVar2 = **(int **)(param_1 + 8);
        uVar1 = (((vtbl_entry*)(iVar2))[7].fn)
                          ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[7].adj,frame_.uStack_c,
                           param_3,param_4);
        iVar2 = **(int **)(param_1 + 8);
        (((vtbl_entry*)(iVar2))[6].fn)
                  ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[6].adj,frame_.uStack_c);
      }
    }
  }
  return uVar1;
}

/* @k10d invoke_virtual_and_check_result @ 0x104e3f28
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on param_1, passes the result to sdfs_locked_remove,
 *   and on success calls a virtual method on param_2 and sets a flag.
 * summary:
 *   The function first calls fill_byte_array to initialize a 256-byte stack buffer. It then
 *   invokes a virtual method (slot 11) on the object pointed to by param_1[6], passing the
 *   stack buffer as an argument. The result of this call is passed to
 *   sdfs_locked_remove along with param_1[2]. If sdfs_locked_remove
 *   returns non-zero, the function invokes a virtual method (slot 2) on the object pointed
 *   to by param_2, sets a byte at offset 0x17 of param_1 to 1, and calls
 *   check_node_in_linked_list. The return value is the result of
 *   sdfs_locked_remove.
 * @end */

int invoke_virtual_and_check_result(uint32_t *param_1,int *param_2)

{
  int iVar1;
  uint8_t auStack_108 [256];
  
  fill_byte_array(auStack_108,0,0x100);
  (((vtbl_entry*)(param_1[6]))[11].fn)((int)((vtbl_entry*)(param_1[6]))[11].adj + (int)param_1,auStack_108);
  iVar1 = sdfs_locked_remove((SdFsLocked *)(uintptr_t)((void *)param_1[2]), auStack_108);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,2,*param_1);
    *(uint8_t *)((int)param_1 + 0x17) = 1;
    check_node_in_linked_list(param_1);
  }
  return iVar1;
}

/* @k10d check_node_in_linked_list @ 0x104e3fa0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t check_node_in_linked_list(void *param_1)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  uint32_t uVar4;
  
  pvVar2 = *(void **)(*(int *)((int)param_1 + 0x10) + 0x1c);
  uVar4 = 0;
  if (pvVar2 == 0) {
    uVar4 = 0;
  }
  else {
    pvVar3 = pvVar2;
    if (pvVar2 == param_1) {
      *(uint32_t *)(*(int *)((int)param_1 + 0x10) + 0x1c) = *(uint32_t *)((int)param_1 + 0xc);
      uVar4 = 1;
    }
    else {
      while (pvVar1 = pvVar2, pvVar1 != 0) {
        if (pvVar1 == param_1) {
          uVar4 = 1;
          *(uint32_t *)((int)pvVar3 + 0xc) = *(uint32_t *)((int)param_1 + 0xc);
          break;
        }
        pvVar3 = pvVar1;
        pvVar2 = *(void **)((int)pvVar1 + 0xc);
      }
    }
    empty_stub_104e406e(0);
  }
  return uVar4;
}

/* @k10d allocate_system_heap_block @ 0x104e3fea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from pool 0 of the system heap descriptor.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and passes it to
 *   mempool_get_block with pool index 0 and the size in param_1. Returns the allocated
 *   block pointer or 0 on failure. No camera-specific subsystem is indicated by the code or
 *   callees.
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_system_heap_block(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_1,0);
  return uVar2;
}

/* @k10d release_heap_block_104e400a @ 0x104e400a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_104e400a(void *param_1)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,param_1);
  }
  return;
}

/* @k10d allocate_block_from_pool_zero_104e402c @ 0x104e402c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from pool 0 of the system heap using the given size.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and passes it to
 *   mempool_get_block with param_1 as the size and 0 as the pool index. The allocated block
 *   pointer is returned by mempool_get_block but is not captured or returned by this
 *   wrapper. No camera-specific behavior is evident.
 * @end */

void allocate_block_from_pool_zero_104e402c(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,param_1,0);
  return;
}

/* @k10d free_heap_block @ 0x104e404c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

void free_heap_block(void *param_1)

{
  void *pvVar1;
  
  if (param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,param_1);
  }
  return;
}

/* @k10d empty_stub_104e406e @ 0x104e406e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t empty_stub_104e406e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104e4070 @ 0x104e4070
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after empty_stub_104e406e 0x104e406e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e4070(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d select_mode_flag_by_param @ 0x104e4072
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Returns 0x3801 if param_2 is zero, otherwise returns 0x3000.
 * summary:
 *   The function takes two parameters and returns one of two hardcoded 16-bit values based
 *   on whether the second parameter is zero. It has no callees and performs no memory
 *   writes or side effects. The caller at 0x104e3a44 is not named, so the specific
 *   subsystem context is unknown.
 * @end */

__attribute__((noinline, noipa)) uint32_t select_mode_flag_by_param(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0x3000;
  if (param_2 == 0) {
    uVar1 = 0x3801;
  }
  return uVar1;
}

/* @k10d parse_structured_data_block @ 0x104e4080
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Reads and validates a structured data block from a stream, handling variable-length
 *   records and error recovery.
 * summary:
 *   The function initializes a local buffer and performs a series of virtual calls on an
 *   object pointed to by param_1. It appears to read a header, then iterates through a
 *   variable number of records (up to 0x21), reading and processing each one. If a specific
 *   error code (0x201) is encountered during record processing, it attempts to recover by
 *   reading additional data and returns a calculated offset. The use of virtual calls
 *   suggests it is operating on a stream or file interface object.
 * @end */

/* WARNING: Instruction at (ram,0x104e4128) overlaps instruction at (ram,0x104e4126)
    */

__attribute__((noinline, noipa)) int parse_structured_data_block(int param_1,uint32_t param_2)

{
  bool bVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  uint16_t *puVar5;
  int iVar6;
  int iVar7;
  /* stock frame offsets 0x138..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_138;
    uint8_t pad_0_[24];
    uint16_t auStack_11c[2];
    uint8_t auStack_118[272];
  } frame_;
  fill_byte_array(frame_.auStack_11c,0,0x114);
  bVar1 = false;
  iVar6 = **(int **)(param_1 + 8);
  iVar6 = (((vtbl_entry*)(iVar6))[9].fn)
                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[9].adj,param_2,0xc,0);
  if (iVar6 != 0) {
    iVar6 = **(int **)(param_1 + 8);
    puVar5 = frame_.auStack_11c;
    iVar6 = (((vtbl_entry*)(iVar6))[7].fn)
                      ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[7].adj,param_2,puVar5,
                       0xc);
    if (iVar6 != 0) {
      uVar2 = check_tiff_header_magic(param_1,puVar5);
      iVar6 = convert_four_bytes_to_uint(param_1,frame_.auStack_118,uVar2);
      iVar3 = swap_two_bytes_if_needed(param_1,(char *)((int)puVar5 + iVar6),uVar2);
      if (((iVar3 < 0x21) &&
          (iVar7 = **(int **)(param_1 + 8),
          iVar6 = (((vtbl_entry*)(iVar7))[9].fn)
                            ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar7))[9].adj,param_2,
                             iVar6 + 0xe + iVar3 * 0xc,0), iVar6 != 0)) &&
         (iVar6 = **(int **)(param_1 + 8),
         iVar6 = (**(code **)(iVar6 + 0x3c))
                           ((int)*(int **)(param_1 + 8) + (int)*(short *)(iVar6 + 0x38),param_2,
                            puVar5,4), iVar6 != 0)) {
        frame_.iStack_138 = convert_four_bytes_to_uint(param_1,(void*)(puVar5),uVar2);
        iVar6 = **(int **)(param_1 + 8);
        iVar6 = (((vtbl_entry*)(iVar6))[9].fn)
                          ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[9].adj,param_2,
                           frame_.iStack_138 + 0xc,0);
        if (((iVar6 != 0) &&
            (iVar6 = **(int **)(param_1 + 8),
            iVar6 = (((vtbl_entry*)(iVar6))[7].fn)
                              ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[7].adj,param_2,
                               puVar5,2), iVar6 != 0)) &&
           (iVar6 = swap_two_bytes_if_needed(param_1,(void*)(puVar5),uVar2), iVar6 < 0x21)) {
          frame_.iStack_138 = frame_.iStack_138 + 0xe;
          iVar3 = **(int **)(param_1 + 8);
          iVar3 = (((vtbl_entry*)(iVar3))[9].fn)
                            ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar3))[9].adj,param_2,
                             frame_.iStack_138,0);
          if ((iVar3 != 0) &&
             (iVar3 = **(int **)(param_1 + 8),
             iVar3 = (((vtbl_entry*)(iVar3))[7].fn)
                               ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar3))[7].adj,param_2,
                                puVar5,iVar6 * 0xc), iVar3 != 0)) {
            uVar4 = 0;
            if (0 < iVar6) {
              do {
                iVar3 = swap_bytes_if_flag_set(param_1,*puVar5,uVar2);
                if (iVar3 == 0x201) {
                  iVar6 = **(int **)(param_1 + 8);
                  iVar6 = (((vtbl_entry*)(iVar6))[9].fn)
                                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[9].adj,
                                     param_2,uVar4 * 0xc + frame_.iStack_138 + 8,0);
                  if (iVar6 == 0) {
                    return 0;
                  }
                  iVar6 = **(int **)(param_1 + 8);
                  iVar6 = (((vtbl_entry*)(iVar6))[7].fn)
                                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar6))[7].adj,
                                     param_2,frame_.auStack_11c,4);
                  if (iVar6 == 0) {
                    return 0;
                  }
                  frame_.iStack_138 = convert_four_bytes_to_uint(param_1,(void*)(frame_.auStack_11c),uVar2);
                  bVar1 = true;
                  break;
                }
                uVar4 = uVar4 + 1 & 0xffff;
                puVar5 = puVar5 + 6;
              } while ((int)uVar4 < iVar6);
            }
            if (bVar1) {
              return frame_.iStack_138 + 0xc;
            }
          }
        }
      }
    }
  }
  return 0;
}

/* @k10d return_0_stub_104e42c2 @ 0x104e42c2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after parse_structured_data_block 0x104e4080)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104e42c2(void)

{
  return 0;
}

/* @k10d swap_two_bytes_if_needed @ 0x104e42d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint16_t swap_two_bytes_if_needed(uint32_t param_1,uint8_t *param_2,int param_3)

{
  uint8_t uVar1;
  uint8_t uVar2;
  
  if (param_3 == 1) {
    uVar1 = *param_2;
    uVar2 = param_2[1];
  }
  else {
    uVar1 = param_2[1];
    uVar2 = *param_2;
  }
  return CONCAT11(uVar1,uVar2);
}

/* @k10d convert_four_bytes_to_uint @ 0x104e42ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint convert_four_bytes_to_uint(uint32_t param_1,byte *param_2,int param_3)

{
  uint uVar1;
  
  if (param_3 == 1) {
    uVar1 = (uint)*param_2 << 0x18 | (uint)param_2[1] << 0x10 | (uint)param_2[2] << 8 |
            (uint)param_2[3];
  }
  else {
    uVar1 = (uint)param_2[3] << 0x18 | (uint)param_2[2] << 0x10 | (uint)param_2[1] << 8 |
            (uint)*param_2;
  }
  return uVar1;
}

/* @k10d check_tiff_header_magic @ 0x104e4326
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool check_tiff_header_magic(uint32_t param_1,short *param_2)

{
  return *param_2 == 0x4d4d;
}

/* @k10d free_object_if_flag_set_104e434c @ 0x104e434c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Writes a fixed 32-bit value to the first word of an object and frees it if the low bit
 *   of param_2 is set.
 * summary:
 *   Checks that param_1 is non-NULL, then stores the constant 0x105c0440 into *param_1. If
 *   the low bit of param_2 is set, it calls heap_free on param_1. The stored value
 *   0x105c0440 is a code address, likely a vtable pointer or marker, but its specific role
 *   is not determinable from this snippet alone.
 * @end */

void free_object_if_flag_set_104e434c(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c0440/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d free_object_if_flag_set_104e436c @ 0x104e436c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104e436c(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c0458/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d call_helper_if_flag_set_104e438c @ 0x104e438c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Invokes an unnamed helper when the first argument is non-null and the low bit of the
 *   second argument is set.
 * summary:
 *   The function checks that param_1 is non-zero and that bit 0 of param_2 is set. If both
 *   conditions hold, it calls release_heap_block_104e6378 with no arguments. No other side
 *   effects or globals are touched.
 * @end */

void call_helper_if_flag_set_104e438c(int param_1,uint param_2)
{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    release_heap_block_104e6378((void *)(uint32_t)param_1);
  }
  return;
}

/* @k10d allocate_and_zero_struct_104e43a4 @ 0x104e43a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

uint32_t * allocate_and_zero_struct_104e43a4(uint32_t *param_1)

{
  void *pv_alloc_;
  uint32_t uVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x4c), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    *(uint8_t *)(param_1 + 9) = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    pv_alloc_ = get_system_heap();
    uVar1 = (uintptr_t)pv_alloc_;
    param_1[0x12] = uVar1;
  }
  return param_1;
}

/* @k10d FUN_104e4422 @ 0x104e4422
 * unit: 252_factory_diagnostic_screen (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void FUN_104e4422(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x40) = param_2;
  *(uint32_t *)(param_1 + 0x44) = param_3;
  return;
}

/* @k10d advance_pairwise_buffer_pointers @ 0x104e442c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */

int advance_pairwise_buffer_pointers(int *param_1)

{
  int iVar1;
  
  if (param_1[4] < *param_1) {
    FUN_104e6350((uint32_t *)(param_1[10] + param_1[6] * 8), (uint32_t)(param_1[0xd] + param_1[8]), (uint8_t)(0xd));
    param_1[8] = param_1[8] + 0xd;
    iVar1 = param_1[6];
    param_1[6] = iVar1 + 1;
    FUN_104e384c((int)(param_1[0xc] + param_1[4] * 0x2c), (uint32_t)(param_1[10] + iVar1 * 8));
    iVar1 = param_1[0xc] + param_1[4] * 0x2c;
    param_1[4] = param_1[4] + 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d advance_buffer_read_pointer_104e44ae @ 0x104e44ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Advances a read index within a buffer and copies a 9-byte chunk to a destination array.
 * summary:
 *   Checks if the current read index (param_1+0x14) is less than the total count
 *   (param_1+4). If so, it calls an unknown function at 0x104e6350 to process 9 bytes from
 *   a source buffer, increments the byte offset and row index, and calls an unknown
 *   function at 0x104e384c to copy data to a destination buffer. Returns 1 on success, 0 if
 *   the buffer is exhausted.
 * @end */

int advance_buffer_read_pointer_104e44ae(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x14) < *(int *)(param_1 + 4)) {
    FUN_104e6350((uint32_t *)(*(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x18) * 8), (uint32_t)(*(int *)(param_1 + 0x34) + *(int *)(param_1 + 0x20)), (uint8_t)(9));
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 9;
    iVar1 = *(int *)(param_1 + 0x18);
    *(int *)(param_1 + 0x18) = iVar1 + 1;
    FUN_104e384c
              (*(int *)(param_1 + 0x2c) + *(int *)(param_1 + 0x14) * 0x20,
               *(int *)(param_1 + 0x28) + iVar1 * 8);
    iVar1 = *(int *)(param_1 + 0x2c) + *(int *)(param_1 + 0x14) * 0x20;
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}


/* @k10d swap_bytes_if_flag_set @ 0x104e4336
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Conditionally swaps the two bytes of a 16-bit value based on a flag parameter.
 * summary:
 *   The function takes a 16-bit value in param_2 and a flag in param_3. If param_3 is zero,
 *   it performs a byte swap on param_2 (swapping the high and low bytes). Otherwise, it
 *   returns param_2 unchanged. The result is returned in the upper 16 bits of the return
 *   value.
 * @end */

__attribute__((noinline, noipa)) uint swap_bytes_if_flag_set(uint32_t param_1,uint param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = (param_2 & 0xff) << 8 | (int)param_2 >> 8 & 0xffffU;
  }
  return param_2;
}
