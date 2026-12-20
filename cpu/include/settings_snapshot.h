/* ---------------------------------------------------------------------------
 * settings_snapshot.h — SettingsSnapshot class (0x85c bytes, 15 methods)
 *
 * 532-word (0x214) settings data block with 2 header words, slot_id (+0x858),
 * and flags (+0x859) exchanged through SettingsDispatcher (Units 152+153).
 * --------------------------------------------------------------------------- */
#ifndef SETTINGS_SNAPSHOT_H
#define SETTINGS_SNAPSHOT_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

#define SETTINGS_SNAP_WORDS 0x214

typedef struct SettingsSnapshot {
  uint32_t header_a;                  /* +0x000 */
  uint32_t header_b;                  /* +0x004 */
  uint32_t words[SETTINGS_SNAP_WORDS]; /* +0x008..+0x857 (532 words = 0x850 B) */
  uint8_t  slot_id;                   /* +0x858 */
  uint8_t  flags;                     /* +0x859 */
  uint8_t  _pad_85a[2];               /* +0x85a..+0x85b */
} SettingsSnapshot;

_Static_assert(offsetof(SettingsSnapshot, header_a) == 0x000, "SettingsSnapshot.header_a");
_Static_assert(offsetof(SettingsSnapshot, header_b) == 0x004, "SettingsSnapshot.header_b");
_Static_assert(offsetof(SettingsSnapshot, words)    == 0x008, "SettingsSnapshot.words");
_Static_assert(offsetof(SettingsSnapshot, slot_id)  == 0x858, "SettingsSnapshot.slot_id");
_Static_assert(offsetof(SettingsSnapshot, flags)    == 0x859, "SettingsSnapshot.flags");
_Static_assert(sizeof(SettingsSnapshot)             == 0x85c, "SettingsSnapshot size");

SettingsSnapshot *settings_snap_new(SettingsSnapshot *self);
void      settings_snap_delete(SettingsSnapshot *self, uint flags);
uint32_t *settings_snap_data_ptr(SettingsSnapshot *self);
void      settings_snap_load_all(SettingsSnapshot *self, const uint32_t *src);
void      settings_snap_store_all(SettingsSnapshot *self, uint32_t *dst);
void      settings_snap_load_range(SettingsSnapshot *self, const uint32_t *src, int count, int start_idx);
void      settings_snap_store_range(SettingsSnapshot *self, uint32_t *dst, int count, int start_idx);
void      settings_snap_set_word(SettingsSnapshot *self, uint32_t val, int idx);
uint32_t  settings_snap_get_word(SettingsSnapshot *self, int idx);
void      settings_snap_set_header_a(SettingsSnapshot *self, uint32_t val);
uint32_t  settings_snap_get_header_a(SettingsSnapshot *self);
void      settings_snap_set_header_b(SettingsSnapshot *self, uint32_t val);
uint32_t  settings_snap_get_header_b(SettingsSnapshot *self);
void      settings_snap_clear_headers(SettingsSnapshot *self);
void      settings_snap_clear_words(SettingsSnapshot *self);

#endif /* SETTINGS_SNAPSHOT_H */
