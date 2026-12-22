/* FatfsMediaIo (14 FATFS media I/O helpers) */
#include "frv_intrinsics.h"
#include "fatfs_table_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_media_io.h"

/* @k10d write_data_via_virtual_interface @ 0x1053df1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes data using a virtual method on an object and handles success or specific error
 *   codes.
 * summary:
 *   The function invokes a virtual method at offset 0x58 of the object in param_1, passing
 *   a data pointer, length, and calculated offset. If the call returns 0, it calls
 *   memcpy_bytes with the provided parameters. If it returns -1000, it sets a flag bit in a
 *   status word at param_1+100. Other return values are passed through as error codes.
 * @end */

uint32_t __attribute__((noinline, noipa)) write_data_via_virtual_interface(int param_1,uint32_t param_2,void *param_3,void *param_4,int param_5)

{
  ushort *puVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x70);
  iVar2 = (*(int (**)())((int)param_1 + 0x58))(*(uint32_t *)(param_1 + 0x60),param_2,1,iVar4 + 4);
  if (iVar2 == 0) {
    memcpy_bytes(param_3,(char *)(iVar4 + 4 + param_5),(int)param_4);
    uVar3 = 0;
  }
  else if (iVar2 == -1000) {
    puVar1 = (ushort *)(*(int *)(param_1 + 100) + 0xe);
    *puVar1 = *puVar1 | 1;
    uVar3 = 0xfffffffa;
  }
  else {
    uVar3 = 0xfffffffb;
  }
  return uVar3;
}

/* @k10d write_buffer_via_virtual_method @ 0x1053df7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a buffer in chunks by repeatedly calling a virtual method on an object, tracking
 *   progress and handling specific error codes.
 * summary:
 *   The function iterates through a data buffer (param_4) of length param_3, calling a
 *   virtual function at offset 0x58 of the object (param_1) to send chunks. It tracks the
 *   number of bytes sent in *param_5 and adjusts the source pointer by a stride
 *   (param_1+0xc). If the virtual call returns -1000, it sets a flag in a status structure;
 *   otherwise, it returns -5 on other errors or 0 on success. The module context suggests
 *   this is part of a firmware update process, but the function itself is a generic chunked
 *   write operation.
 * @end */

int __attribute__((noinline, noipa)) write_buffer_via_virtual_method(void *obj, int dst_offset, uint remaining,
                                    void *src_buf, int *bytes_written)
{
  int    stride;
  uint  *chunk_size_ptr;
  signed char ret_code;
  int    call_result;
  uint   chunk_len;

  stride         = *(int  *)((int)obj + 0xc);
  *bytes_written = 0;
  chunk_size_ptr = *(uint **)((int)obj + 0x70);

  while (1) {
    if (remaining == 0)
      return 0;

    chunk_len = *chunk_size_ptr;
    if (remaining < *chunk_size_ptr)
      chunk_len = remaining;

    /* the block device's read function: a pointer field at +0x58 (+0x5c is write), argument at +0x60 */
    call_result = (*(int (**)())((int)obj + 0x58))(
                      *(uint32_t *)((int)obj + 0x60),
                      dst_offset, chunk_len, src_buf);

    if (call_result != 0)
      break;

    dst_offset   += chunk_len;
    src_buf       = (void *)((int)src_buf + (int)chunk_len * stride);
    *bytes_written += chunk_len;
    remaining    -= chunk_len;
  }

  if (call_result == -1000) {
    /* set bit 0 of the 16-bit status word at *(obj+100)+14 */
    uint16_t *status_word =
        (uint16_t *)(*(int *)((int)obj + 100) + 0xe);
    *status_word |= 1;
    ret_code = -6;
  } else {
    ret_code = -5;
  }
  return (int)ret_code;
}

