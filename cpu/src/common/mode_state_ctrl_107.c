/* Target #144 Phase A: ModeStateCtrl107 (107_settings_manager) verbatim consolidation (65 -> 1).
 * 0x10428222..0x10429916 consolidated from cpu/src/107_settings_manager/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

/* @k10d virtual_destructor_free_10428222 @ 0x10428222
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets the object's vtable pointer to the class vtable and frees the heap block if the
 *   low flag bit is set.
 * summary:
 *   This is virtual slot 1 of cls_1059e4d0, acting as a C++ deleting destructor. It writes
 *   the vtable address 0x1059e4d0 into the object header at offset 0x10, then calls
 *   heap_free on the object if param_2 & 1 is true. The heap_free callee is the standard
 *   operator delete used by C++ destructors. Callers include font atlas builders,
 *   suggesting this class manages UI font resources.
 * @end */

void virtual_destructor_free_10428222(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(void **)((int)param_1 + 0x10) = &DAT_1059e4d0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d settings_block_valid @ 0x10428284
 * name: verified (structural evidence: decomp)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   True when a settings block starts and ends (word 0xd0) with 0xA55A5AA5.
 * summary:
 *   VERIFIED: decomp
 * @end */

uint32_t settings_block_valid(int *block)

{
  uint32_t valid;

  valid = 0;
  if ((*block == -0x5aa5a55b) && (block[0xd0] == -0x5aa5a55b)) {
    valid = 1;
  }
  return valid;
}

/* @k10d write_fill_pattern_word_104282a4 @ 0x104282a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_104282a4(uint32_t *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *param_1 = uVar1;
  return;
}

/* @k10d write_magic_to_offset_0x340 @ 0x104282b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void write_magic_to_offset_0x340(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *(uint32_t *)(param_1 + 0x340) = uVar1;
  return;
}

/* @k10d FUN_104282d0 @ 0x104282d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 107_settings_manager (address-natural: after write_magic_to_offset_0x340 0x104282b8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104282d0(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d FUN_104282e2 @ 0x104282e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 107_settings_manager (address-natural: after write_magic_to_offset_0x340 0x104282b8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104282e2(int param_1)

{
  return *(int *)(param_1 + 0x340) == -0x5aa5a55b;
}

/* @k10d write_field_at_offset_four_104282f8 @ 0x104282f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void write_field_at_offset_four_104282f8(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d get_field_at_offset_four_104282fe @ 0x104282fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_field_at_offset_four_104282fe(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d init_magic_set_8 @ 0x10428304
 * name: verified (structural evidence: decomp)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0xA55A5AA5 (param_2 != 0) or 0xffffffff to param_1+8.
 * summary:
 *   VERIFIED: decomp
 * @end */

void init_magic_set_8(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *(uint32_t *)(param_1 + 8) = uVar1;
  return;
}

/* @k10d init_magic_set_c @ 0x1042831c
 * name: verified (structural evidence: decomp)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0xA55A5AA5 (param_2 != 0) or 0xffffffff to param_1+0xc.
 * summary:
 *   VERIFIED: decomp
 * @end */

void init_magic_set_c(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *(uint32_t *)(param_1 + 0xc) = uVar1;
  return;
}

/* @k10d init_magic_set_10 @ 0x10428334
 * name: verified (structural evidence: decomp)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0xA55A5AA5 (param_2 != 0) or 0xffffffff to param_1+0x10.
 * summary:
 *   VERIFIED: decomp
 * @end */

void init_magic_set_10(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *(uint32_t *)(param_1 + 0x10) = uVar1;
  return;
}

/* @k10d init_magic_set_14 @ 0x1042834c
 * name: verified (structural evidence: decomp)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0xA55A5AA5 (param_2 != 0) or 0xffffffff to param_1+0x14.
 * summary:
 *   VERIFIED: decomp
 * @end */

void init_magic_set_14(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *(uint32_t *)(param_1 + 0x14) = uVar1;
  return;
}

/* @k10d write_two_bytes_to_offset_0x18_10428364 @ 0x10428364
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void write_two_bytes_to_offset_0x18_10428364(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x18) = param_2;
  return;
}

/* @k10d store_value_at_offset_1042836a @ 0x1042836a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void store_value_at_offset_1042836a(int param_1,uint32_t param_2,int param_3)

{
  if (param_3 == 0) {
    *(uint32_t *)(param_1 + 0x1c) = param_2;
  }
  else {
    *(uint32_t *)(param_1 + 0x28) = param_2;
  }
  return;
}

/* @k10d store_value_at_offset_1042837e @ 0x1042837e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void store_value_at_offset_1042837e(int param_1,uint32_t param_2,int param_3)

{
  if (param_3 == 0) {
    *(uint32_t *)(param_1 + 0x20) = param_2;
  }
  else {
    *(uint32_t *)(param_1 + 0x2c) = param_2;
  }
  return;
}

/* @k10d store_value_at_offset_10428394 @ 0x10428394
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void store_value_at_offset_10428394(int param_1,uint32_t param_2,int param_3)

{
  if (param_3 == 0) {
    *(uint32_t *)(param_1 + 0x24) = param_2;
  }
  else {
    *(uint32_t *)(param_1 + 0x30) = param_2;
  }
  return;
}

/* @k10d FUN_104283aa @ 0x104283aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 107_settings_manager (address-natural: after store_value_at_offset_10428394 0x10428394)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104283aa(int param_1,uint16_t param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0x34;
  if (param_3 != 0) {
    iVar1 = 0x36;
  }
  *(uint16_t *)(iVar1 + param_1) = param_2;
  return;
}

/* @k10d is_init_magic_8 @ 0x104283b6
 * name: verified (structural evidence: decomp: == -0x5aa5a55b (0xA55A5AA5, not 0xa55a55a5))
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   True when param_1+8 holds 0xA55A5AA5.
 * summary:
 *   VERIFIED: decomp: == -0x5aa5a55b (0xA55A5AA5, not 0xa55a55a5)
 * @end */

bool is_init_magic_8(int param_1)

{
  return *(int *)(param_1 + 8) == -0x5aa5a55b;
}

/* @k10d is_init_magic_c @ 0x104283ca
 * name: verified (structural evidence: decomp: == -0x5aa5a55b)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   True when param_1+0xc holds 0xA55A5AA5.
 * summary:
 *   VERIFIED: decomp: == -0x5aa5a55b
 * @end */

bool is_init_magic_c(int param_1)

{
  return *(int *)(param_1 + 0xc) == -0x5aa5a55b;
}

/* @k10d is_init_magic_10 @ 0x104283de
 * name: verified (structural evidence: decomp: == -0x5aa5a55b)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   True when param_1+0x10 holds 0xA55A5AA5.
 * summary:
 *   VERIFIED: decomp: == -0x5aa5a55b
 * @end */

bool is_init_magic_10(int param_1)

{
  return *(int *)(param_1 + 0x10) == -0x5aa5a55b;
}

/* @k10d is_init_magic_14 @ 0x104283f2
 * name: verified (structural evidence: decomp: == -0x5aa5a55b)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   True when param_1+0x14 holds 0xA55A5AA5.
 * summary:
 *   VERIFIED: decomp: == -0x5aa5a55b
 * @end */

bool is_init_magic_14(int param_1)

{
  return *(int *)(param_1 + 0x14) == -0x5aa5a55b;
}

/* @k10d read_offset_0x18_field @ 0x10428406
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

uint16_t read_offset_0x18_field(int param_1)

{
  return *(uint16_t *)(param_1 + 0x18);
}

/* @k10d get_field_by_index @ 0x1042840c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer from an object at offset 0x1c or 0x28 based on a boolean flag.
 * summary:
 *   The function takes an object pointer and a flag. If the flag is zero, it returns the
 *   value stored at offset 0x1c of the object; otherwise, it returns the value at offset
 *   0x28. It performs no other operations and has no callees.
 * @end */

uint32_t get_field_by_index(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(param_1 + 0x1c);
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x28);
  }
  return uVar1;
}

/* @k10d get_field_by_flag_10428420 @ 0x10428420
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer from an object at offset 0x20 or 0x2c based on a boolean flag.
 * summary:
 *   The function takes an object pointer and a flag. If the flag is zero, it returns the
 *   32-bit value at offset 0x20 of the object; otherwise, it returns the value at offset
 *   0x2c. It acts as a simple accessor for one of two fields in a structure. No camera-
 *   specific behavior is evident from the code alone.
 * @end */

uint32_t get_field_by_flag_10428420(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(param_1 + 0x20);
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x2c);
  }
  return uVar1;
}

