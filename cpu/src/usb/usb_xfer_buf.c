#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_rx_ep.h"
#include "usb_buf_util.h"
#include "usb_xfer_buf.h"

/* @k10d alloc_and_zero_small_object @ 0x104ad27e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 0x14-byte object (or uses the provided pointer) and zero-initialises
 *   its first 20 bytes.
 * summary:
 *   If param_1 is NULL it calls heap_alloc(0x14); on success (or if a non-NULL pointer was
 *   passed) it writes zeros to the first four words and the fifth byte of the block.
 *   Returns the pointer in r4. Used by several 0x14-byte class constructors as their
 *   allocation+initialisation step.
 * @end */
UsbXferBuf * usb_xfer_buf_new(UsbXferBuf *self)

{
  if ((self != (UsbXferBuf *)0x0) ||
     (self = (UsbXferBuf *)heap_alloc((void *)0x14), self != (UsbXferBuf *)0x0)) {
    self->data = 0;
    self->capacity = 0;
    self->read_pos = 0;
    self->write_pos = 0;
    self->flags = 0;
  }
  return self;
}

/* @k10d zero_four_words_and_maybe_free @ 0x104ad2ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_xfer_buf_delete(UsbXferBuf *self,uint param_2)

{
  if (self != (UsbXferBuf *)0x0) {
    self->write_pos = 0;
    self->read_pos = 0;
    self->capacity = 0;
    self->data = 0;
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d FUN_104ad2d4 @ 0x104ad2d4
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
void usb_xfer_buf_init_empty(UsbXferBuf *self,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  self->data = param_2;
  self->capacity = param_3;
  self->read_pos = 0;
  self->write_pos = 0;
  self->flags = param_4;
  return;
}

/* @k10d FUN_104ad2ea @ 0x104ad2ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 213_settings_manager (address-natural: after FUN_104ad2d4 0x104ad2d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_xfer_buf_init_full(UsbXferBuf *self,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  self->data = param_2;
  self->capacity = param_3;
  self->read_pos = 0;
  self->write_pos = param_3;
  self->flags = param_4;
  return;
}

/* @k10d clear_two_fields_and_reset @ 0x104ad300
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_xfer_buf_reset(UsbXferBuf *self,int param_2)

{
  self->write_pos = 0;
  self->read_pos = 0;
  if (param_2 != 0) {
    usb_buf_zero((uint32_t *)(self->data),(uint)(self->capacity),(uint32_t)(0));
  }
  return;
}

/* @k10d advance_buffer_read_pointer_104ad326 @ 0x104ad326
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint usb_xfer_buf_advance_write(UsbXferBuf *self,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (self->data != 0) {
    uVar1 = self->capacity - self->write_pos;
    if (param_2 <= uVar1) {
      uVar1 = param_2;
    }
    self->write_pos = self->write_pos + uVar1;
  }
  return uVar1;
}

/* @k10d advance_buffer_read_pointer_104ad348 @ 0x104ad348
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Advances a read pointer within a bounded buffer and returns the number of elements
 *   consumed.
 * summary:
 *   Takes a pointer to a structure containing a valid flag, an end pointer (param_1[1]),
 *   and a current read pointer (param_1[2]). If the structure is valid, it calculates the
 *   remaining capacity, clamps the requested count (param_2) to that capacity, advances the
 *   read pointer by the clamped amount, and returns the clamped count. If the structure is
 *   invalid, it returns 0 without modifying the pointers. This is a standard bounded buffer
 *   read/advance operation.
 * @end */
uint usb_xfer_buf_advance_read(UsbXferBuf *self,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (self->data != 0) {
    uVar1 = self->capacity - self->read_pos;
    if (param_2 <= uVar1) {
      uVar1 = param_2;
    }
    self->read_pos = self->read_pos + uVar1;
  }
  return uVar1;
}

