/*
 * SdhcRegs — SDHCI Host Controller Register HAL (0x1044a9a0..0x1044b5ee, 54 functions).
 * Phase A verbatim consolidation from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

/* @k10d call_helper_with_fixed_args_1044a9a0 @ 0x1044a9a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the input pointer and fixed constants 1 and 0x1f, then returns 1.
 * summary:
 *   The function forwards param_1 to forward_three_args_to_helper_10459d64 along with the
 *   literal arguments 1 and 0x1f. It ignores the return value of the callee and
 *   unconditionally returns 1. No other side effects or globals are touched in this
 *   function.
 * @end */

uint32_t call_helper_with_fixed_args_1044a9a0(void *param_1)

{
  rtos_mutex_create_auto((RtosMutex *)(void *)param_1, 1, 0x1f);
  return 1;
}

/* @k10d sdhc_set_block_size @ 0x1044a9ec
 * name: verified (structural evidence: decomp: *(u16*)(regs+4) = (… & 0xf000) | (param_2 & 0xfff))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets the 12-bit transfer block size field of the SDHCI block-size register (+0x04).
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+4) = (… & 0xf000) | (param_2 & 0xfff)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sdhc_set_block_size(void *param_1,ushort param_2)

{
  _DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 4) =
       *(ushort *)(*(int *)((int)param_1 + 8) + 4) & 0xf000 | param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044aa44 @ 0x1044aa44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sdhc_set_block_size 0x1044a9ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044aa44(int param_1,uint16_t param_2)

{
  DAT_00000300 = 0;
  *(uint16_t *)(*(int *)(param_1 + 8) + 6) = param_2;
  return;
}

/* @k10d sdhc_write_argument @ 0x1044aa68
 * name: verified (structural evidence: decomp: *(u32*)(regs+8) = param_2)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the 32-bit SD command argument register (SDHCI +0x08).
 * summary:
 *   VERIFIED: decomp: *(u32*)(regs+8) = param_2
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sdhc_write_argument(void *param_1,uint32_t param_2)

{
  _DAT_00000300 = 0;
  *(uint32_t *)(*(int *)((int)param_1 + 8) + 8) = param_2;
  return;
}

/* @k10d sdhc_write_transfer_mode @ 0x1044aa88
 * name: verified (structural evidence: decomp: *(u16*)(regs+0xc) = param_2 & 0x37)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the SDHCI transfer-mode register (+0x0C), masked to 0x37.
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+0xc) = param_2 & 0x37
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sdhc_write_transfer_mode(void *param_1,ushort param_2)

{
  _DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0xc) = param_2 & 0x37;
  return;
}

/* @k10d sdhc_write_command @ 0x1044aad2
 * name: verified (structural evidence: decomp: *(u16*)(regs+0xe) = param_2)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the SDHCI command register (+0x0E): command index in the high byte, response
 *   type/CRC/index-check flags in the low bits; writing it starts the command.
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+0xe) = param_2
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sdhc_write_command(void *param_1,uint16_t param_2)

{
  _DAT_00000300 = 0;
  *(uint16_t *)(*(int *)((int)param_1 + 8) + 0xe) = param_2;
  return;
}

/* @k10d sdhc_command_response_bits @ 0x1044aafa
 * name: verified (structural evidence: decomp: *(u16*)(regs+0xe) & 0xf)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the low 4 bits of the SDHCI command register (+0x0E): response-type/CRC-check
 *   flags of the command just issued (nonzero = a response is expected).
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+0xe) & 0xf
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort sdhc_command_response_bits(void *param_1)

{
  _DAT_00000300 = 0;
  return *(ushort *)(*(int *)((int)param_1 + 8) + 0xe) & 0xf;
}

/* @k10d read_response_word_at_offset_0x10 @ 0x1044ab10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t read_response_word_at_offset_0x10(void *param_1)

{
  _DAT_00000300 = 0;
  return *(uint32_t *)(*(int *)((int)param_1 + 8) + 0x10);
}

/* @k10d read_pointer_at_offset_0x14 @ 0x1044ab22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t read_pointer_at_offset_0x14(void *param_1)

{
  _DAT_00000300 = 0;
  return *(uint32_t *)(*(int *)((int)param_1 + 8) + 0x14);
}

/* @k10d read_response_word_at_offset @ 0x1044ab34
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t read_response_word_at_offset(void *param_1)

{
  _DAT_00000300 = 0;
  return *(uint32_t *)(*(int *)((int)param_1 + 8) + 0x18);
}

/* @k10d read_sdhc_response_word4 @ 0x1044ab46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the fourth SDHCI response word from a host structure and clears a global flag.
 * summary:
 *   The function clears the global variable DAT_00000300 to zero. It then dereferences the
 *   pointer at offset 8 of param_1 and reads the 32-bit value at offset 0x1c of that
 *   structure. The caller sdhc_latch_response copies response words from offsets 0x10 to
 *   0x1c, indicating this function retrieves the last word of the SD card response.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t read_sdhc_response_word4(void *param_1)

{
  _DAT_00000300 = 0;
  return *(uint32_t *)(*(int *)((int)param_1 + 8) + 0x1c);
}

/* @k10d sdhc_buffer_port_addr @ 0x1044ab58
 * name: verified (structural evidence: decomp: return *(host+8)+0x20)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the address of the SDHCI buffer data port (regs+0x20).
 * summary:
 *   VERIFIED: decomp: return *(host+8)+0x20
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int sdhc_buffer_port_addr(void *param_1)

{
  _DAT_00000300 = 0;
  return *(int *)((int)param_1 + 8) + 0x20;
}

/* @k10d FUN_1044ab8a @ 0x1044ab8a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sdhc_buffer_port_addr 0x1044ab58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_1044ab8a(int param_1)

{
  DAT_00000300 = 0;
  return (*(uint *)(*(int *)(param_1 + 8) + 0x24) & 0xf00000) != 0;
}

/* @k10d layout_ready_chk @ 0x1044ac48
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_bit17_of_mmio_word)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit word from an MMIO address derived from param_1 and returns whether bit
 *   17 is set.
 * summary:
 *   The function dereferences param_1+8 to obtain a base address, adds 0x24 to it, and
 *   reads the 32-bit value at that location. It tests bit 17 (0x20000) of the read value
 *   and returns true if set. It also writes 0 to the global DAT_00000300 before returning.
 *   No callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool layout_ready_chk(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(uint *)(*(int *)((int)param_1 + 8) + 0x24) & 0x20000) != 0;
}

/* @k10d check_bit_19_of_nested_ptr @ 0x1044ac66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears a global flag and returns true if bit 19 of a value at offset 0x24 in a nested
 *   structure is clear.
 * summary:
 *   The function first sets the global variable _DAT_00000300 to 0. It then dereferences
 *   param_1 + 8 to get a pointer, adds 0x24 to that pointer, and reads a 32-bit value. It
 *   checks if bit 19 (0x80000) of that value is 0, returning true if it is clear and false
 *   if it is set. No other callees are involved.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit_19_of_nested_ptr(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(uint *)(*(int *)((int)param_1 + 8) + 0x24) & 0x80000) == 0;
}

/* @k10d layout_ready_chk2 @ 0x1044ac84
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_bit_16_of_nested_ptr)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Tests bit 16 of a 32-bit value located at offset 0x24 in a structure pointed to by the
 *   second pointer of param_1.
 * summary:
 *   The function dereferences param_1 to get a pointer at offset 8, then reads a 32-bit
 *   integer at offset 0x24 of that structure. It checks if bit 16 (0x10000) is set and
 *   returns the boolean result. It also clears the global variable DAT_00000300 to 0 before
 *   returning. No camera-specific subsystem is identifiable from the code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool layout_ready_chk2(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(volatile uint *)(*(int *)((int)param_1 + 8) + 0x24) & 0x10000) != 0;
}

/* @k10d check_bit1_of_nested_ptr @ 0x1044ad36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit1_of_nested_ptr(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(uint *)(*(int *)((int)param_1 + 8) + 0x24) & 2) == 0;
}

/* @k10d check_flag_bit_in_nested_struct @ 0x1044ad52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_flag_bit_in_nested_struct(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(uint *)(*(int *)((int)param_1 + 8) + 0x24) & 1) == 0;
}

/* @k10d FUN_1044ad6e @ 0x1044ad6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_flag_bit_in_nested_struct 0x1044ad52)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_1044ad6e(int param_1)

{
  DAT_00000300 = 0;
  return *(uint *)(*(int *)(param_1 + 8) + 0x24) & 0x1ff0f07;
}

/* @k10d set_object_flag_bit2_1044ad88 @ 0x1044ad88
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears or sets bit 2 of a byte at offset 0x28 in an object's sub-structure, bracketed
 *   by two helper calls.
 * summary:
 *   The function calls call_kernel_with_short_id on the object pointer, then modifies a
 *   specific byte located at param_1[2] + 0x28. If param_2 is 0, it clears bit 2 (mask
 *   0xfb); otherwise, it sets bit 2 (OR 4). It writes the modified byte back, sets the
 *   global _DAT_00000300 to 0, and finally calls check_kernel_call_success_10459d88. The
 *   specific meaning of the flag and the helpers is not determinable from the provided
 *   context.
 * @end */