/* @k10d get_field_by_flag_10428436 @ 0x10428436
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer from an object at offset 0x24 or 0x30 based on a boolean flag.
 * summary:
 *   The function takes an object pointer and a flag. If the flag is zero, it returns the
 *   value stored at offset 0x24 of the object; otherwise, it returns the value at offset
 *   0x30. It performs no other operations and has no callees.
 * @end */

uint32_t get_field_by_flag_10428436(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(param_1 + 0x24);
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x30);
  }
  return uVar1;
}

/* @k10d FUN_1042844c @ 0x1042844c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 107_settings_manager (address-natural: after get_field_by_flag_10428436 0x10428436)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_1042844c(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x34;
  if (param_2 != 0) {
    iVar1 = 0x36;
  }
  return *(uint16_t *)(iVar1 + param_1);
}

/* @k10d FUN_10428458 @ 0x10428458
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 107_settings_manager (address-natural: after get_field_by_flag_10428436 0x10428436)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10428458(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x1a) = param_2;
  return;
}

/* @k10d FUN_1042845e @ 0x1042845e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 107_settings_manager (address-natural: after get_field_by_flag_10428436 0x10428436)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_1042845e(int param_1)

{
  return *(uint16_t *)(param_1 + 0x1a);
}

/* @k10d write_two_byte_field @ 0x10428464
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void write_two_byte_field(int param_1,int param_2,int param_3,uint16_t param_4)

{
  *(uint16_t *)(param_1 + 0x38 + param_3 * 2 + param_2 * 8) = param_4;
  return;
}

/* @k10d copy_words_to_struct_offset_10428474 @ 0x10428474
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void copy_words_to_struct_offset_10428474(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (0 < param_4) {
    param_2 = param_2 << 3;
    param_4 = param_4 + -3;
    iVar1 = 0;
    if (2 < param_4) {
      do {
        iVar2 = param_1 + 0x38;
        *(uint16_t *)(iVar2 + param_2) = *(uint16_t *)(param_3 + iVar1);
        *(uint16_t *)(iVar2 + param_2 + 2) = *(uint16_t *)(param_3 + iVar1 + 2);
        *(uint16_t *)(iVar2 + param_2 + 4) = *(uint16_t *)(param_3 + iVar1 + 4);
        iVar1 = iVar1 + 6;
        param_4 = param_4 + -3;
        param_2 = param_2 + 6;
      } while (-1 < param_4);
    }
    for (param_4 = param_4 + 2; -1 < param_4; param_4 = param_4 + -1) {
      *(uint16_t *)(param_1 + 0x38 + param_2) = *(uint16_t *)(param_3 + iVar1);
      iVar1 = iVar1 + 2;
      param_2 = param_2 + 2;
    }
  }
  return;
}

/* @k10d read_two_byte_from_struct @ 0x104284cc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from a struct at an offset computed from two index parameters.
 * summary:
 *   The function takes a base pointer (param_1) and two indices (param_2, param_3). It
 *   calculates an offset of 0x38 + (param_3 * 2) + (param_2 * 8) and returns the 16-bit
 *   value stored at that location. This suggests accessing an array of 16-bit elements
 *   (stride 2) within a larger structure or array of 8-byte elements (stride 8), starting
 *   at offset 0x38. No callees are involved.
 * @end */

uint16_t read_two_byte_from_struct(int param_1,int param_2,int param_3)

{
  return *(uint16_t *)(param_1 + 0x38 + param_3 * 2 + param_2 * 8);
}

/* @k10d FUN_104284dc @ 0x104284dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 107_settings_manager (address-natural: after read_two_byte_from_struct 0x104284cc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104284dc(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (0 < param_4) {
    param_2 = param_2 << 3;
    param_4 = param_4 + -3;
    iVar1 = 0;
    if (2 < param_4) {
      do {
        iVar2 = param_1 + 0x38;
        *(uint16_t *)(param_3 + iVar1) = *(uint16_t *)(iVar2 + param_2);
        *(uint16_t *)(param_3 + iVar1 + 2) = *(uint16_t *)(iVar2 + param_2 + 2);
        *(uint16_t *)(param_3 + iVar1 + 4) = *(uint16_t *)(iVar2 + param_2 + 4);
        iVar1 = iVar1 + 6;
        param_4 = param_4 + -3;
        param_2 = param_2 + 6;
      } while (-1 < param_4);
    }
    for (param_4 = param_4 + 2; -1 < param_4; param_4 = param_4 + -1) {
      *(uint16_t *)(param_3 + iVar1) = *(uint16_t *)(param_1 + 0x38 + param_2);
      iVar1 = iVar1 + 2;
      param_2 = param_2 + 2;
    }
  }
  return;
}

/* @k10d compute_struct_offset_10428532 @ 0x10428532
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

int compute_struct_offset_10428532(int param_1,int param_2)

{
  return param_1 + 0x38 + param_2 * 8;
}

/* @k10d compute_struct_field_offset_1042853e @ 0x1042853e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the byte offset of an array element within a structure given a base pointer and
 *   index.
 * summary:
 *   The function performs a simple arithmetic calculation: it adds the product of param_2
 *   and 8 to the value of param_1, then adds a constant offset of 0x38. This pattern is
 *   typical for calculating the address of an element in an array of 8-byte structures
 *   located at offset 0x38 within a larger object. No memory is accessed or modified, and
 *   no other functions are called.
 * @end */

int compute_struct_field_offset_1042853e(void *param_1,int param_2)

{
  return (int)param_1 + param_2 * 8 + 0x38;
}

/* @k10d write_u16_to_indexed_table @ 0x1042854a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value into a table at an offset computed from a base pointer and two
 *   indices.
 * summary:
 *   The function selects a stride offset (0x50, 0x68, 0x80, or 0x38) based on param_5. It
 *   then calculates a memory address using param_1 as a base, param_2 as a row index
 *   (stride 8), and param_3 as a column index (stride 2). Finally, it stores the 16-bit
 *   value param_4 at the computed location. No callees are invoked.
 * @end */

void write_u16_to_indexed_table(int param_1,int param_2,int param_3,uint16_t param_4,int param_5)

{
  int iVar1;
  
  if (param_5 == 0) {
    iVar1 = 0x50;
  }
  else if (param_5 == 1) {
    iVar1 = 0x68;
  }
  else {
    iVar1 = 0x80;
    if (param_5 != 2) {
      iVar1 = 0x38;
    }
  }
  *(uint16_t *)(iVar1 + param_1 + param_3 * 2 + param_2 * 8) = param_4;
  return;
}

