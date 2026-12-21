#ifndef K10D_RTOS_EVENT_FLAG_H
#define K10D_RTOS_EVENT_FLAG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * RtosEventFlag (cls_105a2af8, 0x08 bytes) — uITRON event-flag C++ wrapper
 * class (vtable &DAT_105a2af8 at +0x04, uITRON flag ID at +0x00).
 */
typedef struct RtosEventFlag {
    int32_t  flag_id; /* +0x00: uITRON event-flag ID */
    uint32_t vtable;  /* +0x04: ROM vtable pointer (&DAT_105a2af8) */
} RtosEventFlag;

_Static_assert(sizeof(RtosEventFlag) == 0x08, "RtosEventFlag size");
_Static_assert(offsetof(RtosEventFlag, flag_id) == 0x00, "RtosEventFlag.flag_id");
_Static_assert(offsetof(RtosEventFlag, vtable)  == 0x04, "RtosEventFlag.vtable");

RtosEventFlag *rtos_event_flag_new(RtosEventFlag *self);
void           rtos_event_flag_delete(RtosEventFlag *self, uint32_t flags);
int32_t        rtos_event_flag_create_auto(RtosEventFlag *self, uint32_t init_pattern);
bool           rtos_event_flag_set(RtosEventFlag *self, uint32_t pattern);
bool           rtos_event_flag_clear(RtosEventFlag *self, uint32_t clear_bits);
bool           rtos_event_flag_wait_or(RtosEventFlag *self, uint32_t pattern, uint32_t *out_pattern, int32_t timeout_ticks);
bool           rtos_event_flag_wait_and(RtosEventFlag *self, uint32_t pattern, uint32_t *out_pattern, int32_t timeout_ticks);
int32_t        rtos_event_flag_create(RtosEventFlag *self, int32_t flag_id, uint32_t init_pattern);

#endif /* K10D_RTOS_EVENT_FLAG_H */