void set_object_flag_bit2_1044ad88(uint32_t *param_1,int param_2)

{
  byte bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(param_1[2] + 0x28) & 0xfb;
  }
  else {
    bVar1 = *(byte *)(param_1[2] + 0x28) | 4;
  }
  DAT_00000300 = 0;
  *(byte *)(param_1[2] + 0x28) = bVar1;
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return;
}

/* @k10d sdhc_set_data_width @ 0x1044add4
 * name: verified (structural evidence: decomp: *(regs+0x28) = (… & 0xfd) | (param_2 & 2); called with 0 or 2 by sd_select_bus_width)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets SDHCI host-control register (+0x28) bit 1 (4-bit data transfer width) from param_2
 *   & 2, under the host lock.
 * summary:
 *   VERIFIED: decomp: *(regs+0x28) = (… & 0xfd) | (param_2 & 2); called with 0 or 2 by
 *   sd_select_bus_width
 * @end */

void sdhc_set_data_width(uint32_t *param_1,byte param_2)

{
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(byte *)(param_1[2] + 0x28) = *(byte *)(param_1[2] + 0x28) & 0xfd | param_2 & 2;
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return;
}

/* @k10d toggle_bit0_in_object_field @ 0x1044ae1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void toggle_bit0_in_object_field(uint32_t *param_1,int param_2)

{
  byte bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(param_1[2] + 0x28) & 0xfe;
  }
  else {
    bVar1 = *(byte *)(param_1[2] + 0x28) | 1;
  }
  DAT_00000300 = 0;
  *(byte *)(param_1[2] + 0x28) = bVar1;
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return;
}

/* @k10d read_flag_bit_from_param_1044ae68 @ 0x1044ae68
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two helpers, clears a global, and returns bit 2 of a byte at offset 0x28 in a
 *   sub-object.
 * summary:
 *   Invokes call_kernel_with_short_id and check_kernel_call_success_10459d88 with param_1,
 *   sets _DAT_00000300 to 0, reads a byte from *(param_1+2)+0x28, and returns that byte
 *   ANDed with 4. The specific subsystem role is not determinable from the pseudocode or
 *   unnamed callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte read_flag_bit_from_param_1044ae68(uint32_t *param_1)

{
  byte bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  _DAT_00000300 = 0;
  bVar1 = *(byte *)(param_1[2] + 0x28);
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return bVar1 & 4;
}

/* @k10d read_flag_bit_from_param_1044ae9e @ 0x1044ae9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two helpers, clears a global, and returns bit 1 of a byte field at offset 0x28 in
 *   a sub-object.
 * summary:
 *   The function first calls call_kernel_with_short_id with the input pointer, then sets
 *   global _DAT_00000300 to 0. It reads a byte from the address stored in param_1[2] plus
 *   offset 0x28, calls check_kernel_call_success_10459d88, and returns the result of
 *   masking that byte with 0x2 (bit 1). The specific subsystem role is not determinable
 *   from the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte read_flag_bit_from_param_1044ae9e(uint32_t *param_1)

{
  byte bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  _DAT_00000300 = 0;
  bVar1 = *(byte *)(param_1[2] + 0x28);
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return bVar1 & 2;
}

/* @k10d read_bit_from_object_field @ 0x1044aed4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two helpers on an object, clears a global, and returns bit 0 of a byte at offset
 *   0x28 in a sub-object.
 * summary:
 *   The function first calls call_kernel_with_short_id with the object pointer, then sets
 *   global _DAT_00000300 to 0. It dereferences param_1[2] (the third pointer-sized field of
 *   the object) and reads the byte at offset 0x28 from that sub-object. It then calls
 *   check_kernel_call_success_10459d88 with the original object pointer and returns the
 *   least significant bit of the read byte. The two callees are unnamed, so their specific
 *   roles are unknown, but the mechanical operation is a guarded bit extraction from a
 *   nested structure field.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte read_bit_from_object_field(uint32_t *param_1)

{
  byte bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  _DAT_00000300 = 0;
  bVar1 = *(byte *)(param_1[2] + 0x28);
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return bVar1 & 1;
}

/* @k10d set_bit_3_in_offset_0x29 @ 0x1044af0a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 3 of the byte at offset 0x29 in a sub-structure and sets it if param_2 has
 *   bit 1 set.
 * summary:
 *   The function writes 0 to the global DAT_00000300. It then accesses a pointer located at
 *   offset 8 of param_1, reads the byte at offset 0x29 of that structure, clears bit 3
 *   (mask 0xf1), and ORs in bit 1 of param_2 shifted to bit 3 (param_2 & 0xe). This
 *   effectively sets or clears bit 3 of the target byte based on the input parameter. No
 *   other callees are involved.
 * @end */