/* @k10d copy_words_to_struct_offset_10428576 @ 0x10428576
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void copy_words_to_struct_offset_10428576(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_5 == 0) {
    if (0 < param_4) {
      iVar3 = param_2 << 3;
      iVar4 = param_4 + -3;
      iVar1 = 0;
      if (2 < iVar4) {
        do {
          iVar2 = param_1 + 0x50;
          *(uint16_t *)(iVar2 + iVar3) = *(uint16_t *)(param_3 + iVar1);
          *(uint16_t *)(iVar2 + iVar3 + 2) = *(uint16_t *)(param_3 + iVar1 + 2);
          *(uint16_t *)(iVar2 + iVar3 + 4) = *(uint16_t *)(param_3 + iVar1 + 4);
          iVar1 = iVar1 + 6;
          iVar4 = iVar4 + -3;
          iVar3 = iVar3 + 6;
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        *(uint16_t *)(param_1 + 0x50 + iVar3) = *(uint16_t *)(param_3 + iVar1);
        iVar1 = iVar1 + 2;
        iVar3 = iVar3 + 2;
      }
    }
  }
  else if (param_5 == 1) {
    if (0 < param_4) {
      iVar3 = param_2 << 3;
      iVar4 = param_4 + -3;
      iVar1 = 0;
      if (2 < iVar4) {
        do {
          iVar2 = param_1 + 0x68;
          *(uint16_t *)(iVar2 + iVar3) = *(uint16_t *)(param_3 + iVar1);
          *(uint16_t *)(iVar2 + iVar3 + 2) = *(uint16_t *)(param_3 + iVar1 + 2);
          *(uint16_t *)(iVar2 + iVar3 + 4) = *(uint16_t *)(param_3 + iVar1 + 4);
          iVar1 = iVar1 + 6;
          iVar4 = iVar4 + -3;
          iVar3 = iVar3 + 6;
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        *(uint16_t *)(param_1 + 0x68 + iVar3) = *(uint16_t *)(param_3 + iVar1);
        iVar1 = iVar1 + 2;
        iVar3 = iVar3 + 2;
      }
    }
  }
  else if (param_5 == 2) {
    if (0 < param_4) {
      iVar3 = param_2 << 3;
      iVar4 = param_4 + -3;
      iVar1 = 0;
      if (2 < iVar4) {
        do {
          iVar2 = param_1 + 0x80;
          *(uint16_t *)(iVar2 + iVar3) = *(uint16_t *)(param_3 + iVar1);
          *(uint16_t *)(iVar2 + iVar3 + 2) = *(uint16_t *)(param_3 + iVar1 + 2);
          *(uint16_t *)(iVar2 + iVar3 + 4) = *(uint16_t *)(param_3 + iVar1 + 4);
          iVar1 = iVar1 + 6;
          iVar4 = iVar4 + -3;
          iVar3 = iVar3 + 6;
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        *(uint16_t *)(param_1 + 0x80 + iVar3) = *(uint16_t *)(param_3 + iVar1);
        iVar1 = iVar1 + 2;
        iVar3 = iVar3 + 2;
      }
    }
  }
  else if (0 < param_4) {
    iVar3 = param_2 << 3;
    iVar4 = param_4 + -3;
    iVar1 = 0;
    if (2 < iVar4) {
      do {
        iVar2 = param_1 + 0x38;
        *(uint16_t *)(iVar2 + iVar3) = *(uint16_t *)(param_3 + iVar1);
        *(uint16_t *)(iVar2 + iVar3 + 2) = *(uint16_t *)(param_3 + iVar1 + 2);
        *(uint16_t *)(iVar2 + iVar3 + 4) = *(uint16_t *)(param_3 + iVar1 + 4);
        iVar1 = iVar1 + 6;
        iVar4 = iVar4 + -3;
        iVar3 = iVar3 + 6;
      } while (-1 < iVar4);
    }
    for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
      *(uint16_t *)(param_1 + 0x38 + iVar3) = *(uint16_t *)(param_3 + iVar1);
      iVar1 = iVar1 + 2;
      iVar3 = iVar3 + 2;
    }
  }
  return;
}

/* @k10d read_structured_field @ 0x10428704
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 16-bit value from a base pointer offset by a computed index and a mode-
 *   dependent base offset.
 * summary:
 *   The function calculates an offset into memory based on param_2 and param_3 (param_3 * 2
 *   + param_2 * 8) and adds it to a base address derived from param_1 and param_4. The base
 *   address is param_1 + 0x50, 0x68, 0x80, or 0x38 depending on whether param_4 is 0, 1, 2,
 *   or other. It then returns the 16-bit value at that computed address. No callees are
 *   present, and the specific data structure or subsystem is not identifiable from the code
 *   alone.
 * @end */

uint16_t read_structured_field(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (param_4 == 0) {
    iVar2 = param_1 + 0x50;
    iVar1 = param_3 * 2 + param_2 * 8;
  }
  else if (param_4 == 1) {
    iVar2 = param_1 + 0x68;
    iVar1 = param_3 * 2 + param_2 * 8;
  }
  else {
    iVar1 = param_3 * 2 + param_2 * 8;
    if (param_4 == 2) {
      iVar2 = param_1 + 0x80;
    }
    else {
      iVar2 = param_1 + 0x38;
    }
  }
  return *(uint16_t *)(iVar2 + iVar1);
}

/* @k10d copy_structured_field_array @ 0x1042873e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void copy_structured_field_array(void *param_1,int param_2,void *param_3,int param_4,int param_5)

{
  int dst_off;
  int src_off;
  int remaining;

  if (param_5 == 0) {
    if (0 < param_4) {
      src_off = param_2 << 3;
      remaining = param_4 + -3;
      dst_off = 0;
      if (2 < remaining) {
        do {
          *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x50);
          *(uint16_t *)((int)param_3 + dst_off + 2) = *(uint16_t *)((int)param_1 + src_off + 0x52);
          *(uint16_t *)((int)param_3 + dst_off + 4) = *(uint16_t *)((int)param_1 + src_off + 0x54);
          dst_off = dst_off + 6;
          remaining = remaining + -3;
          src_off = src_off + 6;
        } while (-1 < remaining);
      }
      for (remaining = remaining + 2; -1 < remaining; remaining = remaining + -1) {
        *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x50);
        dst_off = dst_off + 2;
        src_off = src_off + 2;
      }
    }
  }
  else if (param_5 == 1) {
    if (0 < param_4) {
      src_off = param_2 << 3;
      remaining = param_4 + -3;
      dst_off = 0;
      if (2 < remaining) {
        do {
          *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x68);
          *(uint16_t *)((int)param_3 + dst_off + 2) = *(uint16_t *)((int)param_1 + src_off + 0x6a);
          *(uint16_t *)((int)param_3 + dst_off + 4) = *(uint16_t *)((int)param_1 + src_off + 0x6c);
          dst_off = dst_off + 6;
          remaining = remaining + -3;
          src_off = src_off + 6;
        } while (-1 < remaining);
      }
      for (remaining = remaining + 2; -1 < remaining; remaining = remaining + -1) {
        *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x68);
        dst_off = dst_off + 2;
        src_off = src_off + 2;
      }
    }
  }
  else if (param_5 == 2) {
    if (0 < param_4) {
      src_off = param_2 << 3;
      remaining = param_4 + -3;
      dst_off = 0;
      if (2 < remaining) {
        do {
          *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x80);
          *(uint16_t *)((int)param_3 + dst_off + 2) = *(uint16_t *)((int)param_1 + src_off + 0x82);
          *(uint16_t *)((int)param_3 + dst_off + 4) = *(uint16_t *)((int)param_1 + src_off + 0x84);
          dst_off = dst_off + 6;
          remaining = remaining + -3;
          src_off = src_off + 6;
        } while (-1 < remaining);
      }
      for (remaining = remaining + 2; -1 < remaining; remaining = remaining + -1) {
        *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x80);
        dst_off = dst_off + 2;
        src_off = src_off + 2;
      }
    }
  }
  else if (0 < param_4) {
    src_off = param_2 << 3;
    remaining = param_4 + -3;
    dst_off = 0;
    if (2 < remaining) {
      do {
        *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x38);
        *(uint16_t *)((int)param_3 + dst_off + 2) = *(uint16_t *)((int)param_1 + src_off + 0x3a);
        *(uint16_t *)((int)param_3 + dst_off + 4) = *(uint16_t *)((int)param_1 + src_off + 0x3c);
        dst_off = dst_off + 6;
        remaining = remaining + -3;
        src_off = src_off + 6;
      } while (-1 < remaining);
    }
    for (remaining = remaining + 2; -1 < remaining; remaining = remaining + -1) {
      *(uint16_t *)((int)param_3 + dst_off) = *(uint16_t *)((int)param_1 + src_off + 0x38);
      dst_off = dst_off + 2;
      src_off = src_off + 2;
    }
  }
  return;
}

/* @k10d FUN_104288bc @ 0x104288bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 107_settings_manager (address-natural: after copy_structured_field_array 0x1042873e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_104288bc(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_3 == 0) {
    iVar1 = 0x50;
  }
  else if (param_3 == 1) {
    iVar1 = 0x68;
  }
  else {
    iVar1 = 0x80;
    if (param_3 != 2) {
      iVar1 = 0x38;
    }
  }
  return iVar1 + param_1 + param_2 * 8;
}

/* @k10d compute_struct_field_offset_104288de @ 0x104288de
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a byte offset into a structure based on an index and a mode parameter.
 * summary:
 *   The function takes a base pointer (param_1), an index (param_2), and a mode (param_3).
 *   It calculates an offset by adding param_2 * 8 to a mode-dependent constant (0x50, 0x68,
 *   0x80, or 0x38) and adds that to the base pointer. The result is returned as an integer,
 *   effectively providing the address of a specific field within a structure or array. No
 *   callees are invoked.
 * @end */

int compute_struct_field_offset_104288de(void *param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_3 == 0) {
    iVar1 = 0x50;
  }
  else if (param_3 == 1) {
    iVar1 = 0x68;
  }
  else {
    iVar1 = 0x80;
    if (param_3 != 2) {
      iVar1 = 0x38;
    }
  }
  return (int)param_1 + param_2 * 8 + iVar1;
}

/* @k10d field_setter @ 0x10428900
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_setting_field_if_enabled)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_3 to a byte offset in a settings object, gated by an enable flag at a
 *   range-dependent offset.
 * summary:
 *   The function selects one of three enable-flag bytes (at offsets 0x148, 0x170, or 0x198)
 *   based on the range of param_2 (0xb1-0xd7, 0xd9-0xff, or 0x101-0x127). If the selected
 *   flag is non-zero, it writes param_3 to the byte at offset 0x98 + param_2 in the object
 *   pointed to by param_1. If the flag is zero or param_2 is outside the valid ranges, the
 *   write is skipped. This acts as a conditional setter for individual fields within a
 *   larger configuration or settings block.
 * @end */

