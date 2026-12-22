/* Target #134 Phase A: SdCardCsdAndBase (cls_105a1798 + cls_105a1838) verbatim consolidation (31 -> 1).
 * 0x104467a6..0x1044742e consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

/* @k10d cls_105a1798_new @ 0x104467a6
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105a1798; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1798 (vtable 0x105a1798, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a1798; returns param_1
 * @end */

cls_105a1798 * cls_105a1798_new(cls_105a1798 *param_1,uint32_t param_2)

{
  if ((param_1 != (cls_105a1798 *)0x0) ||
     (param_1 = (cls_105a1798 *)heap_alloc((void *)0x1c), param_1 != (cls_105a1798 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    param_1->field_0x4 = 0x105a1798/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a1810/*ROM*/;
    param_1->field_0x10 = param_2;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1a = 0;
  }
  return param_1;
}

/* @k10d cls_105a1798_delete @ 0x104467fe
 * name: verified (structural evidence: stores vtable 0x105a1798 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1798 (vtable 0x105a1798): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1798 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a1798_delete(cls_105a1798 *param_1,uint param_2)

{
  if (param_1 != (cls_105a1798 *)0x0) {
    param_1->field_0x4 = 0x105a1798/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a1810/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105a1838_new @ 0x10446840
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a1838; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1838 (vtable 0x105a1838, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a1838; returns param_1
 * @end */

int cls_105a1838_new(cls_105a1838 *param_1)

{
  if ((param_1 != (cls_105a1838 *)0x0) ||
     (param_1 = (cls_105a1838 *)heap_alloc((void *)8), param_1 != (cls_105a1838 *)0x0)) {
    service_base_new((ServiceBase *)param_1);
    param_1->field_0x4 = 0x105a1838/*ROM*/;
  }
  return (int)param_1;
}

/* @k10d cls_105a1838_delete @ 0x10446876
 * name: verified (structural evidence: stores vtable 0x105a1838 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1838 (vtable 0x105a1838): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1838 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a1838_delete(cls_105a1838 *param_1,uint param_2)

{
  if (param_1 != (cls_105a1838 *)0x0) {
    param_1->field_0x4 = 0x105a1838/*ROM*/;
    service_base_delete((ServiceBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d get_or_init_sram_block_10446e84 @ 0x10446e84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t get_or_init_sram_block_10446e84(void)

{
  if (iRam8002efd4 == 0) {
    iRam8002efd4 = 1;
    alloc_one_byte_if_null_10446eb6(0x8002efd0/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fde4/*SDRAM*/);
  }
  return 0x8002efd0/*SDRAM*/;
}

/* @k10d alloc_one_byte_if_null_10446eb6 @ 0x10446eb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_one_byte_if_null_10446eb6(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_10446eca @ 0x10446eca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10446eca(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_16_bytes_10446ee2 @ 0x10446ee2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10446efc) overlaps instruction at (ram,0x10446efa)
    */

uint8_t * alloc_and_zero_16_bytes_10446ee2(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x10), param_1 != (uint8_t *)0x0)) {
    initialize_lens_update_object(param_1,0x10);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
  }
  return param_1;
}

/* @k10d free_heap_if_flagged_10446f50 @ 0x10446f50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_10446f50(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d empty_stub_10446fb6 @ 0x10446fb6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10446f50 0x10446f50)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10446fb6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d read_byte_at_offset_14 @ 0x10446fce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_14(int param_1)

{
  return *(uint8_t *)(param_1 + 0xe);
}

/* @k10d add_offset_to_low_nibble @ 0x10446fd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int add_offset_to_low_nibble(uint32_t param_x0)
{
  uint uVar1;
  
  uVar1 = read_byte_at_offset_14((uint32_t)param_x0);
  return (uVar1 & 0xf) + 0x7cd;
}

/* @k10d extract_nibble_from_shifted_value @ 0x10446fe8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint extract_nibble_from_shifted_value(uint32_t param_x0)
{
  int iVar1;
  
  iVar1 = read_byte_at_offset_14((uint32_t)param_x0);
  return iVar1 >> 4 & 0xf;
}

/* @k10d alloc_and_zero_16_bytes_10446ff8 @ 0x10446ff8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates 16 bytes from the heap (or uses a provided pointer) and zeroes the entire
 *   block.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc(0x10) to obtain a 16-byte block. It then calls
 *   initialize_lens_update_object with the pointer and size 0x10, followed by explicitly
 *   setting all 16 bytes to zero. Returns the pointer to the zeroed memory block.
 * @end */

/* WARNING: Instruction at (ram,0x10447012) overlaps instruction at (ram,0x10447010)
    */

uint8_t * alloc_and_zero_16_bytes_10446ff8(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x10), param_1 != (uint8_t *)0x0)) {
    initialize_lens_update_object(param_1,0x10);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
  }
  return param_1;
}

/* @k10d free_heap_if_flagged_10447066 @ 0x10447066
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_10447066(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d empty_stub_104470cc @ 0x104470cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447066 0x10447066)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104470cc(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_104470d8 @ 0x104470d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447066 0x10447066)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_104470d8(byte *param_1)

{
  return (int)(uint)*param_1 >> 2 & 0xf;
}

/* @k10d read_byte_at_offset_3_104470ee @ 0x104470ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_3_104470ee(int param_1)

{
  return *(uint8_t *)(param_1 + 3);
}

/* @k10d sd_csd_read_bl_len @ 0x1044710e
 * name: verified (structural evidence: decomp: b[5] & 0xf)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts the 4-bit READ_BL_LEN field from a CSD register image (byte 5 low nibble).
 * summary:
 *   VERIFIED: decomp: b[5] & 0xf
 * @end */

