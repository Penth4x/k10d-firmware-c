/* Target #132 Phase A: NvSettingsBlocksC (cls_1059fc7c..cls_105a015c) verbatim consolidation (191 -> 1).
 * 0x10437720..0x10438a4a consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_b.h"
#include "nv_settings_blocks_c.h"
#include "nv_settings_block_base.h"

/* @k10d cls_1059fc7c_new @ 0x10437720
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fc7c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fc7c (vtable 0x1059fc7c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fc7c; returns param_1
 * @end */

cls_105ab830 * cls_1059fc7c_new(cls_1059fc7c *this)

{
  if (this == 0) {
    this = (cls_1059fc7c *)heap_alloc((void *)4);
    if (this == 0) return 0;
  }
  nv_settings_block_base_new((NvSettingsBlockBase *)this);
  ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fc7c/*ROM*/;
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fc7c_delete @ 0x10437754
 * name: verified (structural evidence: stores vtable 0x1059fc7c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fc7c (vtable 0x1059fc7c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fc7c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fc7c_delete(cls_1059fc7c *param_1,uint param_2)

{
  if (param_1 != (cls_1059fc7c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fc7c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_1043778a @ 0x1043778a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address constant as its argument.
 * summary:
 *   The function performs a single call to check_magic_sentinel_10436f0e, passing the
 *   constant 0x10006740. No other operations, loops, or state modifications are visible in
 *   the pseudocode. The role of the callee and the meaning of the constant are not
 *   determinable from the provided information.
 * @end */

void call_single_address_helper_1043778a(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006740/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043779e @ 0x1043779e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e920 (within the SDRAM region) as its argument. No other operations,
 *   loops, or state modifications are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043779e(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e920/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_104377b2 @ 0x104377b2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e920 (an SDRAM address) as the first argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104377b2(void)

{
  check_magic_value_10436f34((void *)0x8001e920/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_from_rom_104377c6 @ 0x104377c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_from_rom_104377c6(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe16e4) = *(uint32_t *)(iVar2 + 0x1000cb54/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104377de @ 0x104377de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104377c6 0x104377c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104377de(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe16e4) = *(uint32_t *)(iVar2 + 0x1000673c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104377f6 @ 0x104377f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104377c6 0x104377c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104377f6(void)

{
  return 0x8001e920/*SDRAM*/;
}

/* @k10d FUN_104377fe @ 0x104377fe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104377c6 0x104377c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104377fe(void)

{
  return 0x10006740/*ROM*/;
}

/* @k10d return_0x20_stub_10437806 @ 0x10437806
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104377c6 0x104377c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437806(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10437822 @ 0x10437822
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e920 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437822(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e920/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437836 @ 0x10437836
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e920 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437836(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e920/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fce4_new @ 0x1043784a
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fce4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fce4 (vtable 0x1059fce4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fce4; returns param_1
 * @end */

cls_105ab830 * cls_1059fce4_new(cls_1059fce4 *this)

{
  if ((this != NULL) ||
     (this = (cls_1059fce4 *)heap_alloc((void *)4), this != NULL)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fce4/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fce4_delete @ 0x1043787e
 * name: verified (structural evidence: stores vtable 0x1059fce4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fce4 (vtable 0x1059fce4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fce4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fce4_delete(cls_1059fce4 *param_1,uint param_2)

{
  if (param_1 != (cls_1059fce4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fce4/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_address_104378b4 @ 0x104378b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address argument.
 * summary:
 *   The function performs a single call to check_magic_sentinel_10436f0e, passing the
 *   constant 0x10006780 as its first argument. No other operations, loops, or state
 *   modifications are visible in the pseudocode. The role of the callee and the meaning of
 *   the address argument are not determinable from the provided information.
 * @end */

void call_single_helper_with_address_104378b4(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006780/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_104378c8 @ 0x104378c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e960 (within the SDRAM region) as its first argument. No other
 *   operations, loops, or state modifications are visible in this function itself. The role
 *   of the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104378c8(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e960/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_104378dc @ 0x104378dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e960 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104378dc(void)

{
  check_magic_value_10436f34((void *)0x8001e960/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_to_sram_104378f0 @ 0x104378f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_to_sram_104378f0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe16a4) = *(uint32_t *)(iVar2 + 0x1000cb94/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437908 @ 0x10437908
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104378f0 0x104378f0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437908(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe16a4) = *(uint32_t *)(iVar2 + 0x1000677c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437920 @ 0x10437920
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104378f0 0x104378f0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437920(void)

{
  return 0x8001e960/*SDRAM*/;
}

/* @k10d FUN_10437928 @ 0x10437928
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104378f0 0x104378f0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437928(void)

{
  return 0x10006780/*ROM*/;
}

/* @k10d return_0x20_stub_10437930 @ 0x10437930
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104378f0 0x104378f0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437930(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_1043794c @ 0x1043794c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to apply_four_param_values with the constant
 *   0x8001e960, which resides in the SDRAM region. It has no other logic, local variables,
 *   or side effects visible in the pseudocode. The role of the callee is unknown, so the
 *   specific camera subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043794c(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e960/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437960 @ 0x10437960
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e960 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437960(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e960/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fd4c_new @ 0x10437974
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fd4c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fd4c (vtable 0x1059fd4c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fd4c; returns param_1
 * @end */

cls_105ab830 * cls_1059fd4c_new(cls_1059fd4c *this)

{
  if ((this != (cls_1059fd4c *)0x0) ||
     (this = (cls_1059fd4c *)heap_alloc((void *)4), this != (cls_1059fd4c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    /* install vtable pointer at offset 0 of the object */
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fd4c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fd4c_delete @ 0x104379a8
 * name: verified (structural evidence: stores vtable 0x1059fd4c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fd4c (vtable 0x1059fd4c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fd4c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fd4c_delete(cls_1059fd4c *param_1,uint param_2)

{
  if (param_1 != (cls_1059fd4c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fd4c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_104379de @ 0x104379de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant argument 0x10436f0e.
 * summary:
 *   The function performs no local computation and has no visible side effects other than
 *   the call to check_magic_sentinel_10436f0e. The callee's role is unknown, so the
 *   specific subsystem cannot be determined. This is a thin wrapper or thunk around the
 *   callee.
 * @end */

void call_single_helper_with_constant_104379de(void)

{
  check_magic_sentinel_10436f0e((void *)0x100067c0/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_104379f2 @ 0x104379f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20 with the
 *   constant 0x8001e9a0, which lies within the SDRAM region (0x80000000..0x8fffffff). No
 *   other operations, loops, or state modifications are visible in this function. The
 *   specific role of the helper and the data at that address are not determinable from this
 *   pseudocode alone.
 * @end */

void call_helper_with_sram_address_104379f2(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e9a0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437a06 @ 0x10437a06
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001e9a0 (an SDRAM address) as the first argument. It then returns immediately. No
 *   other operations, loops, or state modifications are visible in this function itself.
 * @end */

void call_single_helper_with_sram_arg_10437a06(void)

{
  check_magic_value_10436f34((void *)0x8001e9a0/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_from_rom_10437a1a @ 0x10437a1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_from_rom_10437a1a(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1664) = *(uint32_t *)(iVar2 + 0x1000cbd4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437a32 @ 0x10437a32
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437a1a 0x10437a1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437a32(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1664) = *(uint32_t *)(iVar2 + 0x100067bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437a4a @ 0x10437a4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437a1a 0x10437a1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437a4a(void)

{
  return 0x8001e9a0/*SDRAM*/;
}

/* @k10d FUN_10437a52 @ 0x10437a52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437a1a 0x10437a1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437a52(void)

{
  return 0x100067c0/*ROM*/;
}

/* @k10d return_0x20_stub_10437a5a @ 0x10437a5a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_10437a1a 0x10437a1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437a5a(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_10437a76 @ 0x10437a76
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes apply_four_param_values with the
 *   constant 0x8001e9a0. The address falls within the SDRAM region (0x80000000..0x8fffffff)
 *   used for app state and queues. No other operations or side effects are visible in this
 *   function itself.
 * @end */

void call_helper_with_sram_address_10437a76(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e9a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_sdr_address_10437a8a @ 0x10437a8a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with a fixed SDRAM address argument.
 * summary:
 *   The function makes one call to collect_four_status_values, passing the constant
 *   0x8001e9a0, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or side effects are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_sdr_address_10437a8a(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e9a0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fdb4_new @ 0x10437a9e
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fdb4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fdb4 (vtable 0x1059fdb4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fdb4; returns param_1
 * @end */

cls_105ab830 * cls_1059fdb4_new(cls_1059fdb4 *this)

{
  if ((this != (cls_1059fdb4 *)0x0) ||
     (this = (cls_1059fdb4 *)heap_alloc((void *)4), this != (cls_1059fdb4 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fdb4/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fdb4_delete @ 0x10437ad2
 * name: verified (structural evidence: stores vtable 0x1059fdb4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fdb4 (vtable 0x1059fdb4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fdb4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fdb4_delete(cls_1059fdb4 *param_1,uint param_2)

{
  if (param_1 != (cls_1059fdb4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fdb4/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_10437b08 @ 0x10437b08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant address 0x10006800.
 * summary:
 *   The function consists solely of a call to check_magic_sentinel_10436f0e, passing the
 *   fixed value 0x10006800 as its argument. No other operations, loops, or state
 *   modifications are visible in this function. The role of the callee and the meaning of
 *   the address argument are not provided, so the specific subsystem or behavior cannot be
 *   determined.
 * @end */

void call_single_address_helper_10437b08(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006800/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437b1c @ 0x10437b1c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001e9e0 (within the SDRAM region) as its argument. No other operations,
 *   loops, or state modifications are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437b1c(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001e9e0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437b30 @ 0x10437b30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34 with the constant
 *   0x8001e9e0, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or state modifications are visible in the pseudocode. The specific
 *   role of the callee is unknown, so the behavior is described mechanically as a wrapper
 *   around that single call.
 * @end */

void call_single_helper_with_sram_arg_10437b30(void)

{
  check_magic_value_10436f34((void *)0x8001e9e0/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_10437b44 @ 0x10437b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_10437b44(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1624) = *(uint32_t *)(iVar2 + 0x1000cc14/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437b5c @ 0x10437b5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437b44 0x10437b44)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437b5c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1624) = *(uint32_t *)(iVar2 + 0x100067fc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437b74 @ 0x10437b74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437b44 0x10437b44)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437b74(void)

{
  return 0x8001e9e0/*SDRAM*/;
}

/* @k10d FUN_10437b7c @ 0x10437b7c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437b44 0x10437b44)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437b7c(void)

{
  return 0x10006800/*ROM*/;
}

/* @k10d return_0x20_stub_10437b84 @ 0x10437b84
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437b44 0x10437b44)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437b84(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10437ba0 @ 0x10437ba0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001e9e0 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437ba0(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001e9e0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437bb4 @ 0x10437bb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001e9e0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437bb4(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001e9e0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fe1c_new @ 0x10437bc8
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fe1c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fe1c (vtable 0x1059fe1c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fe1c; returns param_1
 * @end */

cls_105ab830 * cls_1059fe1c_new(cls_1059fe1c *this)

{
  if ((this != (cls_1059fe1c *)0x0) ||
     (this = (cls_1059fe1c *)heap_alloc((void *)4), this != (cls_1059fe1c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fe1c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fe1c_delete @ 0x10437bfc
 * name: verified (structural evidence: stores vtable 0x1059fe1c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fe1c (vtable 0x1059fe1c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fe1c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fe1c_delete(cls_1059fe1c *param_1,uint param_2)

{
  if (param_1 != (cls_1059fe1c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fe1c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_constant_10437c32 @ 0x10437c32
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant argument 0x10436f0e.
 * summary:
 *   The function performs no local computation and simply forwards the constant 0x10436f0e
 *   to check_magic_sentinel_10436f0e. No other side effects, memory accesses, or camera-
 *   specific operations are visible in this wrapper. The role of the callee is unknown, so
 *   the wrapper's behavior is described mechanically.
 * @end */

void call_single_helper_with_constant_10437c32(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006840/*ROM*/);
  return;
}

/* @k10d call_init_with_sram_address_10437c46 @ 0x10437c46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_word_10436f20 with
 *   the constant 0x8001ea20. The address 0x8001ea20 falls within the SDRAM region
 *   (0x80000000..0x8fffffff) used for app state, event queues, and task stacks. The
 *   specific role of the helper function is unknown, so the wrapper's purpose is limited to
 *   forwarding this specific memory address to it.
 * @end */

void call_init_with_sram_address_10437c46(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void*)0x8001ea20/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437c5a @ 0x10437c5a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001ea20 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437c5a(void)

{
  check_magic_value_10436f34((void *)0x8001ea20/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_10437c6e @ 0x10437c6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_10437c6e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe15e4) = *(uint32_t *)(iVar2 + 0x1000cc54/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437c86 @ 0x10437c86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437c6e 0x10437c6e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437c86(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe15e4) = *(uint32_t *)(iVar2 + 0x1000683c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437c9e @ 0x10437c9e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437c6e 0x10437c6e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437c9e(void)

{
  return 0x8001ea20/*SDRAM*/;
}

/* @k10d FUN_10437ca6 @ 0x10437ca6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437c6e 0x10437c6e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437ca6(void)

{
  return 0x10006840/*ROM*/;
}

/* @k10d return_0x20_stub_10437cae @ 0x10437cae
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_10437c6e 0x10437c6e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437cae(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10437cca @ 0x10437cca
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001ea20 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437cca(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001ea20/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437cde @ 0x10437cde
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001ea20 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437cde(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001ea20/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059fe84_new @ 0x10437cf2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059fe84; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059fe84 (vtable 0x1059fe84, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059fe84; returns param_1
 * @end */

cls_105ab830 * cls_1059fe84_new(cls_1059fe84 *this)

{
  if ((this != (cls_1059fe84 *)0x0) ||
     (this = (cls_1059fe84 *)heap_alloc((void *)4), this != (cls_1059fe84 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059fe84/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059fe84_delete @ 0x10437d26
 * name: verified (structural evidence: stores vtable 0x1059fe84 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059fe84 (vtable 0x1059fe84): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059fe84 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059fe84_delete(cls_1059fe84 *param_1,uint param_2)

{
  if (param_1 != (cls_1059fe84 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059fe84/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_address_10437d5c @ 0x10437d5c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant argument 0x10436f0e.
 * summary:
 *   The function performs no local computation and simply calls
 *   check_magic_sentinel_10436f0e, passing the constant 0x10006880 as its sole argument. No
 *   other side effects or state changes are visible in this function's own code. The role
 *   of the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_helper_with_address_10437d5c(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006880/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10437d70 @ 0x10437d70
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20 with the
 *   constant 0x8001ea60, which lies within the SDRAM region (0x80000000..0x8fffffff). No
 *   other operations, loops, or state modifications are visible in this function itself.
 *   The specific role of the helper and the data at that address are not determinable from
 *   this pseudocode alone.
 * @end */

void call_helper_with_sram_address_10437d70(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001ea60/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437d84 @ 0x10437d84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001ea60 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The specific role of the
 *   callee is unknown, so the behavior is described mechanically.
 * @end */

void call_single_helper_with_sram_arg_10437d84(void)

{
  check_magic_value_10436f34((void *)0x8001ea60/*SDRAM*/);
  return;
}

/* @k10d copy_32_bytes_from_rom_10437d98 @ 0x10437d98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_32_bytes_from_rom_10437d98(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe15a4) = *(uint32_t *)(iVar2 + 0x1000cc94/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437db0 @ 0x10437db0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437d98 0x10437d98)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437db0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe15a4) = *(uint32_t *)(iVar2 + 0x1000687c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437dc8 @ 0x10437dc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437d98 0x10437d98)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437dc8(void)

{
  return 0x8001ea60/*SDRAM*/;
}

/* @k10d FUN_10437dd0 @ 0x10437dd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437d98 0x10437d98)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437dd0(void)

{
  return 0x10006880/*ROM*/;
}

/* @k10d return_0x20_stub_10437dd8 @ 0x10437dd8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_32_bytes_from_rom_10437d98 0x10437d98)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437dd8(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_10437df4 @ 0x10437df4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001ea60 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes apply_four_param_values with the constant
 *   0x8001ea60. The address 0x8001ea60 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10437df4(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001ea60/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437e08 @ 0x10437e08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function makes one call to collect_four_status_values, passing the constant
 *   0x8001ea60 (an SDRAM address) as its sole argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437e08(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001ea60/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059feec_new @ 0x10437e1c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059feec; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059feec (vtable 0x1059feec, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059feec; returns param_1
 * @end */

cls_105ab830 * cls_1059feec_new(cls_1059feec *this)

{
  if ((this != (cls_1059feec *)0x0) ||
     (this = (cls_1059feec *)heap_alloc((void *)4), this != (cls_1059feec *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059feec/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059feec_delete @ 0x10437e50
 * name: verified (structural evidence: stores vtable 0x1059feec to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059feec (vtable 0x1059feec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059feec to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059feec_delete(cls_1059feec *param_1,uint param_2)

{
  if (param_1 != (cls_1059feec *)0x0) {
    param_1->field_0x0 = (uint)(uintptr_t)&DAT_1059feec/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_with_address_10437e86 @ 0x10437e86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address argument.
 * summary:
 *   The function performs no local computation; it simply calls
 *   check_magic_sentinel_10436f0e passing the constant 0x100068c0 and returns. The callee's
 *   role is unknown, so the subsystem cannot be determined.
 * @end */

void call_single_helper_with_address_10437e86(void)

{
  check_magic_sentinel_10436f0e((void *)0x100068c0/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437e9a @ 0x10437e9a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001eaa0 (within the SDRAM region) as its argument. No other operations,
 *   loops, or state modifications are visible in this function itself. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437e9a(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void*)0x8001eaa0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437eae @ 0x10437eae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001eaa0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437eae(void)

{
  check_magic_value_10436f34((void *)0x8001eaa0/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_to_sram_10437ec2 @ 0x10437ec2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_16_words_from_rom_to_sram_10437ec2(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1564) = *(uint32_t *)(iVar2 + 0x1000ccd4/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437eda @ 0x10437eda
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_10437ec2 0x10437ec2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10437eda(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1564) = *(uint32_t *)(iVar2 + 0x100068bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10437ef2 @ 0x10437ef2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_10437ec2 0x10437ec2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437ef2(void)

{
  return 0x8001eaa0/*SDRAM*/;
}

/* @k10d FUN_10437efa @ 0x10437efa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_10437ec2 0x10437ec2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10437efa(void)

{
  return 0x100068c0/*ROM*/;
}

/* @k10d return_0x20_stub_10437f02 @ 0x10437f02
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_10437ec2 0x10437ec2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10437f02(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10437f1e @ 0x10437f1e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001eaa0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437f1e(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001eaa0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437f32 @ 0x10437f32
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001eaa0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437f32(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001eaa0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059ff54_new @ 0x10437f46
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059ff54; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ff54 (vtable 0x1059ff54, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059ff54; returns param_1
 * @end */

cls_105ab830 * cls_1059ff54_new(cls_1059ff54 *this)

{
  if ((this != NULL) ||
     (this = (cls_1059ff54 *)heap_alloc((void *)4), this != NULL)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_1059ff54/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_1059ff54_delete @ 0x10437f7a
 * name: verified (structural evidence: stores vtable 0x1059ff54 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ff54 (vtable 0x1059ff54): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ff54 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ff54_delete(cls_1059ff54 *param_1,uint param_2)

{
  if (param_1 != (cls_1059ff54 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1059ff54/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_10437fb0 @ 0x10437fb0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the constant address 0x10436f0e.
 * summary:
 *   This function is a thin wrapper that calls check_magic_sentinel_10436f0e with the
 *   argument 0x10006900. The purpose of the callee is unknown, and the argument appears to
 *   be a memory address within the ROM region (0x10000000..0x105fffff). No other operations
 *   or side effects are visible in this function.
 * @end */

void call_single_address_helper_10437fb0(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006900/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437fc4 @ 0x10437fc4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20, passing the
 *   constant 0x8001eae0 (within the SDRAM region) as its first argument. No other
 *   operations, loops, or state modifications are visible in this function itself. The role
 *   of the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437fc4(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001eae0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10437fd8 @ 0x10437fd8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001eae0 (within the SDRAM region) as its argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10437fd8(void)

{
  check_magic_value_10436f34((void *)0x8001eae0/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_to_dat_block_10437fec @ 0x10437fec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_to_dat_block_10437fec(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1524) = *(uint32_t *)(iVar2 + 0x1000cd14/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10438004 @ 0x10438004
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437fec 0x10437fec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10438004(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1524) = *(uint32_t *)(iVar2 + 0x100068fc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043801c @ 0x1043801c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437fec 0x10437fec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043801c(void)

{
  return 0x8001eae0/*SDRAM*/;
}

/* @k10d FUN_10438024 @ 0x10438024
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437fec 0x10437fec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10438024(void)

{
  return 0x10006900/*ROM*/;
}

/* @k10d return_0x20_stub_1043802c @ 0x1043802c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10437fec 0x10437fec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_1043802c(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10438048 @ 0x10438048
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001eae0 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10438048(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001eae0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1043805c @ 0x1043805c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001eae0 (an SDRAM address) as the first argument. No other operations, loops, or
 *   state modifications are visible in this function itself. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_1043805c(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001eae0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_1059ffbc_new @ 0x10438070
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059ffbc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059ffbc (vtable 0x1059ffbc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059ffbc; returns param_1
 * @end */

cls_105ab830 * cls_1059ffbc_new(cls_1059ffbc *obj)

{
  if ((obj != (cls_1059ffbc *)0x0) ||
     (obj = (cls_1059ffbc *)heap_alloc((void *)4), obj != (cls_1059ffbc *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    ((cls_105ab830 *)obj)->field_0x0 = (uint32_t)&DAT_1059ffbc/*ROM*/;
  }
  return (cls_105ab830 *)obj;
}

/* @k10d cls_1059ffbc_delete @ 0x104380a4
 * name: verified (structural evidence: stores vtable 0x1059ffbc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ffbc (vtable 0x1059ffbc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ffbc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059ffbc_delete(cls_1059ffbc *param_1,uint param_2)

{
  if (param_1 != (cls_1059ffbc *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059ffbc/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_104380da @ 0x104380da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address constant as its argument.
 * summary:
 *   The function performs a single call to check_magic_sentinel_10436f0e, passing the
 *   constant 0x10006940. No other operations, loops, or state modifications are visible in
 *   the pseudocode. The role of the callee and the meaning of the address constant are not
 *   determinable from the provided information.
 * @end */

void call_single_address_helper_104380da(void)

{
  check_magic_sentinel_10436f0e((void *)0x10006940/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_104380ee @ 0x104380ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_10436f20 with the
 *   constant 0x8001eb20. This address falls within the SDRAM region
 *   (0x80000000..0x8fffffff) used for app state and queues. No other operations or side
 *   effects are visible in this function.
 * @end */

void call_helper_with_sram_address_104380ee(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_10436f20((void *)0x8001eb20/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10438102 @ 0x10438102
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to check_magic_value_10436f34, passing the constant
 *   0x8001eb20 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10438102(void)

{
  check_magic_value_10436f34((void *)0x8001eb20/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_to_dat_block_10438116 @ 0x10438116
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_to_dat_block_10438116(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe14e4) = *(uint32_t *)(iVar2 + 0x1000cd54/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043812e @ 0x1043812e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10438116 0x10438116)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1043812e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe14e4) = *(uint32_t *)(iVar2 + 0x1000693c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10438146 @ 0x10438146
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10438116 0x10438116)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10438146(void)

{
  return 0x8001eb20/*SDRAM*/;
}

/* @k10d FUN_1043814e @ 0x1043814e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10438116 0x10438116)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043814e(void)

{
  return 0x10006940/*ROM*/;
}

/* @k10d return_0x20_stub_10438156 @ 0x10438156
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_10438116 0x10438116)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10438156(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10438172 @ 0x10438172
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to apply_four_param_values, passing the constant
 *   0x8001eb20 (an SDRAM address) as the first argument. It returns immediately after the
 *   call completes. The specific role of the callee is unknown, so the behavior is
 *   described mechanically.
 * @end */

void call_single_helper_with_sram_arg_10438172(uint32_t param_x0, uint32_t param_x1)
{
  apply_four_param_values(0x8001eb20/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_10438186 @ 0x10438186
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function performs a single call to collect_four_status_values, passing the constant
 *   0x8001eb20 (an SDRAM address) as its argument. No other operations, loops, or state
 *   modifications are visible in this function itself. The role of the callee is unknown,
 *   so the specific subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_10438186(uint32_t param_x0, uint32_t param_x1)
{
  collect_four_status_values(0x8001eb20/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_1043819a @ 0x1043819a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_1043819a(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_104381ac @ 0x104381ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_104381ac(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_104381c0 @ 0x104381c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_104381c0(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d empty_stub_104381d2 @ 0x104381d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t empty_stub_104381d2(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d return_zero_stub_104381d4 @ 0x104381d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_104381d4(uint32_t param_x0)

{
  return 0;
}

/* @k10d cls_105a0024_new @ 0x104381d8
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a0024; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0024 (vtable 0x105a0024, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a0024; returns param_1
 * @end */

cls_105ab830 * cls_105a0024_new(cls_105a0024 *obj)

{
  if ((obj != (cls_105a0024 *)0x0) ||
     (obj = (cls_105a0024 *)heap_alloc((void *)4), obj != (cls_105a0024 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    ((cls_105ab830 *)obj)->field_0x0 = (uint32_t)&DAT_105a0024/*ROM*/;
  }
  return (cls_105ab830 *)obj;
}

/* @k10d cls_105a0024_delete @ 0x1043820c
 * name: verified (structural evidence: stores vtable 0x105a0024 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0024 (vtable 0x105a0024): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0024 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a0024_delete(cls_105a0024 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0024 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105a0024/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_constant_arg_10438242 @ 0x10438242
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x1043819a.
 * summary:
 *   The function performs no local computation and simply invokes
 *   check_magic_value_1043819a, passing the constant 0x1043819a as its sole argument. No
 *   other side effects or state changes are visible in this function's own code.
 * @end */

void call_helper_with_constant_arg_10438242(void)

{
  check_magic_value_1043819a((void *)0x10006080/*ROM*/);
  return;
}

/* @k10d call_helper_with_sram_address_10438250 @ 0x10438250
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_fill_pattern_word_104381ac, passing the
 *   constant 0x8001eb60 (within the SDRAM region) as the first argument. It then returns
 *   immediately. No other operations or side effects are visible in this function's own
 *   code.
 * @end */

void call_helper_with_sram_address_10438250(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_104381ac((void *)0x8001eb60/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_1043825e @ 0x1043825e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001eb60 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes check_magic_value_104381c0 with the
 *   constant 0x8001eb60. The address falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. The specific
 *   role of the operation is unknown because the callee's behavior is not described.
 * @end */

void call_helper_with_sram_address_1043825e(void)

{
  check_magic_value_104381c0((void *)0x8001eb60/*SDRAM*/);
  return;
}

/* @k10d copy_sixteen_words_to_dat_block_1043826c @ 0x1043826c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_sixteen_words_to_dat_block_1043826c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe14a4) = *(uint32_t *)(iVar2 + 0x1000c494/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10438284 @ 0x10438284
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043826c 0x1043826c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10438284(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe14a4) = *(uint32_t *)(iVar2 + 0x1000607c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043829c @ 0x1043829c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043826c 0x1043826c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043829c(void)

{
  return 0x8001eb60/*SDRAM*/;
}

/* @k10d FUN_104382a4 @ 0x104382a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043826c 0x1043826c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104382a4(void)

{
  return 0x10006080/*ROM*/;
}

/* @k10d return_0x20_stub_104382ac @ 0x104382ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_to_dat_block_1043826c 0x1043826c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_104382ac(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_104382c8 @ 0x104382c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_helper_with_sram_address_104382c8(void)

{
  empty_stub_104381d2(0x8001eb60/*SDRAM*/);
  return;
}

/* @k10d call_helper_with_sram_address_104382d6 @ 0x104382d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_helper_with_sram_address_104382d6(void)

{
  return_zero_stub_104381d4(0x8001eb60/*SDRAM*/);
  return;
}

/* @k10d check_magic_value_104382e4 @ 0x104382e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_104382e4(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_to_word_104382f6 @ 0x104382f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_to_word_104382f6(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_1043830a @ 0x1043830a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_1043830a(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_two_bytes_at_offset_four_10438322 @ 0x10438322
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to the memory location at offset 4 of the pointer passed in
 *   param_1.
 * summary:
 *   The function takes a pointer in param_1 and a 16-bit value in param_2, then stores
 *   param_2 at address param_1 + 4. It has no callees and performs no other operations. The
 *   specific role of the data structure at param_1 is not determinable from this code
 *   alone.
 * @end */

void write_two_bytes_at_offset_four_10438322(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d read_offset_four_10438328 @ 0x10438328
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 4 of the object pointer passed in param_1.
 * summary:
 *   The function performs a single 16-bit memory read from the address (param_1 + 4) and
 *   returns it. It has no callees and no side effects. The specific meaning of the field at
 *   offset 4 cannot be determined from this code alone.
 * @end */

uint16_t read_offset_four_10438328(int param_1)

{
  return *(uint16_t *)(param_1 + 4);
}

/* @k10d copy_structured_data_block @ 0x10438366
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_structured_data_block(int param_1,void *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_3 * 0x200 + 0x200U < 0xe11) {
    iVar3 = 0x200;
  }
  else {
    iVar3 = param_3 * -0x200 + 0xe10;
  }
  if (iVar3 != 0) {
    iVar4 = param_3 << 0xb;
    iVar3 = iVar3 + -3;
    iVar2 = 0;
    if (2 < iVar3) {
      iVar1 = param_1 + 8;
      do {
        *(uint32_t *)(iVar1 + iVar4) = *(uint32_t *)((int)param_2 + iVar2);
        *(uint32_t *)(iVar1 + iVar4 + 4) = *(uint32_t *)((int)param_2 + iVar2 + 4);
        *(uint32_t *)(iVar1 + iVar4 + 8) = *(uint32_t *)((int)param_2 + iVar2 + 8);
        iVar2 = iVar2 + 0xc;
        iVar3 = iVar3 + -3;
        iVar4 = iVar4 + 0xc;
      } while (-1 < iVar3);
    }
    iVar3 = iVar3 + 2;
    if (-1 < iVar3) {
      do {
        *(uint32_t *)(param_1 + 8 + iVar4) = *(uint32_t *)((int)param_2 + iVar2);
        iVar2 = iVar2 + 4;
        iVar3 = iVar3 + -1;
        iVar4 = iVar4 + 4;
      } while (-1 < iVar3);
    }
  }
  return;
}

/* @k10d copy_structured_record_array @ 0x104383d4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies an array of 12-byte records from a source buffer to a destination buffer,
 *   returning the number of records copied.
 * summary:
 *   The function calculates the number of 12-byte records to copy based on param_3,
 *   clamping the count to a maximum of 0xe10/0x200. It then performs a bulk copy of the
 *   records from param_1+8 to param_2, handling the copy in chunks of 3 records (36 bytes)
 *   followed by a remainder loop for any leftover records. It returns the number of records
 *   copied in r4.
 * @end */

int copy_structured_record_array(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (param_3 * 0x200 + 0x200U < 0xe11) {
    iVar4 = 0x200;
  }
  else {
    iVar4 = param_3 * -0x200 + 0xe10;
  }
  if (iVar4 != 0) {
    iVar3 = 0;
    iVar1 = iVar4 + -3;
    iVar5 = param_3 << 0xb;
    if (2 < iVar1) {
      iVar2 = param_1 + 8;
      do {
        *(uint32_t *)(param_2 + iVar3) = *(uint32_t *)(iVar2 + iVar5);
        *(uint32_t *)(param_2 + iVar3 + 4) = *(uint32_t *)(iVar2 + iVar5 + 4);
        *(uint32_t *)(param_2 + iVar3 + 8) = *(uint32_t *)(iVar2 + iVar5 + 8);
        iVar5 = iVar5 + 0xc;
        iVar1 = iVar1 + -3;
        iVar3 = iVar3 + 0xc;
      } while (-1 < iVar1);
    }
    iVar1 = iVar1 + 2;
    if (-1 < iVar1) {
      do {
        *(uint32_t *)(param_2 + iVar3) = *(uint32_t *)(param_1 + 8 + iVar5);
        iVar5 = iVar5 + 4;
        iVar1 = iVar1 + -1;
        iVar3 = iVar3 + 4;
      } while (-1 < iVar1);
    }
  }
  return iVar4;
}

/* @k10d FUN_10438446 @ 0x10438446
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_structured_record_array 0x104383d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10438446(int param_1)

{
  return param_1 + 8;
}

/* @k10d dispatch_parameter_pair @ 0x1043844a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Routes a parameter pair to one of two handler functions based on the first field's
 *   value.
 * summary:
 *   Reads the first integer from the param_2 array. If it is zero, it calls
 *   write_two_bytes_at_offset_four_10438322 with the second field masked to 16 bits, then
 *   advances the pointer to the third field. Otherwise, it advances the pointer to the
 *   second field. Finally, it calls copy_structured_data_block with the original first
 *   field and the advanced pointer. The specific roles of the callees are unknown, so the
 *   exact subsystem cannot be determined.
 * @end */

void dispatch_parameter_pair(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *param_2;
  if (iVar2 == 0) {
    write_two_bytes_at_offset_four_10438322(param_1,param_2[1] & 0xffff);
    piVar1 = param_2 + 2;
    iVar2 = *param_2;
  }
  else {
    piVar1 = param_2 + 1;
  }
  copy_structured_data_block(param_1,piVar1,iVar2);
  return;
}

/* @k10d append_or_init_buffer_entry @ 0x10438478
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a two-word structure if empty, then calls a helper to process param_1
 *   against it.
 * summary:
 *   Checks if the second word of the structure pointed to by param_2 is zero. If so, it
 *   calls read_offset_four_10438328 to get a value for the first word and calls
 *   copy_structured_record_array with the second word's address and 0. Otherwise, it calls
 *   copy_structured_record_array with the structure address and the existing second word
 *   value. Returns the result of copy_structured_record_array plus one if initialized,
 *   otherwise the raw result.
 * @end */

int append_or_init_buffer_entry(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if (param_2[1] == 0) {
    uVar1 = read_offset_four_10438328((uint32_t)param_1);
    *param_2 = uVar1;
    iVar2 = copy_structured_record_array(param_1,(int)(param_2 + 1),0);
    iVar2 = iVar2 + 1;
  }
  else {
    iVar2 = copy_structured_record_array(param_1,(int)param_2,param_2[1]);
  }
  return iVar2;
}

/* @k10d check_magic_sentinel_104384a6 @ 0x104384a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_sentinel_104384a6(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_to_word_104384b8 @ 0x104384b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_to_word_104384b8(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_104384cc @ 0x104384cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_104384cc(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_two_bytes_at_offset_four_104384e4 @ 0x104384e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to offset 4 of a memory structure.
 * summary:
 *   The function takes a pointer in param_1 and a 16-bit value in param_2, then stores
 *   param_2 at address param_1 + 4. It has no callees and performs no other operations. The
 *   specific role of the structure at param_1 is not determinable from this code alone.
 * @end */

void write_two_bytes_at_offset_four_104384e4(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d read_offset_four_104384ea @ 0x104384ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the 16-bit value stored at offset 4 of the object pointed to by param_1.
 * summary:
 *   The function performs a single 16-bit memory read from the address param_1 + 4 and
 *   returns it. It has no callees and no side effects. The specific role of the field at
 *   offset 4 cannot be determined from this code alone.
 * @end */

uint16_t read_offset_four_104384ea(int param_1)

{
  return *(uint16_t *)(param_1 + 4);
}

/* @k10d copy_structured_array @ 0x10438528
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies an array of 12-byte records from param_2 into param_1 at an offset determined by
 *   param_3.
 * summary:
 *   The function calculates a destination offset based on param_3 and copies data from
 *   param_2 to param_1. It uses a loop to copy 12-byte chunks (3 words) and handles any
 *   remaining bytes individually. No specific camera subsystem or MMIO registers are
 *   accessed, and no callees are present to provide further context.
 * @end */

void copy_structured_array(int param_1,void *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_3 * 0x200 + 0x200U < 0x301) {
    iVar3 = 0x200;
  }
  else {
    iVar3 = param_3 * -0x200 + 0x300;
  }
  if (iVar3 != 0) {
    iVar4 = param_3 << 0xb;
    iVar3 = iVar3 + -3;
    iVar2 = 0;
    if (2 < iVar3) {
      iVar1 = param_1 + 8;
      do {
        *(uint32_t *)(iVar1 + iVar4) = *(uint32_t *)((int)param_2 + iVar2);
        *(uint32_t *)(iVar1 + iVar4 + 4) = *(uint32_t *)((int)param_2 + iVar2 + 4);
        *(uint32_t *)(iVar1 + iVar4 + 8) = *(uint32_t *)((int)param_2 + iVar2 + 8);
        iVar2 = iVar2 + 0xc;
        iVar3 = iVar3 + -3;
        iVar4 = iVar4 + 0xc;
      } while (-1 < iVar3);
    }
    iVar3 = iVar3 + 2;
    if (-1 < iVar3) {
      do {
        *(uint32_t *)(param_1 + 8 + iVar4) = *(uint32_t *)((int)param_2 + iVar2);
        iVar2 = iVar2 + 4;
        iVar3 = iVar3 + -1;
        iVar4 = iVar4 + 4;
      } while (-1 < iVar3);
    }
  }
  return;
}

/* @k10d copy_structured_record_10438596 @ 0x10438596
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a variable-length record from a source array into a destination buffer,
 *   returning the number of bytes copied.
 * summary:
 *   The function calculates a byte length based on param_3, clamping it to a minimum of
 *   0x200 and a maximum of 0x31ce. It then performs a bulk copy of 12-byte chunks from the
 *   source (param_1 + 8 + offset) to the destination (param_2), followed by a byte-wise
 *   copy for any remaining bytes. The return value is the calculated length. No camera-
 *   specific subsystems or MMIO registers are accessed.
 * @end */

int copy_structured_record_10438596(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if (param_3 * 0x200 + 0x200U < 0x31cf) {
    iVar4 = 0x200;
  }
  else {
    iVar4 = param_3 * -0x200 + 0x31ce;
  }
  if (iVar4 != 0) {
    iVar3 = 0;
    iVar1 = iVar4 + -3;
    iVar5 = param_3 << 0xb;
    if (2 < iVar1) {
      iVar2 = param_1 + 8;
      do {
        *(uint32_t *)(param_2 + iVar3) = *(uint32_t *)(iVar2 + iVar5);
        *(uint32_t *)(param_2 + iVar3 + 4) = *(uint32_t *)(iVar2 + iVar5 + 4);
        *(uint32_t *)(param_2 + iVar3 + 8) = *(uint32_t *)(iVar2 + iVar5 + 8);
        iVar5 = iVar5 + 0xc;
        iVar1 = iVar1 + -3;
        iVar3 = iVar3 + 0xc;
      } while (-1 < iVar1);
    }
    iVar1 = iVar1 + 2;
    if (-1 < iVar1) {
      do {
        *(uint32_t *)(param_2 + iVar3) = *(uint32_t *)(param_1 + 8 + iVar5);
        iVar5 = iVar5 + 4;
        iVar1 = iVar1 + -1;
        iVar3 = iVar3 + 4;
      } while (-1 < iVar1);
    }
  }
  return iVar4;
}

/* @k10d FUN_10438608 @ 0x10438608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_structured_record_10438596 0x10438596)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10438608(int param_1)

{
  return param_1 + 8;
}

/* @k10d add_offset_to_pointer_1043860c @ 0x1043860c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int add_offset_to_pointer_1043860c(int param_1)

{
  return param_1 + 0xc08;
}

/* @k10d dispatch_parameter_list @ 0x10438616
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Routes a parameter list to one of two handler functions based on the first element's
 *   value.
 * summary:
 *   Reads the first word of the list pointed to by param_2. If it is zero, it calls
 *   write_two_bytes_at_offset_four_104384e4 with the second word (masked to 16 bits) and
 *   then passes the pointer advanced by two words to copy_structured_array. If the first
 *   word is non-zero, it passes the pointer advanced by one word to copy_structured_array.
 *   The function acts as a simple dispatcher or parser for a variable-length data
 *   structure.
 * @end */

void dispatch_parameter_list(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *param_2;
  if (iVar2 == 0) {
    write_two_bytes_at_offset_four_104384e4(param_1,param_2[1] & 0xffff);
    piVar1 = param_2 + 2;
    iVar2 = *param_2;
  }
  else {
    piVar1 = param_2 + 1;
  }
  copy_structured_array(param_1,piVar1,iVar2);
  return;
}

/* @k10d append_or_init_buffer @ 0x10438644
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer structure if empty, then appends data to it via a helper function.
 * summary:
 *   Checks if the second element of the param_2 structure is zero. If so, it calls
 *   read_offset_four_104384ea to get an initial value, stores it in the first element, and
 *   calls copy_structured_record_10438596 with a pointer to the second element and a length
 *   of 0. If not empty, it calls copy_structured_record_10438596 with the structure pointer
 *   and the existing length. Returns the result of copy_structured_record_10438596 plus one
 *   if initialization occurred.
 * @end */

int append_or_init_buffer(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if (param_2[1] == 0) {
    uVar1 = read_offset_four_104384ea((uint32_t)param_1);
    *param_2 = uVar1;
    iVar2 = copy_structured_record_10438596(param_1,(int)(param_2 + 1),0);
    iVar2 = iVar2 + 1;
  }
  else {
    iVar2 = copy_structured_record_10438596(param_1,(int)param_2,param_2[1]);
  }
  return iVar2;
}

/* @k10d cls_105a008c_new @ 0x10438672
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a008c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a008c (vtable 0x105a008c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a008c; returns param_1
 * @end */

cls_105ab830 * cls_105a008c_new(cls_105a008c *this)

{
  if ((this != (cls_105a008c *)0x0) ||
     (this = (cls_105a008c *)heap_alloc((void *)4), this != (cls_105a008c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_105a008c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_105a008c_delete @ 0x104386a6
 * name: verified (structural evidence: stores vtable 0x105a008c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a008c (vtable 0x105a008c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a008c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a008c_delete(cls_105a008c *param_1,uint param_2)

{
  if (param_1 != (cls_105a008c *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105a008c/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d query_status_at_0x107e0000 @ 0x104386dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a fixed address and returns its boolean result.
 * summary:
 *   The function passes the constant address 0x107e0000 to check_magic_value_104382e4 and
 *   returns the boolean value it provides. No other operations or side effects are visible
 *   in this function.
 * @end */

bool query_status_at_0x107e0000(void)

{
  bool bVar1;
  
  bVar1 = check_magic_value_104382e4((int *)0x107e0000);
  return bVar1;
}

/* @k10d call_init_with_sram_address_104386ea @ 0x104386ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x800f0000 as its argument.
 * summary:
 *   This function is a one-line wrapper that invokes write_fill_pattern_to_word_104382f6
 *   with the constant 0x800f0000. The address 0x800f0000 falls within the SDRAM region
 *   (0x80000000..0x8fffffff) used for app state, event queues, task stacks, and the
 *   framebuffer. The specific role of the callee is unknown, so the wrapper's purpose is
 *   limited to forwarding this memory address to it.
 * @end */

void call_init_with_sram_address_104386ea(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_to_word_104382f6((void *)0x800f0000/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_init_with_sram_address_104386f8 @ 0x104386f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x800f0000 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes check_magic_value_1043830a with the
 *   constant 0x800f0000. This address falls within the SDRAM region
 *   (0x80000000..0x8fffffff) defined in the project brief. The specific role of the callee
 *   is unknown, so the wrapper's purpose is limited to forwarding this memory address to
 *   the helper.
 * @end */

void call_init_with_sram_address_104386f8(void)

{
  check_magic_value_1043830a((void*)0x800f0000/*SDRAM*/);
  return;
}

/* @k10d copy_0x3848_bytes_to_0x10000000 @ 0x10438706
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 0x3848 bytes from a source buffer at 0x107cfffc to the destination address
 *   0x10000000.
 * summary:
 *   The function performs a word-wise memory copy of 0x3848 bytes (14360 bytes). The source
 *   address is calculated as 0x107cfffc and the destination as 0x10000000 (0x3848 -
 *   0x7ff10004). It iterates downwards from 0x3848 to 0, copying 4-byte chunks. No callees
 *   are present.
 * @end */

void copy_0x3848_bytes_to_0x10000000(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x3848;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ff10004) = *(uint32_t *)(iVar2 + 0x107cfffc);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10438720 @ 0x10438720
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_0x3848_bytes_to_0x10000000 0x10438706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10438720(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x3848;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ff10004) = *(uint32_t *)(iVar2 + 0x107dfffc);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043873a @ 0x1043873a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_0x3848_bytes_to_0x10000000 0x10438706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043873a(void)

{
  return 0x800f0000/*SDRAM*/;
}

/* @k10d return_0x107e0000_stub_10438742 @ 0x10438742
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_0x3848_bytes_to_0x10000000 0x10438706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x107e0000_stub_10438742(void)

{
  return 0x107e0000;
}

/* @k10d return_0x1c24_stub_1043874a @ 0x1043874a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_0x3848_bytes_to_0x10000000 0x10438706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x1c24_stub_1043874a(void)

{
  return 0x1c24;
}

/* @k10d return_sram_base_address @ 0x10438750
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_sram_base_address(uint32_t param_x0)

{
  return 0x800f0000/*SDRAM*/;
}

/* @k10d call_init_with_sram_address_10438768 @ 0x10438768
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the SDRAM address 0x800f0000 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes dispatch_parameter_pair, passing the fixed
 *   memory address 0x800f0000 (within the SDRAM region 0x80000000..0x8fffffff). The
 *   specific role of the callee is unknown, so the behavior is described mechanically as a
 *   single call with a constant pointer argument.
 * @end */

void call_init_with_sram_address_10438768(uint32_t param_x0, uint32_t param_x1)
{
  dispatch_parameter_pair(0x800f0000/*SDRAM*/,(int *)(uint32_t)param_x1);
  return;
}

/* @k10d call_init_with_sram_address_10438776 @ 0x10438776
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function passing the SDRAM address 0x800f0000 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes append_or_init_buffer_entry with the
 *   constant 0x800f0000, which falls within the SDRAM region (0x80000000..0x8fffffff). The
 *   specific role of the callee is unknown, so the wrapper's behavior is described
 *   mechanically as passing a memory address to an initialization or setup routine.
 * @end */

void call_init_with_sram_address_10438776(uint32_t param_x0, uint32_t param_x1)
{
  append_or_init_buffer_entry(0x800f0000/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d cls_105a00f4_new @ 0x10438784
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a00f4; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a00f4 (vtable 0x105a00f4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a00f4; returns param_1
 * @end */

cls_105ab830 * cls_105a00f4_new(cls_105a00f4 *obj)

{
  if ((obj != (cls_105a00f4 *)0x0) ||
     (obj = (cls_105a00f4 *)heap_alloc((void *)4), obj != (cls_105a00f4 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)obj);
    ((cls_105ab830 *)obj)->field_0x0 = (uint32_t)&DAT_105a00f4/*ROM*/;
  }
  return (cls_105ab830 *)obj;
}

/* @k10d cls_105a00f4_delete @ 0x104387b8
 * name: verified (structural evidence: stores vtable 0x105a00f4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a00f4 (vtable 0x105a00f4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a00f4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a00f4_delete(cls_105a00f4 *param_1,uint param_2)

{
  if (param_1 != (cls_105a00f4 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105a00f4/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d query_status_at_0x107e3848 @ 0x104387ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a fixed pointer and returns its boolean result.
 * summary:
 *   The function passes the constant address 0x107e3848 to check_magic_sentinel_104384a6
 *   and returns the boolean value it provides. No other operations or side effects are
 *   visible in this wrapper.
 * @end */

bool query_status_at_0x107e3848(void)

{
  bool bVar1;
  
  bVar1 = check_magic_sentinel_104384a6((int *)0x107e3848);
  return bVar1;
}

/* @k10d call_single_helper_with_sram_arg_104387fc @ 0x104387fc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function makes one call to write_fill_pattern_to_word_104384b8, passing the
 *   constant 0x800f3848 (within the SDRAM region 0x80000000..0x8fffffff). No other
 *   operations, loops, or state changes are visible in this function itself. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_helper_with_sram_arg_104387fc(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_to_word_104384b8((void *)0x800f3848/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_sdr_address_1043880a @ 0x1043880a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs one call to check_magic_value_104384cc, passing the constant
 *   0x800f3848, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or state changes are visible in this function itself. The role of
 *   the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_single_sdr_address_1043880a(void)

{
  check_magic_value_104384cc((void *)0x800f3848/*SDRAM*/);
  return;
}

/* @k10d copy_512_bytes_from_rom @ 0x10438818
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_512_bytes_from_rom(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xc740;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ff0c7bc) = *(uint32_t *)(iVar2 + 0x107d3844);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10438832 @ 0x10438832
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_512_bytes_from_rom 0x10438818)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10438832(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xc740;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ff0c7bc) = *(uint32_t *)(iVar2 + 0x107e3844);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1043884c @ 0x1043884c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_512_bytes_from_rom 0x10438818)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1043884c(void)

{
  return 0x800f3848/*SDRAM*/;
}

/* @k10d return_0x107e3848_stub_10438854 @ 0x10438854
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_512_bytes_from_rom 0x10438818)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x107e3848_stub_10438854(void)

{
  return 0x107e3848;
}

/* @k10d return_0x63a0_stub_1043885c @ 0x1043885c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_512_bytes_from_rom 0x10438818)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x63a0_stub_1043885c(void)

{
  return 0x63a0;
}

/* @k10d return_sram_address_10438862 @ 0x10438862
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_sram_address_10438862(void)

{
  return 0x800f3848/*SDRAM*/;
}

/* @k10d call_helper_with_sram_address_1043887a @ 0x1043887a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to dispatch_parameter_list, passing the constant
 *   0x800f3848 (within the SDRAM region) as the first argument. No other operations or side
 *   effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_1043887a(uint32_t param_x0, uint32_t param_x1)
{
  dispatch_parameter_list(0x800f3848/*SDRAM*/,(int *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10438888 @ 0x10438888
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to append_or_init_buffer, passing the constant
 *   0x800f3848 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   helper and the data at that address are not determinable from this code alone.
 * @end */

void call_helper_with_sram_address_10438888(uint32_t param_x0, uint32_t param_x1)
{
  append_or_init_buffer(0x800f3848/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d check_magic_value_10438896 @ 0x10438896
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_10438896(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_word_104388a8 @ 0x104388a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_104388a8(uint32_t *param_1,int param_2)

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

/* @k10d check_magic_value_104388bc @ 0x104388bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_magic_value_104388bc(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d store_hashed_value_at_offset @ 0x104388e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Computes a value from param_2 via two helper calls and stores the result at param_1 +
 *   4.
 * summary:
 *   The function calls compute_log2_index with param_2 to obtain an intermediate value,
 *   then passes that value and the constant 0x3a83126f to compute_float_division. The
 *   result of compute_float_division is written to the memory location at param_1 + 4. The
 *   specific roles of the callees and the constant are not determinable from the provided
 *   information.
 * @end */

void store_hashed_value_at_offset(int param_1,uint param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = compute_log2_index(param_2);
  uVar2 = compute_float_division(iVar1,0x3a83126f);
  *(uint32_t *)(param_1 + 4) = uVar2;
  return;
}

/* @k10d call_two_stage_helper @ 0x10438910
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Chains two helper calls, passing the first result as the second argument to the first
 *   call.
 * summary:
 *   Reads a pointer from offset 4 of the input object, passes it with constant 0x447a0000
 *   to compute_float_division, then feeds that result into count_leading_zeros and returns
 *   the final value. Both callees are unnamed, so the subsystem role is not determinable
 *   from this code alone.
 * @end */

int call_two_stage_helper(int param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = compute_float_division(*(uint32_t *)(param_1 + 4),0x447a0000);
  iVar2 = count_leading_zeros(uVar1);
  return iVar2;
}

/* @k10d forward_two_args_to_helper_10438930 @ 0x10438930
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes its first argument and the dereferenced second argument to a single callee.
 * summary:
 *   This function is a thin wrapper that calls store_hashed_value_at_offset with param_1
 *   and *param_2. It performs no other operations, has no visible side effects beyond the
 *   callee, and returns void. The specific subsystem role cannot be determined from this
 *   code alone.
 * @end */

void forward_two_args_to_helper_10438930(uint32_t param_1,uint32_t *param_2)

{
  store_hashed_value_at_offset(param_1,*param_2);
  return;
}

/* @k10d call_and_store_result_1043893a @ 0x1043893a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with one argument and stores the return value into a caller-provided
 *   pointer.
 * summary:
 *   Invokes call_two_stage_helper with param_1, writes the returned value to the memory
 *   location pointed to by param_2, and returns 1. The specific role of
 *   call_two_stage_helper is unknown, so the operation is described mechanically as a
 *   wrapper that captures a helper's return value.
 * @end */

uint32_t call_and_store_result_1043893a(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = call_two_stage_helper(param_1);
  *param_2 = uVar1;
  return 1;
}

/* @k10d cls_105a015c_new @ 0x1043894c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105a015c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a015c (vtable 0x105a015c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105a015c; returns param_1
 * @end */

cls_105ab830 * cls_105a015c_new(cls_105a015c *this)

{
  if ((this != (cls_105a015c *)0x0) ||
     (this = (cls_105a015c *)heap_alloc((void *)4), this != (cls_105a015c *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_105a015c/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_105a015c_delete @ 0x10438980
 * name: verified (structural evidence: stores vtable 0x105a015c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a015c (vtable 0x105a015c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a015c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a015c_delete(cls_105a015c *param_1,uint param_2)

{
  if (param_1 != (cls_105a015c *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_105a015c/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_address_0x10006100 @ 0x104389b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x10006100.
 * summary:
 *   The function consists solely of a call to check_magic_value_10438896, passing the
 *   constant 0x10006100. The argument falls within the ROM region (0x10000000..0x105fffff),
 *   suggesting it may be a code or data address, but the callee's role is unknown. No other
 *   operations or side effects are visible in this function.
 * @end */

void call_helper_with_address_0x10006100(void)

{
  check_magic_value_10438896((void *)0x10006100/*ROM*/);
  return;
}

/* @k10d call_init_with_sram_address_104389c4 @ 0x104389c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function passes the constant 0x8001eba0 (within the SDRAM region) to
 *   write_fill_pattern_word_104388a8 and returns. No other operations or side effects are
 *   visible in this function itself.
 * @end */

void call_init_with_sram_address_104389c4(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_word_104388a8((void *)0x8001eba0/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_104389d2 @ 0x104389d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_104388bc, passing the constant
 *   0x8001eba0 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   helper and the data at that address are not determinable from this pseudocode alone.
 * @end */

void call_helper_with_sram_address_104389d2(void)

{
  check_magic_value_104388bc((void *)0x8001eba0/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_to_dat_block @ 0x104389e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 16 consecutive 32-bit words from a source region into a destination region.
 * summary:
 *   The function performs a simple 16-iteration loop, copying 4 bytes at a time from an
 *   address derived from 0x1000c514 to an address derived from DAT_104389e0 (offset
 *   -0x7ffe1464). There are no callees, no conditional logic, and no interaction with known
 *   MMIO regions or camera subsystems. The specific roles of the source and destination
 *   memory regions are not determinable from the pseudocode alone.
 * @end */

void copy_16_words_to_dat_block(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1464) = *(uint32_t *)(iVar2 + 0x1000c514/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_104389f8 @ 0x104389f8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_to_dat_block 0x104389e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104389f8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1464) = *(uint32_t *)(iVar2 + 0x100060fc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10438a10 @ 0x10438a10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_to_dat_block 0x104389e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10438a10(void)

{
  return 0x8001eba0/*SDRAM*/;
}

/* @k10d FUN_10438a18 @ 0x10438a18
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_to_dat_block 0x104389e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10438a18(void)

{
  return 0x10006100/*ROM*/;
}

/* @k10d return_0x20_stub_10438a20 @ 0x10438a20
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_to_dat_block 0x104389e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_10438a20(void)

{
  return 0x20;
}

/* @k10d call_single_helper_with_sram_arg_10438a3c @ 0x10438a3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_single_helper_with_sram_arg_10438a3c(uint32_t param_x0, uint32_t param_x1)
{
  forward_two_args_to_helper_10438930(0x8001eba0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_sram_address_10438a4a @ 0x10438a4a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function, passing the SDRAM address 0x8001eba0 as its argument.
 * summary:
 *   This function is a thin wrapper that invokes call_and_store_result_1043893a with the
 *   constant 0x8001eba0. The address 0x8001eba0 falls within the SDRAM region
 *   (0x80000000..0x8fffffff), likely pointing to a data structure or buffer. No other
 *   operations or side effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_10438a4a(uint32_t param_x0, uint32_t param_x1)
{
  call_and_store_result_1043893a(0x8001eba0/*SDRAM*/,(uint32_t *)(uint32_t)param_x1);
  return;
}
