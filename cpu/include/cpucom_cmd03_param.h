#ifndef __K10D_CPUCOM_CMD03_PARAM_H__
#define __K10D_CPUCOM_CMD03_PARAM_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

typedef struct CpucomCmd03Param {
    uint16_t val_00;     /* +0x00 */
    uint16_t val_02;     /* +0x02 */
    uint8_t  bits_0_1;   /* +0x04 */
    uint8_t  bit_2;      /* +0x05 */
    uint8_t  bits_3_4;   /* +0x06 */
    uint8_t  bit_5;      /* +0x07 */
    uint8_t  bits_6_7;   /* +0x08 */
    uint8_t  pad_09;     /* +0x09 */
} CpucomCmd03Param;

_Static_assert(sizeof(CpucomCmd03Param) == 0x0a, "CpucomCmd03Param size");
_Static_assert(offsetof(CpucomCmd03Param, val_00) == 0x00, "val_00");
_Static_assert(offsetof(CpucomCmd03Param, val_02) == 0x02, "val_02");
_Static_assert(offsetof(CpucomCmd03Param, bits_0_1) == 0x04, "bits_0_1");
_Static_assert(offsetof(CpucomCmd03Param, bit_2) == 0x05, "bit_2");
_Static_assert(offsetof(CpucomCmd03Param, bits_3_4) == 0x06, "bits_3_4");
_Static_assert(offsetof(CpucomCmd03Param, bit_5) == 0x07, "bit_5");
_Static_assert(offsetof(CpucomCmd03Param, bits_6_7) == 0x08, "bits_6_7");

void     cpucom_cmd03_param_new(CpucomCmd03Param *self);
void     cpucom_cmd03_param_delete(CpucomCmd03Param *self, uint flags);
void     cpucom_cmd03_param_set_val00(CpucomCmd03Param *self, uint16_t val);
void     cpucom_cmd03_param_set_bits_0_1(CpucomCmd03Param *self, uint8_t val);
void     cpucom_cmd03_param_set_bit_2(CpucomCmd03Param *self, uint8_t val);
void     cpucom_cmd03_param_set_bits_3_4(CpucomCmd03Param *self, uint8_t val);
void     cpucom_cmd03_param_set_bit_5(CpucomCmd03Param *self, uint8_t val);
void     cpucom_cmd03_param_set_bits_6_7(CpucomCmd03Param *self, uint8_t val);
uint16_t cpucom_cmd03_param_get_val00(CpucomCmd03Param *self);
uint8_t  cpucom_cmd03_param_get_bits_0_1(CpucomCmd03Param *self);
uint8_t  cpucom_cmd03_param_get_bit_2(CpucomCmd03Param *self);
uint8_t  cpucom_cmd03_param_get_bits_3_4(CpucomCmd03Param *self);
uint8_t  cpucom_cmd03_param_get_bit_5(CpucomCmd03Param *self);
uint8_t  cpucom_cmd03_param_get_bits_6_7(CpucomCmd03Param *self);

#endif /* __K10D_CPUCOM_CMD03_PARAM_H__ */
