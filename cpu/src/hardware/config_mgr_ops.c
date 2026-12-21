/* ConfigMgrOps (12 flat C config manager field read/write helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "config_mgr_ops.h"

/* @k10d FUN_104c284c @ 0x104c284c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 228_config_manager (address-natural: after read_byte_at_offset_104c2842 0x104c2842)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int cm_FUN_104c284c(int param_1,int param_2)

{
  return param_1 + 0x38 + param_2 * 0x38;
}

/* @k10d FUN_104c285c @ 0x104c285c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 228_config_manager (address-natural: after read_byte_at_offset_104c2842 0x104c2842)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cm_FUN_104c285c(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + 0x38 + param_2 * 0x38);
}

/* @k10d FUN_104c286c @ 0x104c286c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 228_config_manager (address-natural: after read_byte_at_offset_104c2842 0x104c2842)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cm_FUN_104c286c(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + param_2 * 0x38 + 0x3c);
}

/* @k10d FUN_104c287e @ 0x104c287e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 228_config_manager (address-natural: after read_byte_at_offset_104c2842 0x104c2842)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cm_FUN_104c287e(int param_1,int param_2)

{
  return *(uint32_t *)(param_1 + param_2 * 0x38 + 0x50);
}

/* @k10d copy_14_word_block @ 0x104c27d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 228_config_manager (unit names are model-proposed)
 * purpose:
 *   Copies 14 consecutive 32-bit words from a source buffer to a destination buffer.
 * summary:
 *   The function performs a simple memory copy of 0x38 bytes (14 words) from param_3 to a
 *   location calculated as param_1 + param_2 * 0x38 + 0x38. It uses a loop that decrements
 *   a counter from 0x38 to 0, copying one word per iteration. No callees are involved, and
 *   the specific data being copied is not identifiable from the pseudocode alone.
 * @end */

void cm_copy_14_word_block(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0x38;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1 + 0x38 + param_2 * 0x38) = *(uint32_t *)(iVar1 + param_3);
  } while (iVar1 != 0);
  return;
}

/* @k10d copy_string_with_offset @ 0x104c274a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */

void cm_copy_string_with_offset(int param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = count_string_bytes(param_2);
  if (0xc < iVar4) {
    iVar4 = 0xc;
  }
  iVar2 = 0;
  if (0 < iVar4) {
    iVar4 = iVar4 + -3;
    if (2 < iVar4) {
      iVar1 = param_1 + 0xc;
      do {
        *(char *)(iVar2 + iVar1) = param_2[iVar2];
        iVar3 = iVar2 + 2;
        *(char *)(iVar2 + 1 + iVar1) = param_2[iVar2 + 1];
        iVar2 = iVar2 + 3;
        iVar4 = iVar4 + -3;
        *(char *)(iVar3 + iVar1) = param_2[iVar3];
      } while (-1 < iVar4);
    }
    iVar4 = iVar4 + 2;
    if (-1 < iVar4) {
      iVar1 = iVar2;
      do {
        iVar2 = iVar1 + 1;
        iVar4 = iVar4 + -1;
        *(char *)(iVar1 + param_1 + 0xc) = param_2[iVar1];
        iVar1 = iVar2;
      } while (-1 < iVar4);
    }
  }
  *(uint8_t *)(param_1 + 0xc + iVar2) = 0;
  return;
}

