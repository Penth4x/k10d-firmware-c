/*
 * Pentax K10D Live Single-Sector Bootloader Unlock / Re-Lock (Slice #46)
 *
 * ZERO writable .data sections (100% const tables in NOR ROM, stack/malloc only).
 */
#include "k10d_boot_unlock.h"
#include "k10d_boot_unlock_delta.inc"
#include "k10d_rtos_bridge.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K10D_BOOT_SECTOR_ADDR  0x100f0000U
#define K10D_BOOT_SECTOR_BYTES 0x00010000U /* 64 KB = 32,768 halfwords */
#define K10D_BOOT_SECTOR_HW    0x00008000U

/* Stock silicon-proven SRAM NOR routines (copied to 0x800004xx by rtos_copy_564_bytes_to_sram) */
extern void     rtos_copy_564_bytes_to_sram(void);
extern void     ramflash_80000610(void);
extern void     ramflash_80000646(void);
extern void     ramflash_800004da(void);
extern uint32_t ramflash_8000046e(uint32_t sector_addr);
extern uint32_t ramflash_8000048e(uint32_t dst_addr, uint32_t src_addr, uint32_t halfwords);
extern int      k10d_rtos_dispatch_legal(void);

/* ---- Minimal Pure-C FIPS 180-4 SHA-256 (const table in NOR ROM, 0 .data) ---- */
static const uint32_t k_sha256_k[64] = {
    0x428a2f98U, 0x71374491U, 0xb5c0fbcfU, 0xe9b5dba5U, 0x3956c25bU, 0x59f111f1U, 0x923f82a4U, 0xab1c5ed5U,
    0xd807aa98U, 0x12835b01U, 0x243185beU, 0x550c7dc3U, 0x72be5d74U, 0x80deb1feU, 0x9bdc06a7U, 0xc19bf174U,
    0xe49b69c1U, 0xefbe4786U, 0x0fc19dc6U, 0x240ca1ccU, 0x2de92c6fU, 0x4a7484aaU, 0x5cb0a9dcU, 0x76f988daU,
    0x983e5152U, 0xa831c66dU, 0xb00327c8U, 0xbf597fc7U, 0xc6e00bf3U, 0xd5a79147U, 0x06ca6351U, 0x14292967U,
    0x27b70a85U, 0x2e1b2138U, 0x4d2c6dfcU, 0x53380d13U, 0x650a7354U, 0x766a0abbU, 0x81c2c92eU, 0x92722c85U,
    0xa2bfe8a1U, 0xa81a664bU, 0xc24b8b70U, 0xc76c51a3U, 0xd192e819U, 0xd6990624U, 0xf40e3585U, 0x106aa070U,
    0x19a4c116U, 0x1e376c08U, 0x2748774cU, 0x34b0bcb5U, 0x391c0cb3U, 0x4ed8aa4aU, 0x5b9cca4fU, 0x682e6ff3U,
    0x748f82eeU, 0x78a5636fU, 0x84c87814U, 0x8cc70208U, 0x90befffaU, 0xa4506cebU, 0xbef9a3f7U, 0xc67178f2U
};

static inline uint32_t rotr32(uint32_t x, uint32_t n) {
    return (x >> n) | (x << (32U - n));
}