/* @k10d advance_buffer_pointer @ 0x104ad36a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Advances a pointer within a buffer structure by a computed offset, using either a
 *   scaled offset or a direct offset based on alignment.
 * summary:
 *   The function takes a pointer to a structure (param_1) where the first field is a base
 *   pointer and the fourth field is an offset. It checks if the offset is 4-byte aligned.
 *   If aligned, it calls copy_bytes_with_alignment with a scaled offset and remaining size;
 *   otherwise, it calls copy_bytes_aligned with the new absolute address. It then updates
 *   the offset field in the structure by the returned value and returns that value. The
 *   specific behavior of the callees is unknown, but the structure manipulation suggests a
 *   buffer or stream cursor advancement.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int usb_xfer_buf_write_words(UsbXferBuf *self,uint32_t *param_2,uint32_t param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (int)self->data;
  iVar3 = 0;
  if (iVar2 != 0) {
    uVar1 = self->write_pos;
    if ((uVar1 & 3) == 0) {
      iVar3 = usb_buf_copy_words32((uint32_t *)((uVar1 >> (_DAT_800491c0/*SDRAM*/ & 0x1f)) * 4 + iVar2),(uint32_t *)(param_2),(uint)(param_3), (uint)(self->capacity - uVar1));
    }
    else {
      iVar3 = usb_buf_copy_bytes((uint8_t *)(iVar2 + uVar1),(uint8_t *)param_2,(uint)(param_3),(uint)(self->capacity - uVar1));
    }
    self->write_pos = self->write_pos + iVar3;
  }
  return iVar3;
}

/* @k10d dispatch_aligned_or_unaligned_copy @ 0x104ad3be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects an aligned or unaligned copy helper based on pointer alignment, then reports
 *   the result.
 * summary:
 *   Checks that both param_1 and *param_2 are non-null. If the offset in param_2[2] and
 *   param_1[3] are both 4-byte aligned, it calls advance_buffer_pointer with a computed
 *   pointer (offset shifted by a global shift amount and added to *param_2); otherwise it
 *   calls advance_stream_read_cursor with a byte pointer. The return value is passed to
 *   advance_buffer_read_pointer_104ad348 and returned.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int usb_xfer_buf_copy_from_buf(UsbXferBuf *self,UsbXferBuf *param_2,uint32_t param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = (int)param_2->data;
  if ((self->data != 0) && (iVar1 != 0)) {
    uVar2 = param_2->read_pos;
    if (((uVar2 & 3) == 0) && ((self->write_pos & 3U) == 0)) {
      iVar3 = usb_xfer_buf_write_words(self,(uint32_t *)((uVar2 >> (_DAT_800491c0/*SDRAM*/ & 0x1f)) * 4 + iVar1),
                           param_3);
    }
    else {
      iVar3 = usb_xfer_buf_write_bytes(self,(uint8_t *)(iVar1 + uVar2),param_3);
    }
    usb_xfer_buf_advance_read(param_2,iVar3);
  }
  return iVar3;
}

/* @k10d advance_stream_read_cursor @ 0x104ad410
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a chunk from a stream object and advances its internal offset by the number of
 *   bytes consumed.
 * summary:
 *   Checks if the stream object (param_1) is null; if so returns 0. Otherwise calls
 *   copy_bytes_aligned with the current data pointer (param_1[0] + param_1[3]), destination
 *   buffer (param_2), length (param_3), and remaining size (param_1[1] - param_1[3]). The
 *   return value of the callee is added to the offset field (param_1[3]) and returned. This
 *   is a standard buffered read wrapper that tracks position within a memory region.
 * @end */
int usb_xfer_buf_write_bytes(UsbXferBuf *self,uint8_t *param_2,uint32_t param_3)

{
  int iVar1;
  
  if (self->data == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = usb_buf_copy_bytes((uint8_t *)(self->data + self->write_pos),param_2,param_3,self->capacity - self->write_pos);
    self->write_pos = self->write_pos + iVar1;
  }
  return iVar1;
}

