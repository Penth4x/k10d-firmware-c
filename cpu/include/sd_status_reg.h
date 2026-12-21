#ifndef K10D_SD_STATUS_REG_H
#define K10D_SD_STATUS_REG_H

#include <stdbool.h>
#include <stdint.h>

/*
 * SdStatusReg (65-byte ACMD13 SD Status register value class, 7 methods).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1044b6d4..0x1044b85a).
 * Completes ALL FIVE SD register value classes: OCR+SCR+CID+CSD+SdStatus.
 */
typedef struct SdStatusReg {
    uint8_t data[64];   /* +0x00: ACMD13 status data */
    uint8_t valid;      /* +0x40: validity flag (0=invalid, >=2=full) */
} SdStatusReg;

_Static_assert(sizeof(SdStatusReg) == 0x41, "SdStatusReg must be 0x41 bytes");
_Static_assert(offsetof(SdStatusReg, data) == 0x00, "data at +0x00");
_Static_assert(offsetof(SdStatusReg, valid) == 0x40, "valid at +0x40");

int      sd_status_new(void *self);
void     sd_status_delete(void *self, uint32_t flags);
void     sd_status_reset(void *self);
uint32_t sd_status_raw_data(uint32_t self_addr);
uint16_t sd_status_get_card_type(void *self);   /* big-endian u16 @ +0x02 when valid!=0 */
int      sd_status_get_au_size_code(int self_addr);  /* (data[10]>>4) when valid>=2 */
int      sd_status_get_au_size_kb(uint32_t self_addr); /* 8 << (au_code & 0xf) */

#endif /* K10D_SD_STATUS_REG_H */
