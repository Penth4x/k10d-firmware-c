#ifndef K10D_SD_SCR_REG_H
#define K10D_SD_SCR_REG_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SdScrReg (8-byte SD Configuration Register value class, 8 methods).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1044be2e..0x1044bef0).
 * Embedded at host+0x175 in cls_105a1a84 (SdhcHostDriver).
 */
typedef struct SdScrReg {
    uint8_t bytes[8];
} SdScrReg;

_Static_assert(sizeof(SdScrReg) == 8, "SdScrReg must be 8 bytes");

void     sd_scr_new(void *self);
void     sd_scr_delete(void *self, uint32_t flags);
void     sd_scr_clear(void *self);
uint32_t sd_scr_raw_ptr(uint32_t self_addr);
uint8_t  sd_scr_get_sd_spec(const void *self);
uint8_t  sd_scr_get_bus_widths(const void *self);
bool     sd_scr_supports_4bit(const void *self);
bool     sd_scr_supports_1bit(const void *self);

#endif /* K10D_SD_SCR_REG_H */
