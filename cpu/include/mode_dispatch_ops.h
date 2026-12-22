#ifndef K10D_MODE_DISPATCH_OPS_H
#define K10D_MODE_DISPATCH_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ModeDispatchOps (7 lens/mode dispatch helpers from 254_, VA 0x104e80f4..0x104e8f7e)
 * Consolidated from 254_factory_screen (7 functions).
 * VA range: 0x104e80f4..0x104e8f7e.
 */

uint32_t dispatch_lens_comm_command(cls_105c1610 *param_1,uint32_t param_2,int param_3);
void dispatch_mode_change_event_104e8e04(cls_105c1610 *param_1,uint32_t param_2);
uint32_t call_helper_with_offset_0x38_104e8f3c(int param_1);
uint32_t return_constant_0x1ff(uint32_t param_x0);
uint32_t forward_field_and_param_104e8f54(int param_1,int param_2);
uint32_t call_helper_with_offset_0x38_104e8f66(int param_1);
uint32_t initialize_mode_context(int param_1,int *param_2,int param_3,int param_4);

#endif /* K10D_MODE_DISPATCH_OPS_H */