/* Object field setter: set(obj, field#, value). */

void field_setter(int param_1,int param_2,uint8_t param_3)

{
  char cVar1;
  
  if ((param_2 < 0xb1) || (0xd7 < param_2)) {
    if ((param_2 < 0xd9) || (0xff < param_2)) {
      if ((param_2 < 0x101) || (0x127 < param_2)) goto LAB_10428960;
      cVar1 = *(char *)(param_1 + 0x198);
    }
    else {
      cVar1 = *(char *)(param_1 + 0x170);
    }
  }
  else {
    cVar1 = *(char *)(param_1 + 0x148);
  }
  if (cVar1 == '\0') {
    return;
  }
LAB_10428960:
  *(uint8_t *)(param_1 + 0x98 + param_2) = param_3;
  return;
}

/* @k10d copy_bytes_to_offset_0x98 @ 0x10428964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void copy_bytes_to_offset_0x98(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  if (0 < param_3) {
    param_3 = param_3 + -3;
    if (2 < param_3) {
      do {
        iVar3 = param_1 + 0x98;
        *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + param_2);
        iVar2 = iVar1 + 2;
        *(uint8_t *)(iVar1 + 1 + iVar3) = *(uint8_t *)(iVar1 + 1 + param_2);
        iVar1 = iVar1 + 3;
        param_3 = param_3 + -3;
        *(uint8_t *)(iVar2 + iVar3) = *(uint8_t *)(iVar2 + param_2);
      } while (-1 < param_3);
    }
    for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
      *(uint8_t *)(iVar1 + param_1 + 0x98) = *(uint8_t *)(iVar1 + param_2);
      iVar1 = iVar1 + 1;
    }
  }
  return;
}

/* @k10d FUN_104289aa @ 0x104289aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 107_settings_manager (address-natural: after copy_bytes_to_offset_0x98 0x10428964)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104289aa(int param_1,int param_2,uint8_t param_3,int param_4)

{
  if (param_4 == 0) {
    if (*(char *)(param_1 + 0x148) != '\0') {
      *(uint8_t *)(param_1 + 0x98 + param_2) = param_3;
    }
  }
  else if (param_4 == 1) {
    if (((0xaf < param_2) && (param_2 < 0xd8)) && (*(char *)(param_1 + 0x170) != '\0')) {
      *(uint8_t *)(param_1 + param_2 + 0xc0) = param_3;
    }
  }
  else if ((((param_4 == 2) && (0xaf < param_2)) && (param_2 < 0xd8)) &&
          (*(char *)(param_1 + 0x198) != '\0')) {
    *(uint8_t *)(param_1 + param_2 + 0xe8) = param_3;
  }
  return;
}

/* @k10d copy_bytes_to_struct_offset_10428a0e @ 0x10428a0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10428a1e) overlaps instruction at (ram,0x10428a1c)
    */

void copy_bytes_to_struct_offset_10428a0e(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_4 == 0) {
    if (0 < param_3) {
      iVar2 = 0;
      iVar4 = param_3 + -3;
      iVar1 = 0xb0;
      if (2 < iVar4) {
        do {
          iVar3 = param_1 + 0x98;
          *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(param_2 + iVar2);
          *(uint8_t *)(iVar3 + iVar1 + 1) = *(uint8_t *)(param_2 + iVar2 + 1);
          *(uint8_t *)(iVar3 + iVar1 + 2) = *(uint8_t *)(param_2 + iVar2 + 2);
          iVar2 = iVar2 + 3;
          iVar4 = iVar4 + -3;
          iVar1 = iVar1 + 3;
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        *(uint8_t *)(param_1 + 0x98 + iVar1) = *(uint8_t *)(param_2 + iVar2);
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 1;
      }
    }
  }
  else if (param_4 == 1) {
    iVar4 = 0;
    if (0 < param_3) {
      iVar1 = param_3 + -3;
      iVar2 = 0xd8;
      if (2 < iVar1) {
        do {
          iVar3 = param_1 + 0x98;
          *(uint8_t *)(iVar3 + iVar2) = *(uint8_t *)(param_2 + iVar4);
          *(uint8_t *)(iVar3 + iVar2 + 1) = *(uint8_t *)(param_2 + iVar4 + 1);
          *(uint8_t *)(iVar3 + iVar2 + 2) = *(uint8_t *)(param_2 + iVar4 + 2);
          iVar4 = iVar4 + 3;
          iVar1 = iVar1 + -3;
          iVar2 = iVar2 + 3;
        } while (-1 < iVar1);
      }
      for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
        *(uint8_t *)(param_1 + 0x98 + iVar2) = *(uint8_t *)(param_2 + iVar4);
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + 1;
      }
    }
  }
  else if ((param_4 == 2) && (iVar4 = 0, 0 < param_3)) {
    iVar2 = 0x100;
    iVar1 = param_3 + -3;
    if (2 < iVar1) {
      do {
        iVar3 = param_1 + 0x98;
        *(uint8_t *)(iVar3 + iVar2) = *(uint8_t *)(param_2 + iVar4);
        *(uint8_t *)(iVar3 + iVar2 + 1) = *(uint8_t *)(param_2 + iVar4 + 1);
        *(uint8_t *)(iVar3 + iVar2 + 2) = *(uint8_t *)(param_2 + iVar4 + 2);
        iVar4 = iVar4 + 3;
        iVar1 = iVar1 + -3;
        iVar2 = iVar2 + 3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *(uint8_t *)(param_1 + 0x98 + iVar2) = *(uint8_t *)(param_2 + iVar4);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + 1;
    }
  }
  return;
}

/* @k10d FUN_10428b2c @ 0x10428b2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 107_settings_manager (address-natural: after copy_bytes_to_struct_offset_10428a0e 0x10428a0e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10428b2c(int param_1,int param_2,uint8_t param_3,int param_4)

{
  if (param_4 == 0) {
    *(uint8_t *)(param_1 + 0x98 + param_2) = param_3;
  }
  else if (param_4 == 1) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      *(uint8_t *)(param_1 + param_2 + 0x118) = param_3;
    }
  }
  else if (((param_4 == 2) && (0x127 < param_2)) && (param_2 < 0x1a8)) {
    *(uint8_t *)(param_1 + param_2 + 0x198) = param_3;
  }
  return;
}

/* @k10d copy_bytes_to_struct_offset_10428b80 @ 0x10428b80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10428b90) overlaps instruction at (ram,0x10428b8e)
    */

void copy_bytes_to_struct_offset_10428b80(int param_1,void *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_4 == 0) {
    if (0 < param_3) {
      iVar2 = 0;
      iVar1 = 0x128;
      iVar4 = param_3 + -3;
      if (2 < iVar4) {
        do {
          iVar3 = param_1 + 0x98;
          *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)((int)param_2 + iVar2);
          *(uint8_t *)(iVar3 + iVar1 + 1) = *(uint8_t *)((int)param_2 + iVar2 + 1);
          *(uint8_t *)(iVar3 + iVar1 + 2) = *(uint8_t *)((int)param_2 + iVar2 + 2);
          iVar2 = iVar2 + 3;
          iVar4 = iVar4 + -3;
          iVar1 = iVar1 + 3;
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        *(uint8_t *)(param_1 + 0x98 + iVar1) = *(uint8_t *)((int)param_2 + iVar2);
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 1;
      }
    }
  }
  else if (param_4 == 1) {
    iVar4 = 0;
    if (0 < param_3) {
      iVar2 = 0x1a8;
      iVar1 = param_3 + -3;
      if (2 < iVar1) {
        do {
          iVar3 = param_1 + 0x98;
          *(uint8_t *)(iVar3 + iVar2) = *(uint8_t *)((int)param_2 + iVar4);
          *(uint8_t *)(iVar3 + iVar2 + 1) = *(uint8_t *)((int)param_2 + iVar4 + 1);
          *(uint8_t *)(iVar3 + iVar2 + 2) = *(uint8_t *)((int)param_2 + iVar4 + 2);
          iVar4 = iVar4 + 3;
          iVar1 = iVar1 + -3;
          iVar2 = iVar2 + 3;
        } while (-1 < iVar1);
      }
      for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
        *(uint8_t *)(param_1 + 0x98 + iVar2) = *(uint8_t *)((int)param_2 + iVar4);
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + 1;
      }
    }
  }
  else if ((param_4 == 2) && (iVar4 = 0, 0 < param_3)) {
    iVar2 = 0x228;
    iVar1 = param_3 + -3;
    if (2 < iVar1) {
      do {
        iVar3 = param_1 + 0x98;
        *(uint8_t *)(iVar3 + iVar2) = *(uint8_t *)((int)param_2 + iVar4);
        *(uint8_t *)(iVar3 + iVar2 + 1) = *(uint8_t *)((int)param_2 + iVar4 + 1);
        *(uint8_t *)(iVar3 + iVar2 + 2) = *(uint8_t *)((int)param_2 + iVar4 + 2);
        iVar4 = iVar4 + 3;
        iVar1 = iVar1 + -3;
        iVar2 = iVar2 + 3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *(uint8_t *)(param_1 + 0x98 + iVar2) = *(uint8_t *)((int)param_2 + iVar4);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + 1;
    }
  }
  return;
}

