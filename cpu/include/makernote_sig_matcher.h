/* ---------------------------------------------------------------------------
 * makernote_sig_matcher.h — MakernoteSigMatcher (0x18 bytes: singleton matching Pentax "AOC\0" & "PENTAX " MakerNote headers), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef MAKERNOTE_SIG_MATCHER_H
#define MAKERNOTE_SIG_MATCHER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct MakernoteSigMatcher {
  uint16_t aoc_len;        /* +0x00: 4 ("AOC\0" signature length) */
  uint16_t aoc_hdr_len;    /* +0x02: 6 (AOC MakerNote header length) */
  uint16_t pad_04;         /* +0x04: 0 */
  uint16_t aoc_sig_len;    /* +0x06: 4 */
  uint16_t aoc_ifd_off;    /* +0x08: 6 (IFD offset after AOC header) */
  uint16_t pentax_len;     /* +0x0a: 4-byte aligned length of "PENTAX " signature */
  uint16_t pentax_hdr_len; /* +0x0c: pentax_len + 2 */
  uint16_t pad_0e;         /* +0x0e: 0 */
  uint16_t pentax_sig_len; /* +0x10: pentax_len */
  uint16_t pentax_ifd_off; /* +0x12: pentax_len + 2 */
  char *pentax_str;        /* +0x14: heap-allocated space-padded "PENTAX " signature */
} MakernoteSigMatcher;

_Static_assert(sizeof(MakernoteSigMatcher) == 0x18, "MakernoteSigMatcher size");
_Static_assert(offsetof(MakernoteSigMatcher, pentax_len) == 0x0a, "pentax_len offset");
_Static_assert(offsetof(MakernoteSigMatcher, pentax_str) == 0x14, "pentax_str offset");

MakernoteSigMatcher *makernote_sig_matcher_get_instance(void);
bool makernote_sig_matcher_match_aoc(MakernoteSigMatcher *self, void *header_buf);
bool makernote_sig_matcher_check_header(MakernoteSigMatcher *self, void *header_buf);
MakernoteSigMatcher *makernote_sig_matcher_new(MakernoteSigMatcher *self);
void makernote_sig_matcher_delete(MakernoteSigMatcher *self, uint flags);

#endif /* MAKERNOTE_SIG_MATCHER_H */
