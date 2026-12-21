#ifndef K10D_RTOS_MAILBOX_H
#define K10D_RTOS_MAILBOX_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void rtos_mailbox_new(cls_105a2b30 *self);
void rtos_mailbox_delete(void *param_1,uint param_2);
void rtos_mailbox_init_default(int *mailbox_id);
int rtos_mailbox_send(uint32_t *mailbox_id_ptr, void *payload, uint32_t priority);
bool rtos_mailbox_recv_timed(uint32_t *param_1, uint32_t *param_2, uint32_t param_x2);
uint32_t rtos_mailbox_recv_poll(uint32_t *param_1,uint32_t *param_2);
uint32_t rtos_mailbox_has_pending(uint32_t *param_1);
int rtos_mailbox_create(int *mailbox_id_out, int mailbox_id, uint16_t code_hi, uint16_t code_lo);

#endif /* K10D_RTOS_MAILBOX_H */
