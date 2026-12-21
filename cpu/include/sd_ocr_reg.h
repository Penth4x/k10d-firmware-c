#ifndef K10D_SD_OCR_REG_H
#define K10D_SD_OCR_REG_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SdOcrReg (4-byte SD Operating Conditions Register value class, 10 methods).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1044b870..0x1044b956).
 * Embedded at host+0x161 in cls_105a1a84 (SdhcHostDriver); also used as a
 * 4-byte stack temporary during ACMD41 polling in sdhc_init_xfer.c.
 */
typedef struct SdOcrReg {
    uint8_t bytes[4];
} SdOcrReg;

_Static_assert(sizeof(SdOcrReg) == 4, "SdOcrReg must be 4 bytes");

void     sd_ocr_new(void *self);
void     sd_ocr_delete(void *self, uint32_t flags);
void     sd_ocr_clear(void *self);
void     sd_ocr_copy(void *dst, const void *src);
uint32_t sd_ocr_raw_ptr(uint32_t self_addr);
bool     sd_ocr_is_ready(const void *self);
bool     sd_ocr_is_sdhc(const void *self);
void     sd_ocr_set_hcs(void *self, int32_t enable);
void     sd_ocr_set_vdd_2v7_3v6(void *self);
void     sd_ocr_set_low_voltage(void *self, int32_t enable);

#endif /* K10D_SD_OCR_REG_H */
