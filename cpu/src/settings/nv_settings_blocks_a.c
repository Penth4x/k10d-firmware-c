/* Target #130A: NvSettingsBlocksA (cls_1059f5fc..cls_1059f86c) verbatim consolidation (152 -> 1).
 * 0x10435714..0x10436bcc consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_record_helpers.h"
#include "nv_settings_block_base.h"

/* @k10d cls_1059f5fc_new @ 0x10435714
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f5fc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f5fc (vtable 0x1059f5fc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f5fc; returns param_1
 * @end */

cls_105ab830 * cls_1059f5fc_new(cls_1059f5fc *this)

{
  if ((this != 0) ||
     (this = (cls_1059f5fc *)heap_alloc((void *)4), this != 0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f5fc/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f5fc_delete @ 0x10435748
 * name: verified (structural evidence: stores vtable 0x1059f5fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f5fc (vtable 0x1059f5fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f5fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f5fc_delete(cls_1059f5fc *param_1,uint param_2)

{
  if (param_1 != (cls_1059f5fc *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1059f5fc/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_init_with_static_arg @ 0x1043577e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the address of a static data object.
 * summary:
 *   The function takes no arguments and makes one call to check_magic_sentinel_104355e6,
 *   passing the address of DAT_10006280 as the sole parameter. No other operations, loops,
 *   or side effects are visible in this wrapper. The role of the callee and the data object
 *   are not known from the provided information.
 * @end */

void call_init_with_static_arg(void)

{
  check_magic_sentinel_104355e6(&DAT_10006280/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_1043578c @ 0x1043578c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2a0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_word_104355f8 with
 *   the constant 0x8001e2a0. The address 0x8001e2a0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address is not determinable from this
 *   pseudocode alone.
 * @end */

void call_helper_with_sram_address_1043578c(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_104355f8((void *)0x8001e2a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_1043579a @ 0x1043579a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2a0 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes check_magic_value_1043560c with a fixed
 *   pointer to SDRAM (0x8001e2a0). It has no other logic, local variables, or side effects
 *   of its own. The specific role of the helper and the data at that address is not
 *   determinable from this snippet alone.
 * @end */

void call_helper_with_sram_address_1043579a(void)

{
  check_magic_value_1043560c((void *)0x8001e2a0/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_to_sram_104357a8 @ 0x104357a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_to_sram_104357a8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(DAT_8001e29c/*SDRAM*/ + iVar2) = *(uint32_t *)(iVar2 + 0x1000c694/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104357c0 @ 0x104357c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104357a8 0x104357a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104357c0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)( DAT_8001e29c/*SDRAM*/ + iVar2) = *(uint32_t *)(iVar2 + 0x1000627c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104357d8 @ 0x104357d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104357a8 0x104357a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104357d8(void)

{
  return 0x8001e2a0/*SDRAM*/;
}

/* @k10d FUN_104357e0 @ 0x104357e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104357a8 0x104357a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void * FUN_104357e0(void)

{
  return &DAT_10006280/*ROM*/;
}

/* @k10d return_0x20_stub_104357e8 @ 0x104357e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104357a8 0x104357a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104357e8(void)

{
  return 0x20;
}

/* @k10d return_sram_address_104357ec @ 0x104357ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_sram_address_104357ec(void)

{
  return 0x8001e2a0/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_10435804 @ 0x10435804
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_four_words_to_param, passing the constant
 *   0x8001e2a0 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   helper and the data at that address are not determined by this code alone.
 * @end */

void call_helper_with_sram_address_10435804(uint32_t param_x0, uint32_t param_x1)
{
  write_four_words_to_param(0x8001e2a0/*SDRAM*/,(uint *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435812 @ 0x10435812
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2a0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes read_four_words_from_source with the
 *   constant 0x8001e2a0. The address 0x8001e2a0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address is not determinable from this
 *   pseudocode alone.
 * @end */

void call_helper_with_sram_address_10435812(uint32_t param_x0, uint32_t param_x1)
{
  read_four_words_from_source(0x8001e2a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10435820 @ 0x10435820
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10435820(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_magic_marker_word @ 0x10435832
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit magic marker (0xa55a5aa5 or 0xffffffff) to the first word of a memory
 *   block.
 * summary:
 *   The function takes a pointer and an integer flag. If the flag is zero, it writes
 *   0xffffffff to the pointed-to location; otherwise, it writes the pattern 0xa55a5aa5.
 *   This is a common idiom for initializing or invalidating a data structure header with a
 *   recognizable signature. No other side effects or callees are present.
 * @end */

void write_magic_marker_word(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10435846 @ 0x10435846
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10435846(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d debug_flag_reader_0x1c @ 0x10435858
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the 32-bit value at offset 0x1c of the given pointer equals 0x5aa5a55a.
 * summary:
 *   The function performs a single memory read from param_1 + 0x1c and compares it to the
 *   constant 0x5aa5a55a. It returns a boolean result indicating whether the magic value is
 *   present. No other side effects or callees are involved.
 * @end */

/* DEBUG_MODE reader (settings field). PATCHED in Image A: file 0x435869 04->14 forces return 1. */

bool debug_flag_reader_0x1c(int param_1)

{
  return *(int *)(param_1 + 0x1c) == 0x5aa5a55a;
}

/* @k10d debug_flag_writer_0x1c @ 0x1043586c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_magic_to_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit magic constant (0x5aa5a55a or 0xffffffff) to offset 0x1c of a
 *   structure.
 * summary:
 *   The function takes a base pointer and a flag. If the flag is zero, it writes 0xffffffff
 *   to the memory location at base+0x1c; otherwise, it writes the pattern 0x5aa5a55a. This
 *   is a simple memory write operation with no other side effects or callees.
 * @end */

void debug_flag_writer_0x1c(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0x5aa5a55a;
  }
  *(uint32_t *)(param_1 + 0x1c) = uVar1;
  return;
}

/* @k10d debug_flag_reader_0x08 @ 0x10435884
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the 32-bit value at offset 0x1c of the given structure equals
 *   0x5aa5a55a.
 * summary:
 *   The function dereferences the pointer in param_1, adds 0x1c, and compares the resulting
 *   32-bit integer to the constant 0x5aa5a55a. It returns a boolean indicating whether the
 *   magic number matches. No other side effects or callees are involved.
 * @end */

bool debug_flag_reader_0x08(void *obj)

{
  uint magic_word = *(uint *)((int)obj + 0x1c); // 32-bit magic at fixed offset 0x1c
  return magic_word == 0x5aa5a55a;
}

/* @k10d debug_flag_writer_0x08 @ 0x10435898
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_magic_to_offset_8)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit magic constant (0x5aa5a55a or 0xffffffff) to the 8th byte of the object
 *   pointed to by param_1.
 * summary:
 *   The function takes a pointer (param_1) and a flag (param_2). If the flag is zero, it
 *   writes 0xffffffff to the memory location at param_1 + 8; otherwise, it writes the
 *   pattern 0x5aa5a55a. This is a common idiom for initializing or invalidating a data
 *   structure header or sentinel value. No other side effects or callees are present.
 * @end */

void debug_flag_writer_0x08(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0x5aa5a55a;
  }
  *(uint32_t *)(param_1 + 8) = uVar1;
  return;
}

/* @k10d debug_flag_reader_0x0c @ 0x104358b0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_8)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the 32-bit value at offset 8 of the given pointer equals 0x5aa5a55a.
 * summary:
 *   The function dereferences param_1 + 8 and compares the loaded integer against the
 *   constant 0x5aa5a55a. It has no callees and performs no writes, acting as a simple
 *   magic-number or validity check on a structure field. The specific meaning of the
 *   0x5aa5a55a constant is not determinable from the code alone.
 * @end */

bool debug_flag_reader_0x0c(void *obj)

{
  int magic_word = *(int *)((int)obj + 8); // 32-bit status/magic word at offset 8
  return magic_word == 0x5aa5a55a;
}

/* @k10d debug_flag_writer_0x0c @ 0x104358c4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_magic_to_offset_0xc)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit magic constant (0x5aa5a55a or 0xffffffff) to offset 0xc of a structure.
 * summary:
 *   The function takes a base pointer (param_1) and a flag (param_2). If param_2 is zero,
 *   it writes 0xffffffff to *(param_1 + 0xc); otherwise, it writes 0x5aa5a55a. The constant
 *   0x5aa5a55a is a common pattern used for memory initialization or as a 'magic'
 *   identifier for valid data structures. No other side effects or callees are present.
 * @end */

void debug_flag_writer_0x0c(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0x5aa5a55a;
  }
  *(uint32_t *)(param_1 + 0xc) = uVar1;
  return;
}

/* @k10d check_magic_at_offset_0xc @ 0x104358dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_at_offset_0xc(uint32_t *obj)
{
  // 0x5aa5a55a is the object's magic word, stored at offset 0xc
  return obj[3] == 0x5aa5a55a;
}

/* @k10d write_pattern_to_offset_0x10 @ 0x104358f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_pattern_to_offset_0x10(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0x5aa5a55a;
  }
  *(uint32_t *)(param_1 + 0x10) = uVar1;
  return;
}

/* @k10d debug_flag_reader_0x10 @ 0x10435906
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_0x10)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores a value into a struct field and checks if the field at offset 0x10 equals the
 *   magic constant 0x5aa5a55a.
 * summary:
 *   The function writes the value in register r0 to the memory location pointed to by (r13
 *   + param_1). It then reads the 32-bit value at offset 0x10 from param_1 and compares it
 *   to 0x5aa5a55a. The result of this comparison is returned as a boolean. The constant
 *   0x5aa5a55a is a common magic number used for validation or state checking.
 * @end */

bool debug_flag_reader_0x10(int param_1)

{
  return *(int *)(param_1 + 0x10) == 0x5aa5a55a;
}

/* @k10d check_magic_at_offset_0x10 @ 0x10435908
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_at_offset_0x10(void *obj)

{
  /* word at byte offset 0x10 of obj; true when it holds the 0x5AA5A55A magic */
  int word_at_0x10 = *(int *)((int)obj + 0x10);
  return word_at_0x10 == 0x5aa5a55a;
}

/* @k10d debug_flag_reader_0x14 @ 0x10435932
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_0x14)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores a value into a struct field and checks if the field at offset 0x14 equals the
 *   magic constant 0x5aa5a55a.
 * summary:
 *   The function writes the value in register r0 to the memory location pointed to by (r13
 *   + param_1). It then reads the 32-bit value at offset 0x14 from the same base pointer
 *   (param_1) and compares it to the constant 0x5aa5a55a. The result of this comparison is
 *   returned as a boolean. The constant 0x5aa5a55a is a common magic number used for
 *   validation or state checking.
 * @end */

bool debug_flag_reader_0x14(int param_1)

{
  return *(int *)(param_1 + 0x14) == 0x5aa5a55a;
}

/* @k10d debug_flag_writer_0x14 @ 0x10435948
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_magic_word_to_offset_0x18)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit magic constant (0x5aa5a55a or 0xffffffff) to offset 0x18 of a
 *   structure.
 * summary:
 *   The function takes a base pointer and a flag. If the flag is zero, it writes 0xffffffff
 *   to the memory location at base+0x18; otherwise, it writes the pattern 0x5aa5a55a. This
 *   is a common idiom for initializing or invalidating a data structure field with a known
 *   signature or sentinel value. No other side effects or callees are present.
 * @end */

void debug_flag_writer_0x14(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0x5aa5a55a;
  }
  *(uint32_t *)(param_1 + 0x18) = uVar1;
  return;
}

/* @k10d debug_flag_reader_0x18 @ 0x1043595e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_0x18)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores a value into a struct field and checks if the field at offset 0x18 equals the
 *   magic constant 0x5aa5a55a.
 * summary:
 *   The function writes the value in register r0 to the memory location pointed to by (r13
 *   + param_1). It then reads the 32-bit value at offset 0x18 from param_1 and compares it
 *   to 0x5aa5a55a. The result of this comparison is returned as a boolean. The constant
 *   0x5aa5a55a is a common magic number used for validation or state checking.
 * @end */

bool debug_flag_reader_0x18(int param_1)

{
  return *(int *)(param_1 + 0x18) == 0x5aa5a55a;
}

/* @k10d debug_flag_writer_0x18 @ 0x10435960
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_magic_at_offset_0x18)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the 32-bit value at offset 0x18 of the given structure equals
 *   0x5aa5a55a.
 * summary:
 *   The function dereferences param_1, adds 0x18, and compares the resulting 32-bit integer
 *   to the constant 0x5aa5a55a. It returns a boolean indicating whether the magic value
 *   matches. No other side effects or callees are present.
 * @end */

bool debug_flag_writer_0x18(uint32_t *obj)

{
  /* obj[6] is the 32-bit word at byte offset 0x18 (6 * sizeof(uint32_t) = 0x18) */
  return obj[6] == 0x5aa5a55a;
}

/* @k10d set_four_boolean_flags @ 0x10435974
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Converts four boolean values from an array into individual flag-setting calls.
 * summary:
 *   The function takes an object pointer and an array of four integers. It checks each of
 *   the first four elements for non-zero values and passes the resulting boolean (0 or 1)
 *   to four distinct, unnamed callee functions along with the object pointer. The specific
 *   meaning of the flags and the object is unknown because the callees are not named.
 * @end */

void set_four_boolean_flags(int param_1,int *param_2)

{
  debug_flag_writer_0x1c(param_1,(uint)(*param_2 != 0));
  debug_flag_writer_0x08(param_1,(uint)(param_2[1] != 0));
  debug_flag_writer_0x0c(param_1,(uint)(param_2[2] != 0));
  write_pattern_to_offset_0x10(param_1,(uint)(param_2[3] != 0));
  return;
}

/* @k10d collect_four_boolean_flags @ 0x104359c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t collect_four_boolean_flags(void *param_1,uint *param_2)

{
  bool bVar1;
  
  bVar1 = debug_flag_reader_0x08(param_1);
  *param_2 = (uint)bVar1;
  bVar1 = debug_flag_reader_0x0c(param_1);
  param_2[1] = (uint)bVar1;
  bVar1 = check_magic_at_offset_0xc(param_1);
  param_2[2] = (uint)bVar1;
  bVar1 = check_magic_at_offset_0x10(param_1);
  param_2[3] = (uint)bVar1;
  return 4;
}

/* @k10d cls_1059f664_new @ 0x10435a0c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f664; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f664 (vtable 0x1059f664, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f664; returns param_1
 * @end */

cls_105ab830 * cls_1059f664_new(cls_1059f664 *this)

{
  if ((this != (cls_1059f664 *)0x0) ||
     (this = (cls_1059f664 *)heap_alloc((void *)4), this != (cls_1059f664 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f664/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f664_delete @ 0x10435a40
 * name: verified (structural evidence: stores vtable 0x1059f664 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f664 (vtable 0x1059f664): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f664 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f664_delete(cls_1059f664 *param_1,uint param_2)

{
  if (param_1 != (cls_1059f664 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059f664/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_10435a76 @ 0x10435a76
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address argument.
 * summary:
 *   The function makes one call to check_magic_value_10435820, passing the constant
 *   0x100060c0 as its sole argument. No other operations, loops, or state changes are
 *   visible in the pseudocode. The role of the callee and the meaning of the address
 *   argument are not determinable from the provided information.
 * @end */

void call_single_address_helper_10435a76(void)

{
  check_magic_value_10435820((void*)0x100060c0/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10435a84 @ 0x10435a84
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2e0 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes write_magic_marker_word with the constant
 *   0x8001e2e0. The address 0x8001e2e0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435a84(uint32_t param_x0, uint32_t param_x1)
{
  write_magic_marker_word((void *)0x8001e2e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435a92 @ 0x10435a92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2e0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_10435846 with the
 *   constant 0x8001e2e0. The address 0x8001e2e0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure or buffer in main
 *   memory. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435a92(void)

{
  check_magic_value_10435846((void *)0x8001e2e0/*SDRAM*/);
  return;
}

/* @k10d copy_32_bytes_to_dat_block @ 0x10435aa0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 32 bytes from a source buffer to a destination buffer in a loop.
 * summary:
 *   The function iterates 16 times, copying 4-byte words from the address 0x1000c4d4 (plus
 *   offset) to the address 0x1000c4d4 - 0x7ffe1d24 (plus offset). This results in a total
 *   of 64 bytes being copied from the source region to the destination region. No callees
 *   are invoked, and the specific roles of the source and destination memory regions are
 *   not determinable from the pseudocode alone.
 * @end */

void copy_32_bytes_to_dat_block(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1d24) = *(uint32_t *)(iVar2 + 0x1000c4d4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435ab8 @ 0x10435ab8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_dat_block 0x10435aa0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10435ab8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1d24) = *(uint32_t *)(iVar2 + 0x100060bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435ad0 @ 0x10435ad0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_dat_block 0x10435aa0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435ad0(void)

{
  return 0x8001e2e0/*SDRAM*/;
}

/* @k10d FUN_10435ad8 @ 0x10435ad8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_dat_block 0x10435aa0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435ad8(void)

{
  return 0x100060c0/*ROM*/;
}

/* @k10d return_0x20_stub_10435ae0 @ 0x10435ae0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_dat_block 0x10435aa0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10435ae0(void)

{
  return 0x20;
}

/* @k10d return_sram_address_10435ae4 @ 0x10435ae4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_sram_address_10435ae4(void)

{
  return 0x8001e2e0/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_10435afc @ 0x10435afc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2e0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes set_four_boolean_flags with the
 *   constant 0x8001e2e0. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address is unknown.
 * @end */

void call_helper_with_sram_address_10435afc(uint32_t param_x0, uint32_t param_x1)
{
  set_four_boolean_flags(0x8001e2e0/*SDRAM*/,(int *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435b0a @ 0x10435b0a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e2e0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes collect_four_boolean_flags with the
 *   constant 0x8001e2e0. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address is not determinable from this
 *   pseudocode alone.
 * @end */

void call_helper_with_sram_address_10435b0a(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_boolean_flags((void *)(0x8001e2e0/*SDRAM*/),(uint *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10435b18 @ 0x10435b18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10435b18(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_to_word_10435b2a @ 0x10435b2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_to_word_10435b2a(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10435b3e @ 0x10435b3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10435b3e(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d store_value_at_offset_four_10435b50 @ 0x10435b50
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument to the memory location at offset 4 of the first argument.
 * summary:
 *   The function performs a single 32-bit store operation, writing param_2 to the address
 *   param_1 + 4. It has no callees and no other side effects. The specific role of the data
 *   structure being modified is not determinable from the pseudocode alone.
 * @end */

void store_value_at_offset_four_10435b50(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d get_field_at_offset_four_10435b56 @ 0x10435b56
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 4 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 32-bit memory read from the address param_1 + 4 and
 *   returns it. It has no callees and no side effects. The specific meaning of the field at
 *   offset 4 cannot be determined from this code alone.
 * @end */

uint32_t get_field_at_offset_four_10435b56(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d copy_first_word_to_offset_four @ 0x10435b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_first_word_to_offset_four(int param_1,uint32_t *param_2)

{
  *(uint32_t *)(param_1 + 4) = *param_2;
  return;
}

/* @k10d copy_field_at_offset_four @ 0x10435b68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t copy_field_at_offset_four(int param_1,uint32_t *param_2)

{
  *param_2 = *(uint32_t *)(param_1 + 4);
  return 1;
}

/* @k10d cls_1059f6cc_new @ 0x10435b72
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f6cc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f6cc (vtable 0x1059f6cc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f6cc; returns param_1
 * @end */

cls_105ab830 * cls_1059f6cc_new(cls_1059f6cc *this)

{
  if ((this != 0) ||
     (this = (cls_1059f6cc *)heap_alloc((void *)4), this != 0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f6cc/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f6cc_delete @ 0x10435ba6
 * name: verified (structural evidence: stores vtable 0x1059f6cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f6cc (vtable 0x1059f6cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f6cc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f6cc_delete(cls_1059f6cc *param_1,uint param_2)

{
  if (param_1 != (cls_1059f6cc *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1059f6cc/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_constant_arg_10435bdc @ 0x10435bdc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x10435b18.
 * summary:
 *   The function performs no local computation; it simply invokes
 *   check_magic_value_10435b18 with the immediate value 0x10006240 and returns. No other
 *   side effects or globals are touched in this function.
 * @end */

void call_helper_with_constant_arg_10435bdc(void)

{
  check_magic_value_10435b18((void *)0x10006240/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10435bea @ 0x10435bea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e320 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes write_fill_pattern_to_word_10435b2a with
 *   the constant 0x8001e320. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure, buffer, or state
 *   object in main memory. No other operations or side effects are visible in this function
 *   itself.
 * @end */

void call_helper_with_sram_address_10435bea(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_to_word_10435b2a((void *)0x8001e320/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435bf8 @ 0x10435bf8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e320 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes check_magic_value_10435b3e with a fixed
 *   pointer to SDRAM (0x8001e320). It has no other logic, local variables, or side effects.
 *   The specific role of the helper and the data at that address are unknown.
 * @end */

void call_helper_with_sram_address_10435bf8(void)

{
  check_magic_value_10435b3e((void *)0x8001e320/*SDRAM*/);
  return;
}

/* @k10d copy_32_bytes_from_rom_10435c06 @ 0x10435c06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_32_bytes_from_rom_10435c06(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1ce4) = *(uint32_t *)(iVar2 + 0x1000c654/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435c1e @ 0x10435c1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10435c06 0x10435c06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10435c1e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1ce4) = *(uint32_t *)(iVar2 + 0x1000623c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435c36 @ 0x10435c36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10435c06 0x10435c06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435c36(void)

{
  return 0x8001e320/*SDRAM*/;
}

/* @k10d FUN_10435c3e @ 0x10435c3e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10435c06 0x10435c06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435c3e(void)

{
  return 0x10006240/*ROM*/;
}

/* @k10d return_0x20_stub_10435c46 @ 0x10435c46
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10435c06 0x10435c06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10435c46(void)

{
  return 0x20;
}

/* @k10d return_sram_address_0x8001e320 @ 0x10435c4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_sram_address_0x8001e320(void)

{
  return 0x8001e320/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_10435c62 @ 0x10435c62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e320 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes copy_first_word_to_offset_four with
 *   the constant 0x8001e320. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure or buffer in main
 *   memory. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435c62(uint32_t param_x0, uint32_t param_x1)
{
  copy_first_word_to_offset_four(0x8001e320/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435c70 @ 0x10435c70
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e320 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes copy_field_at_offset_four with the
 *   constant 0x8001e320. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure or buffer in main
 *   memory. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435c70(uint32_t param_x0, uint32_t param_x1)
{
  copy_field_at_offset_four(0x8001e320/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10435c7e @ 0x10435c7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10435c7e(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_10435c90 @ 0x10435c90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_10435c90(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10435ca4 @ 0x10435ca4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10435ca4(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d FUN_10435d02 @ 0x10435d02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d02(int param_1)

{
  return *(uint16_t *)(param_1 + 4);
}

/* @k10d FUN_10435d08 @ 0x10435d08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d08(int param_1)

{
  return *(uint16_t *)(param_1 + 6);
}

/* @k10d FUN_10435d10 @ 0x10435d10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d10(int param_1)

{
  return *(uint16_t *)(param_1 + 8);
}

/* @k10d FUN_10435d18 @ 0x10435d18
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d18(int param_1)

{
  return *(uint16_t *)(param_1 + 10);
}

/* @k10d FUN_10435d20 @ 0x10435d20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d20(int param_1)

{
  return *(uint16_t *)(param_1 + 0xc);
}

/* @k10d FUN_10435d28 @ 0x10435d28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d28(int param_1)

{
  return *(uint16_t *)(param_1 + 0xe);
}

/* @k10d FUN_10435d30 @ 0x10435d30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d30(int param_1)

{
  return *(uint16_t *)(param_1 + 0x10);
}

/* @k10d FUN_10435d38 @ 0x10435d38
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d38(int param_1)

{
  return *(uint16_t *)(param_1 + 0x12);
}

/* @k10d FUN_10435d40 @ 0x10435d40
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d40(int param_1)

{
  return *(uint16_t *)(param_1 + 0x14);
}

/* @k10d FUN_10435d48 @ 0x10435d48
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d48(int param_1)

{
  return *(uint16_t *)(param_1 + 0x16);
}

/* @k10d FUN_10435d50 @ 0x10435d50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_magic_value_10435ca4 0x10435ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10435d50(int param_1)

{
  return *(uint16_t *)(param_1 + 0x18);
}

/* @k10d convert_32bit_words_to_16bit_array @ 0x10435d58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void convert_32bit_words_to_16bit_array(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = 0;
  iVar2 = 0;
  param_1 = param_1 + 4;
  iVar3 = 8;
  do {
    iVar4 = iVar3;
    *(short *)(param_1 + iVar1) = (short)*(uint32_t *)(param_2 + iVar2);
    *(short *)(param_1 + iVar1 + 2) = (short)*(uint32_t *)(param_2 + iVar2 + 4);
    *(short *)(param_1 + iVar1 + 4) = (short)*(uint32_t *)(param_2 + iVar2 + 8);
    iVar2 = iVar2 + 0xc;
    iVar3 = iVar4 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar3);
  iVar4 = iVar4 + -1;
  do {
    *(short *)(param_1 + iVar1) = (short)*(uint32_t *)(param_2 + iVar2);
    iVar2 = iVar2 + 4;
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar4);
  return;
}

/* @k10d convert_11_to_16_bit_words @ 0x10435da0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Converts a packed array of 11-bit values into an array of 16-bit words.
 * summary:
 *   The function takes a source pointer (param_1) and a destination pointer (param_2). It
 *   skips the first 4 bytes of the source (likely a header or alignment padding) and then
 *   reads 11-bit values from the source, writing them as 16-bit unsigned integers to the
 *   destination. It processes 8 values in a first loop and 1 value in a second loop,
 *   totaling 9 values. It returns the constant 0xb (11), likely indicating the bit-width of
 *   the source data or the number of elements processed.
 * @end */

uint32_t convert_11_to_16_bit_words(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = 0;
  iVar2 = 0;
  param_1 = param_1 + 4;
  iVar3 = 8;
  do {
    iVar4 = iVar3;
    *(uint *)(param_2 + iVar1) = (uint)*(ushort *)(param_1 + iVar2);
    *(uint *)(param_2 + iVar1 + 4) = (uint)*(ushort *)(param_1 + iVar2 + 2);
    *(uint *)(param_2 + iVar1 + 8) = (uint)*(ushort *)(param_1 + iVar2 + 4);
    iVar2 = iVar2 + 6;
    iVar3 = iVar4 + -3;
    iVar1 = iVar1 + 0xc;
  } while (-1 < iVar3);
  iVar4 = iVar4 + -1;
  do {
    *(uint *)(param_2 + iVar1) = (uint)*(ushort *)(param_1 + iVar2);
    iVar2 = iVar2 + 2;
    iVar4 = iVar4 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar4);
  return 0xb;
}

/* @k10d cls_1059f734_new @ 0x10435dea
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f734; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f734 (vtable 0x1059f734, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f734; returns param_1
 * @end */

cls_105ab830 * cls_1059f734_new(cls_1059f734 *this)

{
  if ((this != (cls_1059f734 *)0x0) ||
     (this = (cls_1059f734 *)heap_alloc((void *)4), this != (cls_1059f734 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f734/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f734_delete @ 0x10435e1e
 * name: verified (structural evidence: stores vtable 0x1059f734 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f734 (vtable 0x1059f734): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f734 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f734_delete(cls_1059f734 *param_1,uint param_2)

{
  if (param_1 != (cls_1059f734 *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_1059f734/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_10435e54 @ 0x10435e54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address constant as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10435c7e, passing the constant
 *   0x10006140. No other operations, loops, or state modifications are visible in the
 *   pseudocode. The role of the callee and the meaning of the constant are not determinable
 *   from the provided information.
 * @end */

void call_single_address_helper_10435e54(void)

{
  check_magic_value_10435c7e((void *)0x10006140/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10435e62 @ 0x10435e62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e360 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_word_10435c90 with
 *   the constant 0x8001e360. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435e62(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10435c90((void*)0x8001e360/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435e70 @ 0x10435e70
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10435ca4, providing the
 *   constant 0x8001e360 (within the SDRAM region) as the first argument. It then returns
 *   immediately. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435e70(void)

{
  check_magic_value_10435ca4((void *)0x8001e360/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_to_dat_block_10435e7e @ 0x10435e7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_to_dat_block_10435e7e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1ca4) = *(uint32_t *)(iVar2 + 0x1000c554/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435e96 @ 0x10435e96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10435e7e 0x10435e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10435e96(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1ca4) = *(uint32_t *)(iVar2 + 0x1000613c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435eae @ 0x10435eae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10435e7e 0x10435e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435eae(void)

{
  return 0x8001e360/*SDRAM*/;
}

/* @k10d FUN_10435eb6 @ 0x10435eb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10435e7e 0x10435e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435eb6(void)

{
  return 0x10006140/*ROM*/;
}

/* @k10d return_0x20_stub_10435ebe @ 0x10435ebe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10435e7e 0x10435e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10435ebe(void)

{
  return 0x20;
}

/* @k10d FUN_10435ec2 @ 0x10435ec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10435e7e 0x10435e7e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435ec2(void)

{
  return 0x8001e360/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_10435eda @ 0x10435eda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function passes the constant 0x8001e360 (within the SDRAM region) to
 *   convert_32bit_words_to_16bit_array and returns. No other operations or side effects are
 *   visible in this wrapper.
 * @end */

void call_helper_with_sram_address_10435eda(uint32_t param_x0, uint32_t param_x1)
{
  convert_32bit_words_to_16bit_array(0x8001e360/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435ee8 @ 0x10435ee8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to convert_11_to_16_bit_words, passing the constant
 *   0x8001e360 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   callee is unknown, so the behavior is described mechanically as a wrapper around that
 *   call.
 * @end */

void call_helper_with_sram_address_10435ee8(uint32_t param_x0, uint32_t param_x1)
{
  convert_11_to_16_bit_words(0x8001e360/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d cls_1059f79c_new @ 0x10435ef6
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f79c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f79c (vtable 0x1059f79c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f79c; returns param_1
 * @end */

cls_105ab830 * cls_1059f79c_new(cls_1059f79c *this)

{
  if ((this != (cls_1059f79c *)0x0) ||
     (this = (cls_1059f79c *)heap_alloc((void *)4), this != (cls_1059f79c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f79c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f79c_delete @ 0x10435f2a
 * name: verified (structural evidence: stores vtable 0x1059f79c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f79c (vtable 0x1059f79c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f79c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f79c_delete(cls_1059f79c *param_1,uint param_2)

{
  if (param_1 != (cls_1059f79c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059f79c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_10435f60 @ 0x10435f60
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address constant as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10435c7e, passing the constant
 *   0x10006180. No other operations, loops, or state modifications are visible in the
 *   pseudocode. The role of the callee and the meaning of the address constant are not
 *   determinable from the provided information.
 * @end */

void call_single_address_helper_10435f60(void)

{
  check_magic_value_10435c7e((void *)0x10006180/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10435f6e @ 0x10435f6e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e3a0 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes write_fill_pattern_word_10435c90 with the
 *   constant 0x8001e3a0. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10435f6e(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10435c90((void *)0x8001e3a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10435f7c @ 0x10435f7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10435ca4, passing the constant
 *   0x8001e3a0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The specific role of the
 *   callee is unknown, so the behavior is described mechanically.
 * @end */

void call_single_helper_with_sram_arg_10435f7c(void)

{
  check_magic_value_10435ca4((void *)0x8001e3a0/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_10435f8a @ 0x10435f8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_10435f8a(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1c64) = *(uint32_t *)(iVar2 + 0x1000c594/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435fa2 @ 0x10435fa2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10435f8a 0x10435f8a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10435fa2(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1c64) = *(uint32_t *)(iVar2 + 0x1000617c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10435fba @ 0x10435fba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10435f8a 0x10435f8a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435fba(void)

{
  return 0x8001e3a0/*SDRAM*/;
}

/* @k10d FUN_10435fc2 @ 0x10435fc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10435f8a 0x10435f8a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10435fc2(void)

{
  return 0x10006180/*ROM*/;
}

/* @k10d return_0x20_stub_10435fca @ 0x10435fca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10435f8a 0x10435f8a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10435fca(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_arg @ 0x10435fe6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to convert_32bit_words_to_16bit_array, passing the
 *   constant 0x8001e3a0 (within the SDRAM region) as the first argument. No other
 *   operations, loops, or state modifications are visible in this function itself. The role
 *   of the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_sram_arg(uint32_t param_x0, uint32_t param_x1)
{
  convert_32bit_words_to_16bit_array(0x8001e3a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10435ff4 @ 0x10435ff4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to convert_11_to_16_bit_words, passing the constant
 *   0x8001e3a0 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   helper and the data at that address are not determined by this code alone.
 * @end */

void call_helper_with_sram_address_10435ff4(uint32_t param_x0, uint32_t param_x1)
{
  convert_11_to_16_bit_words(0x8001e3a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10436002 @ 0x10436002
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436002(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_to_word_10436014 @ 0x10436014
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_to_word_10436014(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10436028 @ 0x10436028
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436028(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_word_to_array @ 0x1043603a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to a specific element of a word array.
 * summary:
 *   The function calculates the address of an element in an array of 16-bit words using
 *   param_1 as the base address and param_2 as the index. It stores the value of param_3 at
 *   the calculated offset. No other side effects or callees are present.
 * @end */

void write_word_to_array(int param_1,int param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 4 + param_2 * 2) = param_3;
  return;
}

/* @k10d read_short_from_array @ 0x104360d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit signed value from an array at a given index.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). It calculates the
 *   offset by multiplying the index by 2 and adding 4, then dereferences the resulting
 *   address as a short integer. It returns the value found at that location. No other side
 *   effects or callees are present.
 * @end */

int read_short_from_array(int param_1,int param_2)

{
  return (int)*(short *)(param_1 + 4 + param_2 * 2);
}

/* @k10d write_fifty_three_shorts @ 0x1043617c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fifty_three_shorts(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int uStack_c;
  
  iVar1 = 0;
  uStack_c = 0x35;
  iVar2 = 0;
  do {
    write_word_to_array(param_1,iVar1,(int)(short)*(uint32_t *)(param_2 + iVar2));
    write_word_to_array(param_1,iVar1 + 1,(int)(short)*(uint32_t *)(param_2 + iVar2 + 4));
    write_word_to_array(param_1,iVar1 + 2,(int)(short)*(uint32_t *)(param_2 + iVar2 + 8));
    iVar1 = iVar1 + 3;
    uStack_c = uStack_c + -1;
    iVar2 = iVar2 + 0xc;
  } while (-1 < uStack_c);
  return;
}

/* @k10d copy_53_words_from_source @ 0x104361d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 53 consecutive 32-bit words from a source buffer into a destination buffer.
 * summary:
 *   Iterates 53 times, calling read_short_from_array to fetch three consecutive words from
 *   param_1 and writing them to param_2. The loop counter is initialized to 0x35 (53) and
 *   decremented each iteration. Returns the constant 0xa2.
 * @end */

uint32_t copy_53_words_from_source(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int uStack_c;
  
  iVar2 = 0;
  uStack_c = 0x35;
  iVar3 = 0;
  do {
    uVar1 = read_short_from_array(param_1,iVar2);
    *(uint32_t *)(param_2 + iVar3) = uVar1;
    uVar1 = read_short_from_array(param_1,iVar2 + 1);
    *(uint32_t *)(param_2 + iVar3 + 4) = uVar1;
    uVar1 = read_short_from_array(param_1,iVar2 + 2);
    *(uint32_t *)(param_2 + iVar3 + 8) = uVar1;
    iVar2 = iVar2 + 3;
    uStack_c = uStack_c + -1;
    iVar3 = iVar3 + 0xc;
  } while (-1 < uStack_c);
  return 0xa2;
}

/* @k10d cls_1059f804_new @ 0x10436220
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f804; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f804 (vtable 0x1059f804, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f804; returns param_1
 * @end */

cls_105ab830 * cls_1059f804_new(cls_1059f804 *this)

{
  if ((this != (cls_1059f804 *)0x0) ||
     (this = (cls_1059f804 *)heap_alloc((void *)4), this != (cls_1059f804 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f804/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f804_delete @ 0x10436254
 * name: verified (structural evidence: stores vtable 0x1059f804 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f804 (vtable 0x1059f804): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f804 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f804_delete(cls_1059f804 *param_1,uint param_2)

{
  if (param_1 != (cls_1059f804 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1059f804/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_1043628a @ 0x1043628a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x104362c0.
 * summary:
 *   The function performs no local computation and simply invokes
 *   check_magic_value_10436002 with the immediate value 0x104362c0. No other side effects
 *   or state changes are visible in this function's own code. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_helper_with_constant_1043628a(void)

{
  check_magic_value_10436002((void *)0x100062c0/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10436298 @ 0x10436298
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e3e0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_to_word_10436014
 *   with the constant 0x8001e3e0. The address 0x8001e3e0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436298(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_to_word_10436014((void*)0x8001e3e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_104362a6 @ 0x104362a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_10436028 with the
 *   constant 0x8001e3e0. The address 0x8001e3e0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_104362a6(void)

{
  check_magic_value_10436028((void *)0x8001e3e0/*SDRAM*/);
  return;
}

/* @k10d copy_160_words_to_dat_block @ 0x104362b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 160 consecutive 32-bit words from a source region to a destination region.
 * summary:
 *   The function performs a simple memory copy of 0x280 bytes (160 words) in a backward
 *   loop. It reads from an address derived from 0x1000c6d4 and writes to an address derived
 *   from 0x7ffe1c24. No callees are present, and the specific roles of the source and
 *   destination memory regions are not determinable from the pseudocode alone.
 * @end */

void copy_160_words_to_dat_block(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x280;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1c24) = *(uint32_t *)(iVar2 + 0x1000c6d4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104362ce @ 0x104362ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_160_words_to_dat_block 0x104362b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104362ce(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x280;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1c24) = *(uint32_t *)(iVar2 + 0x100062bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104362e8 @ 0x104362e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_160_words_to_dat_block 0x104362b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104362e8(void)

{
  return 0x8001e3e0/*SDRAM*/;
}

/* @k10d FUN_104362f0 @ 0x104362f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_160_words_to_dat_block 0x104362b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104362f0(void)

{
  return 0x100062c0/*ROM*/;
}

/* @k10d return_0x140_stub_104362f8 @ 0x104362f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_160_words_to_dat_block 0x104362b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x140_stub_104362f8(void)

{
  return 0x140;
}

/* @k10d call_helper_with_sram_address_10436316 @ 0x10436316
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fifty_three_shorts with the constant
 *   0x8001e3e0. This address falls within the SDRAM region (0x80000000..0x8fffffff) used
 *   for app state and queues. No other operations or side effects are visible in this
 *   function.
 * @end */

void call_helper_with_sram_address_10436316(uint32_t param_x0, uint32_t param_x1)
{
  write_fifty_three_shorts(0x8001e3e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_init_with_sram_address_10436324 @ 0x10436324
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes copy_53_words_from_source with the
 *   constant 0x8001e3e0. The address 0x8001e3e0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the callee is unknown, so the wrapper's purpose is limited to forwarding this
 *   address.
 * @end */

void call_init_with_sram_address_10436324(uint32_t param_x0, uint32_t param_x1)
{
  copy_53_words_from_source(0x8001e3e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10436332 @ 0x10436332
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436332(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_10436344 @ 0x10436344
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_10436344(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10436358 @ 0x10436358
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436358(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d store_value_at_offset_four_1043636a @ 0x1043636a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_four_1043636a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d read_field_at_offset_four_10436370 @ 0x10436370
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_four_10436370(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d forward_param_and_pointer_value @ 0x10436376
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the first argument and the value pointed to by the second argument to a helper
 *   function.
 * summary:
 *   This function acts as a thin wrapper that dereferences the pointer in param_2 and
 *   passes both param_1 and the dereferenced value to store_value_at_offset_four_1043636a.
 *   It has no other side effects or logic. The specific role of the underlying operation is
 *   unknown because the callee is not named.
 * @end */

void forward_param_and_pointer_value(uint32_t param_1,uint32_t *param_2)

{
  store_value_at_offset_four_1043636a(param_1,*param_2);
  return;
}

/* @k10d get_value_and_store_in_out_param @ 0x10436380
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper to get a value, stores it in the pointer argument, and returns 1.
 * summary:
 *   The function calls read_field_at_offset_four_10436370 with no arguments. It stores the
 *   return value of that call into the memory location pointed to by param_2. It then
 *   returns the constant 1. The specific role of read_field_at_offset_four_10436370 is
 *   unknown, so the mechanical behavior is a wrapper that retrieves a value and writes it
 *   to an output parameter.
 * @end */

uint32_t get_value_and_store_in_out_param(uint32_t param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = read_field_at_offset_four_10436370((uint32_t)param_1);
  *param_2 = uVar1;
  return 1;
}

/* @k10d cls_1059f86c_new @ 0x10436392
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f86c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f86c (vtable 0x1059f86c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f86c; returns param_1
 * @end */

cls_105ab830 * cls_1059f86c_new(cls_1059f86c *this)

{
  if ((this != NULL) ||
     (this = (cls_1059f86c *)heap_alloc((void *)4), this != NULL)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f86c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f86c_delete @ 0x104363c6
 * name: verified (structural evidence: stores vtable 0x1059f86c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f86c (vtable 0x1059f86c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f86c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f86c_delete(cls_1059f86c *param_1,uint param_2)

{
  if (param_1 != (cls_1059f86c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059f86c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_address_0x10006040 @ 0x104363fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant address 0x10006040 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes check_magic_value_10436332 with the fixed
 *   parameter 0x10436332. The address 0x10006040 falls within the ROM region
 *   (0x10000000..0x105fffff), suggesting it may point to a data structure or code section
 *   within the firmware image. No other operations or side effects are visible in this
 *   function.
 * @end */

void call_helper_with_address_0x10006040(void)

{
  check_magic_value_10436332((void *)0x10006040/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_1043640a @ 0x1043640a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e660 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_word_10436344 with
 *   the constant 0x8001e660. This address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address is unknown.
 * @end */

void call_helper_with_sram_address_1043640a(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436344((void *)0x8001e660/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10436418 @ 0x10436418
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436358, passing the constant
 *   0x8001e660 (within the SDRAM region) as the first argument. It then returns
 *   immediately. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436418(void)

{
  check_magic_value_10436358((void *)0x8001e660/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_10436426 @ 0x10436426
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_10436426(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe19a4) = *(uint32_t *)(iVar2 + 0x1000c454/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043643e @ 0x1043643e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436426 0x10436426)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1043643e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe19a4) = *(uint32_t *)(iVar2 + 0x1000603c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10436456 @ 0x10436456
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436426 0x10436426)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10436456(void)

{
  return 0x8001e660/*SDRAM*/;
}

/* @k10d FUN_1043645e @ 0x1043645e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436426 0x10436426)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043645e(void)

{
  return 0x10006040/*ROM*/;
}

/* @k10d return_0x20_stub_10436466 @ 0x10436466
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436426 0x10436426)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10436466(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_10436482 @ 0x10436482
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e660 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes forward_param_and_pointer_value with
 *   the constant 0x8001e660. The address 0x8001e660 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure or buffer in main
 *   memory. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436482(uint32_t param_x0, uint32_t param_x1)
{
  forward_param_and_pointer_value(0x8001e660/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10436490 @ 0x10436490
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to get_value_and_store_in_out_param with the
 *   constant 0x8001e660, which lies within the SDRAM region (0x80000000..0x8fffffff). No
 *   other operations, loops, or side effects are visible in the pseudocode. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_sram_address_10436490(uint32_t param_x0, uint32_t param_x1)
{
  get_value_and_store_in_out_param(0x8001e660/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_1043649e @ 0x1043649e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_1043649e(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_104364b0 @ 0x104364b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_104364b0(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_104364c4 @ 0x104364c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_104364c4(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_byte_to_buffer_offset @ 0x10436542
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_byte_to_buffer_offset(int param_1,int param_2,uint8_t param_3)

{
  *(uint8_t *)(param_1 + 4 + param_2) = param_3;
  return;
}

/* @k10d add_four_to_param @ 0x10436886
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int add_four_to_param(int param_1)

{
  return param_1 + 4;
}

/* @k10d read_byte_at_offset_1043688a @ 0x1043688a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_1043688a(int param_1,int param_2)

{
  return *(uint8_t *)(param_1 + 4 + param_2);
}

/* @k10d write_twelve_byte_blocks @ 0x10436b78
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 0x1e 12-byte chunks from param_2 into param_1 via a byte-write helper.
 * summary:
 *   Loops 0x1e times, advancing a source pointer by 0xc each iteration. For each chunk it
 *   calls write_byte_to_buffer_offset three times with consecutive destination offsets and
 *   the low byte of each 4-byte word from param_2. The destination offset (iVar1)
 *   increments by 3 per chunk. The role of write_byte_to_buffer_offset and the DAT globals
 *   are not provided, so the specific subsystem is not determinable.
 * @end */

void write_twelve_byte_blocks(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int uStack_c;
  
  iVar1 = 0;
  uStack_c = 0x1e;
  iVar2 = 0;
  do {
    write_byte_to_buffer_offset(param_1,iVar1,*(uint *)(param_2 + iVar2) & 0xff);
    write_byte_to_buffer_offset(param_1,iVar1 + 1,*(uint *)(param_2 + iVar2 + 4) & 0xff);
    write_byte_to_buffer_offset(param_1,iVar1 + 2,*(uint *)(param_2 + iVar2 + 8) & 0xff);
    iVar1 = iVar1 + 3;
    uStack_c = uStack_c + -1;
    iVar2 = iVar2 + 0xc;
  } while (-1 < uStack_c);
  return;
}

/* @k10d copy_three_word_array @ 0x10436bcc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 30 consecutive 32-bit words from a source buffer into a destination buffer.
 * summary:
 *   Iterates 10 times, calling read_byte_at_offset_1043688a to fetch three consecutive
 *   words from param_1 and writing them to param_2. Returns the constant 0x5d (93). The
 *   callee read_byte_at_offset_1043688a is not named, so the specific data being copied is
 *   unknown.
 * @end */

uint32_t copy_three_word_array(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int uStack_c;
  
  iVar2 = 0;
  uStack_c = 0x1e;
  iVar3 = 0;
  do {
    uVar1 = read_byte_at_offset_1043688a(param_1,iVar2);
    *(uint32_t *)(param_2 + iVar3) = uVar1;
    uVar1 = read_byte_at_offset_1043688a(param_1,iVar2 + 1);
    *(uint32_t *)(param_2 + iVar3 + 4) = uVar1;
    uVar1 = read_byte_at_offset_1043688a(param_1,iVar2 + 2);
    *(uint32_t *)(param_2 + iVar3 + 8) = uVar1;
    iVar2 = iVar2 + 3;
    uStack_c = uStack_c + -1;
    iVar3 = iVar3 + 0xc;
  } while (-1 < uStack_c);
  return 0x5d;
}
