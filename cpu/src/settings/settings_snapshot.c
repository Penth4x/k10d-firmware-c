/* ---------------------------------------------------------------------------
 * settings_snapshot.c — SettingsSnapshot class (0x85c bytes, 15 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"

/* @k10d settings_snap_new @ 0x1046c686
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
SettingsSnapshot *settings_snap_new(SettingsSnapshot *self)
{
  int i;

  if ((self != (SettingsSnapshot *)0x0) ||
      (self = (SettingsSnapshot *)heap_alloc((void *)sizeof(SettingsSnapshot)),
       self != (SettingsSnapshot *)0x0)) {
    self->header_a = 0;
    self->header_b = 0;
    self->slot_id = 0;
    self->flags = 0;
    for (i = 0; i < SETTINGS_SNAP_WORDS; i += 4) {
      self->words[i]     = 0;
      self->words[i + 1] = 0;
      self->words[i + 2] = 0;
      self->words[i + 3] = 0;
    }
  }
  return self;
}

/* @k10d settings_snap_delete @ 0x1046c6dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
void settings_snap_delete(SettingsSnapshot *self, uint flags)
{
  if ((self != (SettingsSnapshot *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
}

/* @k10d settings_snap_data_ptr @ 0x1046c6f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
uint32_t *settings_snap_data_ptr(SettingsSnapshot *self)
{
  return self->words;
}

/* @k10d settings_snap_load_all @ 0x1046c6f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the two input parameters and two fixed constants.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   settings_snap_load_range, appending the constant 0x214 as the third argument and 0 as the
 *   fourth. It performs no other operations or side effects. The specific role of the
 *   underlying helper is unknown as it is not named.
 * @end */
void settings_snap_load_all(SettingsSnapshot *self, const uint32_t *src)
{
  settings_snap_load_range(self, src, SETTINGS_SNAP_WORDS, 0);
}

/* @k10d settings_snap_store_all @ 0x1046c706
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the two input parameters plus two fixed constants.
 * summary:
 *   The function is a thin wrapper that forwards param_1 and param_2 to settings_snap_store_range,
 *   appending the constant 0x214 as the third argument and 0 as the fourth. No other logic,
 *   state changes, or side effects are visible in this function itself. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */
void settings_snap_store_all(SettingsSnapshot *self, uint32_t *dst)
{
  settings_snap_store_range(self, dst, SETTINGS_SNAP_WORDS, 0);
}

/* @k10d settings_snap_load_range @ 0x1046c714
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
void settings_snap_load_range(SettingsSnapshot *self, const uint32_t *src, int count, int start_idx)
{
  int i = 0;
  int rem;

  if (0 < count) {
    rem = count - 3;
    if (2 < rem) {
      do {
        self->words[start_idx]     = src[i];
        self->words[start_idx + 1] = src[i + 1];
        self->words[start_idx + 2] = src[i + 2];
        i += 3;
        start_idx += 3;
        rem -= 3;
      } while (-1 < rem);
    }
    rem += 2;
    if (-1 < rem) {
      do {
        self->words[start_idx] = src[i];
        i += 1;
        start_idx += 1;
        rem -= 1;
      } while (-1 < rem);
    }
  }
}

/* @k10d settings_snap_store_range @ 0x1046c76a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
void settings_snap_store_range(SettingsSnapshot *self, uint32_t *dst, int count, int start_idx)
{
  int i = 0;
  int rem;

  if (0 < count) {
    rem = count - 3;
    if (2 < rem) {
      do {
        dst[i]     = self->words[start_idx];
        dst[i + 1] = self->words[start_idx + 1];
        dst[i + 2] = self->words[start_idx + 2];
        start_idx += 3;
        rem -= 3;
        i += 3;
      } while (-1 < rem);
    }
    rem += 2;
    if (-1 < rem) {
      do {
        dst[i] = self->words[start_idx];
        start_idx += 1;
        rem -= 1;
        i += 1;
      } while (-1 < rem);
    }
  }
}

/* @k10d settings_snap_set_word @ 0x1046c7c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
void settings_snap_set_word(SettingsSnapshot *self, uint32_t val, int idx)
{
  self->words[idx] = val;
}

/* @k10d settings_snap_get_word @ 0x1046c7ca
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value at offset 8 plus index*4 within a structure pointed to by
 *   param_1.
 * summary:
 *   The function performs a simple memory dereference: it adds 8 to param_1, adds param_2
 *   multiplied by 4, and returns the 32-bit value at that address. This pattern is typical
 *   for accessing an array of 32-bit elements that starts at offset 8 of a structure. No
 *   callees are involved, and no specific camera subsystem behavior is evident from the
 *   code alone.
 * @end */
uint32_t settings_snap_get_word(SettingsSnapshot *self, int idx)
{
  return self->words[idx];
}

/* @k10d settings_snap_set_header_a @ 0x1046c7d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
void settings_snap_set_header_a(SettingsSnapshot *self, uint32_t val)
{
  self->header_a = val;
}

/* @k10d settings_snap_get_header_a @ 0x1046c7d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
uint32_t settings_snap_get_header_a(SettingsSnapshot *self)
{
  return self->header_a;
}

/* @k10d settings_snap_set_header_b @ 0x1046c7dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the 4-byte field at offset 4 of the structure pointed
 *   to by the first argument.
 * summary:
 *   The function performs a single 32-bit store to param_1 + 4 using param_2. It has no
 *   callees and no other side effects. The specific meaning of the field is not
 *   determinable from this code alone.
 * @end */
void settings_snap_set_header_b(SettingsSnapshot *self, uint32_t val)
{
  self->header_b = val;
}

/* @k10d settings_snap_get_header_b @ 0x1046c7e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 152_settings_manager (address-natural: after settings_snap_set_header_b 0x1046c7dc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t settings_snap_get_header_b(SettingsSnapshot *self)
{
  return self->header_b;
}

/* @k10d settings_snap_clear_headers @ 0x1046c7e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * @end */
void settings_snap_clear_headers(SettingsSnapshot *self)
{
  self->header_a = 0;
  self->header_b = 0;
  self->slot_id = 0;
  self->flags = 0;
}

/* @k10d settings_snap_clear_words @ 0x1046c7fe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Zeroes 132 consecutive 32-bit words starting at param_1+8.
 * summary:
 *   The function takes a base pointer in param_1, offsets it by 8, and then loops 132 times
 *   (0x84) writing four zeroed 32-bit words per iteration. This clears a total of 2112
 *   bytes (0x840) of memory. No callees are invoked, and the specific data structure being
 *   cleared is not identifiable from the pseudocode alone.
 * @end */
void settings_snap_clear_words(SettingsSnapshot *self)
{
  int i;
  for (i = 0; i < SETTINGS_SNAP_WORDS; i += 4) {
    self->words[i]     = 0;
    self->words[i + 1] = 0;
    self->words[i + 2] = 0;
    self->words[i + 3] = 0;
  }
}