/* @k10d transfer_data_via_virtual_method @ 0x1053e016
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

int __attribute__((noinline, noipa)) transfer_data_via_virtual_method(int param_1,int param_2,uint param_3,int param_4,int *param_5)

{
  int iVar1;
  uint *puVar2;
  signed char cVar3;
  int iVar4;
  uint uVar5;
  
  iVar1 = *(int *)(param_1 + 0xc);
  *param_5 = 0;
  puVar2 = *(uint **)(param_1 + 0x70);
  while( true ) {
    if (param_3 == 0) {
      return 0;
    }
    uVar5 = *puVar2;
    if (param_3 < *puVar2) {
      uVar5 = param_3;
    }
    iVar4 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_2,uVar5,param_4);
    if (iVar4 != 0) break;
    param_2 = param_2 + uVar5;
    param_4 = param_4 + uVar5 * iVar1;
    *param_5 = *param_5 + uVar5;
    param_3 = param_3 - uVar5;
  }
  if (iVar4 == -1000) {
    *(ushort *)(*(int *)(param_1 + 100) + 0xe) = *(ushort *)(*(int *)(param_1 + 100) + 0xe) | 1;
    cVar3 = -6;
  }
  else {
    cVar3 = -5;
  }
  return (int)cVar3;
}

/* @k10d write_two_buffer_blocks @ 0x1053e0b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t
__attribute__((noinline, noipa)) write_two_buffer_blocks(int param_1,uint32_t param_2,uint32_t param_3,void *param_4,int param_5,int param_6
            )

{
  ushort *puVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x70);
  iVar2 = (*(int (**)())((int)param_1 + 0x58))(*(uint32_t *)(param_1 + 0x60),param_2,1,iVar4 + 4);
  if (iVar2 == 0) {
    memcpy_bytes((char *)(iVar4 + 4 + param_6),param_4,param_5);
    iVar2 = (*(int (**)())((int)param_1 + 0x5c))(*(uint32_t *)(param_1 + 0x60),param_3,1,iVar4 + 4);
    uVar3 = 0;
    if (iVar2 != 0) {
      if (iVar2 == -1000) {
        puVar1 = (ushort *)(*(int *)(param_1 + 100) + 0xe);
        *puVar1 = *puVar1 | 1;
        uVar3 = 0xfffffffa;
      }
      else {
        uVar3 = 0xfffffffb;
      }
    }
  }
  else if (iVar2 == -1000) {
    puVar1 = (ushort *)(*(int *)(param_1 + 100) + 0xe);
    *puVar1 = *puVar1 | 1;
    uVar3 = 0xfffffffa;
  }
  else {
    uVar3 = 0xfffffffb;
  }
  return uVar3;
}

/* @k10d transmit_buffer_segment @ 0x1053e144
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Copies a data segment into a fixed-size buffer, pads the remainder, and invokes a
 *   virtual send method.
 * summary:
 *   The function reads a buffer pointer from the object at offset 0x70, copies param_4
 *   bytes from param_3 into the buffer using memcpy_bytes, and zero-fills the remaining
 *   space up to 0x200 bytes using fill_byte_array. It then calls a virtual method (slot 2)
 *   on the object at offset 0x5c, passing the buffer pointer and other parameters. If the
 *   virtual call returns -1000, it sets bit 0 of a 16-bit field at offset 0x64; other non-
 *   zero returns indicate a different error state.
 * @end */

uint32_t __attribute__((noinline, noipa)) transmit_buffer_segment(int param_1,uint32_t param_2,void *param_3,void *param_4)

{
  ushort *puVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 0x70);
  memcpy_bytes((char *)(iVar3 + 4),param_3,(int)param_4);
  fill_byte_array((char *)(iVar3 + 4 + (int)param_4),0,0x200 - (int)param_4);
  iVar3 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_2,1,iVar3 + 4);
  uVar2 = 0;
  if (iVar3 != 0) {
    if (iVar3 == -1000) {
      puVar1 = (ushort *)(*(int *)(param_1 + 100) + 0xe);
      *puVar1 = *puVar1 | 1;
      uVar2 = 0xfffffffa;
    }
    else {
      uVar2 = 0xfffffffb;
    }
  }
  return uVar2;
}

