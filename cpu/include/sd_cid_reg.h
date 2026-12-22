#ifndef K10D_SD_CID_REG_H
#define K10D_SD_CID_REG_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SdCidReg (16-byte SD Card Identification Register value class, 12 methods).
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1044b964..0x1044ba62).
 * Embedded at host+0x?? in cls_105a1a84 (SdhcHostDriver); also used as a
 * 16-byte stack temporary during SD card identification.
 */
typedef struct SdCidReg {
    uint8_t bytes[16];
} SdCidReg;

_Static_assert(sizeof(SdCidReg) == 16, "SdCidReg must be 16 bytes");

void     sd_cid_new(void *self);
void     sd_cid_delete(void *self, uint32_t flags);
void     sd_cid_clear(void *self);
uint32_t sd_cid_raw_ptr(uint32_t self_addr);
uint8_t  sd_cid_get_mid(const void *self);       /* Manufacturer ID byte[0] */
int      sd_cid_get_oid_ptr(int self_addr);      /* OEM ID bytes[1..2] */
int      sd_cid_get_pnm_ptr(int self_addr);      /* Product Name bytes[3..7] */
uint8_t  sd_cid_get_prv(int self_addr);          /* Product Rev byte[8] */
int      sd_cid_get_psn_ptr(int self_addr);      /* Serial Num bytes[9..12] */
byte     sd_cid_get_mdt_raw(void *self_addr);    /* Mfg Date raw bytes[13..14] */
int      sd_cid_get_mfg_year(int self_addr);     /* + 2000 */
byte     sd_cid_get_mfg_month(int self_addr);    /* & 7 */

#endif /* K10D_SD_CID_REG_H */
