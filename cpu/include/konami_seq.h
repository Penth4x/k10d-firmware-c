/* ---------------------------------------------------------------------------
 * konami_seq.h — KonamiState state machine (cls_105b3830 + 6 states, 28 methods)
 *
 * K10D hidden service-menu unlock recognizer on FwVerScreen (Unit 184):
 *   S0 (0x105b3850 @ 0x80048c18) -> key 0x1f ->
 *   S1 (0x105b3870 @ 0x80048c1c) -> key 0x1f ->
 *   S2 (0x105b38b0 @ 0x80048c20) -> key 0x0d ->
 *   S3 (0x105b38d0 @ 0x80048c24) -> key 0x17 ->
 *   Match (0x105b38f0 @ 0x80048c2c) | Fail (0x105b3890 @ 0x80048c28).
 * --------------------------------------------------------------------------- */
#ifndef KONAMI_SEQ_H
#define KONAMI_SEQ_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct KonamiState {
  uint32_t vtable; /* +0x00: state vtable (0x105b3830..0x105b38f0) */
} KonamiState;

_Static_assert(offsetof(KonamiState, vtable) == 0x00, "KonamiState.vtable");
_Static_assert(sizeof(KonamiState)           == 0x04, "KonamiState size");

KonamiState *konami_state_new(KonamiState *self);
void         konami_state_delete(KonamiState *self, uint flags);
uint32_t     konami_state_any_key_pressed(KonamiState *self, int *key_rec);

KonamiState *konami_s0_new(KonamiState *self);
void         konami_s0_delete(KonamiState *self, uint flags);
KonamiState *konami_s0_get_instance(void);
KonamiState *konami_s0_on_key(KonamiState *self, int *key_rec);
uint32_t     konami_seq_check_hold_keys(KonamiState *self, int *key_rec);

KonamiState *konami_s1_new(KonamiState *self);
void         konami_s1_delete(KonamiState *self, uint flags);
KonamiState *konami_s1_get_instance(void);
KonamiState *konami_s1_on_key(KonamiState *self, int *key_rec);

KonamiState *konami_s2_new(KonamiState *self);
void         konami_s2_delete(KonamiState *self, uint flags);
KonamiState *konami_s2_get_instance(void);
KonamiState *konami_s2_on_key(KonamiState *self, int *key_rec);

KonamiState *konami_s3_new(KonamiState *self);
void         konami_s3_delete(KonamiState *self, uint flags);
KonamiState *konami_s3_get_instance(void);
KonamiState *konami_s3_on_key(KonamiState *self, int *key_rec);

KonamiState *konami_fail_new(KonamiState *self);
void         konami_fail_delete(KonamiState *self, uint flags);
KonamiState *konami_fail_get_instance(void);
KonamiState *konami_fail_on_key(KonamiState *self);

KonamiState *konami_match_new(KonamiState *self);
void         konami_match_delete(KonamiState *self, uint flags);
KonamiState *konami_match_get_instance(void);
KonamiState *konami_match_on_key(KonamiState *self);

#endif /* KONAMI_SEQ_H */