/* @k10d write_two_buffers_via_vtable @ 0x1053e1b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 150 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after transmit_buffer_segment 0x1053e144)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t write_two_buffers_via_vtable(int param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  ushort *puVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x70);
  iVar2 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_2,1,iVar4 + 4);
  if (iVar2 == 0) {
    fill_byte_array((void *)(iVar4 + 4 + param_4),0,0x200 - param_4);
    iVar2 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_3,1,iVar4 + 4);
    uVar3 = 0;
    if (iVar2 != 0) {
      if (iVar2 == -1000) {
        puVar1 = (ushort *)(*(int *)(param_1 + 100) + 0xe);
        *puVar1 = *puVar1 | 1;
        uVar3 = 0xfffffffa;
      }
      else {
        uVar3 = 0xfffffffb;
      }
    }
  }
  else if (iVar2 == -1000) {
    puVar1 = (ushort *)(*(int *)(param_1 + 100) + 0xe);
    *puVar1 = *puVar1 | 1;
    uVar3 = 0xfffffffa;
  }
  else {
    uVar3 = 0xfffffffb;
  }
  return uVar3;
}

/* @k10d write_via_virtual_interface @ 0x1053e24c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t __attribute__((noinline, noipa)) write_via_virtual_interface(void *param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  
  while( true ) {
    if (param_3 == 0) {
      return 0;
    }
    uVar2 = 8;
    if (param_3 < 8) {
      uVar2 = param_3;
    }
    iVar1 = (((vtbl_entry*)((int)param_1))[11].fn)
                      (*(uint32_t *)((int)param_1 + 0x60),param_2,uVar2,_DAT_8005b2b0/*SDRAM*/);
    if (iVar1 != 0) break;
    param_2 = param_2 + uVar2;
    param_3 = param_3 - uVar2;
  }
  if (iVar1 == -1000) {
    *(ushort *)(*(int *)((int)param_1 + 100) + 0xe) =
         *(ushort *)(*(int *)((int)param_1 + 100) + 0xe) | 1;
    return 0xfffffffa;
  }
  return 0xfffffffb;
}

/* @k10d send_two_channel_block @ 0x1053e2b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 154 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_via_virtual_interface 0x1053e24c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t send_two_channel_block(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x70);
  while( true ) {
    iVar2 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_2,1,iVar1 + 4);
    if (iVar2 != 0) {
      if (iVar2 == -1000) {
        *(ushort *)(*(int *)(param_1 + 100) + 0xe) = *(ushort *)(*(int *)(param_1 + 100) + 0xe) | 1;
        return 0xfffffffa;
      }
      return 0xfffffffb;
    }
    iVar2 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_3,1,iVar1 + 4);
    if (iVar2 != 0) break;
    param_2 = param_2 + 1;
    param_4 = param_4 + -1;
    param_3 = param_3 + 1;
    if (param_4 == 0) {
      return 0;
    }
  }
  if (iVar2 == -1000) {
    *(ushort *)(*(int *)(param_1 + 100) + 0xe) = *(ushort *)(*(int *)(param_1 + 100) + 0xe) | 1;
    return 0xfffffffa;
  }
  return 0xfffffffb;
}

/* @k10d allocate_lens_fw_update_buffer @ 0x1053e34c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "sdfs_driver.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t allocate_lens_fw_update_buffer(void)

{
  uint32_t uVar1;
  int iVar2;
  
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    _DAT_800149fc/*SDRAM*/ = (void *)fatfs_pool_alloc((void *)0x230);
    if (_DAT_800149fc/*SDRAM*/ == 0) {
      uVar1 = 0xfffffff4;
    }
    else {
      fill_byte_array(_DAT_800149fc/*SDRAM*/,0,0x230);
      for (iVar2 = 0; iVar2 < 0x230; iVar2 = iVar2 + 0x1c) {
        *(uint32_t *)(iVar2 + (int)_DAT_800149fc/*SDRAM*/) = 0;
      }
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0xfffffda8;
  }
  return uVar1;
}

/* @k10d release_lens_update_buffer @ 0x1053e3b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "sdfs_driver.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void release_lens_update_buffer(void)

{
  if (_DAT_800149fc/*SDRAM*/ != 0) {
    iterate_lens_update_entries();
    fatfs_pool_free(_DAT_800149fc/*SDRAM*/);
    _DAT_800149fc/*SDRAM*/ = (void *)0x0;
  }
  return;
}

/* @k10d iterate_lens_update_entries @ 0x1053e3da
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Loops over 20 lens-update state entries and invokes a handler for those flagged as
 *   active.
 * summary:
 *   Iterates 20 (0x14) 28-byte (0x1c) records starting at DAT_800149fc. For each record
 *   whose first int field equals 1, it calls reset_lens_update_context with a pointer to
 *   that record. The module context is lens firmware update, so this appears to dispatch
 *   per-entry processing for active lens-update items. No other side effects are visible in
 *   this function.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __attribute__((noinline, noipa)) iterate_lens_update_entries(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)((char*)_DAT_800149fc/*SDRAM*/ + iVar2) == 1) {
      reset_lens_update_context((int *)((char*)_DAT_800149fc/*SDRAM*/ + iVar2));
    }
    uVar1 = uVar1 + 1;
    iVar2 = iVar2 + 0x1c;
  } while (uVar1 < 0x14);
  return;
}