void set_bit_3_in_offset_0x29(void *param_1,byte param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(byte *)(*(int *)((int)param_1 + 8) + 0x29) =
       *(byte *)(*(int *)((int)param_1 + 8) + 0x29) & 0xf1 | param_2 & 0xe;
  return;
}

/* @k10d toggle_bit0_of_struct_field_1044af4a @ 0x1044af4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void toggle_bit0_of_struct_field_1044af4a(void *param_1,int param_2)

{
  byte bVar1;
  
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(*(int *)((int)param_1 + 8) + 0x29) & 0xfe;
  }
  else {
    bVar1 = *(byte *)(*(int *)((int)param_1 + 8) + 0x29) | 1;
  }
  DAT_00000300 = 0;
  *(byte *)(*(int *)((int)param_1 + 8) + 0x29) = bVar1;
  return;
}

/* @k10d set_high_byte_of_struct_field @ 0x1044b13a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_high_byte_of_struct_field(void *param_1,short param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  volatile uint16_t *reg = (volatile uint16_t *)(*(int *)((int)param_1 + 8) + 0x2c);
  *reg = (uint16_t)CONCAT21(param_2,(char)*reg);
  return;
}

/* @k10d toggle_bit2_in_struct_field @ 0x1044b172
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears or sets bit 2 of a 16-bit field at offset 0x2c in a sub-structure pointed to by
 *   param_1+8.
 * summary:
 *   The function dereferences param_1+8 to get a pointer to a sub-structure, then accesses
 *   the 16-bit value at offset 0x2c. If param_2 is 0, it clears bit 2 (mask 0xfffb);
 *   otherwise, it sets bit 2 (OR 4). It also writes 0 to the global DAT_00000300 before
 *   storing the modified value back. No camera-specific subsystem is identifiable from the
 *   code alone.
 * @end */