/* @k10d settings_getter @ 0x10428ca2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_indexed_byte)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a byte from an object at an offset, with conditional gating for three specific
 *   index ranges.
 * summary:
 *   The function takes an object pointer (param_1) and an index (param_2). For indices in
 *   [0xb0-0xd7], [0xd8-0xff], and [0x100-0x127], it checks a specific byte at offsets
 *   0x148, 0x170, or 0x198 respectively; if that byte is zero, it returns 0. Otherwise, or
 *   for other indices, it returns the byte at offset 0x98 + param_2. This pattern suggests
 *   a sparse or conditional data structure where certain fields are gated by enable flags.
 * @end */

/* Persistent-settings getter: get(obj, setting#). [state+0x164] = the settings/calibration store.
    */

uint8_t settings_getter(int param_1,int param_2)

{
  char cVar1;
  
  if ((param_2 < 0xb0) || (0xd7 < param_2)) {
    if ((param_2 < 0xd8) || (0xff < param_2)) {
      if ((param_2 < 0x100) || (0x127 < param_2)) goto LAB_10428cba;
      cVar1 = *(char *)(param_1 + 0x198);
    }
    else {
      cVar1 = *(char *)(param_1 + 0x170);
    }
  }
  else {
    cVar1 = *(char *)(param_1 + 0x148);
  }
  if (cVar1 == '\0') {
    return 0;
  }
LAB_10428cba:
  return *(uint8_t *)(param_1 + 0x98 + param_2);
}

/* @k10d read_byte_from_offset @ 0x10428d04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_from_offset(int param_1,int param_2)

{
  return *(uint8_t *)(param_1 + 0x98 + param_2);
}

/* @k10d FUN_10428d0e @ 0x10428d0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 107_settings_manager (address-natural: after read_byte_from_offset 0x10428d04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10428d0e(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  if (0 < param_3) {
    param_3 = param_3 + -3;
    if (2 < param_3) {
      do {
        iVar3 = param_1 + 0x98;
        *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + iVar3);
        iVar2 = iVar1 + 2;
        *(uint8_t *)(iVar1 + 1 + param_2) = *(uint8_t *)(iVar1 + 1 + iVar3);
        iVar1 = iVar1 + 3;
        param_3 = param_3 + -3;
        *(uint8_t *)(iVar2 + param_2) = *(uint8_t *)(iVar2 + iVar3);
      } while (-1 < param_3);
    }
    for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
      *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + param_1 + 0x98);
      iVar1 = iVar1 + 1;
    }
  }
  return;
}

/* @k10d FUN_10428d54 @ 0x10428d54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 107_settings_manager (address-natural: after read_byte_from_offset 0x10428d04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10428d54(int param_1)

{
  return param_1 + 0x98;
}

/* @k10d add_offset_to_pointer_10428d5c @ 0x10428d5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

int add_offset_to_pointer_10428d5c(void *param_1)

{
  return (int)param_1 + 0x98;
}

/* @k10d read_byte_from_three_buffers @ 0x10428d64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_from_three_buffers(int param_1,int param_2,int param_3)

{
  if (param_3 == 0) {
    if (*(char *)(param_1 + 0x148) != '\0') {
      return *(uint8_t *)(param_1 + 0x98 + param_2);
    }
  }
  else if (param_3 == 1) {
    if (((0xaf < param_2) && (param_2 < 0xd8)) && (*(char *)(param_1 + 0x170) != '\0')) {
      return *(uint8_t *)(param_1 + param_2 + 0xc0);
    }
  }
  else if ((((param_3 == 2) && (0xaf < param_2)) && (param_2 < 0xd8)) &&
          (*(char *)(param_1 + 0x198) != '\0')) {
    return *(uint8_t *)(param_1 + param_2 + 0xe8);
  }
  return 0;
}

/* @k10d copy_channel_bytes_from_struct @ 0x10428dcc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10428ddc) overlaps instruction at (ram,0x10428dda)
    */

void copy_channel_bytes_from_struct(void *param_1,void *param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_4 == 0) {
    if (0 < param_3) {
      iVar2 = 0;
      iVar3 = param_3 + -3;
      iVar1 = 0xb0;
      if (2 < iVar3) {
        do {
          *(uint8_t *)((int)param_2 + iVar2) = *(uint8_t *)((int)param_1 + iVar1 + 0x98);
          *(uint8_t *)((int)param_2 + iVar2 + 1) = *(uint8_t *)((int)param_1 + iVar1 + 0x99);
          *(uint8_t *)((int)param_2 + iVar2 + 2) = *(uint8_t *)((int)param_1 + iVar1 + 0x9a);
          iVar2 = iVar2 + 3;
          iVar3 = iVar3 + -3;
          iVar1 = iVar1 + 3;
        } while (-1 < iVar3);
      }
      for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(uint8_t *)((int)param_2 + iVar2) = *(uint8_t *)((int)param_1 + iVar1 + 0x98);
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 1;
      }
    }
  }
  else if (param_4 == 1) {
    iVar3 = 0;
    if (0 < param_3) {
      iVar1 = param_3 + -3;
      iVar2 = 0xd8;
      if (2 < iVar1) {
        do {
          *(uint8_t *)((int)param_2 + iVar3) = *(uint8_t *)((int)param_1 + iVar2 + 0x98);
          *(uint8_t *)((int)param_2 + iVar3 + 1) = *(uint8_t *)((int)param_1 + iVar2 + 0x99);
          *(uint8_t *)((int)param_2 + iVar3 + 2) = *(uint8_t *)((int)param_1 + iVar2 + 0x9a);
          iVar3 = iVar3 + 3;
          iVar1 = iVar1 + -3;
          iVar2 = iVar2 + 3;
        } while (-1 < iVar1);
      }
      for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
        *(uint8_t *)((int)param_2 + iVar3) = *(uint8_t *)((int)param_1 + iVar2 + 0x98);
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 1;
      }
    }
  }
  else if ((param_4 == 2) && (iVar3 = 0, 0 < param_3)) {
    iVar2 = 0x100;
    iVar1 = param_3 + -3;
    if (2 < iVar1) {
      do {
        *(uint8_t *)((int)param_2 + iVar3) = *(uint8_t *)((int)param_1 + iVar2 + 0x98);
        *(uint8_t *)((int)param_2 + iVar3 + 1) = *(uint8_t *)((int)param_1 + iVar2 + 0x99);
        *(uint8_t *)((int)param_2 + iVar3 + 2) = *(uint8_t *)((int)param_1 + iVar2 + 0x9a);
        iVar3 = iVar3 + 3;
        iVar1 = iVar1 + -3;
        iVar2 = iVar2 + 3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *(uint8_t *)((int)param_2 + iVar3) = *(uint8_t *)((int)param_1 + iVar2 + 0x98);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 1;
    }
  }
  return;
}

/* @k10d FUN_10428ee4 @ 0x10428ee4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 107_settings_manager (address-natural: after copy_channel_bytes_from_struct 0x10428dcc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10428ee4(int param_1,int param_2,int param_3)

{
  uint8_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = *(uint8_t *)(param_1 + 0x98 + param_2);
  }
  else {
    if (param_3 == 1) {
      if ((0x127 < param_2) && (param_2 < 0x1a8)) {
        return *(uint8_t *)(param_1 + param_2 + 0x118);
      }
    }
    else if (((param_3 == 2) && (0x127 < param_2)) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + 0x198);
    }
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d copy_rgb_triplets_from_struct @ 0x10428f3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10428f4a) overlaps instruction at (ram,0x10428f48)
    */

/* Deinterleaves one colour channel from packed RGB rows into a flat buffer.
 * channel 0: R bytes at src+0x128, channel 1: G at src+0x1a8, channel 2: B at src+0x228.
 * Each channel byte sits at offset 0x98 within a 0x80-byte RGB row. */
