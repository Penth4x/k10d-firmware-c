/* ---------------------------------------------------------------------------
 * cpucom_spi_driver.h — CpucomSpiDriver class (vtable 0x105a7d14, 0x28 bytes, 43 methods)
 *
 * Low-level SPI command/response and block-transfer driver for the K10D
 * companion chip (Unit 142).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_SPI_DRIVER_H
#define CPUCOM_SPI_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

struct CpucomMsg;

typedef struct CpucomSpiDriver {
  uint32_t     vtable;     /* +0x00: DAT_105a7d14 (cls_1059e4e0) */
  uint32_t     irq_vtable; /* +0x04: vtable DAT_105a7d44 (cls_1059e408) */
  uint32_t     irq_ctx;    /* +0x08: cls_1059e408 member */
  void        *spi_hw;     /* +0x0c: table entry 0xb6 (SPI peripheral) */
  void        *gpio_cs;    /* +0x10: table entry 0x45 (chip-select / ack GPIO) */
  void        *gpio_req;   /* +0x14: table entry 9 (IRQ 0xf request line) */
  void        *timer_hw;   /* +0x18: table entry 0x8c (transfer timeout timer) */
  uint32_t     error_code; /* +0x1c: (phase << 16) | code; 0 == OK */
  uint32_t     phase;      /* +0x20: current transfer phase counter */
  uint32_t    *lock;       /* +0x24: mutex / short_id (&CpucomMgr::lock) */
} CpucomSpiDriver;

_Static_assert(offsetof(CpucomSpiDriver, vtable)     == 0x00, "CpucomSpiDriver.vtable");
_Static_assert(offsetof(CpucomSpiDriver, irq_vtable) == 0x04, "CpucomSpiDriver.irq_vtable");
_Static_assert(offsetof(CpucomSpiDriver, spi_hw)     == 0x0c, "CpucomSpiDriver.spi_hw");
_Static_assert(offsetof(CpucomSpiDriver, gpio_cs)    == 0x10, "CpucomSpiDriver.gpio_cs");
_Static_assert(offsetof(CpucomSpiDriver, gpio_req)   == 0x14, "CpucomSpiDriver.gpio_req");
_Static_assert(offsetof(CpucomSpiDriver, timer_hw)   == 0x18, "CpucomSpiDriver.timer_hw");
_Static_assert(offsetof(CpucomSpiDriver, error_code) == 0x1c, "CpucomSpiDriver.error_code");
_Static_assert(offsetof(CpucomSpiDriver, phase)      == 0x20, "CpucomSpiDriver.phase");
_Static_assert(offsetof(CpucomSpiDriver, lock)       == 0x24, "CpucomSpiDriver.lock");
_Static_assert(sizeof(CpucomSpiDriver)               == 0x28, "CpucomSpiDriver size");

CpucomSpiDriver *cpucom_spi_driver_new(CpucomSpiDriver *self);
void     cpucom_spi_driver_delete(CpucomSpiDriver *self, uint flags);
uint32_t cpucom_spi_driver_init(CpucomSpiDriver *self);
uint32_t cpucom_spi_driver_stub_true(void);
uint32_t cpucom_spi_driver_stub_noop(uint32_t arg);
uint32_t cpucom_spi_driver_on_irq(CpucomSpiDriver *self, int irq_num);
void     cpucom_spi_driver_reset_hw(CpucomSpiDriver *self);
void     cpucom_spi_driver_shutdown_hw(CpucomSpiDriver *self);
void     cpucom_spi_driver_configure_hw(CpucomSpiDriver *self, int enable);

uint32_t cpucom_spi_xfer(CpucomSpiDriver *self, struct CpucomMsg *tx_msg, struct CpucomMsg *rx_msg);
uint32_t cpucom_spi_transaction(CpucomSpiDriver *self, uint cmd, const uint8_t *tx_buf, uint tx_len,
                                uint8_t *rx_cmd_out, uint8_t *rx_buf, uint *rx_len_out);
uint32_t cpucom_spi_write_block(CpucomSpiDriver *self, uint32_t cmd, const uint8_t *tx_buf, uint len);
uint32_t cpucom_spi_read_block(CpucomSpiDriver *self, uint expected_cmd, uint8_t *rx_buf, uint len);

void     cpucom_spi_wait_req_low(CpucomSpiDriver *self);
void     cpucom_spi_wait_req_high(CpucomSpiDriver *self);
void     cpucom_spi_wait_handshake(CpucomSpiDriver *self);

void     cpucom_spi_hw_op_10_a(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_10_b(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_18_a(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_18_b(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_18_c(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_18_d(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_18_e(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_14_a(CpucomSpiDriver *self);
uint32_t cpucom_spi_hw_read_status(CpucomSpiDriver *self);
void     cpucom_spi_hw_op_14_b(CpucomSpiDriver *self);

void     cpucom_spi_cs_deassert(CpucomSpiDriver *self);
void     cpucom_spi_cs_assert(CpucomSpiDriver *self);
void     cpucom_spi_cs_set_mode(CpucomSpiDriver *self);

uint     cpucom_spi_req_is_low(CpucomSpiDriver *self);
uint     cpucom_request_line_asserted(CpucomSpiDriver *self);
void     cpucom_spi_req_clear(CpucomSpiDriver *self);
void     cpucom_spi_req_disable_irq(CpucomSpiDriver *self);
void     cpucom_spi_req_enable_irq(CpucomSpiDriver *self);

bool     cpucom_handshake_ok(CpucomSpiDriver *self);
bool     cpucom_spi_has_error(CpucomSpiDriver *self);
uint32_t cpucom_spi_get_error(CpucomSpiDriver *self);
void     cpucom_spi_set_error(CpucomSpiDriver *self, uint code);
void     cpucom_spi_set_phase(CpucomSpiDriver *self, uint32_t phase);
void     cpucom_spi_inc_phase(CpucomSpiDriver *self);

void     cpucom_spi_timer_start(CpucomSpiDriver *self, uint32_t timeout_ms);
void     cpucom_spi_timer_stop(CpucomSpiDriver *self);
uint32_t cpucom_spi_timer_expired(CpucomSpiDriver *self);

#endif /* CPUCOM_SPI_DRIVER_H */
