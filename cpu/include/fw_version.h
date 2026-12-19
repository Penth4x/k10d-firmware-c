/* ---------------------------------------------------------------------------
 * fw_version.h — FwVersion class (0x08 bytes, 18 methods)
 *
 * 8-byte firmware version record embedded at FwUpdater+0x205 (major, minor,
 * rev, build, variant, flags, check) sent/received during companion handshake.
 * --------------------------------------------------------------------------- */
#ifndef FW_VERSION_H
#define FW_VERSION_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct FwVersion {
  uint8_t bytes[8];
} FwVersion;

typedef char _fwversion_size_check[(sizeof(FwVersion) == 0x08) ? 1 : -1];

static inline uint8_t fwver_get_byte(const FwVersion *v, int off, uint8_t mask)
{
  return v->bytes[off] & mask;
}

FwVersion *zero_init_eight_byte_buffer(FwVersion *self);
void       free_heap_block_if_flagged_10467726(FwVersion *self, uint flags);
uint32_t   fwver_get_major(const FwVersion *self);
uint32_t   fwver_get_minor(const FwVersion *self);
uint32_t   combine_two_byte_values(const FwVersion *self);
uint32_t   fwver_get_rev(const FwVersion *self);
uint32_t   fwver_get_build(const FwVersion *self);
uint32_t   combine_two_lookup_results(const FwVersion *self);
uint32_t   call_two_helpers_then_third(const FwVersion *self);
uint32_t   read_two_bytes_and_combine(const FwVersion *self);
uint       extract_byte_from_helper_result(const FwVersion *self);
uint32_t   fwver_get_variant(const FwVersion *self);
uint32_t   fwver_get_flags(const FwVersion *self);
uint32_t   fwver_get_check(const FwVersion *self);
int        copy_bytes_unaligned(FwVersion *self, const void *src, uint32_t tag, int len);
byte       fwver_read_masked_byte(const FwVersion *self, int offset, byte mask);
ushort     fwver_pack_u16_be(const FwVersion *self, ushort lo_byte, short hi_byte);
uint       fwver_pack_u32_halves(const FwVersion *self, uint lo_half, int hi_half);

#endif /* FW_VERSION_H */
