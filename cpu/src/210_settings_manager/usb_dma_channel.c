#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_dma_channel.h"

/* @k10d build_parameter_table_entry @ 0x104aae08
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 100-byte struct and fills it with fixed pointers and two indexed 10-word
 *   blocks from SDRAM.
 * summary:
 *   If param_1 is NULL it heap_allocs 100 bytes; on failure returns NULL. It copies seven
 *   fixed words from uRam105b8cc0..uRam105b8d34 into the first seven slots, then copies ten
 *   consecutive 4-byte words from SDRAM base 0x800490e0 indexed by param_2 into slots
 *   7..15, and the same ten words indexed by param_3 into slots 16..24. The caller
 *   initialize_exposure_metering_state is unnamed, so the camera subsystem role is not
 *   determinable from the given context.
 * @end */
uint32_t * usb_dma_channel_new(uint32_t *param_1,int param_2,int param_3)

{
  int iVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)100), param_1 != (uint32_t *)0x0)) {
    *param_1 = uRam105b8cc0;
    param_1[1] = uRam105b8cc4;
    param_1[2] = uRam105b8cc8;
    param_1[3] = uRam105b8ccc;
    param_1[4] = uRam105b8cd0;
    param_1[5] = uRam105b8d30;
    param_1[6] = uRam105b8d34;
    iVar1 = param_2 * 4;
    param_1[7] = *(uint32_t *)(DAT_800490e0/*SDRAM*/ + iVar1);
    param_1[8] = *(uint32_t *)(DAT_800490f0/*SDRAM*/ + iVar1);
    param_1[9] = *(uint32_t *)(DAT_80049100/*SDRAM*/ + iVar1);
    param_1[10] = *(uint32_t *)(DAT_80049110/*SDRAM*/ + iVar1);
    param_1[0xb] = *(uint32_t *)(DAT_80049120/*SDRAM*/ + iVar1);
    param_1[0xc] = *(uint32_t *)(DAT_80049130/*SDRAM*/ + iVar1);
    param_1[0xd] = *(uint32_t *)(DAT_80049140/*SDRAM*/ + iVar1);
    param_1[0xe] = *(uint32_t *)(DAT_80049150/*SDRAM*/ + iVar1);
    param_1[0xf] = *(uint32_t *)(DAT_80049160/*SDRAM*/ + iVar1);
    iVar1 = param_3 * 4;
    param_1[0x10] = *(uint32_t *)(DAT_800490e0/*SDRAM*/ + iVar1);
    param_1[0x11] = *(uint32_t *)(DAT_800490f0/*SDRAM*/ + iVar1);
    param_1[0x12] = *(uint32_t *)(DAT_80049100/*SDRAM*/ + iVar1);
    param_1[0x13] = *(uint32_t *)(DAT_80049110/*SDRAM*/ + iVar1);
    param_1[0x14] = *(uint32_t *)(DAT_80049120/*SDRAM*/ + iVar1);
    param_1[0x15] = *(uint32_t *)(DAT_80049130/*SDRAM*/ + iVar1);
    param_1[0x16] = *(uint32_t *)(DAT_80049140/*SDRAM*/ + iVar1);
    param_1[0x17] = *(uint32_t *)(DAT_80049150/*SDRAM*/ + iVar1);
    param_1[0x18] = *(uint32_t *)(DAT_80049160/*SDRAM*/ + iVar1);
  }
  return param_1;
}

/* @k10d destroy_object_with_flag @ 0x104aaf4c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a cleanup routine on an object and frees its heap block if the second argument's
 *   low bit is set.
 * summary:
 *   Checks that param_1 is non-NULL, then calls init_struct_with_two_helpers(param_1)
 *   unconditionally. If bit 0 of param_2 is set, it calls heap_free on param_1. This
 *   matches the C++ operator delete pattern where a destructor is invoked before freeing
 *   memory, with the flag controlling whether the allocation is actually released.
 * @end */
