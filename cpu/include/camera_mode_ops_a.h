#ifndef K10D_CAMERA_MODE_OPS_A_H
#define K10D_CAMERA_MODE_OPS_A_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * CameraModeOpsA (63 camera mode/shooting helpers from 255_, VA 0x104e9fae..0x104ea164)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104e9fae..0x104ea164.
 */

uint32_t call_helper_with_offset_0x38_104e9fae(int param_1,uint32_t param_2);
void alloc_and_zero_twelve_bytes_104e9fc2(uint32_t *param_1);
void free_heap_if_flag_set_104e9fe8(int param_1,uint param_2);
void cls_105c16e0_delete(cls_1059e2e0 *param_1,uint param_2);
void free_object_if_flag_set_104ea042(int param_1,uint param_2);
void free_object_if_flag_set_104ea064(uint32_t *param_1,uint param_2);
uint32_t return_0_stub_104ea084(void);
uint32_t return_0_stub_104ea088(void);
uint32_t return_0_stub_104ea08c(void);
uint32_t return_0_stub_104ea090(void);
uint32_t return_0_stub_104ea094(void);
uint32_t return_1_stub_104ea098(void);
uint32_t return_1_stub_104ea09c(void);
uint32_t return_1_stub_104ea0a0(void);
uint32_t return_1_stub_104ea0a4(void);
uint32_t return_2_stub_104ea0a8(void);
uint32_t return_0_stub_104ea0ac(void);
uint32_t return_0_stub_104ea0b0(void);
uint32_t return_0_stub_104ea0b4(void);
uint32_t return_0_stub_104ea0b8(void);
uint32_t return_0_stub_104ea0bc(void);
uint32_t return_0_stub_104ea0c0(void);
uint32_t return_0_stub_104ea0c4(void);
uint32_t return_0_stub_104ea0c8(void);
uint32_t return_0_stub_104ea0cc(void);
uint32_t return_0_stub_104ea0d0(void);
uint32_t return_1_stub_104ea0d4(void);
uint32_t return_0_stub_104ea0d8(void);
uint32_t return_0_stub_104ea0dc(void);
uint32_t return_0_stub_104ea0e0(void);
uint32_t return_0_stub_104ea0e4(void);
uint32_t return_0_stub_104ea0e8(void);
uint32_t return_0_stub_104ea0ec(void);
uint32_t return_0_stub_104ea0f0(void);
uint32_t return_0_stub_104ea0f4(void);
uint32_t return_0_stub_104ea0f8(void);
uint32_t return_0_stub_104ea0fc(void);
uint32_t return_0_stub_104ea100(void);
uint32_t return_0_stub_104ea104(void);
uint32_t return_0_stub_104ea108(void);
uint32_t return_0_stub_104ea10c(void);
uint32_t return_0_stub_104ea110(void);
uint32_t return_0_stub_104ea114(void);
uint32_t return_0_stub_104ea118(void);
uint32_t return_1_stub_104ea11c(void);
uint32_t return_0_stub_104ea120(void);
uint32_t return_1_stub_104ea124(void);
uint32_t return_0_stub_104ea128(void);
uint32_t return_0_stub_104ea12c(void);
uint32_t return_1_stub_104ea130(void);
uint32_t return_0_stub_104ea134(void);
uint32_t return_0_stub_104ea138(void);
uint32_t return_0_stub_104ea13c(void);
uint32_t return_0_stub_104ea140(void);
uint32_t return_0_stub_104ea144(void);
uint32_t return_0_stub_104ea148(void);
uint32_t return_0_stub_104ea14c(void);
uint32_t return_0_stub_104ea150(void);
uint32_t return_0_stub_104ea154(void);
uint32_t return_0_stub_104ea158(void);
uint32_t return_0_stub_104ea15c(void);
uint32_t return_0_stub_104ea160(void);
uint32_t return_0_stub_104ea164(void);

#endif /* K10D_CAMERA_MODE_OPS_A_H */