static void sha256_block(uint32_t st[8], const uint8_t blk[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = ((uint32_t)blk[i * 4] << 24) | ((uint32_t)blk[i * 4 + 1] << 16) |
               ((uint32_t)blk[i * 4 + 2] << 8) | (uint32_t)blk[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = st[0], b = st[1], c = st[2], d = st[3];
    uint32_t e = st[4], f = st[5], g = st[6], h = st[7];
    for (int i = 0; i < 64; i++) {
        uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + k_sha256_k[i] + w[i];
        uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    st[0] += a; st[1] += b; st[2] += c; st[3] += d;
    st[4] += e; st[5] += f; st[6] += g; st[7] += h;
}

static void sha256_64k(const uint8_t *data, uint8_t out[32]) {
    uint32_t st[8] = {
        0x6a09e667U, 0xbb67ae85U, 0x3c6ef372U, 0xa54ff53aU,
        0x510e527fU, 0x9b05688cU, 0x1f83d9abU, 0x5be0cd19U
    };
    for (uint32_t off = 0U; off < K10D_BOOT_SECTOR_BYTES; off += 64U) {
        sha256_block(st, data + off);
    }
    uint8_t pad[64];
    memset(pad, 0, sizeof(pad));
    pad[0] = 0x80U;
    /* Length in bits = 65536 * 8 = 524288 = 0x00080000 (big-endian 64-bit at pad[56..63]) */
    pad[61] = 0x08U;
    sha256_block(st, pad);
    for (int i = 0; i < 8; i++) {
        out[i * 4 + 0] = (uint8_t)(st[i] >> 24);
        out[i * 4 + 1] = (uint8_t)(st[i] >> 16);
        out[i * 4 + 2] = (uint8_t)(st[i] >> 8);
        out[i * 4 + 3] = (uint8_t)(st[i]);
    }
}

static uint32_t wordsum_64k(const uint8_t *data) {
    uint32_t sum = 0U;
    for (uint32_t off = 0U; off < K10D_BOOT_SECTOR_BYTES; off += 4U) {
        uint32_t w = ((uint32_t)data[off] << 24) | ((uint32_t)data[off + 1U] << 16) |
                     ((uint32_t)data[off + 2U] << 8) | (uint32_t)data[off + 3U];
        sum += w;
    }
    return sum;
}

static void sha_to_hex(const uint8_t sha[32], char hex[65]) {
    static const char k_hex[16] = "0123456789abcdef";
    for (int i = 0; i < 32; i++) {
        hex[i * 2 + 0] = k_hex[sha[i] >> 4];
        hex[i * 2 + 1] = k_hex[sha[i] & 0x0fU];
    }
    hex[64] = '\0';
}

/* Check whether data64k is ANY genuine Pentax K10D factory boot block (1.00..1.31):
 * zero-malloc streaming SHA-256 after adding the single uniform halfword SDRAM shift
 * across the exact 72 factory relocation offsets. Returns 1 iff normalized SHA-256 == Stock 1.31. */
static int k10d_boot_is_factory_stock(const uint8_t *data, uint16_t *shift_out) {
    if (shift_out) *shift_out = 0U;
    uint32_t o0 = k_boot_reloc_offs[0];
    uint16_t w0 = (uint16_t)(((uint16_t)data[o0] << 8) | data[o0 + 1U]);
    uint16_t shift = (uint16_t)(K10D_BOOT_RELOC_REF_W0 - w0);
    /* Allow uniform BSS base shift within +-8 KB of Stock 1.31 */
    if (shift > 0x2000U && shift < 0xe000U) return 0;

    uint32_t st[8] = {
        0x6a09e667U, 0xbb67ae85U, 0x3c6ef372U, 0xa54ff53aU,
        0x510e527fU, 0x9b05688cU, 0x1f83d9abU, 0x5be0cd19U
    };
    uint32_t ri = 0U;
    for (uint32_t off = 0U; off < K10D_BOOT_SECTOR_BYTES; off += 64U) {
        if (shift != 0U && ri < K10D_BOOT_RELOC_COUNT && k_boot_reloc_offs[ri] < off + 64U) {
            uint8_t blk[64];
            memcpy(blk, data + off, 64U);
            while (ri < K10D_BOOT_RELOC_COUNT && k_boot_reloc_offs[ri] < off + 64U) {
                uint32_t rel = (uint32_t)k_boot_reloc_offs[ri] - off;
                uint16_t w = (uint16_t)(((uint16_t)blk[rel] << 8) | blk[rel + 1U]);
                w = (uint16_t)(w + shift);
                blk[rel]      = (uint8_t)(w >> 8);
                blk[rel + 1U] = (uint8_t)(w & 0xffU);
                ri++;
            }
            sha256_block(st, blk);
        } else {
            sha256_block(st, data + off);
        }
    }
    uint8_t pad[64];
    memset(pad, 0, sizeof(pad));
    pad[0] = 0x80U;
    pad[61] = 0x08U;
    sha256_block(st, pad);
    uint8_t norm_sha[32];
    for (int i = 0; i < 8; i++) {
        norm_sha[i * 4 + 0] = (uint8_t)(st[i] >> 24);
        norm_sha[i * 4 + 1] = (uint8_t)(st[i] >> 16);
        norm_sha[i * 4 + 2] = (uint8_t)(st[i] >> 8);
        norm_sha[i * 4 + 3] = (uint8_t)(st[i]);
    }
    if (memcmp(norm_sha, k_boot_stock_sha256, 32U) != 0) return 0;
    if (shift_out) *shift_out = shift;
    return 1;
}

static uint8_t g_boot_flash_dirty; /* .bss: 1 while 0x100F0000 failed post-flash verify */

void k10d_boot_get_status(k10d_boot_status_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    const uint8_t *bb = (const uint8_t *)(uintptr_t)K10D_BOOT_SECTOR_ADDR;
    uint8_t sha[32];
    sha256_64k(bb, sha);
    sha_to_hex(sha, out->sha256);
    out->wordsum = wordsum_64k(bb);
    out->flash_dirty = (g_boot_flash_dirty != 0U) ? 1 : 0;
    if (memcmp(sha, k_boot_rev10_sha256, 32U) == 0) {
        out->state = "rev10";
        out->can_relock = 1;
    } else if (memcmp(sha, k_boot_stock_sha256, 32U) == 0 || k10d_boot_is_factory_stock(bb, NULL)) {
        out->state = "stock";
        out->can_unlock = 1;
    } else {
        out->state = "unknown";
    }
}

static int k10d_boot_program_verified_64k(const uint8_t *buf, const uint8_t expect_sha[32],
                                          char *err_out, size_t err_cap) {
    const uint8_t *bb = (const uint8_t *)(uintptr_t)K10D_BOOT_SECTOR_ADDR;

    /* Ensure silicon-proven stock SRAM flasher at 0x800004xx is pristine before locking CPU */
    rtos_copy_564_bytes_to_sram();
    g_boot_flash_dirty = 1U;

    int legal = k10d_rtos_dispatch_legal();
    if (legal) __trap_call_kernel_service_at_0x1000d3ce(); /* loc_cpu: mask all IRQs */

    ramflash_80000610(); /* CS0 flash-write unlock + cache off */
    int flashed_ok = 0;
    for (int attempt = 0; attempt < 3; attempt++) {
        uint32_t rc_e = ramflash_8000046e(K10D_BOOT_SECTOR_ADDR);
        if (rc_e == 0U) {
            uint32_t rc_p = ramflash_8000048e(K10D_BOOT_SECTOR_ADDR, (uint32_t)(uintptr_t)buf, K10D_BOOT_SECTOR_HW);
            ramflash_800004da(); /* Force NOR back to Read-Array mode (0xF0) */
            if (rc_p == 0U && memcmp(bb, buf, K10D_BOOT_SECTOR_BYTES) == 0) {
                flashed_ok = 1;
                break;
            }
        } else {
            ramflash_800004da();
        }
    }
    ramflash_80000646(); /* CS0 flash-write re-lock + cache on */

    if (legal) __trap_call_kernel_service_at_0x1000d3e8(); /* unl_cpu: restore IRQs */

    if (!flashed_ok) {
        if (err_out) snprintf(err_out, err_cap, "NOR erase/program/verify failed! DO NOT POWER OFF - restore via USB");
        return 0;
    }

    /* Final cryptographic post-verification directly from live NOR 0x100F0000 */
    uint8_t post_sha[32];
    sha256_64k(bb, post_sha);
    if (memcmp(post_sha, expect_sha, 32U) != 0) {
        if (err_out) snprintf(err_out, err_cap, "Post-flash SHA-256 mismatch! DO NOT POWER OFF - restore via USB");
        return 0;
    }

    g_boot_flash_dirty = 0U;
    return 1;
}

int k10d_boot_flash_from_base(const uint8_t *base64k, int target_rev10, char *err_out, size_t err_cap) {
    const uint8_t *bb = (const uint8_t *)(uintptr_t)K10D_BOOT_SECTOR_ADDR;
    const uint8_t *src = base64k ? base64k : bb;
    uint8_t live_sha[32], src_sha[32];
    sha256_64k(bb, live_sha);
    sha256_64k(src, src_sha);

    const uint8_t *expect_src = target_rev10 ? k_boot_stock_sha256 : k_boot_rev10_sha256;
    const uint8_t *expect_dst = target_rev10 ? k_boot_rev10_sha256 : k_boot_stock_sha256;

    if (memcmp(live_sha, expect_dst, 32U) == 0) {
        g_boot_flash_dirty = 0U;
        if (err_out) snprintf(err_out, err_cap, target_rev10 ? "Already unlocked (Rev 10 active)" : "Already locked (Stock 1.31)");
        return 1;
    }
    uint16_t reloc_shift = 0U;
    int src_ok = (memcmp(src_sha, expect_src, 32U) == 0);
    if (!src_ok && target_rev10) {
        src_ok = k10d_boot_is_factory_stock(src, &reloc_shift);
    }
    if (!src_ok) {
        if (err_out) snprintf(err_out, err_cap, "Refused: unrecognized 0x100F0000 boot block");
        return 0;
    }

    uint8_t *buf = (uint8_t *)malloc(K10D_BOOT_SECTOR_BYTES);
    if (!buf) {
        if (err_out) snprintf(err_out, err_cap, "Out of SDRAM for 64 KB staging buffer");
        return 0;
    }
    memcpy(buf, src, K10D_BOOT_SECTOR_BYTES);

    /* Normalize earlier Pentax factory boot blocks (1.00/1.10/1.20/1.30) to Stock 1.31 before delta */
    if (reloc_shift != 0U) {
        for (uint32_t i = 0U; i < K10D_BOOT_RELOC_COUNT; i++) {
            uint32_t off = k_boot_reloc_offs[i];
            uint16_t w = (uint16_t)(((uint16_t)buf[off] << 8) | buf[off + 1U]);
            w = (uint16_t)(w + reloc_shift);
            buf[off]      = (uint8_t)(w >> 8);
            buf[off + 1U] = (uint8_t)(w & 0xffU);
        }
    }

    /* Apply compact 6-run verified Stock 1.31 <-> Rev 10 delta in SDRAM */
    for (uint32_t i = 0U; i < K10D_BOOT_DELTA_RUNS; i++) {
        uint16_t off = k_boot_runs[i].off;
        uint16_t len = k_boot_runs[i].len;
        if (target_rev10) {
            memcpy(buf + off, k_boot_r10_data + k_boot_runs[i].r10_idx, len);
        } else {
            if (k_boot_runs[i].stk_idx == 0xffffU) {
                memset(buf + off, 0xff, len);
            } else {
                memcpy(buf + off, k_boot_stk_data + k_boot_runs[i].stk_idx, len);
            }
        }
    }

    /* Cryptographic pre-flight check BEFORE touching NOR flash! */
    uint8_t staged_sha[32];
    sha256_64k(buf, staged_sha);
    uint32_t staged_ws = wordsum_64k(buf);
    if (memcmp(staged_sha, expect_dst, 32U) != 0 || staged_ws != K10D_BOOT_SECTOR_WORD_SUM) {
        free(buf);
        if (err_out) snprintf(err_out, err_cap, "Pre-flight SHA-256 / wordsum gate failed!");
        return 0;
    }

    int ok = k10d_boot_program_verified_64k(buf, expect_dst, err_out, err_cap);
    free(buf);
    if (!ok) return 0;

    if (err_out) {
        snprintf(err_out, err_cap, target_rev10
                 ? "UNLOCKED! Rev 10 Rescue active (no reboot needed)"
                 : "RE-LOCKED! Stock 1.31 bootloader restored");
    }
    return 1;
}

int k10d_boot_flash_sector(int target_rev10, char *err_out, size_t err_cap) {
    return k10d_boot_flash_from_base(NULL, target_rev10, err_out, err_cap);
}

int k10d_boot_restore_buf(const uint8_t *buf64k, size_t len, int allow_any, char *err_out, size_t err_cap) {
    if (!buf64k || len != K10D_BOOT_SECTOR_BYTES) {
        if (err_out) snprintf(err_out, err_cap, "Refused: boot block image must be exactly 65536 bytes");
        return 0;
    }
    uint8_t sha[32];
    sha256_64k(buf64k, sha);
    uint32_t ws = wordsum_64k(buf64k);
    int is_stock131 = (memcmp(sha, k_boot_stock_sha256, 32U) == 0);
    int is_factory  = is_stock131 || k10d_boot_is_factory_stock(buf64k, NULL);
    int is_rev10    = (memcmp(sha, k_boot_rev10_sha256, 32U) == 0);
    if (!is_factory && !is_rev10) {
        if (!allow_any) {
            if (err_out) snprintf(err_out, err_cap, "Refused: image SHA-256 is neither Stock 1.31 nor Rev 10 (pass force=true to override)");
            return 0;
        }
        /* Even in force mode, refuse all-0xFF / all-0x00 garbage images */
        int any_non_ff = 0, any_non_00 = 0;
        for (uint32_t i = 0U; i < K10D_BOOT_SECTOR_BYTES; i++) {
            if (buf64k[i] != 0xffU) any_non_ff = 1;
            if (buf64k[i] != 0x00U) any_non_00 = 1;
            if (any_non_ff && any_non_00) break;
        }
        if (!any_non_ff || !any_non_00) {
            if (err_out) snprintf(err_out, err_cap, "Refused: blank all-0x00 or all-0xFF image");
            return 0;
        }
    } else if ((is_stock131 || is_rev10) && ws != K10D_BOOT_SECTOR_WORD_SUM) {
        if (err_out) snprintf(err_out, err_cap, "Refused: boot block wordsum mismatch");
        return 0;
    }

    int ok = k10d_boot_program_verified_64k(buf64k, sha, err_out, err_cap);
    if (!ok) return 0;

    if (err_out) {
        snprintf(err_out, err_cap, is_rev10
                 ? "RESTORED Rev 10 Rescue bootloader (SHA-256 verified!)"
                 : (is_stock131
                    ? "RESTORED Stock 1.31 bootloader (SHA-256 verified!)"
                    : (is_factory
                       ? "RESTORED original factory K10D bootloader (SHA-256 verified!)"
                       : "RESTORED custom 64 KB boot block (SHA-256 verified!)")));
    }
    return 1;
}