byte sd_csd_read_bl_len(int param_1)

{
  return *(byte *)(param_1 + 5) & 0xf;
}

/* @k10d sd_csd_c_size @ 0x10447148
 * name: verified (structural evidence: decomp: (b[6]&3)<<10 | b[7]<<2 | b[8]>>6)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts the 12-bit C_SIZE field (CSD v1 bits 73:62) from a CSD register image.
 * summary:
 *   VERIFIED: decomp: (b[6]&3)<<10 | b[7]<<2 | b[8]>>6
 * @end */

uint sd_csd_c_size(int param_1)

{
  return (*(byte *)(param_1 + 6) & 3) << 10 | (uint)*(byte *)(param_1 + 7) << 2 |
         (int)(uint)*(byte *)(param_1 + 8) >> 6;
}

/* @k10d sd_csd_c_size_mult @ 0x10447196
 * name: verified (structural evidence: decomp: (b[9]&3)<<1 | b[10]>>7)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts the 3-bit C_SIZE_MULT field (CSD v1 bits 49:47) from a CSD register image.
 * summary:
 *   VERIFIED: decomp: (b[9]&3)<<1 | b[10]>>7
 * @end */

uint sd_csd_c_size_mult(int param_1)

{
  return (*(byte *)(param_1 + 9) & 3) << 1 | (int)(uint)*(byte *)(param_1 + 10) >> 7;
}

/* @k10d FUN_10447236 @ 0x10447236
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sd_csd_c_size_mult 0x10447196)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_10447236(int param_1)

{
  return (int)(uint)*(byte *)(param_1 + 0xe) >> 5 & 1;
}

/* @k10d sd_csd_capacity_sectors @ 0x10447266
 * name: verified (structural evidence: decomp: (c_size+1) * (2<<(mult+1)) * ((2<<(bl_len-1))>>9))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Card capacity in 512-byte sectors from a CSD v1 image: (C_SIZE+1) * 2^(C_SIZE_MULT+2) *
 *   2^READ_BL_LEN / 512.
 * summary:
 *   VERIFIED: decomp: (c_size+1) * (2<<(mult+1)) * ((2<<(bl_len-1))>>9)
 * @end */

int sd_csd_capacity_sectors(uint32_t param_1)

{
  char cVar2;
  char cVar3;
  int iVar1;
  
  cVar2 = sd_csd_read_bl_len((uint32_t)param_1);
  cVar3 = sd_csd_c_size_mult(param_1);
  iVar1 = sd_csd_c_size(param_1);
  return (iVar1 + 1) * (2 << (cVar3 + 1U & 0xf)) * ((uint)(2 << (cVar2 - 1U & 0xf)) >> 9);
}

/* @k10d compute_scaled_table_lookup @ 0x10447296
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a table lookup using two indices derived from param_1 and returns a scaled
 *   product.
 * summary:
 *   Calls read_byte_at_offset_3_104470ee twice: once with no argument to get an index into
 *   a table at 0x105a18e4, and once with param_1 to get an index into a table at
 *   0x105a1904. It extracts the low 3 bits of the first result and bits 3-6 of the second
 *   result to index into two separate 8-entry integer tables. The function returns the
 *   product of the first table entry and the second table entry divided by 10.
 * @end */

int compute_scaled_table_lookup(uint32_t param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = read_byte_at_offset_3_104470ee((uint32_t)param_1);
  iVar2 = read_byte_at_offset_3_104470ee(param_1);
  return *(int *)((iVar2 >> 3 & 0xfU) * 4 + 0x105a1904/*ROM*/) *
         (*(uint *)((uVar1 & 7) * 4 + 0x105a18e4/*ROM*/) / 10);
}

/* @k10d alloc_and_init_512_bytes @ 0x10447314
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x200-byte block and initializes it via two helper calls.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc(0x200) to obtain a 512-byte buffer. It then
 *   calls initialize_lens_update_object and fill_byte_array on the buffer, likely
 *   performing zeroing or initialization. Returns the pointer to the allocated or provided
 *   buffer.
 * @end */

/* WARNING: Instruction at (ram,0x10447330) overlaps instruction at (ram,0x1044732e)
    */

void * alloc_and_init_512_bytes(void *param_1)

{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x200), param_1 != 0)) {
    initialize_lens_update_object(param_1,0x200);
    fill_byte_array(param_1,0,0x200);
  }
  return param_1;
}

/* @k10d free_heap_if_flagged_10447356 @ 0x10447356
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_10447356(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d empty_stub_1044736e @ 0x1044736e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447356 0x10447356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1044736e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_10447378 @ 0x10447378
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447356 0x10447356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_10447378(int param_1)

{
  return (uint)*(byte *)(param_1 + 0xd7) << 0x18 | (uint)*(byte *)(param_1 + 0xd6) << 0x10 |
         (uint)*(byte *)(param_1 + 0xd5) << 8 | (uint)*(byte *)(param_1 + 0xd4);
}

/* @k10d FUN_104473da @ 0x104473da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447356 0x10447356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104473da(int param_1)

{
  return (*(byte *)(param_1 + 0xc4) & 2) == 2;
}

/* @k10d FUN_104473ec @ 0x104473ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after free_heap_if_flagged_10447356 0x10447356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_104473ec(int param_1)

{
  return (*(byte *)(param_1 + 0xc4) & 1) == 1;
}

/* @k10d clamp_value_to_max_1044742e @ 0x1044742e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint clamp_value_to_max_1044742e(uint param_1,uint param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}
