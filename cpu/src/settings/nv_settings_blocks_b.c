/* Target #131A: NvSettingsBlocksB (cls_1059f8d4..cls_1059fc14) verbatim consolidation (138 -> 1).
 * 0x10436c1c..0x10437712 consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_blocks_b.h"
#include "nv_settings_block_base.h"

/* @k10d cls_1059f8d4_new @ 0x10436c1c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f8d4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f8d4 (vtable 0x1059f8d4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f8d4; returns param_1
 * @end */

cls_105ab830 * cls_1059f8d4_new(cls_1059f8d4 *this)

{
  /* If this is NULL, allocate a 4-byte object on the heap. */
  if ((this != (cls_1059f8d4 *)0x0) ||
     (this = (cls_1059f8d4 *)heap_alloc((void *)4), this != (cls_1059f8d4 *)0x0)) {
    /* Base-class constructor, then install the derived vtable at offset 0. */
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f8d4/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f8d4_delete @ 0x10436c50
 * name: verified (structural evidence: stores vtable 0x1059f8d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f8d4 (vtable 0x1059f8d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f8d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f8d4_delete(cls_1059f8d4 *param_1,uint param_2)

{
  if (param_1 != (cls_1059f8d4 *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_1059f8d4/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_10436c86 @ 0x10436c86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed 32-bit constant argument.
 * summary:
 *   The function performs a single call to check_magic_value_1043649e, passing the constant
 *   0x100061c0 as the first argument. No other operations, loops, or state modifications
 *   are visible in the pseudocode. The role of the callee and the meaning of the constant
 *   are not determinable from the provided information.
 * @end */

void call_single_helper_with_constant_10436c86(void)

{
  check_magic_value_1043649e((void *)0x100061c0/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10436c94 @ 0x10436c94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_104364b0, passing the
 *   constant 0x8001e6a0 (within the SDRAM region) as the first argument. No other
 *   operations, loops, or state modifications are visible in this function itself. The role
 *   of the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_sram_address_10436c94(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_104364b0((void *)0x8001e6a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10436ca2 @ 0x10436ca2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_104364c4 with the
 *   constant 0x8001e6a0. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436ca2(void)

{
  check_magic_value_104364c4((void *)0x8001e6a0/*SDRAM*/);
  return;
}

/* @k10d copy_32_bytes_to_sram @ 0x10436cb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_32_bytes_to_sram(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x80;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1964) = *(uint32_t *)(iVar2 + 0x1000c5d4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10436cc8 @ 0x10436cc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_sram 0x10436cb0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10436cc8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x80;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1964) = *(uint32_t *)(iVar2 + 0x100061bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10436ce0 @ 0x10436ce0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_sram 0x10436cb0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10436ce0(void)

{
  return 0x8001e6a0/*SDRAM*/;
}

/* @k10d FUN_10436ce8 @ 0x10436ce8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_sram 0x10436cb0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10436ce8(void)

{
  return 0x100061c0/*ROM*/;
}

/* @k10d return_0x40_stub_10436cf0 @ 0x10436cf0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_to_sram 0x10436cb0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x40_stub_10436cf0(void)

{
  return 0x40;
}

/* @k10d return_sram_address_10436cf4 @ 0x10436cf4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_sram_address_10436cf4(void)

{
  return 0x8001e6a0/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_10436d0c @ 0x10436d0c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e6a0 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes write_twelve_byte_blocks with the constant
 *   argument 0x8001e6a0. The address 0x8001e6a0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436d0c(uint32_t param_x0, uint32_t param_x1)
{
  write_twelve_byte_blocks(0x8001e6a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10436d1a @ 0x10436d1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to copy_three_word_array with the constant
 *   0x8001e6a0. This address falls within the SDRAM region (0x80000000..0x8fffffff) used
 *   for app state and data structures. No other operations or side effects are visible in
 *   this function.
 * @end */

void call_helper_with_sram_address_10436d1a(uint32_t param_x0, uint32_t param_x1)
{
  copy_three_word_array(0x8001e6a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10436d28 @ 0x10436d28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436d28(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_10436d3a @ 0x10436d3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_10436d3a(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10436d4e @ 0x10436d4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436d4e(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d store_value_at_offset_four_10436d60 @ 0x10436d60
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the memory location at offset 4 of the first argument.
 * summary:
 *   The function performs a single 32-bit store operation, writing param_2 to the address
 *   param_1 + 4. It has no callees and no other side effects. The specific role of the data
 *   structure being modified is not determinable from the provided pseudocode and caller
 *   addresses.
 * @end */

void store_value_at_offset_four_10436d60(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d store_value_at_offset_8_10436d66 @ 0x10436d66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_8_10436d66(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d store_value_at_offset_0xc_10436d6c @ 0x10436d6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0xc_10436d6c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0xc) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x10_10436d72 @ 0x10436d72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x10_10436d72(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x14 @ 0x10436d78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x14(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  return;
}

/* @k10d read_field_at_offset_four_10436d7e @ 0x10436d7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_four_10436d7e(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d read_field_at_offset_8_10436d84 @ 0x10436d84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_8_10436d84(int param_1)

{
  return *(uint32_t *)(param_1 + 8);
}

/* @k10d get_offset_c_from_struct @ 0x10436d8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 0xc of the structure pointed to by param_1.
 * summary:
 *   This is a trivial accessor function that dereferences the pointer in param_1 and
 *   returns the word at offset 0xc. It has no callees and performs no side effects. The
 *   specific role of the data at this offset cannot be determined from the pseudocode
 *   alone.
 * @end */

uint32_t get_offset_c_from_struct(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d get_field_at_offset_0x10_10436d90 @ 0x10436d90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t get_field_at_offset_0x10_10436d90(int param_1)

{
  return *(uint32_t *)(param_1 + 0x10);
}

/* @k10d read_offset_0x14 @ 0x10436d96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t read_offset_0x14(int param_1)

{
  return *(uint32_t *)(param_1 + 0x14);
}

/* @k10d apply_five_params_to_target @ 0x10436d9c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes five consecutive values from an array to five small helper functions, each
 *   receiving the first argument and one array element.
 * summary:
 *   The function takes an identifier (param_1) and a pointer to an array (param_2). It
 *   sequentially calls five adjacent helper functions (store_value_at_offset_four_10436d60
 *   through store_value_at_offset_0x14), passing param_1 and param_2[0] through param_2[4]
 *   respectively. The helpers are unnamed and their specific roles are unknown, but the
 *   pattern suggests applying a set of five parameters to a target object or context.
 * @end */

void apply_five_params_to_target(uint32_t param_1,uint32_t *param_2)

{
  store_value_at_offset_four_10436d60(param_1,*param_2);
  store_value_at_offset_8_10436d66(param_1,param_2[1]);
  store_value_at_offset_0xc_10436d6c(param_1,param_2[2]);
  store_value_at_offset_0x10_10436d72(param_1,param_2[3]);
  store_value_at_offset_0x14(param_1,param_2[4]);
  return;
}

/* @k10d collect_five_property_values @ 0x10436dce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Fills a 5-element array with values returned by five consecutive getter functions.
 * summary:
 *   The function calls read_field_at_offset_four_10436d7e (no args) and four other
 *   functions (read_field_at_offset_8_10436d84, get_offset_c_from_struct,
 *   get_field_at_offset_0x10_10436d90, read_offset_0x14) that each take param_1 as an
 *   argument. It stores the return values sequentially into the array pointed to by param_2
 *   and returns the constant 5. The specific meaning of the values is unknown because the
 *   callees are not named.
 * @end */

uint32_t collect_five_property_values(uint32_t param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = read_field_at_offset_four_10436d7e((uint32_t)param_1);
  *param_2 = uVar1;
  uVar1 = read_field_at_offset_8_10436d84(param_1);
  param_2[1] = uVar1;
  uVar1 = get_offset_c_from_struct(param_1);
  param_2[2] = uVar1;
  uVar1 = get_field_at_offset_0x10_10436d90(param_1);
  param_2[3] = uVar1;
  uVar1 = read_offset_0x14(param_1);
  param_2[4] = uVar1;
  return 5;
}

/* @k10d cls_1059f93c_new @ 0x10436e02
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f93c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f93c (vtable 0x1059f93c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f93c; returns param_1
 * @end */

cls_105ab830 * cls_1059f93c_new(cls_1059f93c *this)

{
  if ((this != (cls_1059f93c *)0x0) ||
     (this = (cls_1059f93c *)heap_alloc((void *)4), this != (cls_1059f93c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f93c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059f93c_delete @ 0x10436e36
 * name: verified (structural evidence: stores vtable 0x1059f93c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f93c (vtable 0x1059f93c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f93c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f93c_delete(cls_1059f93c *param_1,uint param_2)

{
  if (param_1 != (cls_1059f93c *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1059f93c/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_init_with_rodata_ptr @ 0x10436e6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing a pointer to a ROM data block at 0x10006000.
 * summary:
 *   The function performs one call to check_magic_value_10436d28 with the address of
 *   DAT_10006000 as its sole argument. No other operations, loops, or state changes are
 *   visible in this function itself. The role of the callee and the data block are not
 *   provided, so the specific subsystem cannot be determined.
 * @end */

void call_init_with_rodata_ptr(void)

{
  check_magic_value_10436d28(&DAT_10006000/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10436e7a @ 0x10436e7a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function passes the constant 0x8001e720 (within the SDRAM region) to
 *   write_fill_pattern_word_10436d3a and returns. No other operations or side effects are
 *   visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436e7a(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436d3a((void *)0x8001e720/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10436e88 @ 0x10436e88
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e720 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_10436d4e with the
 *   constant 0x8001e720. The address 0x8001e720 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure, buffer, or state
 *   object in main memory. No other operations or side effects are visible in this function
 *   itself.
 * @end */

void call_helper_with_sram_address_10436e88(void)

{
  check_magic_value_10436d4e((void *)0x8001e720/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_10436e96 @ 0x10436e96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_10436e96(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe18e4) = *(uint32_t *)(iVar2 + 0x1000c414/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10436eae @ 0x10436eae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436e96 0x10436e96)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10436eae(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe18e4) = *(uint32_t *)(iVar2 + 0x10005ffc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10436ec6 @ 0x10436ec6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436e96 0x10436e96)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10436ec6(void)

{
  return 0x8001e720/*SDRAM*/;
}

/* @k10d FUN_10436ece @ 0x10436ece
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436e96 0x10436e96)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void * FUN_10436ece(void)

{
  return &DAT_10006000/*ROM*/;
}

/* @k10d return_0x20_stub_10436ed6 @ 0x10436ed6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10436e96 0x10436e96)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10436ed6(void)

{
  return 0x20;
}

/* @k10d return_sram_address_0x8001e720 @ 0x10436eda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the fixed SDRAM address 0x8001e720.
 * summary:
 *   The function is a trivial accessor that returns the constant 0x8001e720, which falls
 *   within the SDRAM region (0x80000000..0x8fffffff). It has no side effects and no
 *   callees. The specific purpose of the data at this address is not determinable from the
 *   function body alone.
 * @end */

uint32_t return_sram_address_0x8001e720(void)

{
  return 0x8001e720/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_10436ef2 @ 0x10436ef2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to apply_five_params_to_target with the constant
 *   0x8001e720, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or state modifications are visible in this function. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_sram_address_10436ef2(uint32_t param_x0, uint32_t param_x1)
{
  apply_five_params_to_target(0x8001e720/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10436f00 @ 0x10436f00
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function is a one-line wrapper that invokes collect_five_property_values with the
 *   constant 0x8001e720. This address falls within the SDRAM region
 *   (0x80000000..0x8fffffff) used for app state and queues. No other operations or side
 *   effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10436f00(uint32_t param_x0, uint32_t param_x1)
{
  collect_five_property_values(0x8001e720/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_sentinel_10436f0e @ 0x10436f0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_sentinel_10436f0e(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_10436f20 @ 0x10436f20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_10436f20(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_10436f34 @ 0x10436f34
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10436f34(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d store_value_at_offset_four_10436f46 @ 0x10436f46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument to the memory location four bytes after the first argument.
 * summary:
 *   The function performs a single 32-bit store operation, writing param_2 to the address
 *   param_1 + 4. It has no other side effects or conditional logic. The specific role of
 *   the data structure being modified is not determinable from the pseudocode alone.
 * @end */

void store_value_at_offset_four_10436f46(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d store_value_at_offset_eight_10436f4c @ 0x10436f4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_eight_10436f4c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d store_value_at_offset_0xc_10436f52 @ 0x10436f52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0xc_10436f52(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0xc) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x10_10436f58 @ 0x10436f58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x10_10436f58(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d get_field_at_offset_four_10436f5e @ 0x10436f5e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 4 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 32-bit memory read from the address param_1 + 4 and
 *   returns it. It has no callees and no side effects. The specific role of the field at
 *   offset 4 cannot be determined from this code alone.
 * @end */

uint32_t get_field_at_offset_four_10436f5e(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d get_field_at_offset_8_10436f64 @ 0x10436f64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t get_field_at_offset_8_10436f64(int param_1)

{
  return *(uint32_t *)(param_1 + 8);
}

/* @k10d get_field_at_offset_0xc @ 0x10436f6a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 0xc of the object pointed to by param_1.
 * summary:
 *   The function performs a single memory read from param_1 + 0xc and returns it in r4. It
 *   has no callees and no side effects. The semantic role of the field at offset 0xc cannot
 *   be determined from this code alone.
 * @end */

uint32_t get_field_at_offset_0xc(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d get_field_at_offset_0x10_10436f70 @ 0x10436f70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t get_field_at_offset_0x10_10436f70(int param_1)

{
  return *(uint32_t *)(param_1 + 0x10);
}

/* @k10d apply_four_param_values @ 0x10436f76
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Applies four consecutive values from a parameter array to an object via four helper
 *   calls.
 * summary:
 *   The function takes an object pointer (param_1) and a pointer to an array of four 32-bit
 *   values (param_2). It sequentially calls four distinct helper functions
 *   (store_value_at_offset_four_10436f46, store_value_at_offset_eight_10436f4c,
 *   store_value_at_offset_0xc_10436f52, store_value_at_offset_0x10_10436f58), passing the
 *   object and each successive array element as arguments. This pattern suggests a batch
 *   update or configuration routine where multiple properties are set at once.
 * @end */

void apply_four_param_values(uint32_t param_1,uint32_t *param_2)

{
  store_value_at_offset_four_10436f46(param_1,*param_2);
  store_value_at_offset_eight_10436f4c(param_1,param_2[1]);
  store_value_at_offset_0xc_10436f52(param_1,param_2[2]);
  store_value_at_offset_0x10_10436f58(param_1,param_2[3]);
  return;
}

/* @k10d collect_four_status_values @ 0x10436fa0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls four small getter functions and stores their return values into a four-element
 *   output array.
 * summary:
 *   The function invokes get_field_at_offset_four_10436f5e (no args),
 *   get_field_at_offset_8_10436f64, get_field_at_offset_0xc, and
 *   get_field_at_offset_0x10_10436f70 (each taking param_1), writing the results
 *   sequentially into param_2[0] through param_2[3]. It returns the constant 4, likely
 *   indicating the number of values populated. The specific meaning of the four values is
 *   unknown because the callees are unnamed and their behavior is not provided.
 * @end */

uint32_t collect_four_status_values(uint32_t param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_field_at_offset_four_10436f5e((uint32_t)param_1);
  *param_2 = uVar1;
  uVar1 = get_field_at_offset_8_10436f64(param_1);
  param_2[1] = uVar1;
  uVar1 = get_field_at_offset_0xc(param_1);
  param_2[2] = uVar1;
  uVar1 = get_field_at_offset_0x10_10436f70(param_1);
  param_2[3] = uVar1;
  return 4;
}

/* @k10d cls_1059f9a4_new @ 0x10436fcc
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059f9a4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f9a4 (vtable 0x1059f9a4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059f9a4; returns param_1
 * @end */

cls_105ab830 * cls_1059f9a4_new(cls_1059f9a4 *this)
{
    if (this != NULL || (this = (cls_1059f9a4 *)heap_alloc((void *)4), this != NULL)) {
        nv_settings_block_base_new((NvSettingsBlockBase *)this);
        ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059f9a4;
    }
    return (cls_105ab830 *)this;
}

/* @k10d cls_1059f9a4_delete @ 0x10437000
 * name: verified (structural evidence: stores vtable 0x1059f9a4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f9a4 (vtable 0x1059f9a4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f9a4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059f9a4_delete(cls_1059f9a4 *param_1,uint param_2)

{
  if (param_1 != (cls_1059f9a4 *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_1059f9a4/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_10437036 @ 0x10437036
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant argument 0x10436f0e.
 * summary:
 *   The function consists of a single call to check_magic_sentinel_10436f0e, passing the
 *   constant 0x10006580 as its argument. No other operations, local variables, or side
 *   effects are visible in the pseudocode. The role of the callee is unknown, so the
 *   overall purpose cannot be determined beyond this single invocation.
 * @end */

void call_single_helper_with_constant_10437036(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006580/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10437044 @ 0x10437044
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e760 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_word_10436f20 with
 *   the constant 0x8001e760. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10437044(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e760/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437052 @ 0x10437052
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e760 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437052(void)

{
  check_magic_value_10436f34((void *)0x8001e760/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_to_dat_block_10437060 @ 0x10437060
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_to_dat_block_10437060(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe18a4) = *(uint32_t *)(iVar2 + 0x1000c994/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437078 @ 0x10437078
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437060 0x10437060)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437078(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe18a4) = *(uint32_t *)(iVar2 + 0x1000657c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437090 @ 0x10437090
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437060 0x10437060)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437090(void)

{
  return 0x8001e760/*SDRAM*/;
}

/* @k10d FUN_10437098 @ 0x10437098
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437060 0x10437060)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437098(void)

{
  return 0x10006580/*ROM*/;
}

/* @k10d return_0x20_stub_104370a0 @ 0x104370a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437060 0x10437060)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104370a0(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_104370bc @ 0x104370bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e760 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes apply_four_param_values with the
 *   constant 0x8001e760. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address are unknown, so the function's broader
 *   purpose cannot be determined.
 * @end */

void call_helper_with_sram_address_104370bc(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e760/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_104370ca @ 0x104370ca
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to collect_four_status_values with the constant
 *   0x8001e760, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or state modifications are visible in this function. The specific
 *   role of the helper or the data at that address is not determinable from this pseudocode
 *   alone.
 * @end */

void call_helper_with_sram_address_104370ca(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e760/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fa0c_new @ 0x104370d8
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fa0c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fa0c (vtable 0x1059fa0c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fa0c; returns param_1
 * @end */

cls_105ab830 * cls_1059fa0c_new(cls_1059fa0c *this)

{
  if ((this != NULL) ||
     (this = (cls_1059fa0c *)heap_alloc((void *)4), this != NULL)) {
    cls_105ab830 *base = (cls_105ab830 *)this;
    nv_settings_block_base_new((NvSettingsBlockBase *)base);
    base->field_0x0 = (uint32_t)&DAT_1059fa0c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fa0c_delete @ 0x1043710c
 * name: verified (structural evidence: stores vtable 0x1059fa0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fa0c (vtable 0x1059fa0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fa0c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fa0c_delete(cls_1059fa0c *param_1,uint param_2)

{
  if (param_1 != (cls_1059fa0c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fa0c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_10437142 @ 0x10437142
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x10436f0e.
 * summary:
 *   The function performs no local computation and simply invokes
 *   check_magic_sentinel_10436f0e with the immediate value 0x100065c0. No other side
 *   effects or state changes are visible in this wrapper.
 * @end */

void call_single_helper_with_constant_10437142(void)

{
  check_magic_sentinel_10436f0e((void *)0x100065c0/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437150 @ 0x10437150
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e7a0 (within the SDRAM region) as the first argument. It returns
 *   immediately after the call completes. No other operations or side effects are visible
 *   in this function itself.
 * @end */

void call_single_helper_with_sram_arg_10437150(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e7a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043715e @ 0x1043715e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e7a0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043715e(void)

{
  check_magic_value_10436f34((void *)0x8001e7a0/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_to_dat_block_1043716c @ 0x1043716c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_to_dat_block_1043716c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1864) = *(uint32_t *)(iVar2 + 0x1000c9d4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437184 @ 0x10437184
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043716c 0x1043716c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437184(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1864) = *(uint32_t *)(iVar2 + 0x100065bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043719c @ 0x1043719c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043716c 0x1043716c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043719c(void)

{
  return 0x8001e7a0/*SDRAM*/;
}

/* @k10d FUN_104371a4 @ 0x104371a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043716c 0x1043716c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104371a4(void)

{
  return 0x100065c0/*ROM*/;
}

/* @k10d return_0x20_stub_104371ac @ 0x104371ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043716c 0x1043716c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104371ac(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_104371c8 @ 0x104371c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e7a0 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104371c8(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e7a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_104371d6 @ 0x104371d6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e7a0 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   callee is unknown, so the behavior is described mechanically.
 * @end */

void call_single_helper_with_sram_arg_104371d6(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e7a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fa74_new @ 0x104371e4
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fa74; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fa74 (vtable 0x1059fa74, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fa74; returns param_1
 * @end */

cls_105ab830 * cls_1059fa74_new(cls_1059fa74 *this)

{
  if ((this != (cls_1059fa74 *)0x0) ||
     (this = (cls_1059fa74 *)heap_alloc((void *)4), this != (cls_1059fa74 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fa74/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fa74_delete @ 0x10437218
 * name: verified (structural evidence: stores vtable 0x1059fa74 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fa74 (vtable 0x1059fa74): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fa74 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fa74_delete(cls_1059fa74 *param_1,uint param_2)

{
  if (param_1 != (cls_1059fa74 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fa74/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_address_0x10006600 @ 0x1043724e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x10006600.
 * summary:
 *   The function consists solely of a call to check_magic_sentinel_10436f0e, passing the
 *   constant 0x10006600. The argument falls within the ROM region (0x10000000..0x105fffff),
 *   suggesting it may be a pointer to firmware data or code, but the callee's role is
 *   unknown. No other operations or side effects are visible in this function.
 * @end */

void call_helper_with_address_0x10006600(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006600/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043725c @ 0x1043725c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e7e0 (within the SDRAM region) as its argument. No other operations,
 *   loops, or state modifications are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043725c(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e7e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_1043726a @ 0x1043726a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_10436f34 with the
 *   constant 0x8001e7e0. The address 0x8001e7e0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address are unknown.
 * @end */

void call_helper_with_sram_address_1043726a(void)

{
  check_magic_value_10436f34((void *)0x8001e7e0/*SDRAM*/);
  return;
}

/* @k10d copy_32_bytes_from_rom_10437278 @ 0x10437278
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_32_bytes_from_rom_10437278(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1824) = *(uint32_t *)(iVar2 + 0x1000ca14/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437290 @ 0x10437290
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437278 0x10437278)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437290(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1824) = *(uint32_t *)(iVar2 + 0x100065fc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104372a8 @ 0x104372a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437278 0x10437278)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104372a8(void)

{
  return 0x8001e7e0/*SDRAM*/;
}

/* @k10d FUN_104372b0 @ 0x104372b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437278 0x10437278)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104372b0(void)

{
  return 0x10006600/*ROM*/;
}

/* @k10d return_0x20_stub_104372b8 @ 0x104372b8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437278 0x10437278)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104372b8(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_104372d4 @ 0x104372d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e7e0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104372d4(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e7e0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_104372e2 @ 0x104372e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e7e0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104372e2(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e7e0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fadc_new @ 0x104372f0
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fadc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fadc (vtable 0x1059fadc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fadc; returns param_1
 * @end */

cls_105ab830 * cls_1059fadc_new(cls_1059fadc *this)

{
  if ((this != (cls_1059fadc *)0x0) ||
     (this = (cls_1059fadc *)heap_alloc((void *)4), this != (cls_1059fadc *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fadc/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fadc_delete @ 0x10437324
 * name: verified (structural evidence: stores vtable 0x1059fadc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fadc (vtable 0x1059fadc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fadc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fadc_delete(cls_1059fadc *param_1,uint param_2)

{
  if (param_1 != (cls_1059fadc *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fadc/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_1043735a @ 0x1043735a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address argument.
 * summary:
 *   The function makes one call to check_magic_sentinel_10436f0e, passing the constant
 *   0x10006640 as its sole argument. No other operations, loops, or state changes are
 *   visible in the pseudocode. The role of the callee and the meaning of the address
 *   argument are not determinable from the provided information.
 * @end */

void call_single_address_helper_1043735a(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006640/*ROM*/);
  return;
}

/* @k10d call_single_sdram_address_10437368 @ 0x10437368
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs one call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e820 (within the SDRAM region 0x80000000..0x8fffffff). No other
 *   operations, loops, or side effects are visible in this function itself. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_sdram_address_10437368(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e820/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10437376 @ 0x10437376
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e820 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_10436f34 with the
 *   constant 0x8001e820. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the operation is unknown because the callee's behavior is not described.
 * @end */

void call_helper_with_sram_address_10437376(void)

{
  check_magic_value_10436f34((void *)0x8001e820/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_from_rom_10437384 @ 0x10437384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_from_rom_10437384(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe17e4) = *(uint32_t *)(iVar2 + 0x1000ca54/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043739c @ 0x1043739c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437384 0x10437384)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1043739c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe17e4) = *(uint32_t *)(iVar2 + 0x1000663c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104373b4 @ 0x104373b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437384 0x10437384)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104373b4(void)

{
  return 0x8001e820/*SDRAM*/;
}

/* @k10d FUN_104373bc @ 0x104373bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437384 0x10437384)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104373bc(void)

{
  return 0x10006640/*ROM*/;
}

/* @k10d return_0x20_stub_104373c4 @ 0x104373c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437384 0x10437384)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104373c4(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_104373e0 @ 0x104373e0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as the argument.
 * summary:
 *   The function performs a single call to apply_four_param_values with the constant
 *   0x8001e820, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or state modifications are visible in this function. The specific
 *   role of the helper and the data at that address are not determinable from this
 *   pseudocode alone.
 * @end */

void call_helper_with_sram_address_104373e0(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e820/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_104373ee @ 0x104373ee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e820 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes collect_four_status_values with the
 *   constant 0x8001e820. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the helper and the data at that address is unknown, so the function's broader
 *   purpose cannot be determined.
 * @end */

void call_helper_with_sram_address_104373ee(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e820/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fb44_new @ 0x104373fc
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fb44; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fb44 (vtable 0x1059fb44, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fb44; returns param_1
 * @end */

cls_105ab830 * cls_1059fb44_new(cls_1059fb44 *this)

{
  cls_105ab830 *obj;

  if ((this != NULL) ||
     (this = (cls_1059fb44 *)heap_alloc((void *)4), this != NULL)) {
    obj = (cls_105ab830 *)this;
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    obj->field_0x0 = (uint32_t)&DAT_1059fb44/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fb44_delete @ 0x10437430
 * name: verified (structural evidence: stores vtable 0x1059fb44 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fb44 (vtable 0x1059fb44): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fb44 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fb44_delete(cls_1059fb44 *param_1,uint param_2)

{
  if (param_1 != (cls_1059fb44 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fb44/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_10437466 @ 0x10437466
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit constant argument.
 * summary:
 *   The function performs no local computation and simply calls
 *   check_magic_sentinel_10436f0e, passing the constant 0x10006680 as its sole argument.
 *   The callee's role is unknown, so the specific subsystem or behavior cannot be
 *   determined from this wrapper alone. No other side effects or state changes are visible
 *   in this function.
 * @end */

void call_single_helper_with_constant_10437466(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006680/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10437474 @ 0x10437474
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e860 (within the SDRAM region 0x80000000..0x8fffffff) as the first
 *   argument. No other operations, loops, or state modifications are visible in this
 *   function itself. The role of the callee is unknown, so the specific subsystem or
 *   behavior cannot be determined from this wrapper alone.
 * @end */

void call_helper_with_sram_address_10437474(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e860/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10437482 @ 0x10437482
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e860 (within the SDRAM region) as the first argument. It then returns
 *   immediately. No other operations, loops, or state modifications are visible in this
 *   function itself.
 * @end */

void call_helper_with_sram_address_10437482(void)

{
  check_magic_value_10436f34((void *)0x8001e860/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_from_rom_10437490 @ 0x10437490
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_from_rom_10437490(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe17a4) = *(uint32_t *)(iVar2 + 0x1000ca94/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104374a8 @ 0x104374a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437490 0x10437490)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104374a8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe17a4) = *(uint32_t *)(iVar2 + 0x1000667c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104374c0 @ 0x104374c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437490 0x10437490)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104374c0(void)

{
  return 0x8001e860/*SDRAM*/;
}

/* @k10d FUN_104374c8 @ 0x104374c8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437490 0x10437490)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104374c8(void)

{
  return 0x10006680/*ROM*/;
}

/* @k10d return_0x20_stub_104374d0 @ 0x104374d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437490 0x10437490)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104374d0(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_104374ec @ 0x104374ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e860 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104374ec(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e860/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_104374fa @ 0x104374fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e860 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes collect_four_status_values with the
 *   constant 0x8001e860. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure or buffer in main
 *   memory. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_104374fa(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e860/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fbac_new @ 0x10437508
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fbac; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fbac (vtable 0x1059fbac, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fbac; returns param_1
 * @end */

cls_105ab830 * cls_1059fbac_new(cls_1059fbac *this)

{
  if ((this != 0) ||
     (this = (cls_1059fbac *)heap_alloc((void *)4), this != 0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fbac/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fbac_delete @ 0x1043753c
 * name: verified (structural evidence: stores vtable 0x1059fbac to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fbac (vtable 0x1059fbac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fbac to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fbac_delete(cls_1059fbac *param_1,uint param_2)

{
  if (param_1 != (cls_1059fbac *)0x0) {
    param_1->field_0x0 = (uint32_t)(&DAT_1059fbac/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_address_10437572 @ 0x10437572
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address argument.
 * summary:
 *   The function performs a single call to check_magic_sentinel_10436f0e, passing the
 *   constant 0x100066c0 as its first argument. No other operations, loops, or state
 *   modifications are visible in the pseudocode. The role of the callee and the meaning of
 *   the address argument are not determinable from the provided information.
 * @end */

void call_single_helper_with_address_10437572(void)

{
  check_magic_sentinel_10436f0e((void *)0x100066c0/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10437580 @ 0x10437580
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001e8a0 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_word_10436f20 with
 *   the constant 0x8001e8a0. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), suggesting it points to a data structure or buffer in main
 *   memory. No other operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10437580(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e8a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043758e @ 0x1043758e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e8a0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043758e(void)

{
  check_magic_value_10436f34((void *)0x8001e8a0/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_1043759c @ 0x1043759c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_1043759c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1764) = *(uint32_t *)(iVar2 + 0x1000cad4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104375b4 @ 0x104375b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_1043759c 0x1043759c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104375b4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1764) = *(uint32_t *)(iVar2 + 0x100066bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104375cc @ 0x104375cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_1043759c 0x1043759c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104375cc(void)

{
  return 0x8001e8a0/*SDRAM*/;
}

/* @k10d FUN_104375d4 @ 0x104375d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_1043759c 0x1043759c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104375d4(void)

{
  return 0x100066c0/*ROM*/;
}

/* @k10d return_0x20_stub_104375dc @ 0x104375dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_1043759c 0x1043759c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104375dc(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_104375f8 @ 0x104375f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e8a0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is not
 *   provided, so the specific subsystem or behavior cannot be determined from this wrapper
 *   alone.
 * @end */

void call_single_helper_with_sram_arg_104375f8(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e8a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437606 @ 0x10437606
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e8a0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The specific role of the
 *   callee is unknown, so the behavior is described mechanically as a single indirect call
 *   with a fixed pointer.
 * @end */

void call_single_helper_with_sram_arg_10437606(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e8a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fc14_new @ 0x10437614
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fc14; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fc14 (vtable 0x1059fc14, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fc14; returns param_1
 * @end */

cls_105ab830 * cls_1059fc14_new(cls_1059fc14 *this)

{
  if ((this != (cls_1059fc14 *)0x0) ||
     (this = (cls_1059fc14 *)heap_alloc((void *)4), this != (cls_1059fc14 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fc14/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fc14_delete @ 0x10437648
 * name: verified (structural evidence: stores vtable 0x1059fc14 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fc14 (vtable 0x1059fc14): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fc14 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fc14_delete(cls_1059fc14 *param_1,uint param_2)

{
  if (param_1 != (cls_1059fc14 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fc14/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_argument_helper_1043767e @ 0x1043767e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant argument 0x10006700.
 * summary:
 *   The function consists solely of a call to check_magic_sentinel_10436f0e, passing the
 *   immediate value 0x10006700. No other operations, local variables, or side effects are
 *   visible in this function itself. The role of the callee is unknown, so the specific
 *   subsystem or behavior cannot be determined from this code alone.
 * @end */

void call_single_argument_helper_1043767e(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006700/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043768c @ 0x1043768c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e8e0 (within the SDRAM region) as its argument. No other operations,
 *   loops, or state modifications are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043768c(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e8e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043769a @ 0x1043769a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34 with the constant
 *   0x8001e8e0, which lies in the SDRAM region. No other operations, loops, or state
 *   modifications are visible in the pseudocode. The role of the callee is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043769a(void)

{
  check_magic_value_10436f34((void *)0x8001e8e0/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_from_rom_104376a8 @ 0x104376a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_from_rom_104376a8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1724) = *(uint32_t *)(iVar2 + 0x1000cb14/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104376c0 @ 0x104376c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104376a8 0x104376a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104376c0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1724) = *(uint32_t *)(iVar2 + 0x100066fc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104376d8 @ 0x104376d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104376a8 0x104376a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104376d8(void)

{
  return 0x8001e8e0/*SDRAM*/;
}

/* @k10d FUN_104376e0 @ 0x104376e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104376a8 0x104376a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104376e0(void)

{
  return 0x10006700/*ROM*/;
}

/* @k10d return_0x20_stub_104376e8 @ 0x104376e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104376a8 0x104376a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104376e8(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10437704 @ 0x10437704
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e8e0 (within the SDRAM region 0x80000000..0x8fffffff). No other operations,
 *   loops, or state modifications are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437704(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e8e0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437712 @ 0x10437712
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e8e0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437712(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e8e0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}
