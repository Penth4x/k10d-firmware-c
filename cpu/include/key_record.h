/* ---------------------------------------------------------------------------
 * key_record.h — KeyRecord class (vtable 0x105a8a1c, 0x40 bytes, 11 methods)
 *
 * 15-byte camera switch/button state snapshot + rising/falling/changed edge
 * masks decoded via ROM status-item descriptor tables 0x105a686c / 0x105a89dc.
 * --------------------------------------------------------------------------- */
#ifndef KEY_RECORD_H
#define KEY_RECORD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "osd_blitter.h"

typedef struct StatusItemDesc {
  int     byte_offset; /* +0x00: offset into 15-byte state bank */
  uint8_t bit_mask;    /* +0x04: bit mask within byte */
  uint8_t bit_shift;   /* +0x05: right-shift count for multi-bit fields */
  uint8_t _pad[2];     /* +0x06 */
} StatusItemDesc;

_Static_assert(sizeof(StatusItemDesc) == 0x08, "StatusItemDesc size");

typedef struct KeyRecord {
  uint32_t vtable;             /* +0x00: &DAT_105a8a1c (derives from OsdBase) */
  uint8_t  state[15];          /* +0x04..+0x12: current switch state (init 0xff) */
  uint8_t  newly_asserted[15]; /* +0x13..+0x21: rising/pressed edge mask */
  uint8_t  newly_released[15]; /* +0x22..+0x30: falling/released edge mask */
  uint8_t  changed[15];        /* +0x31..+0x3f: any-change edge mask */
} KeyRecord;

_Static_assert(offsetof(KeyRecord, vtable)         == 0x00, "KeyRecord.vtable");
_Static_assert(offsetof(KeyRecord, state)          == 0x04, "KeyRecord.state");
_Static_assert(offsetof(KeyRecord, newly_asserted) == 0x13, "KeyRecord.newly_asserted");
_Static_assert(offsetof(KeyRecord, newly_released) == 0x22, "KeyRecord.newly_released");
_Static_assert(offsetof(KeyRecord, changed)        == 0x31, "KeyRecord.changed");
_Static_assert(sizeof(KeyRecord)                   == 0x40, "KeyRecord size");

KeyRecord            *key_record_new(KeyRecord *self);
void                  key_record_delete(KeyRecord *self, uint flags);
uint32_t              status_item_asserted(KeyRecord *self, int item_id);
uint32_t              status_item_released(KeyRecord *self, int item_id);
bool                  status_item_newly_asserted(KeyRecord *self, uint32_t item_id);
bool                  status_item_newly_released(KeyRecord *self, uint32_t item_id);
bool                  status_item_changed(KeyRecord *self, uint32_t item_id);
int                   extract_status_bitfield(KeyRecord *self, uint32_t item_id);
const StatusItemDesc *status_item_location(int item_id);
void                  key_record_copy_newly_asserted(KeyRecord *self, uint8_t *dst);
void                  key_record_store(KeyRecord *self, const uint8_t *state_src,
                                       const uint8_t *asserted_src,
                                       const uint8_t *released_src,
                                       const uint8_t *changed_src);

#endif /* KEY_RECORD_H */
