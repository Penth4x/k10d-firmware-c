/* ---------------------------------------------------------------------------
 * cpucom_poll_timeout.h — CpucomPollTimeout class (vtable 0x105a7df8, 0x3c bytes, 33 methods)
 *
 * Companion reset/request/ready GPIO control, line-clear polling, and timeout
 * timer wrapper for CPUCOM (Units 142 + 143).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_POLL_TIMEOUT_H
#define CPUCOM_POLL_TIMEOUT_H

#include "cpucom_channel.h"

struct CpucomSpiDriver;
struct CpucomCtrlChannel;

/* CpucomPollTimeout (cls_105a7df8, Units 142+143) — sizeof == 0x3c */
typedef struct CpucomPollTimeout {
  uint32_t                  vtable;        /* +0x00: DAT_105a7df8 (cls_1059e4e0) */
  uint32_t                  irq_vtable;    /* +0x04: vtable DAT_105a7e40 (cls_1059e408) */
  uint32_t                  irq_ctx;       /* +0x08: cls_1059e408 member */
  uint32_t                  timer_id;      /* +0x0c: cls_105a2a8c timer id */
  uint32_t                  timer_vtable;  /* +0x10: vtable DAT_105a7e68 */
  uint32_t                  listener_vtbl; /* +0x14: vtable DAT_105a7e80 (cls_1059e458) */
  void                     *gpio_rst;      /* +0x18: table entry 0x44 (reset line) */
  void                     *gpio_req;      /* +0x1c: table entry 0x46 (request line) */
  void                     *gpio_rdy;      /* +0x20: table entry 8 (IRQ 0xe ready line) */
  uint32_t                  _unk_24;       /* +0x24 */
  uint8_t                   expired;       /* +0x28 */
  uint8_t                   armed;         /* +0x29 */
  uint8_t                   _pad_2a[2];    /* +0x2a..+0x2b */
  int                      *listener;      /* +0x2c */
  uint32_t                 *lock;          /* +0x30: &CpucomMgr::lock */
  struct CpucomSpiDriver   *spi_driver;    /* +0x34 */
  struct CpucomCtrlChannel *ctrl_ch;       /* +0x38 */
} CpucomPollTimeout;

_Static_assert(offsetof(CpucomPollTimeout, vtable)        == 0x00, "CpucomPollTimeout.vtable");
_Static_assert(offsetof(CpucomPollTimeout, irq_vtable)    == 0x04, "CpucomPollTimeout.irq_vtable");
_Static_assert(offsetof(CpucomPollTimeout, timer_id)      == 0x0c, "CpucomPollTimeout.timer_id");
_Static_assert(offsetof(CpucomPollTimeout, timer_vtable)  == 0x10, "CpucomPollTimeout.timer_vtable");
_Static_assert(offsetof(CpucomPollTimeout, listener_vtbl) == 0x14, "CpucomPollTimeout.listener_vtbl");
_Static_assert(offsetof(CpucomPollTimeout, gpio_rst)      == 0x18, "CpucomPollTimeout.gpio_rst");
_Static_assert(offsetof(CpucomPollTimeout, gpio_req)      == 0x1c, "CpucomPollTimeout.gpio_req");
_Static_assert(offsetof(CpucomPollTimeout, gpio_rdy)      == 0x20, "CpucomPollTimeout.gpio_rdy");
_Static_assert(offsetof(CpucomPollTimeout, expired)       == 0x28, "CpucomPollTimeout.expired");
_Static_assert(offsetof(CpucomPollTimeout, armed)         == 0x29, "CpucomPollTimeout.armed");
_Static_assert(offsetof(CpucomPollTimeout, listener)      == 0x2c, "CpucomPollTimeout.listener");
_Static_assert(offsetof(CpucomPollTimeout, lock)          == 0x30, "CpucomPollTimeout.lock");
_Static_assert(offsetof(CpucomPollTimeout, spi_driver)    == 0x34, "CpucomPollTimeout.spi_driver");
_Static_assert(offsetof(CpucomPollTimeout, ctrl_ch)       == 0x38, "CpucomPollTimeout.ctrl_ch");
_Static_assert(sizeof(CpucomPollTimeout)                  == 0x3c, "CpucomPollTimeout size");

/* Unit 142 methods (0x10466a2a..0x10466f00) */
CpucomPollTimeout *cpucom_poll_timeout_new(CpucomPollTimeout *self);
void     cpucom_poll_timeout_delete(CpucomPollTimeout *self, uint flags);
uint32_t cpucom_poll_timeout_init(CpucomPollTimeout *self);
uint32_t cpucom_poll_timeout_stub_true(void);
uint32_t cpucom_poll_timeout_stub_noop(uint32_t arg);
uint32_t cpucom_poll_timeout_on_irq(CpucomPollTimeout *self, int irq_num);
uint32_t cpucom_poll_timeout_stub_one(void);
uint32_t cpucom_poll_timeout_on_ctrl_cmd(CpucomPollTimeout *self, int cmd);
uint32_t cpucom_poll_timeout_reset_hw(CpucomPollTimeout *self);
int      cpucom_execute_transaction(CpucomPollTimeout *self);
void     cpucom_poll_timeout_rst_low(CpucomPollTimeout *self);
void     cpucom_poll_timeout_rst_high(CpucomPollTimeout *self);
void     cpucom_poll_timeout_rst_test_low(CpucomPollTimeout *self);
void     cpucom_poll_timeout_rst_test_high(CpucomPollTimeout *self);
void     cpucom_poll_timeout_req_low(CpucomPollTimeout *self);
void     cpucom_poll_timeout_req_high(CpucomPollTimeout *self);
void     cpucom_poll_timeout_req_test_low(CpucomPollTimeout *self);
void     cpucom_poll_timeout_req_test_high(CpucomPollTimeout *self);
uint     cpucom_poll_timeout_rdy_is_low(CpucomPollTimeout *self);
uint     cpucom_poll_timeout_rdy_is_high(CpucomPollTimeout *self);
void     cpucom_poll_timeout_rdy_disable_irq(CpucomPollTimeout *self);
void     cpucom_poll_timeout_rdy_set_edge(CpucomPollTimeout *self, int mode);
uint32_t cpucom_wait_line_set(CpucomPollTimeout *self, int timeout_ms);
uint32_t cpucom_wait_line_clear(CpucomPollTimeout *self, int timeout_ms);

/* Unit 143 methods (0x10466f6e..0x10466ffa) */
void     cpucom_timeout_on_expire(CpucomPollTimeout *self);
void     cpucom_timeout_start(CpucomPollTimeout *self, int duration);
void     cpucom_timeout_stop(CpucomPollTimeout *self);
uint8_t  cpucom_timeout_is_expired(CpucomPollTimeout *self);
void     cpucom_timeout_mark_expired(CpucomPollTimeout *self);
void     cpucom_timeout_clear_expired(CpucomPollTimeout *self);
uint8_t  cpucom_timeout_is_armed(CpucomPollTimeout *self);
void     cpucom_timeout_set_armed(CpucomPollTimeout *self, uint8_t value);
void     cpucom_timeout_notify_listener(CpucomPollTimeout *self, uint32_t event, uint32_t arg3);

#endif /* CPUCOM_POLL_TIMEOUT_H */
