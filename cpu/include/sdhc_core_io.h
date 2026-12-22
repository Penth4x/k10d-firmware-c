#ifndef K10D_SDHC_CORE_IO_H
#define K10D_SDHC_CORE_IO_H

#include "frv_intrinsics.h"

#include <stdint.h>

/*
 * SdhcCoreIo (flat C module, 5 functions) — SDHCI core IO primitives.
 * Consolidated from cpu/src/126_companion_spi_driver/ (5 functions).
 * All take void *host (legacy callers stay clean without an unverified host struct).
 */

void     sdhc_latch_response(void *host);
void     sdhc_copy_response_bytes(void *host, void *dst);
void     reset_sdhc_controller_regs(void *host);
uint32_t sdhc_wait_int_status(void *host, uint mask, int timeout);
uint32_t sdhc_wait_data_ready(void *host, int timeout);

#endif /* K10D_SDHC_CORE_IO_H */