void toggle_bit2_in_struct_field(void *param_1,int param_2)

{
  ushort uVar1;
  
  DAT_00000300 = 0;
  if (param_2 == 0) {
    uVar1 = *(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) & 0xfffb;
  }
  else {
    uVar1 = *(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) | 4;
  }
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) = uVar1;
  return;
}

/* @k10d check_bit2_of_nested_struct @ 0x1044b1a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit2_of_nested_struct(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) & 4) != 0;
}

/* @k10d check_flag_bit1_in_nested_struct @ 0x1044b1bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_flag_bit1_in_nested_struct(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) & 2) != 0;
}

/* @k10d toggle_bit0_of_struct_field_1044b1d8 @ 0x1044b1d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears or sets bit 0 of a 16-bit field at offset 0x2c in a sub-structure pointed to by
 *   param_1+8.
 * summary:
 *   The function reads a 16-bit value from *(param_1+8)+0x2c. If param_2 is 0, it clears
 *   bit 0 (AND 0xfffe); otherwise it sets bit 0 (OR 1). It writes the modified value back
 *   to the same location. It also writes 0 to the global DAT_00000300, whose role is
 *   unknown. No callees are present.
 * @end */

void toggle_bit0_of_struct_field_1044b1d8(void *param_1,int param_2)