void usb_dma_channel_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (usb_dma_channel_reset_all(param_1), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d init_struct_with_two_helpers @ 0x104aaf72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a struct by calling two helper functions and zeroing two fields.
 * summary:
 *   The function takes a pointer to a struct (param_1) and calls two unnamed helper
 *   functions, clear_and_set_flag_in_struct and reset_and_flag_object_state, passing the
 *   struct pointer to both. It then explicitly sets the 3rd and 7th 32-bit fields of the
 *   struct (param_1[2] and param_1[6]) to zero. Finally, it returns 1, likely indicating
 *   success. The specific subsystem or data structure being initialized is not determinable
 *   from the provided pseudocode and unknown callees.
 * @end */
uint32_t usb_dma_channel_reset_all(uint32_t *param_1)

{
  usb_dma_channel_reset_tx(param_1);
  usb_dma_channel_reset_rx(param_1);
  *(uint32_t *)param_1[2] = 0;
  *(uint32_t *)param_1[6] = 0;
  return 1;
}

/* @k10d FUN_104aaf94 @ 0x104aaf94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 114 bytes)
 * unit: 210_settings_manager (address-natural: after init_struct_with_two_helpers 0x104aaf72)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_dma_channel_start_tx(uint32_t *param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  *(ushort *)param_1[9] = *(ushort *)param_1[9] & 0x7fff;
  *(ushort *)param_1[9] = *(ushort *)param_1[9] | 0x800;
  do {
  } while ((*(volatile ushort *)param_1[8] & 0x8000) != 0);
  *(uint32_t *)*param_1 = 6;
  *(int *)param_1[4] = param_4;
  *(uint16_t *)param_1[7] = 0x813;
  *(uint32_t *)param_1[10] = param_2;
  *(uint32_t *)param_1[0xb] = param_3;
  *(uint *)param_1[0xe] = param_4 + 3U & 0xfffffffc;
  *(uint32_t *)*param_1 = 0x40002;
  *(uint16_t *)param_1[9] = 0xa04a;
  return;
}

/* @k10d FUN_104ab006 @ 0x104ab006
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 138 bytes)
 * unit: 210_settings_manager (address-natural: after init_struct_with_two_helpers 0x104aaf72)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_dma_channel_start_rx(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint param_4)

{
  uint uVar1;
  ushort uVar2;
  
  *(ushort *)param_1[0x12] = *(ushort *)param_1[0x12] & 0x7fff;
  *(ushort *)param_1[0x12] = *(ushort *)param_1[0x12] | 0x800;
  do {
  } while ((*(volatile ushort *)param_1[0x11] & 0x8000) != 0);
  uVar1 = param_4 + 3 & 0xfffffffc;
  *(uint32_t *)*param_1 = 6;
  *(uint *)param_1[5] = uVar1;
  *(uint *)param_1[3] = param_4;
  *(uint16_t *)param_1[0x10] = 0x823;
  *(uint32_t *)param_1[0x13] = param_3;
  *(uint32_t *)param_1[0x14] = param_2;
  uVar2 = 2;
  if ((param_4 & 0x1f) == 0) {
    uVar2 = 5;
  }
  *(uint *)param_1[0x17] = uVar1;
  *(uint32_t *)*param_1 = 0x20004;
  *(ushort *)param_1[0x12] = uVar2 | 0xa140;
  return;
}

/* @k10d clear_and_set_flag_in_struct @ 0x104ab090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
void usb_dma_channel_reset_tx(uint32_t *param_1)

{
  *(uint16_t *)param_1[9] = 0x800;
  *(uint16_t *)param_1[7] = 0;
  *(uint32_t *)param_1[10] = 0;
  *(uint32_t *)param_1[0xb] = 0;
  *(uint32_t *)param_1[0xc] = 0;
  *(uint32_t *)param_1[0xd] = 0;
  *(uint32_t *)param_1[0xe] = 0;
  do {
  } while ((*(volatile ushort *)param_1[8] & 0x8000) != 0);
  *(ushort *)param_1[8] = 0;
  *(uint *)*param_1 = *(uint *)*param_1 & 0xfffbffff | 4;
  return;
}

/* @k10d reset_and_flag_object_state @ 0x104ab0ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears several fields of a struct, waits for a bit to clear, then sets a flag bit in a
 *   pointer field.
 * summary:
 *   The function writes specific values to offsets 0x10, 0x12, 0x14-0x17 of the object
 *   pointed to by param_1. It then busy-waits until bit 15 of the word at offset 0x11 is
 *   cleared. Finally, it clears that word and sets bit 1 of the 32-bit value stored at the
 *   address pointed to by the first field of the object. No callees are invoked.
 * @end */
void usb_dma_channel_reset_rx(uint32_t *param_1)

{
  *(uint16_t *)param_1[0x12] = 0x800;
  *(uint16_t *)param_1[0x10] = 0;
  *(uint32_t *)param_1[5] = 0;
  *(uint32_t *)param_1[0x13] = 0;
  *(uint32_t *)param_1[0x14] = 0;
  *(uint32_t *)param_1[0x15] = 0;
  *(uint32_t *)param_1[0x16] = 0;
  *(uint32_t *)param_1[0x17] = 0;
  do {
  } while ((*(volatile ushort *)param_1[0x11] & 0x8000) != 0);
  *(ushort *)param_1[0x11] = 0;
  *(uint *)*param_1 = *(uint *)*param_1 & 0xfffdffff | 2;
  return;
}

/* @k10d copy_rodata_table_to_sram @ 0x104ab14a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 32-entry table of 32-bit values from ROM to SDRAM.
 * summary:
 *   The function performs a straight-line copy of 32 consecutive 32-bit words from the ROM
 *   region (0x105b8d3c-0x105b8dc8) to the SDRAM region (0x800490e0-0x8004916c). There are
 *   no function calls, conditional branches, or MMIO operations. The source data is
 *   interleaved in groups of four, suggesting a structured table layout, but the specific
 *   semantic role of the data cannot be determined from the pseudocode alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_dma_channel_init_table(uint32_t param_1)

{
  _DAT_800490e0/*SDRAM*/ = _DAT_105b8d3c/*ROM*/;
  _DAT_800490e4/*SDRAM*/ = _DAT_105b8d60/*ROM*/;
  _DAT_800490e8/*SDRAM*/ = _DAT_105b8d84/*ROM*/;
  _DAT_800490ec/*SDRAM*/ = _DAT_105b8da8/*ROM*/;
  _DAT_800490f0/*SDRAM*/ = _DAT_105b8d40/*ROM*/;
  _DAT_800490f4/*SDRAM*/ = _DAT_105b8d64/*ROM*/;
  _DAT_800490f8/*SDRAM*/ = _DAT_105b8d88/*ROM*/;
  _DAT_800490fc/*SDRAM*/ = _DAT_105b8dac/*ROM*/;
  _DAT_80049100/*SDRAM*/ = _DAT_105b8d44/*ROM*/;
  _DAT_80049104/*SDRAM*/ = _DAT_105b8d68/*ROM*/;
  _DAT_80049108/*SDRAM*/ = _DAT_105b8d8c/*ROM*/;
  _DAT_8004910c/*SDRAM*/ = _DAT_105b8db0/*ROM*/;
  _DAT_80049110/*SDRAM*/ = _DAT_105b8d48/*ROM*/;
  _DAT_80049114/*SDRAM*/ = _DAT_105b8d6c/*ROM*/;
  _DAT_80049118/*SDRAM*/ = _DAT_105b8d90/*ROM*/;
  _DAT_8004911c/*SDRAM*/ = _DAT_105b8db4/*ROM*/;
  _DAT_80049120/*SDRAM*/ = _DAT_105b8d4c/*ROM*/;
  _DAT_80049124/*SDRAM*/ = _DAT_105b8d70/*ROM*/;
  _DAT_80049128/*SDRAM*/ = _DAT_105b8d94/*ROM*/;
  _DAT_8004912c/*SDRAM*/ = _DAT_105b8db8/*ROM*/;
  _DAT_80049130/*SDRAM*/ = _DAT_105b8d50/*ROM*/;
  _DAT_80049134/*SDRAM*/ = _DAT_105b8d74/*ROM*/;
  _DAT_80049138/*SDRAM*/ = _DAT_105b8d98/*ROM*/;
  _DAT_8004913c/*SDRAM*/ = _DAT_105b8dbc/*ROM*/;
  _DAT_80049140/*SDRAM*/ = _DAT_105b8d54/*ROM*/;
  _DAT_80049144/*SDRAM*/ = _DAT_105b8d78/*ROM*/;
  _DAT_80049148/*SDRAM*/ = _DAT_105b8d9c/*ROM*/;
  _DAT_8004914c/*SDRAM*/ = _DAT_105b8dc0/*ROM*/;
  _DAT_80049150/*SDRAM*/ = _DAT_105b8d58/*ROM*/;
  _DAT_80049154/*SDRAM*/ = _DAT_105b8d7c/*ROM*/;
  _DAT_80049158/*SDRAM*/ = _DAT_105b8da0/*ROM*/;
  _DAT_8004915c/*SDRAM*/ = _DAT_105b8dc4/*ROM*/;
  _DAT_80049160/*SDRAM*/ = _DAT_105b8d5c/*ROM*/;
  _DAT_80049164/*SDRAM*/ = _DAT_105b8d80/*ROM*/;
  _DAT_80049168/*SDRAM*/ = _DAT_105b8da4/*ROM*/;
  _DAT_8004916c/*SDRAM*/ = _DAT_105b8dc8/*ROM*/;
  return param_1;
}