void copy_rgb_triplets_from_struct(uint8_t *rgb_row_base, uint8_t *channel_out,
                                   int row_count, int channel_sel)
{
  int src_off;
  int dst_off;
  int rem;

  if (channel_sel == 0) {
    if (0 < row_count) {
      dst_off = 0;
      src_off = 0x128;
      rem = row_count - 3;
      if (2 < rem) {
        do {
          channel_out[dst_off]     = rgb_row_base[src_off + 0x98];
          channel_out[dst_off + 1] = rgb_row_base[src_off + 0x99];
          channel_out[dst_off + 2] = rgb_row_base[src_off + 0x9a];
          dst_off += 3;
          rem     -= 3;
          src_off += 3;
        } while (-1 < rem);
      }
      for (rem += 2; -1 < rem; rem--) {
        channel_out[dst_off] = rgb_row_base[src_off + 0x98];
        dst_off++;
        src_off++;
      }
    }
  }
  else if (channel_sel == 1) {
    dst_off = 0;
    if (0 < row_count) {
      src_off = 0x1a8;
      rem = row_count - 3;
      if (2 < rem) {
        do {
          channel_out[dst_off]     = rgb_row_base[src_off + 0x98];
          channel_out[dst_off + 1] = rgb_row_base[src_off + 0x99];
          channel_out[dst_off + 2] = rgb_row_base[src_off + 0x9a];
          dst_off += 3;
          rem     -= 3;
          src_off += 3;
        } while (-1 < rem);
      }
      for (rem += 2; -1 < rem; rem--) {
        channel_out[dst_off] = rgb_row_base[src_off + 0x98];
        dst_off++;
        src_off++;
      }
    }
  }
  else if ((channel_sel == 2) && (dst_off = 0, 0 < row_count)) {
    src_off = 0x228;
    rem = row_count - 3;
    if (2 < rem) {
      do {
        channel_out[dst_off]     = rgb_row_base[src_off + 0x98];
        channel_out[dst_off + 1] = rgb_row_base[src_off + 0x99];
        channel_out[dst_off + 2] = rgb_row_base[src_off + 0x9a];
        dst_off += 3;
        rem     -= 3;
        src_off += 3;
      } while (-1 < rem);
    }
    for (rem += 2; -1 < rem; rem--) {
      channel_out[dst_off] = rgb_row_base[src_off + 0x98];
      dst_off++;
      src_off++;
    }
  }
  return;
}

/* @k10d copy_struct_fields_to_buffer_10429056 @ 0x10429056
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void copy_struct_fields_to_buffer_10429056(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint32_t auStack_10[1];
  
  piVar5 = (int *)auStack_10;
  iVar3 = compute_struct_offset_10428532(param_1,0);
  *piVar5 = param_2;
  copy_words_to_struct_offset_10428576(param_1,0,iVar3,4,*piVar5);
  iVar3 = compute_struct_offset_10428532(param_1,1);
  *piVar5 = param_2;
  copy_words_to_struct_offset_10428576(param_1,1,iVar3,4,*piVar5);
  iVar3 = compute_struct_offset_10428532(param_1,2);
  *piVar5 = param_2;
  copy_words_to_struct_offset_10428576(param_1,2,iVar3,4,*piVar5);
  iVar4 = param_2 * 0x80 + 0x128;
  iVar3 = 0;
  iVar2 = 0xd;
  do {
    iVar1 = param_1 + 0x98;
    *(uint8_t *)(iVar1 + iVar4) = *(uint8_t *)(iVar1 + iVar3);
    *(uint8_t *)(iVar1 + iVar4 + 1) = *(uint8_t *)(iVar1 + iVar3 + 1);
    *(uint8_t *)(iVar1 + iVar4 + 2) = *(uint8_t *)(iVar1 + iVar3 + 2);
    *(uint8_t *)(iVar1 + iVar4 + 3) = *(uint8_t *)(iVar1 + iVar3 + 3);
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + -1;
    iVar4 = iVar4 + 4;
  } while (-1 < iVar2);
  iVar3 = 0x50;
  iVar2 = 7;
  do {
    iVar1 = param_1 + 0x98;
    *(uint8_t *)(iVar1 + iVar4) = *(uint8_t *)(iVar1 + iVar3);
    *(uint8_t *)(iVar1 + iVar4 + 1) = *(uint8_t *)(iVar1 + iVar3 + 1);
    *(uint8_t *)(iVar1 + iVar4 + 2) = *(uint8_t *)(iVar1 + iVar3 + 2);
    *(uint8_t *)(iVar1 + iVar4 + 3) = *(uint8_t *)(iVar1 + iVar3 + 3);
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + -1;
    iVar4 = iVar4 + 4;
  } while (-1 < iVar2);
  iVar3 = 0xb0;
  iVar2 = 7;
  do {
    iVar1 = param_1 + 0x98;
    *(uint8_t *)(iVar1 + iVar4) = *(uint8_t *)(iVar1 + iVar3);
    *(uint8_t *)(iVar1 + iVar4 + 1) = *(uint8_t *)(iVar1 + iVar3 + 1);
    *(uint8_t *)(iVar1 + iVar4 + 2) = *(uint8_t *)(iVar1 + iVar3 + 2);
    *(uint8_t *)(iVar1 + iVar4 + 3) = *(uint8_t *)(iVar1 + iVar3 + 3);
    *(uint8_t *)(iVar1 + iVar4 + 4) = *(uint8_t *)(iVar1 + iVar3 + 4);
    iVar3 = iVar3 + 5;
    iVar2 = iVar2 + -1;
    iVar4 = iVar4 + 5;
  } while (-1 < iVar2);
  return;
}

/* @k10d copy_struct_fields_and_call_helpers @ 0x10429160
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void copy_struct_fields_and_call_helpers(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  
  uVar4 = FUN_104288bc((int)(param_1), (int)(0), (int)(param_2));
  copy_words_to_struct_offset_10428474(param_1,0,uVar4,4);
  uVar4 = FUN_104288bc((int)(param_1), (int)(1), (int)(param_2));
  copy_words_to_struct_offset_10428474(param_1,1,uVar4,4);
  uVar4 = FUN_104288bc((int)(param_1), (int)(2), (int)(param_2));
  copy_words_to_struct_offset_10428474(param_1,2,uVar4,4);
  iVar5 = param_2 * 0x80 + 0x128;
  iVar1 = 0;
  iVar3 = 0xd;
  do {
    iVar2 = param_1 + 0x98;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + iVar5);
    *(uint8_t *)(iVar2 + iVar1 + 1) = *(uint8_t *)(iVar2 + iVar5 + 1);
    *(uint8_t *)(iVar2 + iVar1 + 2) = *(uint8_t *)(iVar2 + iVar5 + 2);
    *(uint8_t *)(iVar2 + iVar1 + 3) = *(uint8_t *)(iVar2 + iVar5 + 3);
    iVar1 = iVar1 + 4;
    iVar3 = iVar3 + -1;
    iVar5 = iVar5 + 4;
  } while (-1 < iVar3);
  iVar1 = 0x50;
  iVar3 = 7;
  do {
    iVar2 = param_1 + 0x98;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + iVar5);
    *(uint8_t *)(iVar2 + iVar1 + 1) = *(uint8_t *)(iVar2 + iVar5 + 1);
    *(uint8_t *)(iVar2 + iVar1 + 2) = *(uint8_t *)(iVar2 + iVar5 + 2);
    *(uint8_t *)(iVar2 + iVar1 + 3) = *(uint8_t *)(iVar2 + iVar5 + 3);
    iVar1 = iVar1 + 4;
    iVar3 = iVar3 + -1;
    iVar5 = iVar5 + 4;
  } while (-1 < iVar3);
  iVar1 = 0xb0;
  iVar3 = 7;
  do {
    iVar2 = param_1 + 0x98;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + iVar5);
    *(uint8_t *)(iVar2 + iVar1 + 1) = *(uint8_t *)(iVar2 + iVar5 + 1);
    *(uint8_t *)(iVar2 + iVar1 + 2) = *(uint8_t *)(iVar2 + iVar5 + 2);
    *(uint8_t *)(iVar2 + iVar1 + 3) = *(uint8_t *)(iVar2 + iVar5 + 3);
    *(uint8_t *)(iVar2 + iVar1 + 4) = *(uint8_t *)(iVar2 + iVar5 + 4);
    iVar1 = iVar1 + 5;
    iVar3 = iVar3 + -1;
    iVar5 = iVar5 + 5;
  } while (-1 < iVar3);
  return;
}

/* @k10d copy_structured_data_to_buffer @ 0x10429266
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies byte sequences from param_2 into param_1+0x98 based on the value of *param_2.
 * summary:
 *   The function reads the first integer of param_2 and uses it as a selector (0, 1, 3, 4,
 *   or 5) to determine the layout and destination offsets for copying data. It performs
 *   byte-wise copies from param_2 into the memory region starting at param_1 + 0x98, with
 *   specific loop counts and stride patterns for each case. No other functions are called,
 *   and no global state is modified.
 * @end */

