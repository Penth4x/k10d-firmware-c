/* ---------------------------------------------------------------------------
 * fw_version.c — FwVersion class (0x08 bytes, 18 methods)
 *
 * Methods (in ROM address order):
 *   zero_init_eight_byte_buffer         @ 0x104676ea
 *   free_heap_block_if_flagged_10467726 @ 0x10467726
 *   fwver_get_major                     @ 0x1046773e
 *   fwver_get_minor                     @ 0x1046774a
 *   combine_two_byte_values             @ 0x10467756
 *   fwver_get_rev                       @ 0x1046777a
 *   fwver_get_build                     @ 0x10467786
 *   combine_two_lookup_results          @ 0x10467792
 *   call_two_helpers_then_third         @ 0x104677b6
 *   read_two_bytes_and_combine          @ 0x104677d2
 *   extract_byte_from_helper_result     @ 0x104677f6
 *   fwver_get_variant                   @ 0x10467806
 *   fwver_get_flags                     @ 0x10467812
 *   fwver_get_check                     @ 0x1046781e
 *   copy_bytes_unaligned                @ 0x1046782a
 *   fwver_read_masked_byte              @ 0x1046786c
 *   fwver_pack_u16_be                   @ 0x10467876
 *   fwver_pack_u32_halves               @ 0x10467880
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_version.h"

/* @k10d zero_init_eight_byte_buffer @ 0x104676ea
 * name: verified (FwVersion constructor: heap_alloc(8) when NULL, zeroes all 8 bytes)
 * unit: 146_firmware_update
 * @end */
FwVersion *zero_init_eight_byte_buffer(FwVersion *self)
{
  int i;

  if (self != NULL || (self = (FwVersion *)heap_alloc((void *)sizeof(FwVersion)), self != NULL)) {
    for (i = 0; i < 8; i++) {
      self->bytes[i] = 0;
    }
  }
  return self;
}

/* @k10d free_heap_block_if_flagged_10467726 @ 0x10467726
 * name: verified (FwVersion destructor: heap_free if flags & 1)
 * unit: 146_firmware_update
 * @end */
void free_heap_block_if_flagged_10467726(FwVersion *self, uint flags)
{
  if (self != NULL && (flags & 1) != 0) {
    heap_free(self);
  }
}

/* @k10d fwver_get_major @ 0x1046773e
 * name: verified (reads byte 0 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_major(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 0, 0xff);
}

/* @k10d fwver_get_minor @ 0x1046774a
 * name: verified (reads byte 1 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_minor(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 1, 0xff);
}

/* @k10d combine_two_byte_values @ 0x10467756
 * name: model (packs major [byte 0] and minor [byte 1] into BE u16)
 * unit: 146_firmware_update
 * @end */
uint32_t combine_two_byte_values(const FwVersion *self)
{
  uint32_t minor = fwver_read_masked_byte(self, 1, 0xff);
  uint32_t major = fwver_read_masked_byte(self, 0, 0xff);
  return fwver_pack_u16_be(self, (ushort)minor, (short)major);
}

/* @k10d fwver_get_rev @ 0x1046777a
 * name: verified (reads byte 2 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_rev(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 2, 0xff);
}

/* @k10d fwver_get_build @ 0x10467786
 * name: verified (reads byte 3 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_build(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 3, 0xff);
}

/* @k10d combine_two_lookup_results @ 0x10467792
 * name: model (packs rev [byte 2] and build [byte 3] into BE u16)
 * unit: 146_firmware_update
 * @end */
uint32_t combine_two_lookup_results(const FwVersion *self)
{
  uint32_t build = fwver_read_masked_byte(self, 3, 0xff);
  uint32_t rev = fwver_read_masked_byte(self, 2, 0xff);
  return fwver_pack_u16_be(self, (ushort)build, (short)rev);
}

