/* ---------------------------------------------------------------------------
 * cpucom_be16_req.h — CpucomBe16Req (0x10 B, 11 methods)
 *
 * 16-byte big-endian parameter buffer (8x uint16_t) for CPUCOM command 0xbe.
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_BE16_REQ_H
#define CPUCOM_BE16_REQ_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomBe16Req {
  uint8_t data[16]; /* +0x00..+0x0f: 8x big-endian uint16_t */
} CpucomBe16Req;

typedef char _be16_req_size_check[(sizeof(CpucomBe16Req) == 0x10) ? 1 : -1];

void     cpucom_be16_req_new(CpucomBe16Req *self);
void     cpucom_be16_req_delete(CpucomBe16Req *self, uint flags);
void     cpucom_be16_req_set_u16_0(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_1(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_2(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_3(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_4(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_5(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_6(CpucomBe16Req *self, uint32_t val);
void     cpucom_be16_req_set_u16_7(CpucomBe16Req *self, uint32_t val);
uint8_t *cpucom_be16_req_data_ptr(CpucomBe16Req *self);

#endif /* CPUCOM_BE16_REQ_H */
