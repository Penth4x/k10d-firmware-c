/* Target #138 Phase A: NvSettingsRecordHelpers (cls_1059f43c tail) verbatim consolidation (19 -> 1).
 * 0x1043555a..0x104356e0 consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_record_helpers.h"
#include "irq_driver_base.h"

/* @k10d store_byte_at_offset_0xc_1043555a @ 0x1043555a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_byte_at_offset_0xc_1043555a(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0xc) = param_2;
  return;
}

/* @k10d free_object_if_flag_set_10435560 @ 0x10435560
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_10435560(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x1059f42c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059f43c_delete @ 0x10435582
 * name: verified (structural evidence: stores vtable 0x1059f43c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f43c (vtable 0x1059f43c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f43c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f43c_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x1059f43c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x1059f5ac/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_104355c4 @ 0x104355c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104355c4(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 8) = &DAT_1059f5d4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d check_magic_sentinel_104355e6 @ 0x104355e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_sentinel_104355e6(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_104355f8 @ 0x104355f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_104355f8(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_1043560c @ 0x1043560c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_1043560c(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_two_bytes_at_offset_four_1043561e @ 0x1043561e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to offset 4 of a memory structure.
 * summary:
 *   The function takes a pointer in param_1 and a 16-bit value in param_2, then stores
 *   param_2 at address param_1 + 4. It has no callees and performs no other operations. The
 *   specific role of the structure or the meaning of the field at offset 4 cannot be
 *   determined from the pseudocode alone.
 * @end */

void write_two_bytes_at_offset_four_1043561e(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d write_two_bytes_to_offset_six_10435624 @ 0x10435624
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_two_bytes_to_offset_six_10435624(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 6) = param_2;
  return;
}

/* @k10d write_two_bytes_at_offset_eight_1043562a @ 0x1043562a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_two_bytes_at_offset_eight_1043562a(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d store_two_bytes_at_offset_ten @ 0x10435630
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_two_bytes_at_offset_ten(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 10) = param_2;
  return;
}

/* @k10d write_short_to_array_offset @ 0x10435636
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_short_to_array_offset(int param_1,int param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 4 + param_2 * 2) = param_3;
  return;
}

/* @k10d read_offset_four_10435660 @ 0x10435660
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 4 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 16-bit memory read from the address param_1 + 4 and
 *   returns it. It has no callees and no side effects. The specific role of the object or
 *   the meaning of the field at offset 4 cannot be determined from the provided pseudocode
 *   and caller addresses alone.
 * @end */

uint16_t read_offset_four_10435660(int param_1)

{
  return *(uint16_t *)(param_1 + 4);
}

/* @k10d read_offset_six_word_10435666 @ 0x10435666
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint16_t read_offset_six_word_10435666(int param_1)

{
  return *(uint16_t *)(param_1 + 6);
}

/* @k10d read_offset_eight_word @ 0x1043566e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint16_t read_offset_eight_word(int param_1)

{
  return *(uint16_t *)(param_1 + 8);
}

/* @k10d read_offset_10_field @ 0x10435676
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 10 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 16-bit memory read from param_1 + 10 and returns it. It
 *   has no callees and no side effects. The specific role of the field at offset 10 cannot
 *   be determined from the pseudocode alone.
 * @end */

uint16_t read_offset_10_field(int param_1)

{
  return *(uint16_t *)(param_1 + 10);
}

/* @k10d read_two_byte_array_element @ 0x1043567e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value at index param_2 in a 16-bit array located at param_1+4.
 * summary:
 *   The function performs a simple memory read: it computes the address param_1 + 4 +
 *   param_2 * 2 and returns the 16-bit value stored there. The offset of 4 suggests param_1
 *   points to a structure with a 32-bit header or first field, followed by an array of
 *   16-bit elements. No side effects or callees are involved.
 * @end */

uint16_t read_two_byte_array_element(int param_1,int param_2)

{
  return *(uint16_t *)(param_1 + 4 + param_2 * 2);
}

/* @k10d write_four_words_to_param @ 0x104356a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_four_words_to_param(uint32_t param_1,uint *param_2)

{
  write_short_to_array_offset(param_1,0,*param_2 & 0xffff);
  write_short_to_array_offset(param_1,1,param_2[1] & 0xffff);
  write_short_to_array_offset(param_1,2,param_2[2] & 0xffff);
  write_short_to_array_offset(param_1,3,param_2[3] & 0xffff);
  return;
}

/* @k10d read_four_words_from_source @ 0x104356e0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads four consecutive 32-bit values from param_1 via read_two_byte_array_element and
 *   stores them in param_2.
 * summary:
 *   Calls read_two_byte_array_element four times with indices 0 through 3, writing each
 *   result into successive elements of the param_2 array. Returns the constant 4, likely
 *   indicating the number of words transferred. The callee read_two_byte_array_element is
 *   not named, so the specific data source or subsystem is not determinable from this
 *   pseudocode alone.
 * @end */

uint32_t read_four_words_from_source(uint32_t param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = read_two_byte_array_element(param_1,0);
  *param_2 = uVar1;
  uVar1 = read_two_byte_array_element(param_1,1);
  param_2[1] = uVar1;
  uVar1 = read_two_byte_array_element(param_1,2);
  param_2[2] = uVar1;
  uVar1 = read_two_byte_array_element(param_1,3);
  param_2[3] = uVar1;
  return 4;
}