/* @k10d init_lens_update_context_1053e40a @ 0x1053e40a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes a lens firmware update context structure by allocating a sub-object and
 *   zeroing fields.
 * summary:
 *   Calls scan_buffer_for_byte_marker to obtain a pointer (stored in param_1[2]). If
 *   successful, it zeroes out 16 bytes of the structure starting at offset 0xc, sets
 *   param_1[1] to the input parameter param_2, and sets the first field (param_1[0]) to 1.
 *   Returns 0 on success or the error code from scan_buffer_for_byte_marker. The module
 *   context is lens firmware update.
 * @end */

int __attribute__((noinline, noipa)) init_lens_update_context_1053e40a(uint32_t *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uStack_14;
  
  iVar1 = scan_buffer_for_byte_marker(&uStack_14);
  if (iVar1 == 0) {
    param_1[2] = uStack_14;
    iVar1 = 0;
    do {
      puVar2 = (uint32_t *)((int)param_1 + iVar1 + 0xc);
      *puVar2 = 0;
      puVar2[1] = 0;
      iVar1 = iVar1 + 8;
    } while (iVar1 < 0x10);
    param_1[1] = param_2;
    *param_1 = 1;
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d allocate_lens_update_slot @ 0x1053e45e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Finds or creates a free entry in a lens firmware update table and returns its pointer.
 * summary:
 *   Iterates through a fixed-size array of 0x1c-byte structures pointed to by
 *   _DAT_800149fc. It checks for an existing entry matching a value obtained from
 *   fatfs_get_tick_count. If no match is found and a free slot (indicated
 *   by a flag of 0) exists, it initializes the slot via init_lens_update_context_1053e40a.
 *   Returns 0 on success with the slot pointer in param_1, or an error code if the table is
 *   full or invalid.
 * @end */
#include "sdfs_driver.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __attribute__((noinline, noipa)) allocate_lens_update_slot(int *param_1)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  int iStack_18;
  
  uVar4 = 0x14;
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    iVar1 = -0x259;
  }
  else {
    fatfs_get_tick_count(&iStack_18);
    uVar2 = 0;
    iVar1 = 0;
    do {
      piVar3 = (int *)((char*)_DAT_800149fc/*SDRAM*/ + iVar1);
      *param_1 = (int)piVar3;
      if (*piVar3 == 1) {
        if (piVar3[1] == iStack_18) {
          return 0;
        }
      }
      else if (uVar2 < uVar4) {
        uVar4 = uVar2;
      }
      uVar2 = uVar2 + 1;
      iVar1 = iVar1 + 0x1c;
    } while ((int)uVar2 < 0x14);
    if (uVar4 < 0x14) {
      *param_1 = (int)((char*)_DAT_800149fc/*SDRAM*/ + uVar4 * 0x1c);
      iVar1 = init_lens_update_context_1053e40a((uint32_t *)(*param_1),(uint32_t)(iStack_18));
      if (iVar1 != 0) {
        *param_1 = 0;
      }
    }
    else {
      *param_1 = 0;
      iVar1 = -0x26c;
    }
  }
  return iVar1;
}

/* @k10d find_and_activate_lens_fw_entry @ 0x1053e4f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after allocate_lens_update_slot 0x1053e45e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "sdfs_driver.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t find_and_activate_lens_fw_entry(void)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int iStack_10;
  
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar1 = 0xfffffda7;
  }
  else {
    fatfs_get_tick_count(&iStack_10);
    uVar2 = 0;
    iVar3 = 0;
    do {
      piVar4 = (int *)((int)_DAT_800149fc/*SDRAM*/ + iVar3);
      if ((*piVar4 == 1) && (piVar4[1] == iStack_10)) {
        reset_lens_update_context(piVar4);
        break;
      }
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 0x1c;
    } while (uVar2 < 0x14);
    uVar1 = 0;
  }
  return uVar1;
}
