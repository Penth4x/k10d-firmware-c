#ifndef K10D_SPI_CONTEXT_OPS_H
#define K10D_SPI_CONTEXT_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SpiContextOps (8 flat C SPI context manager helpers).
 * Consolidated from cpu/src/268_spi_context_manager/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

uint32_t spc_dispatch_event_to_subobject(cls_105d5104 *param_1,int param_2,uint32_t param_3);
uint32_t spc_empty_stub_10506c30(uint32_t param_x0);
uint32_t spc_empty_stub_10506c32(uint32_t param_x0);
uint32_t spc_empty_stub_10506c34(uint32_t param_x0);
void spc_release_object_at_offset_0x18_10506bda(int param_1);
void spc_release_object_at_offset_0x18_10506c0c(int param_1);
void spc_release_object_at_offset_0x18_10506c1e(int param_1);
void spc_wait_cpucom_line_clear_10506bc0(int param_1);

#endif /* K10D_SPI_CONTEXT_OPS_H */