/* key_event_decoder.h - Unit 200 Batch 1 Phase B
 * Typed KeyEventDecoder struct (cls_105b5410, 0x44 bytes).
 * Embeds KeyRecord at +0x04 (from key_record.h).
 */

#ifndef __UNIT200_KEY_EVENT_DECODER__
#define __UNIT200_KEY_EVENT_DECODER__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "key_record.h"

typedef struct KeyEventDecoder {
  uint32_t vtable;        /* +0x00: vtable (0x105b5410, derives cls_105f9ac8) */
  KeyRecord record;       /* +0x04..+0x43: embedded KeyRecord (0x40 bytes) */
} KeyEventDecoder;

_Static_assert(sizeof(KeyEventDecoder) == 0x44, "KeyEventDecoder must be 0x44 bytes");
_Static_assert(offsetof(KeyEventDecoder, vtable) == 0x00, "vtable at +0x00");
_Static_assert(offsetof(KeyEventDecoder, record) == 0x04, "record at +0x04");

KeyEventDecoder * key_event_decoder_new(KeyEventDecoder *self);
void key_event_decoder_delete(KeyEventDecoder *self,uint param_2);
void key_event_decoder_copy_record(KeyEventDecoder *self,int param_2);
int key_event_decoder_get_record(KeyEventDecoder *self);
uint32_t key_event_decoder_is_pressed(KeyEventDecoder *self,int param_2);
void key_event_decoder_is_released(KeyEventDecoder *self,int param_2);
bool key_event_decoder_is_newly_pressed(KeyEventDecoder *self,int param_2);
uint key_event_decoder_is_newly_released(KeyEventDecoder *self,int param_2);
bool key_event_decoder_poll_dial_change(KeyEventDecoder *self,int param_2);
int key_event_decoder_get_dial_index(KeyEventDecoder *self,uint32_t param_2);
uint32_t key_event_decoder_find_active_dir(KeyEventDecoder *self);
int key_event_decoder_poll_released_dir(KeyEventDecoder *self);
uint32_t key_event_decoder_is_changed_and_pressed(KeyEventDecoder *self,int param_2);

#endif /* __UNIT200_KEY_EVENT_DECODER__ */