{
  ushort uVar1;
  
  DAT_00000300 = 0;
  if (param_2 == 0) {
    uVar1 = *(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) & 0xfffe;
  }
  else {
    uVar1 = *(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) | 1;
  }
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x2c) = uVar1;
  return;
}

/* @k10d FUN_1044b222 @ 0x1044b222
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044b222(int param_1,byte param_2)

{
  DAT_00000300 = 0;
  *(byte *)(*(int *)(param_1 + 8) + 0x2e) = param_2 & 0xf;
  return;
}

/* @k10d FUN_1044b24e @ 0x1044b24e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044b24e(int param_1,int param_2)

{
  byte bVar1;
  
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(*(int *)(param_1 + 8) + 0x2f) & 0xfb;
  }
  else {
    bVar1 = *(byte *)(*(int *)(param_1 + 8) + 0x2f) | 4;
  }
  DAT_00000300 = 0;
  *(byte *)(*(int *)(param_1 + 8) + 0x2f) = bVar1;
  return;
}

/* @k10d FUN_1044b27c @ 0x1044b27c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_1044b27c(int param_1)

{
  DAT_00000300 = 0;
  return (*(byte *)(*(int *)(param_1 + 8) + 0x2f) & 4) != 0;
}

/* @k10d FUN_1044b298 @ 0x1044b298
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044b298(int param_1,int param_2)

{
  byte bVar1;
  
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(*(int *)(param_1 + 8) + 0x2f) & 0xfd;
  }
  else {
    bVar1 = *(byte *)(*(int *)(param_1 + 8) + 0x2f) | 2;
  }
  *(byte *)(*(int *)(param_1 + 8) + 0x2f) = bVar1;
  return;
}

/* @k10d FUN_1044b2c6 @ 0x1044b2c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_bit0_of_struct_field_1044b1d8 0x1044b1d8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_1044b2c6(int param_1)

{
  DAT_00000300 = 0;
  return (*(byte *)(*(int *)(param_1 + 8) + 0x2f) & 2) != 0;
}

/* @k10d toggle_bit0_of_struct_field_1044b2e2 @ 0x1044b2e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears or sets bit 0 of a byte field at offset 0x2f in a sub-structure pointed to by
 *   param_1+8.
 * summary:
 *   The function dereferences the pointer stored at param_1+8 and accesses the byte at
 *   offset 0x2f. If param_2 is 0, it clears bit 0 (AND with 0xfe); otherwise it sets bit 0
 *   (OR with 1). It also writes 0 to the global DAT_00000300 before storing the modified
 *   byte back. No callees are present, and the specific subsystem role of this flag is not
 *   determinable from the code alone.
 * @end */

