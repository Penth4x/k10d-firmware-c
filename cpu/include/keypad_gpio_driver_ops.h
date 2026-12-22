#ifndef K10D_KEYPAD_GPIO_DRIVER_OPS_H
#define K10D_KEYPAD_GPIO_DRIVER_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * KeypadGpioDriverOps (12 flat C image processor + keypad GPIO helpers).
 * Consolidated from cpu/src/263_keypad_gpio_driver/. Clears the entire directory.
 */

uint32_t kp_FUN_104fff0a(uint32_t param_1,uint param_2,uint param_3,int param_4,uint param_5);
void kp_adjust_image_processor_gain_104ff85c(int param_1,uint32_t *param_2);
void kp_adjust_image_processor_gain_104ffb94(int param_1,int param_2,uint32_t *param_3);
void kp_cls_105d439c_delete(cls_1059e2e0 *param_1,uint param_2);
void kp_cls_105d4534_delete(int param_1,uint param_2);
void kp_cls_105d49dc_delete(cls_105d49dc *param_1,uint param_2);
uint32_t * kp_cls_105d49dc_new(uint32_t *param_1);
void kp_dispatch_image_processor_command(cls_105d49dc *param_1,int *param_2);
uint32_t kp_empty_stub_104ff422(uint32_t param_1);
uint32_t kp_init_image_processor_channel(cls_105d49dc *param_1);
uint32_t kp_return_true_stub_104ff41e(void);
uint32_t kp_set_image_processor_param(cls_105d49dc *param_1,int param_2,uint32_t param_3);
uint32_t clamp_index_to_fifteen_104fff62(uint32_t param_1,int param_2);

#endif /* K10D_KEYPAD_GPIO_DRIVER_OPS_H */