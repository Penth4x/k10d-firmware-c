#ifndef K10D_SD_CSD_REG_H
#define K10D_SD_CSD_REG_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SdCsdReg (16-byte SD Card-Specific Data Register value class, 16 methods).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1044ba70..0x1044bdb0).
 * Completes the full SD register suite alongside sd_ocr_reg/sd_scr_reg/sd_cid_reg.
 */
typedef struct SdCsdReg {
    uint8_t bytes[16];
} SdCsdReg;

_Static_assert(sizeof(SdCsdReg) == 16, "SdCsdReg must be 16 bytes");

void     sd_csd_new(void *self);
void     sd_csd_delete(void *self, uint32_t flags);
void     sd_csd_clear(void *self);
uint32_t sd_csd_raw_ptr(uint32_t self_addr);
int      sd_csd_get_structure(byte *self);           /* CSD_STRUCTURE v1/v2 */
uint8_t  sd_csd_get_tran_speed(void *self);
byte     sd_csd_get_read_bl_len(void *self);
uint     sd_csd_get_c_size(byte *self);
uint     sd_csd_get_vdd_r_curr_min(byte *self);
byte     sd_csd_get_vdd_r_curr_max(byte *self);
int      sd_csd_get_vdd_w_curr_min(byte *self);
uint     sd_csd_get_vdd_w_curr_max(byte *self);
uint     sd_csd_get_c_size_mult(byte *self);
uint     sd_csd_is_write_protected(int self_addr);
int      sd_csd_get_sector_count(byte *self);
int      sd_csd_get_max_clock_khz(void *self);

#endif /* K10D_SD_CSD_REG_H */