void toggle_bit0_of_struct_field_1044b2e2(void *param_1,int param_2)

{
  byte bVar1;
  
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(*(int *)((int)param_1 + 8) + 0x2f) & 0xfe;
  }
  else {
    bVar1 = *(byte *)(*(int *)((int)param_1 + 8) + 0x2f) | 1;
  }
  DAT_00000300 = 0;
  *(byte *)(*(int *)((int)param_1 + 8) + 0x2f) = bVar1;
  return;
}

/* @k10d check_flag_in_nested_struct @ 0x1044b310
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a single bit from a byte in a struct pointed to by a field at offset 8 of
 *   param_1.
 * summary:
 *   The function clears the global DAT_00000300 to 0. It then dereferences the pointer
 *   stored at offset 8 of param_1, adds 0x2f to that address, and checks if bit 0 of the
 *   byte at that location is set. The result is returned as a boolean. No camera-specific
 *   subsystems or MMIO regions are accessed.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_flag_in_nested_struct(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(byte *)(*(int *)((int)param_1 + 8) + 0x2f) & 1) != 0;
}

/* @k10d sdhc_read_int_status @ 0x1044b32c
 * name: verified (structural evidence: decomp: *(u16*)(regs+0x30) & 0x81ff)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the SDHCI normal interrupt status register (+0x30), masked 0x81ff.
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+0x30) & 0x81ff
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort sdhc_read_int_status(void *param_1)

{
  _DAT_00000300 = 0;
  return *(ushort *)(*(int *)((int)param_1 + 8) + 0x30) & 0x81ff;
}

/* @k10d sdhc_ack_int_status @ 0x1044b346
 * name: verified (structural evidence: decomp: *(u16*)(regs+0x30) = param_2 & 0x81ff)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Acknowledges (write-1-to-clear) bits of the SDHCI normal interrupt status register
 *   (+0x30).
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+0x30) = param_2 & 0x81ff
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sdhc_ack_int_status(void *param_1,ushort param_2)

{
  _DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x30) = param_2 & 0x81ff;
  return;
}

/* @k10d sdhc_error_interrupt_pending @ 0x1044b35e
 * name: verified (structural evidence: decomp: *(u16*)(regs+0x30) & 0x8000)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   True when the SDHCI normal-interrupt-status register (+0x30) has bit 15 (error
 *   interrupt) set.
 * summary:
 *   VERIFIED: decomp: *(u16*)(regs+0x30) & 0x8000
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sdhc_error_interrupt_pending(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(ushort *)(*(int *)((int)param_1 + 8) + 0x30) & 0x8000) != 0;
}

/* @k10d rearui_draw_flags @ 0x1044b37c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_9bit_field_from_param)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears DAT_00000300 and returns the lower 9 bits of a ushort at offset 0x32 of a
 *   pointer stored at param_1+8.
 * summary:
 *   The function writes 0 to the global DAT_00000300, then dereferences the pointer at
 *   param_1+8 and reads the 16-bit value at offset 0x32. It masks this value with 0x1ff to
 *   extract a 9-bit field and returns it. No callees are invoked, and the specific hardware
 *   or subsystem role of the data structure is not determinable from the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rearui_draw_flags(void *param_1)

{
  _DAT_00000300 = 0;
  return *(ushort *)(*(int *)((int)param_1 + 8) + 0x32) & 0x1ff;
}

/* @k10d write_masked_value_to_struct_offset_1044b396 @ 0x1044b396
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears a global flag and writes a masked 9-bit value to a struct field at offset 0x32.
 * summary:
 *   The function sets the global DAT_00000300 to 0. It then dereferences the pointer at
 *   offset 8 of param_1 and writes the lower 9 bits of param_2 to the memory location at
 *   offset 0x32 of that dereferenced structure. No other side effects or callees are
 *   present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_struct_offset_1044b396(void *param_1,ushort param_2)

{
  _DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x32) = param_2 & 0x1ff;
  return;
}

/* @k10d set_flag_bits_in_struct_1044b3ae @ 0x1044b3ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_flag_bits_in_struct_1044b3ae(void *param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x34) =
       *(ushort *)(*(int *)((int)param_1 + 8) + 0x34) | param_2 & 0x81ff;
  return;
}

/* @k10d set_flag_in_nested_struct @ 0x1044b416
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_flag_in_nested_struct(void *param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x38) =
       *(ushort *)(*(int *)((int)param_1 + 8) + 0x38) | param_2 & 0x81ff;
  return;
}

/* @k10d clear_flag_in_struct_field @ 0x1044b43a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_flag_in_struct_field(void *param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x38) =
       *(ushort *)(*(int *)((int)param_1 + 8) + 0x38) & (param_2 & 0x81ff ^ 0xffff);
  return;
}

/* @k10d set_flag_bits_in_struct_1044b47e @ 0x1044b47e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_flag_bits_in_struct_1044b47e(void *param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x36) =
       *(ushort *)(*(int *)((int)param_1 + 8) + 0x36) | param_2 & 0x1ff;
  return;
}

/* @k10d FUN_1044b4a2 @ 0x1044b4a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_flag_bits_in_struct_1044b47e 0x1044b47e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044b4a2(int param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)(param_1 + 8) + 0x36) =
       *(ushort *)(*(int *)(param_1 + 8) + 0x36) & (param_2 & 0x1ff ^ 0xffff);
  return;
}

/* @k10d clear_status_bit_mask @ 0x1044b50a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears specific bits in a 16-bit status field within a struct and resets a global flag.
 * summary:
 *   The function first sets the global variable _DAT_00000300 to 0. It then accesses a
 *   16-bit value at offset 0x3a within a sub-structure pointed to by the field at offset 8
 *   of param_1. It performs a bitwise AND with the inverse of the lower 9 bits of param_2
 *   (param_2 & 0x1ff ^ 0xffff), effectively clearing the bits specified in param_2 within
 *   that status field. No other functions are called.
 * @end */

