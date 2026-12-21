/* ---------------------------------------------------------------------------
 * rtos_mailbox.h — RtosMailbox class (vtable 0x105a2b30, 0x8 bytes, 8 methods)
 *
 * REALOS / uITRON mailbox C++ wrapper (cre_mbx / snd_mbx / trcv_mbx / prcv_mbx).
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_MAILBOX_H
#define K10D_RTOS_MAILBOX_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

#ifndef K10D_RTOS_MAILBOX_TYPE_DEFINED
#define K10D_RTOS_MAILBOX_TYPE_DEFINED
typedef struct RtosMailbox {
  int32_t  mbx_id;  /* +0x00: REALOS mailbox ID (from acre_mbx/cre_mbx) */
  uint32_t vtable;  /* +0x04: vtable pointer (DAT_105a2b30) */
} RtosMailbox;
_Static_assert(sizeof(RtosMailbox) == 0x8, "RtosMailbox size");
_Static_assert(offsetof(RtosMailbox, mbx_id) == 0x0, "RtosMailbox.mbx_id");
_Static_assert(offsetof(RtosMailbox, vtable) == 0x4, "RtosMailbox.vtable");
#endif

typedef struct RtosMbxPacket {
  uint32_t header;       /* +0x00: REALOS T_MSG queue link (zeroed before snd_mbx) */
  uint16_t priority;     /* +0x04: message priority */
  uint16_t pad_06;       /* +0x06 */
  uint8_t  payload[4];   /* +0x08..+0x0b: 32-bit payload packed little-endian */
  uint8_t  reserved[12]; /* +0x0c..+0x17 */
} RtosMbxPacket;
_Static_assert(sizeof(RtosMbxPacket) == 0x18, "RtosMbxPacket size");
_Static_assert(offsetof(RtosMbxPacket, priority) == 0x4, "RtosMbxPacket.priority");
_Static_assert(offsetof(RtosMbxPacket, payload) == 0x8, "RtosMbxPacket.payload");

void     rtos_mailbox_new(RtosMailbox *self);
void     rtos_mailbox_delete(RtosMailbox *self, uint flags);
void     rtos_mailbox_init_default(RtosMailbox *self);
int      rtos_mailbox_send(RtosMailbox *self, void *payload, uint32_t priority);
bool     rtos_mailbox_recv_timed(RtosMailbox *self, uint32_t *out_payload, uint32_t timeout);
uint32_t rtos_mailbox_recv_poll(RtosMailbox *self, uint32_t *out_payload);
uint32_t rtos_mailbox_has_pending(RtosMailbox *self);
int      rtos_mailbox_create(RtosMailbox *self, int mailbox_id, uint16_t code_hi, uint16_t code_lo);

#endif /* K10D_RTOS_MAILBOX_H */