void copy_structured_data_to_buffer(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    iVar3 = 0;
    iVar1 = 1;
    iVar5 = 0xd;
    iVar2 = 4;
    do {
      iVar4 = param_1 + 0x98;
      *(char *)(iVar4 + iVar3) = (char)*(uint32_t *)((int)param_2 + iVar2);
      *(char *)(iVar4 + iVar3 + 1) = (char)*(uint32_t *)((int)param_2 + iVar2 + 4);
      *(char *)(iVar4 + iVar3 + 2) = (char)*(uint32_t *)((int)param_2 + iVar2 + 8);
      *(char *)(iVar4 + iVar3 + 3) = (char)*(uint32_t *)((int)param_2 + iVar2 + 0xc);
      iVar3 = iVar3 + 4;
      iVar1 = iVar1 + 4;
      iVar5 = iVar5 + -1;
      iVar2 = iVar2 + 0x10;
    } while (-1 < iVar5);
    iVar3 = 0x50;
    iVar5 = 7;
    iVar2 = iVar1 * 4;
    do {
      iVar4 = param_1 + 0x98;
      *(char *)(iVar4 + iVar3) = (char)*(uint32_t *)((int)param_2 + iVar2);
      *(char *)(iVar4 + iVar3 + 1) = (char)*(uint32_t *)((int)param_2 + iVar2 + 4);
      *(char *)(iVar4 + iVar3 + 2) = (char)*(uint32_t *)((int)param_2 + iVar2 + 8);
      *(char *)(iVar4 + iVar3 + 3) = (char)*(uint32_t *)((int)param_2 + iVar2 + 0xc);
      iVar3 = iVar3 + 4;
      iVar1 = iVar1 + 4;
      iVar5 = iVar5 + -1;
      iVar2 = iVar2 + 0x10;
    } while (-1 < iVar5);
    iVar2 = 0xb0;
    iVar3 = 7;
    iVar1 = iVar1 * 4;
    do {
      iVar5 = param_1 + 0x98;
      *(char *)(iVar5 + iVar2) = (char)*(uint32_t *)((int)param_2 + iVar1);
      *(char *)(iVar5 + iVar2 + 1) = (char)*(uint32_t *)((int)param_2 + iVar1 + 4);
      *(char *)(iVar5 + iVar2 + 2) = (char)*(uint32_t *)((int)param_2 + iVar1 + 8);
      *(char *)(iVar5 + iVar2 + 3) = (char)*(uint32_t *)((int)param_2 + iVar1 + 0xc);
      *(char *)(iVar5 + iVar2 + 4) = (char)*(uint32_t *)((int)param_2 + iVar1 + 0x10);
      iVar2 = iVar2 + 5;
      iVar3 = iVar3 + -1;
      iVar1 = iVar1 + 0x14;
    } while (-1 < iVar3);
  }
  else if (iVar1 == 1) {
    iVar3 = 0x38;
    iVar1 = 1;
    iVar5 = 5;
    iVar2 = 4;
    do {
      iVar4 = param_1 + 0x98;
      *(char *)(iVar4 + iVar3) = (char)*(uint32_t *)((int)param_2 + iVar2);
      *(char *)(iVar4 + iVar3 + 1) = (char)*(uint32_t *)((int)param_2 + iVar2 + 4);
      *(char *)(iVar4 + iVar3 + 2) = (char)*(uint32_t *)((int)param_2 + iVar2 + 8);
      *(char *)(iVar4 + iVar3 + 3) = (char)*(uint32_t *)((int)param_2 + iVar2 + 0xc);
      iVar3 = iVar3 + 4;
      iVar1 = iVar1 + 4;
      iVar5 = iVar5 + -1;
      iVar2 = iVar2 + 0x10;
    } while (-1 < iVar5);
    iVar3 = 0x70;
    iVar5 = 7;
    iVar2 = iVar1 * 4;
    do {
      iVar4 = param_1 + 0x98;
      *(char *)(iVar4 + iVar3) = (char)*(uint32_t *)((int)param_2 + iVar2);
      *(char *)(iVar4 + iVar3 + 1) = (char)*(uint32_t *)((int)param_2 + iVar2 + 4);
      *(char *)(iVar4 + iVar3 + 2) = (char)*(uint32_t *)((int)param_2 + iVar2 + 8);
      *(char *)(iVar4 + iVar3 + 3) = (char)*(uint32_t *)((int)param_2 + iVar2 + 0xc);
      iVar3 = iVar3 + 4;
      iVar1 = iVar1 + 4;
      iVar5 = iVar5 + -1;
      iVar2 = iVar2 + 0x10;
    } while (-1 < iVar5);
    iVar2 = 0x90;
    iVar3 = 7;
    iVar1 = iVar1 * 4;
    do {
      iVar5 = param_1 + 0x98;
      *(char *)(iVar5 + iVar2) = (char)*(uint32_t *)((int)param_2 + iVar1);
      *(char *)(iVar5 + iVar2 + 1) = (char)*(uint32_t *)((int)param_2 + iVar1 + 4);
      *(char *)(iVar5 + iVar2 + 2) = (char)*(uint32_t *)((int)param_2 + iVar1 + 8);
      *(char *)(iVar5 + iVar2 + 3) = (char)*(uint32_t *)((int)param_2 + iVar1 + 0xc);
      iVar2 = iVar2 + 4;
      iVar3 = iVar3 + -1;
      iVar1 = iVar1 + 0x10;
    } while (-1 < iVar3);
  }
  else if (iVar1 == 3) {
    iVar2 = 0x128;
    iVar3 = 0x1f;
    iVar1 = 4;
    do {
      iVar5 = param_1 + 0x98;
      *(char *)(iVar5 + iVar2) = (char)*(uint32_t *)((int)param_2 + iVar1);
      *(char *)(iVar5 + iVar2 + 1) = (char)*(uint32_t *)((int)param_2 + iVar1 + 4);
      *(char *)(iVar5 + iVar2 + 2) = (char)*(uint32_t *)((int)param_2 + iVar1 + 8);
      *(char *)(iVar5 + iVar2 + 3) = (char)*(uint32_t *)((int)param_2 + iVar1 + 0xc);
      iVar1 = iVar1 + 0x10;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 4;
    } while (-1 < iVar3);
  }
  else if (iVar1 == 4) {
    iVar2 = 0x1a8;
    iVar3 = 0x1f;
    iVar1 = 4;
    do {
      iVar5 = param_1 + 0x98;
      *(char *)(iVar5 + iVar2) = (char)*(uint32_t *)((int)param_2 + iVar1);
      *(char *)(iVar5 + iVar2 + 1) = (char)*(uint32_t *)((int)param_2 + iVar1 + 4);
      *(char *)(iVar5 + iVar2 + 2) = (char)*(uint32_t *)((int)param_2 + iVar1 + 8);
      *(char *)(iVar5 + iVar2 + 3) = (char)*(uint32_t *)((int)param_2 + iVar1 + 0xc);
      iVar1 = iVar1 + 0x10;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 4;
    } while (-1 < iVar3);
  }
  else if (iVar1 == 5) {
    iVar2 = 0x228;
    iVar3 = 0x1f;
    iVar1 = 4;
    do {
      iVar5 = param_1 + 0x98;
      *(char *)(iVar5 + iVar2) = (char)*(uint32_t *)((int)param_2 + iVar1);
      *(char *)(iVar5 + iVar2 + 1) = (char)*(uint32_t *)((int)param_2 + iVar1 + 4);
      *(char *)(iVar5 + iVar2 + 2) = (char)*(uint32_t *)((int)param_2 + iVar1 + 8);
      *(char *)(iVar5 + iVar2 + 3) = (char)*(uint32_t *)((int)param_2 + iVar1 + 0xc);
      iVar1 = iVar1 + 0x10;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 4;
    } while (-1 < iVar3);
  }
  return;
}

/* @k10d copy_structured_data_blocks @ 0x10429506
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies byte data from fixed offsets in param_1 into param_2 based on a mode value.
 * summary:
 *   The function reads a mode integer from *param_2 and branches on its value (0, 1, 3, 4,
 *   5). For each mode, it copies specific sequences of bytes from param_1 + 0x98 into
 *   param_2, using different source offsets and destination strides. The function always
 *   returns 0x80. No callees are invoked.
 * @end */