/* @k10d append_bytes_to_dynamic_buffer @ 0x104ad444
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint usb_xfer_buf_write_from_fifo(UsbXferBuf *self,uint32_t *param_2,uint param_3)

{
  uint32_t *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint32_t uStack_c;
  
  uVar4 = 0;
  if ((self->data != 0) && ((self->write_pos & 3U) == 0)) {
    uVar4 = self->capacity - self->write_pos;
    if (param_3 <= uVar4) {
      uVar4 = param_3;
    }
    iVar2 = usb_buf_div_pow2(uVar4,4,0);
    iVar3 = usb_buf_div_pow2(self->write_pos,4,0);
    puVar1 = (uint32_t *)(self->data + iVar3 * 4);
    if (iVar2 != 0) {
      iVar2 = iVar2 + -3;
      if (2 < iVar2) {
        do {
          *puVar1 = *param_2;
          puVar1[1] = *param_2;
          puVar1[2] = *param_2;
          iVar2 = iVar2 + -3;
          puVar1 = puVar1 + 3;
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        *puVar1 = *param_2;
        puVar1 = puVar1 + 1;
      }
    }
    if ((uVar4 & 3) != 0) {
      uStack_c = *param_2;
      usb_buf_copy_bytes(puVar1,&uStack_c,uVar4 & 3,0);
    }
    self->write_pos = self->write_pos + uVar4;
  }
  return uVar4;
}

/* @k10d advance_buffer_read_pointer_104ad4f8 @ 0x104ad4f8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a chunk from a buffer, advancing the internal offset by the number of bytes
 *   consumed.
 * summary:
 *   Checks if the buffer object (param_1) is valid and if the current offset (param_1[2])
 *   is within bounds. Depending on whether the offset is 4-byte aligned, it calls either
 *   copy_bytes_with_alignment or copy_bytes_aligned to copy data into param_2. It then
 *   updates the offset in param_1[2] by the return value of the copy function. The specific
 *   behavior of the callees is unknown, but the structure strongly suggests a buffered I/O
 *   or stream reading operation.
 * @end */
int usb_xfer_buf_read_words(UsbXferBuf *self,void *param_2,uint32_t param_3)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = 0;
  if (self->data != 0) {
    uVar2 = self->read_pos;
    if ((uVar2 & 3) == 0) {
      iVar1 = usb_buf_div_pow2(uVar2,4,0);
      iVar1 = usb_buf_copy_words32((uint32_t *)(param_2),(uint32_t *)(self->data + iVar1 * 4),(uint)(param_3),(uint)(self->write_pos - self->read_pos));
    }
    else {
      iVar1 = usb_buf_copy_bytes((uint8_t *)(param_2),(uint8_t *)(self->data + uVar2),(uint)(param_3),(uint)(self->write_pos - uVar2));
    }
    self->read_pos = self->read_pos + iVar1;
  }
  return iVar1;
}

/* @k10d dispatch_buffer_copy @ 0x104ad562
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies data from a source buffer to a destination, selecting an aligned or unaligned
 *   copy routine based on pointer alignment.
 * summary:
 *   The function checks if the source and destination pointers (param_1 and param_2) are
 *   non-null and 4-byte aligned. If aligned, it calls extract_bitfield_with_offset (likely
 *   a size calculation or alignment helper) and advance_buffer_read_pointer_104ad4f8
 *   (likely an aligned copy). If unaligned, it calls append_to_buffer (likely an unaligned
 *   copy). Finally, it updates the destination structure via
 *   advance_buffer_read_pointer_104ad326 with the result of the copy operation. The
 *   specific camera subsystem is not identifiable from the pseudocode alone.
 * @end */
/* WARNING: Instruction at (ram,0x104ad590) overlaps instruction at (ram,0x104ad58e)
    */

int usb_xfer_buf_copy_to_buf(UsbXferBuf *self,UsbXferBuf *param_2,uint32_t param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = (int)param_2->data;
  if ((self->data != 0) && (iVar3 != 0)) {
    uVar1 = param_2->write_pos;
    if (((uVar1 & 3) == 0) && ((self->read_pos & 3U) == 0)) {
      iVar2 = usb_buf_div_pow2(uVar1,4,0);
      iVar2 = usb_xfer_buf_read_words(self,(char *)(iVar2 * 4 + iVar3),param_3);
    }
    else {
      iVar2 = usb_xfer_buf_read_bytes(self,(uint8_t *)(iVar3 + uVar1),param_3);
    }
    usb_xfer_buf_advance_write(param_2,iVar2);
  }
  return iVar2;
}