/* @k10d initialize_large_struct @ 0x104c2562
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */
#include "calendar_date.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cm_initialize_large_struct(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint16_t auStack_10 [4];
  
  *param_1 = 0xffffffff;
  *(uint16_t *)(param_1 + 1) = 0;
  *(uint16_t *)((int)param_1 + 6) = 0;
  param_1[2] = 0xffffffff;
  iVar3 = 3;
  iVar2 = 0;
  do {
    iVar1 = iVar2;
    *(uint8_t *)((int)param_1 + iVar1 + 0xc) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0xd) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0xe) = 0;
    iVar3 = iVar3 + -1;
    iVar2 = iVar1 + 3;
  } while (-1 < iVar3);
  *(uint8_t *)((int)param_1 + iVar1 + 0xf) = 0;
  *(uint8_t *)((int)param_1 + 0x19) = 0;
  param_1[7] = 0;
  calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
  calendar_date_copy((uint16_t *)(param_1 + 8),auStack_10);
  *(uint8_t *)(param_1 + 10) = 0;
  *(uint8_t *)((int)param_1 + 0x31) = 0;
  *(uint8_t *)((int)param_1 + 0x32) = 0;
  *(uint8_t *)((int)param_1 + 0x33) = 0;
  *(uint8_t *)(param_1 + 0xd) = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0xffffffff;
  param_1[0x16] = 0xffffffff;
  *(uint16_t *)(param_1 + 0x17) = 0;
  param_1[0x18] = 0xffffffff;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  *(uint8_t *)(param_1 + 0x1b) = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  param_1[0x1f] = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  param_1[0x23] = 0xffffffff;
  param_1[0x24] = 0xffffffff;
  *(uint16_t *)(param_1 + 0x25) = 0;
  param_1[0x26] = 0xffffffff;
  param_1[0x27] = 0;
  param_1[0x28] = 0;
  *(uint8_t *)(param_1 + 0x29) = 0;
  param_1[0x2a] = 0;
  param_1[0x2b] = 0;
  param_1[0x2c] = 0;
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  param_1[0x30] = 0;
  param_1[0x31] = 0xffffffff;
  param_1[0x32] = 0xffffffff;
  *(uint16_t *)(param_1 + 0x33) = 0;
  param_1[0x34] = 0xffffffff;
  param_1[0x35] = 0;
  param_1[0x36] = 0;
  *(uint8_t *)(param_1 + 0x37) = 0;
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  param_1[0x3a] = 0;
  param_1[0x3b] = 0;
  param_1[0x3c] = 0;
  param_1[0x3d] = 0;
  param_1[0x3e] = 0;
  param_1[0x3f] = 0xffffffff;
  param_1[0x40] = 0xffffffff;
  *(uint16_t *)(param_1 + 0x41) = 0;
  param_1[0x42] = 0xffffffff;
  param_1[0x43] = 0;
  param_1[0x44] = 0;
  *(uint8_t *)(param_1 + 0x45) = 0;
  iVar2 = 8;
  iVar3 = 0;
  do {
    *(uint32_t *)((int)param_1 + iVar3 + 0x118) = 0;
    *(uint32_t *)((int)param_1 + iVar3 + 0x11c) = 0;
    *(uint32_t *)((int)param_1 + iVar3 + 0x120) = 0;
    *(uint32_t *)((int)param_1 + iVar3 + 0x124) = 0;
    *(uint32_t *)((int)param_1 + iVar3 + 0x128) = 0;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + 0x14;
  } while (-1 < iVar2);
  calendar_date_copy((uint16_t *)(param_1 + 0x73),auStack_10);
  *(uint16_t *)(param_1 + 0x75) = 0;
  *(uint8_t *)((int)param_1 + 0x1d6) = 0;
  *(uint8_t *)((int)param_1 + 0x1d7) = 0;
  calendar_date_delete(auStack_10,2);
  return;
}

/* @k10d read_byte_at_offset_104c2842 @ 0x104c2842
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */

uint8_t cm_read_byte_at_offset_104c2842(void *param_1,int param_2)

{
  return *(uint8_t *)((int)param_1 + param_2 + 0x31);
}

/* @k10d write_byte_to_struct_offset_104c27c8 @ 0x104c27c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */

void cm_write_byte_to_struct_offset_104c27c8(int param_1,int param_2,uint8_t param_3)

{
  *(uint8_t *)(param_1 + 0x31 + param_2) = param_3;
  return;
}

/* @k10d write_field_at_offset_0x1cc @ 0x104c282c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */
#include "calendar_date.h"

void cm_write_field_at_offset_0x1cc(int param_1,uint16_t *param_2)

{
  calendar_date_copy((uint16_t *)(param_1 + 0x1cc),param_2);
  return;
}

/* @k10d write_field_at_offset_0x20 @ 0x104c27b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 228_config_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value into a struct field at offset 0x20 via a helper.
 * summary:
 *   The function takes a base pointer (param_1) and a 16-bit value (param_2). It calls
 *   copy_eight_bytes_1045c584 with the address of the field at offset 0x20 (param_1 + 0x20)
 *   and the value. The specific role of the struct or the field is not determinable from
 *   the provided pseudocode and unknown callee.
 * @end */
#include "calendar_date.h"

void cm_write_field_at_offset_0x20(int param_1,uint16_t *param_2)

{
  calendar_date_copy((uint16_t *)(param_1 + 0x20),param_2);
  return;
}

/* @k10d write_field_at_offset_104c281e @ 0x104c281e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 228_config_manager (unit names are model-proposed)
 * @end */

void cm_write_field_at_offset_104c281e(int param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x118 + param_2 * 4) = param_3;
  return;
}