void clear_status_bit_mask(void *param_1,ushort param_2)

{
  DAT_00000300 = 0;
  DAT_00000300 = 0;
  *(ushort *)(*(int *)((int)param_1 + 8) + 0x3a) =
       *(ushort *)(*(int *)((int)param_1 + 8) + 0x3a) & (param_2 & 0x1ff ^ 0xffff);
  return;
}

/* @k10d check_bit7_of_nested_pointer @ 0x1044b580
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit7_of_nested_pointer(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(ushort *)(*(int *)((int)param_1 + 8) + 0x40) & 0x80) != 0;
}

/* @k10d check_bit10_of_nested_struct @ 0x1044b5b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit10_of_nested_struct(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(ushort *)(*(int *)((int)param_1 + 8) + 0x42) & 0x400) != 0;
}

/* @k10d check_bit9_of_nested_pointer @ 0x1044b5d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit9_of_nested_pointer(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(ushort *)(*(int *)((int)param_1 + 8) + 0x42) & 0x200) != 0;
}

/* @k10d check_bit_8_of_nested_pointer @ 0x1044b5ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit_8_of_nested_pointer(void *param_1)

{
  _DAT_00000300 = 0;
  return (*(volatile ushort *)(*(int *)((int)param_1 + 8) + 0x42) & 0x100) != 0;
}