uint32_t copy_structured_data_blocks(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    iVar1 = 0;
    iVar3 = 0;
    iVar4 = 0xd;
    iVar2 = 0;
    do {
      iVar5 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar2) = (uint)*(byte *)(iVar5 + iVar3);
      *(uint *)((int)param_2 + iVar2 + 4) = (uint)*(byte *)(iVar5 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar2 + 8) = (uint)*(byte *)(iVar5 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar2 + 0xc) = (uint)*(byte *)(iVar5 + iVar3 + 3);
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 0x10;
      iVar4 = iVar4 + -1;
      iVar3 = iVar3 + 4;
    } while (-1 < iVar4);
    iVar3 = 0x50;
    iVar4 = 7;
    iVar2 = iVar1 * 4;
    do {
      iVar5 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar2) = (uint)*(byte *)(iVar5 + iVar3);
      *(uint *)((int)param_2 + iVar2 + 4) = (uint)*(byte *)(iVar5 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar2 + 8) = (uint)*(byte *)(iVar5 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar2 + 0xc) = (uint)*(byte *)(iVar5 + iVar3 + 3);
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 0x10;
      iVar4 = iVar4 + -1;
      iVar3 = iVar3 + 4;
    } while (-1 < iVar4);
    iVar3 = 0xb0;
    iVar2 = 7;
    iVar1 = iVar1 * 4;
    do {
      iVar4 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar3);
      *(uint *)((int)param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar3 + 3);
      *(uint *)((int)param_2 + iVar1 + 0x10) = (uint)*(byte *)(iVar4 + iVar3 + 4);
      iVar1 = iVar1 + 0x14;
      iVar2 = iVar2 + -1;
      iVar3 = iVar3 + 5;
    } while (-1 < iVar2);
  }
  else if (iVar1 == 1) {
    iVar1 = 0;
    iVar3 = 0x38;
    iVar4 = 5;
    iVar2 = 0;
    do {
      iVar5 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar2) = (uint)*(byte *)(iVar5 + iVar3);
      *(uint *)((int)param_2 + iVar2 + 4) = (uint)*(byte *)(iVar5 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar2 + 8) = (uint)*(byte *)(iVar5 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar2 + 0xc) = (uint)*(byte *)(iVar5 + iVar3 + 3);
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 0x10;
      iVar4 = iVar4 + -1;
      iVar3 = iVar3 + 4;
    } while (-1 < iVar4);
    iVar3 = 0x70;
    iVar4 = 7;
    iVar2 = iVar1 * 4;
    do {
      iVar5 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar2) = (uint)*(byte *)(iVar5 + iVar3);
      *(uint *)((int)param_2 + iVar2 + 4) = (uint)*(byte *)(iVar5 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar2 + 8) = (uint)*(byte *)(iVar5 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar2 + 0xc) = (uint)*(byte *)(iVar5 + iVar3 + 3);
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 0x10;
      iVar4 = iVar4 + -1;
      iVar3 = iVar3 + 4;
    } while (-1 < iVar4);
    iVar3 = 0x90;
    iVar4 = 7;
    iVar2 = iVar1 * 4;
    do {
      iVar5 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar2) = (uint)*(byte *)(iVar5 + iVar3);
      *(uint *)((int)param_2 + iVar2 + 4) = (uint)*(byte *)(iVar5 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar2 + 8) = (uint)*(byte *)(iVar5 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar2 + 0xc) = (uint)*(byte *)(iVar5 + iVar3 + 3);
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 0x10;
      iVar4 = iVar4 + -1;
      iVar3 = iVar3 + 4;
    } while (-1 < iVar4);
    iVar3 = 0xb0;
    iVar2 = 7;
    iVar1 = iVar1 * 4;
    do {
      iVar4 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar3);
      *(uint *)((int)param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar3 + 1);
      *(uint *)((int)param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar3 + 2);
      *(uint *)((int)param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar3 + 3);
      *(uint *)((int)param_2 + iVar1 + 0x10) = (uint)*(byte *)(iVar4 + iVar3 + 4);
      iVar1 = iVar1 + 0x14;
      iVar2 = iVar2 + -1;
      iVar3 = iVar3 + 5;
    } while (-1 < iVar2);
  }
  else if (iVar1 == 3) {
    iVar2 = 0x128;
    iVar3 = 0x1f;
    iVar1 = 0;
    do {
      iVar4 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar2);
      *(uint *)((int)param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar2 + 1);
      *(uint *)((int)param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar2 + 2);
      *(uint *)((int)param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar2 + 3);
      iVar1 = iVar1 + 0x10;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 4;
    } while (-1 < iVar3);
  }
  else if (iVar1 == 4) {
    iVar2 = 0x1a8;
    iVar3 = 0x1f;
    iVar1 = 0;
    do {
      iVar4 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar2);
      *(uint *)((int)param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar2 + 1);
      *(uint *)((int)param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar2 + 2);
      *(uint *)((int)param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar2 + 3);
      iVar1 = iVar1 + 0x10;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 4;
    } while (-1 < iVar3);
  }
  else if (iVar1 == 5) {
    iVar2 = 0x228;
    iVar3 = 0x1f;
    iVar1 = 0;
    do {
      iVar4 = param_1 + 0x98;
      *(uint *)((int)param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar2);
      *(uint *)((int)param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar2 + 1);
      *(uint *)((int)param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar2 + 2);
      *(uint *)((int)param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar2 + 3);
      iVar1 = iVar1 + 0x10;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 4;
    } while (-1 < iVar3);
  }
  return 0x80;
}

/* @k10d FUN_10429806 @ 0x10429806
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 107_settings_manager (address-natural: after copy_structured_data_blocks 0x10429506)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10429806(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = param_3 * 0x80 + 0x128;
  iVar3 = 0x1f;
  iVar1 = 0;
  do {
    iVar2 = param_1 + 0x98;
    *(char *)(iVar2 + iVar4) = (char)*(uint32_t *)(param_2 + iVar1);
    *(char *)(iVar2 + iVar4 + 1) = (char)*(uint32_t *)(param_2 + iVar1 + 4);
    *(char *)(iVar2 + iVar4 + 2) = (char)*(uint32_t *)(param_2 + iVar1 + 8);
    *(char *)(iVar2 + iVar4 + 3) = (char)*(uint32_t *)(param_2 + iVar1 + 0xc);
    iVar1 = iVar1 + 0x10;
    iVar3 = iVar3 + -1;
    iVar4 = iVar4 + 4;
  } while (-1 < iVar3);
  return;
}

/* @k10d FUN_1042984e @ 0x1042984e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 107_settings_manager (address-natural: after copy_structured_data_blocks 0x10429506)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1042984e(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = param_3 * 0x80 + 0x128;
  iVar2 = 0x1f;
  iVar1 = 0;
  do {
    iVar4 = param_1 + 0x98;
    *(uint *)(param_2 + iVar1) = (uint)*(byte *)(iVar4 + iVar3);
    *(uint *)(param_2 + iVar1 + 4) = (uint)*(byte *)(iVar4 + iVar3 + 1);
    *(uint *)(param_2 + iVar1 + 8) = (uint)*(byte *)(iVar4 + iVar3 + 2);
    *(uint *)(param_2 + iVar1 + 0xc) = (uint)*(byte *)(iVar4 + iVar3 + 3);
    iVar1 = iVar1 + 0x10;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + 4;
  } while (-1 < iVar2);
  return 0x80;
}

/* @k10d cls_1059e508_new @ 0x10429898
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e508; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e508 (vtable 0x1059e508, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059e508; returns param_1
 * @end */

cls_105ab830 * cls_1059e508_new(cls_1059e508 *this)

{
  if ((this != NULL) ||
     (this = (cls_1059e508 *)heap_alloc((void *)4), this != NULL)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059e508/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059e508_delete @ 0x104298cc
 * name: verified (structural evidence: stores vtable 0x1059e508 to *this; heap_free(this) under (param_2 & 1))
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e508 (vtable 0x1059e508): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e508 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059e508_delete(cls_1059e508 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e508 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059e508/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d validate_settings_block @ 0x10429902
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

void validate_settings_block(void)

{
  settings_block_valid((int *)(0x10004000/*ROM*/));
  return;
}

/* @k10d FUN_10429916 @ 0x10429916
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 107_settings_manager (address-natural: after validate_settings_block 0x10429902)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10429916(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x344;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)( DAT_8001ded8/*SDRAM*/ + iVar2) = *(uint32_t *)((char *)0x1000bfc5/*ROM*/ + iVar2 + 3);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
