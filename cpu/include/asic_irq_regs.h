#ifndef K10D_ASIC_IRQ_REGS_H
#define K10D_ASIC_IRQ_REGS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * AsicIrqRegs (flat C module, 12 functions) — ASIC IRQ-controller MMIO primitives.
 * Consolidated from cpu/src/127_rtos_kernel_services/ (12 flat MMIO IRQ functions).
 * All take a uint32_t unused first arg (preserved for ABI fidelity; the original
 * machine code never reads it — the MMIO address is hardcoded in each function).
 */

/* 0x4007000c — IRQ enable/pending register (bits 15, 7) */
void asic_irq_4007_set_enable(uint32_t unused, int enable);
bool asic_irq_4007_is_enabled(uint32_t unused);
bool asic_irq_4007_is_pending(uint32_t unused);
void asic_irq_4007_ack_pending(uint32_t unused);

/* 0x40050008/0x4005000a — IRQ mask/status registers (mask 0x8800) */
void asic_irq_4005_set_mask(uint32_t unused, uint16_t mask);
uint16_t asic_irq_4005_get_mask(uint32_t unused);
uint16_t asic_irq_4005_get_status(uint32_t unused);
void asic_irq_4005_ack_status(uint32_t unused, uint16_t status);

/* 0x400403f4/0x400403f6 — IRQ mask/status registers (mask 0xb802) */
void asic_irq_4004_set_mask(uint32_t unused, uint16_t mask);
uint16_t asic_irq_4004_get_mask(uint32_t unused);
uint16_t asic_irq_4004_get_status(uint32_t unused);
void asic_irq_4004_ack_status(uint32_t unused, uint16_t status);

#endif /* K10D_ASIC_IRQ_REGS_H */