/* @k10d call_two_helpers_then_third @ 0x104677b6
 * name: model (packs major.minor.rev.build into BE u32)
 * unit: 146_firmware_update
 * @end */
uint32_t call_two_helpers_then_third(const FwVersion *self)
{
  uint32_t lo_half = combine_two_lookup_results(self);
  uint32_t hi_half = combine_two_byte_values(self);
  return fwver_pack_u32_halves(self, lo_half, (int)hi_half);
}

/* @k10d read_two_bytes_and_combine @ 0x104677d2
 * name: unnamed (packs byte 4 and byte 5 into BE u16)
 * unit: 146_firmware_update
 * @end */
uint32_t read_two_bytes_and_combine(const FwVersion *self)
{
  uint32_t lo_byte = fwver_read_masked_byte(self, 5, 0xff);
  uint32_t hi_byte = fwver_read_masked_byte(self, 4, 0xff);
  return fwver_pack_u16_be(self, (ushort)lo_byte, (short)hi_byte);
}

/* @k10d extract_byte_from_helper_result @ 0x104677f6
 * name: unnamed (extracts top 3 bits of byte 6)
 * unit: 146_firmware_update
 * @end */
uint extract_byte_from_helper_result(const FwVersion *self)
{
  int val = fwver_read_masked_byte(self, 6, 0xe0);
  return (uint)(val >> 5) & 0xff;
}

/* @k10d fwver_get_variant @ 0x10467806
 * name: verified (reads byte 6 of FwVersion with mask 0x10)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_variant(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 6, 0x10);
}

/* @k10d fwver_get_flags @ 0x10467812
 * name: verified (reads byte 6 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_flags(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 6, 0xff);
}

/* @k10d fwver_get_check @ 0x1046781e
 * name: verified (reads byte 7 of FwVersion with mask 0xff)
 * unit: 146_firmware_update
 * @end */
uint32_t fwver_get_check(const FwVersion *self)
{
  return fwver_read_masked_byte(self, 7, 0xff);
}

/* @k10d copy_bytes_unaligned @ 0x1046782a
 * name: model (copies len bytes from src into FwVersion bytes using 3-byte unrolled loop)
 * unit: 146_firmware_update
 * @end */
int copy_bytes_unaligned(FwVersion *self, const void *src, uint32_t tag, int len)
{
  const uint8_t *src_bytes = (const uint8_t *)src;
  int rem;
  int i = 0;

  (void)tag;
  if (len > 0) {
    rem = len - 3;
    if (rem > 2) {
      do {
        self->bytes[i]     = src_bytes[i];
        self->bytes[i + 1] = src_bytes[i + 1];
        self->bytes[i + 2] = src_bytes[i + 2];
        i += 3;
        rem -= 3;
      } while (rem >= 0);
    }
    for (rem = rem + 2; rem >= 0; rem--) {
      self->bytes[i] = src_bytes[i];
      i++;
    }
  }
  return len;
}

/* @k10d fwver_read_masked_byte @ 0x1046786c
 * name: verified (reads self->bytes[offset] & mask)
 * unit: 146_firmware_update
 * @end */
byte fwver_read_masked_byte(const FwVersion *self, int offset, byte mask)
{
  return self->bytes[offset] & mask;
}

/* @k10d fwver_pack_u16_be @ 0x10467876
 * name: verified (packs high byte + low byte into BE u16)
 * unit: 146_firmware_update
 * @end */
ushort fwver_pack_u16_be(const FwVersion *self, ushort lo_byte, short hi_byte)
{
  (void)self;
  return (ushort)((hi_byte << 8) | lo_byte);
}

/* @k10d fwver_pack_u32_halves @ 0x10467880
 * name: verified (packs two 16-bit halves into BE u32)
 * unit: 146_firmware_update
 * @end */
uint fwver_pack_u32_halves(const FwVersion *self, uint lo_half, int hi_half)
{
  (void)self;
  return (uint)(hi_half << 0x10) | lo_half;
}
