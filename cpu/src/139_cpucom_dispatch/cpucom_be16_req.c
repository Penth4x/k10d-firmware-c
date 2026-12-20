/* CpucomBe16Req (11 methods) — 16-byte BE request buffer for CPUCOM 0xbe. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_be16_req.h"

/* @k10d cpucom_be16_req_new @ 0x10463790
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_new(CpucomBe16Req *self)
{
  if ((self != NULL) ||
      (self = (CpucomBe16Req *)heap_alloc((void *)sizeof(CpucomBe16Req)), self != NULL)) {
    int i;
    for (i = 0; i < 16; i++) {
      self->data[i] = 0;
    }
  }
}

/* @k10d cpucom_be16_req_delete @ 0x104637cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_delete(CpucomBe16Req *self, uint flags)
{
  if ((self != NULL) && ((flags & 1u) != 0)) {
    heap_free(self);
  }
}

/* @k10d cpucom_be16_req_set_u16_0 @ 0x104637e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to memory in big-endian byte order.
 * summary:
 *   The function takes a pointer and a 32-bit value, extracting the upper and lower bytes
 *   of the value's lower 16 bits. It stores the upper byte at the pointer location and the
 *   lower byte at the next location, effectively writing a big-endian 16-bit integer. No
 *   callees are involved.
 * @end */
void cpucom_be16_req_set_u16_0(CpucomBe16Req *self, uint32_t val)
{
  self->data[0] = (uint8_t)(val >> 8);
  self->data[1] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_1 @ 0x104637f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_1(CpucomBe16Req *self, uint32_t val)
{
  self->data[2] = (uint8_t)(val >> 8);
  self->data[3] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_2 @ 0x104637fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_2(CpucomBe16Req *self, uint32_t val)
{
  self->data[4] = (uint8_t)(val >> 8);
  self->data[5] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_3 @ 0x1046380c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_3(CpucomBe16Req *self, uint32_t val)
{
  self->data[6] = (uint8_t)(val >> 8);
  self->data[7] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_4 @ 0x1046381a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_4(CpucomBe16Req *self, uint32_t val)
{
  self->data[8] = (uint8_t)(val >> 8);
  self->data[9] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_5 @ 0x10463828
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_5(CpucomBe16Req *self, uint32_t val)
{
  self->data[10] = (uint8_t)(val >> 8);
  self->data[11] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_6 @ 0x10463836
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_6(CpucomBe16Req *self, uint32_t val)
{
  self->data[12] = (uint8_t)(val >> 8);
  self->data[13] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_set_u16_7 @ 0x10463844
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_be16_req_set_u16_7(CpucomBe16Req *self, uint32_t val)
{
  self->data[14] = (uint8_t)(val >> 8);
  self->data[15] = (uint8_t)val;
}

/* @k10d cpucom_be16_req_data_ptr @ 0x10463852
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint8_t *cpucom_be16_req_data_ptr(CpucomBe16Req *self)
{
  return self->data;
}
