#ifndef K10D_AE_BUFFER_CONFIG_OPS_H
#define K10D_AE_BUFFER_CONFIG_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * AeBufferConfigOps (9 flat C AE/ev offset buffer allocation, image pipeline config,
 * pixel smoothing helpers). Consolidated from cpu/src/260_ae_ev_offset_config/.
 * Clears the entire directory. Zero vtables, zero inheritance, zero cpu/gen refs.
 */

void aebuf_allocate_and_configure_buffer_104f6c38(int param_1,int *param_2);
void aebuf_allocate_and_configure_image_buffers(int param_1,void *param_2,int param_3);
void aebuf_allocate_and_dispatch_three_blocks(int param_1,int param_2,int param_3);
void aebuf_call_helper_with_128_128(int param_1,int *param_2);
void aebuf_compute_scaled_pair_and_call(int param_1,int param_2,uint param_3);
void aebuf_configure_image_pipeline_buffers(int param_1,uint32_t *param_2,int param_3);
void aebuf_mark_invalid_pixel_pairs(uint32_t param_1,int *param_2);
void aebuf_median_smooth_image_rows(uint32_t param_1, int param_2, uint32_t param_x2);
void aebuf_select_pair_by_two_flags(int param_1,int *param_2,uint param_3);

#endif /* K10D_AE_BUFFER_CONFIG_OPS_H */