/* @k10d append_to_buffer @ 0x104ad5c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_xfer_buf_read_bytes(UsbXferBuf *self,uint8_t *param_2,uint32_t param_3)

{
  int iVar1;
  
  if (self->data != 0) {
    iVar1 = usb_buf_copy_bytes(param_2,(uint8_t *)(self->data + self->read_pos),param_3,self->write_pos - self->read_pos);
    self->read_pos = self->read_pos + iVar1;
  }
  return param_3;
}

/* @k10d read_bytes_from_buffer @ 0x104ad600
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a specified number of bytes from a source buffer to a destination, advancing the
 *   source offset.
 * summary:
 *   The function reads up to param_3 bytes from the buffer pointed to by *param_1, starting
 *   at the offset stored in param_1[2]. It uses extract_bitfield_with_offset to calculate
 *   byte offsets (likely multiplying by 4 or handling alignment) and performs the copy in
 *   chunks of 3 bytes followed by a remainder loop. Finally, it updates the offset in
 *   param_1[2] by the number of bytes read and returns that count. The caller
 *   check_and_update_timer_state is a virtual method, suggesting this is part of a stream
 *   or buffer interface.
 * @end */
uint usb_xfer_buf_read_to_fifo(UsbXferBuf *self,uint32_t *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  uint uVar5;
  uint32_t uVar6;
  
  uVar5 = 0;
  if ((self->data != 0) && (uVar1 = self->read_pos, (uVar1 & 3) == 0)) {
    uVar5 = self->write_pos - uVar1;
    if (param_3 < self->write_pos - uVar1) {
      uVar5 = param_3;
    }
    iVar2 = usb_buf_div_pow2(uVar1,4,0);
    puVar3 = (uint32_t *)(self->data + iVar2 * 4);
    uVar1 = uVar5 & 3;
    iVar2 = usb_buf_div_pow2(uVar5,4,0);
    if (iVar2 != 0) {
      iVar2 = iVar2 + -3;
      if (2 < iVar2) {
        do {
          *param_2 = *puVar3;
          puVar4 = puVar3 + 2;
          *param_2 = puVar3[1];
          puVar3 = puVar3 + 3;
          *param_2 = *puVar4;
          iVar2 = iVar2 + -3;
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        uVar6 = *puVar3;
        puVar3 = puVar3 + 1;
        *param_2 = uVar6;
      }
    }
    if (uVar1 != 0) {
      iVar2 = uVar1 - 3;
      if (2 < iVar2) {
        do {
          *(uint8_t *)param_2 = *(uint8_t *)puVar3;
          *(uint8_t *)((int)param_2 + 1) = *(uint8_t *)((int)puVar3 + 1);
          *(uint8_t *)((int)param_2 + 2) = *(uint8_t *)((int)puVar3 + 2);
          param_2 = (uint32_t *)((int)param_2 + 3);
          iVar2 = iVar2 + -3;
          puVar3 = (uint32_t *)((int)puVar3 + 3);
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        *(uint8_t *)param_2 = *(uint8_t *)puVar3;
        param_2 = (uint32_t *)((int)param_2 + 1);
        puVar3 = (uint32_t *)((int)puVar3 + 1);
      }
    }
  }
  self->read_pos = self->read_pos + uVar5;
  return uVar5;
}

/* @k10d store_byte_from_helper @ 0x104ad6dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with argument 4 and stores the returned byte into a global at
 *   0x800491c0.
 * summary:
 *   The function invokes find_index_in_table with the constant 4, casts the returned byte
 *   to uint, and writes it to the global DAT_800491c0 in SDRAM. No other side effects or
 *   camera-specific operations are visible in the pseudocode.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void usb_xfer_buf_init_shift(void)

{
  byte bVar1;
  
  bVar1 = usb_buf_log2_pow2(4);
  _DAT_800491c0/*SDRAM*/ = (uint)bVar1;
  return;
}
