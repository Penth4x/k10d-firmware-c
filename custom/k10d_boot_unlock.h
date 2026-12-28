/*
 * Pentax K10D Live Single-Sector Bootloader Unlock / Re-Lock (Slice #46)
 *
 * Installs (or reverts) our silicon-certified Rev 10 Hardened Rescue Bootloader
 * in the single 64 KB boot block sector 0x100F0000..0x100FFFFF using:
 *   - Compact 887-byte Stock 1.31 <-> Rev 10 delta (same 0x441e559c sector wordsum,
 *     so full 8 MiB wordsum32 == 0x00000000 is preserved with 0 edits to other sectors!)
 *   - Full FIPS 180-4 SHA-256 identity verification BEFORE and AFTER flashing
 *   - Stock silicon-proven SRAM NOR routines (ramflash_80000610/046e/048e/04da/0646)
 *     under loc_cpu()/unl_cpu() (~0.4s live single-sector flash, ZERO reboot required!)
 */
#ifndef K10D_BOOT_UNLOCK_H
#define K10D_BOOT_UNLOCK_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char *state;      /* "stock", "rev10", or "unknown" */
    char        sha256[65]; /* lowercase hex SHA-256 of live 0x100F0000..0x100FFFFF */
    uint32_t    wordsum;    /* 32-bit BE wordsum of live 64 KB boot block */
    int         can_unlock; /* 1 iff live boot block == exact Stock 1.31 */
    int         can_relock; /* 1 iff live boot block == exact Rev 10 */
    int         flash_dirty;/* 1 iff a live boot-block flash failed and NOR needs USB restore */
} k10d_boot_status_t;

void k10d_boot_get_status(k10d_boot_status_t *out);
int  k10d_boot_flash_sector(int target_rev10, char *err_out, size_t err_cap);
int  k10d_boot_flash_from_base(const uint8_t *base64k, int target_rev10, char *err_out, size_t err_cap);
int  k10d_boot_restore_buf(const uint8_t *buf64k, size_t len, int allow_any, char *err_out, size_t err_cap);

#endif /* K10D_BOOT_UNLOCK_H */
