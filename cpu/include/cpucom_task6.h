/* ---------------------------------------------------------------------------
 * cpucom_task6.h — CpucomTask6 class (vtable 0x105a7d6c, 0x140 bytes, 9 methods)
 *
 * RTOS Task 6 request/poll loop for companion CPUCOM transactions (Unit 142).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_TASK6_H
#define CPUCOM_TASK6_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "rtos_mailbox.h"

struct CpucomPollTimeout;
struct CpucomSpiDriver;
struct CpucomMsg;
struct CpucomIrq15Task;
struct CpucomRegistry;

typedef struct CpucomTask6 {
  uint32_t                  vtable;         /* +0x00: DAT_105a7d6c (cls_1059e4e0) */
  uint32_t                  task_ctx[4];    /* +0x04..+0x13: cls_105a2c1c RTOS task base */
  uint32_t                  task_vtable;    /* +0x14: vtable DAT_105a7d9c */
  RtosMailbox               mailbox;        /* +0x18..+0x1f: Task 6 request mailbox */
  struct CpucomPollTimeout *poll_timeout;   /* +0x20 */
  struct CpucomSpiDriver   *spi_driver;     /* +0x24 */
  struct CpucomMsg         *rx_msg;         /* +0x28: 0x18-byte RX message wrapper */
  uint8_t                   rx_buf[0x100];  /* +0x2c..+0x12b: 256-byte RX payload buffer */
  uint32_t                  init_status;    /* +0x12c: initial handshake transaction status */
  uint32_t                  last_error;     /* +0x130: last cpucom_spi_xfer error code */
  int                      *event_listener; /* +0x134: mode_ctrl event sink */
  struct CpucomIrq15Task   *irq15_task;     /* +0x138: Task 5 IRQ15 handler */
  struct CpucomRegistry    *registry;       /* +0x13c: CpucomRegistry singleton */
} CpucomTask6;

_Static_assert(offsetof(CpucomTask6, vtable)         == 0x00,  "CpucomTask6.vtable");
_Static_assert(offsetof(CpucomTask6, task_ctx)       == 0x04,  "CpucomTask6.task_ctx");
_Static_assert(offsetof(CpucomTask6, task_vtable)    == 0x14,  "CpucomTask6.task_vtable");
_Static_assert(offsetof(CpucomTask6, mailbox)        == 0x18,  "CpucomTask6.mailbox");
_Static_assert(offsetof(CpucomTask6, poll_timeout)   == 0x20,  "CpucomTask6.poll_timeout");
_Static_assert(offsetof(CpucomTask6, spi_driver)     == 0x24,  "CpucomTask6.spi_driver");
_Static_assert(offsetof(CpucomTask6, rx_msg)         == 0x28,  "CpucomTask6.rx_msg");
_Static_assert(offsetof(CpucomTask6, rx_buf)         == 0x2c,  "CpucomTask6.rx_buf");
_Static_assert(offsetof(CpucomTask6, init_status)    == 0x12c, "CpucomTask6.init_status");
_Static_assert(offsetof(CpucomTask6, last_error)     == 0x130, "CpucomTask6.last_error");
_Static_assert(offsetof(CpucomTask6, event_listener) == 0x134, "CpucomTask6.event_listener");
_Static_assert(offsetof(CpucomTask6, irq15_task)     == 0x138, "CpucomTask6.irq15_task");
_Static_assert(offsetof(CpucomTask6, registry)       == 0x13c, "CpucomTask6.registry");
_Static_assert(sizeof(CpucomTask6)                   == 0x140, "CpucomTask6 size");

CpucomTask6 *cpucom_task6_new(CpucomTask6 *self);
void         cpucom_task6_delete(CpucomTask6 *self, uint flags);
uint32_t     cpucom_task6_init(CpucomTask6 *self);
uint32_t     cpucom_task6_stub_true(void);
uint32_t     cpucom_task6_stub_noop(uint32_t arg);
uint32_t     cpucom_repost_request(CpucomTask6 *self, struct CpucomMsg *msg);
void         ui_task6_body(CpucomTask6 *self);
void         cpucom_poll_driver(CpucomTask6 *self, struct CpucomMsg *tx_msg);
void         cpucom_task6_notify_event(CpucomTask6 *self, uint32_t event, uint32_t arg);

#endif /* CPUCOM_TASK6_H */
