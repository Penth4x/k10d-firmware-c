#ifndef __K10D_CPUCOM_CMD03_PARAM_H__
#define __K10D_CPUCOM_CMD03_PARAM_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void cpucom_cmd03_param_new(uint16_t *param_1);
void cpucom_cmd03_param_delete(void *param_1,uint param_2);
void cpucom_cmd03_param_set_val00(uint16_t *param_1,uint16_t param_2);
void cpucom_cmd03_param_set_bits_0_1(int param_1,uint8_t param_2);
void cpucom_cmd03_param_set_bit_2(int param_1,uint8_t param_2);
void cpucom_cmd03_param_set_bits_3_4(int param_1,uint8_t param_2);
void cpucom_cmd03_param_set_bit_5(int param_1,uint8_t param_2);
void cpucom_cmd03_param_set_bits_6_7(int param_1,uint8_t param_2);
uint16_t cpucom_cmd03_param_get_val00(uint16_t *param_1);
uint8_t cpucom_cmd03_param_get_bits_0_1(int param_1);
uint8_t cpucom_cmd03_param_get_bit_2(int param_1);
uint8_t cpucom_cmd03_param_get_bits_3_4(int param_1);
uint8_t cpucom_cmd03_param_get_bit_5(int param_1);
uint8_t cpucom_cmd03_param_get_bits_6_7(int param_1);

#endif /* __K10D_CPUCOM_CMD03_PARAM_H__ */
