/* CpucomD1Packet (30 methods) — 70-byte BE TX/RX buffer for CPUCOM 0xd1. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_d1_packet.h"
#include "cpucom_cam_cmd_handler.h"

/* @k10d cpucom_d1_packet_new @ 0x10463880
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Zero-initializes a 0x46-byte structure, allocating it from the heap if the input
 *   pointer is NULL.
 * summary:
 *   The function accepts a pointer to a 0x46-byte structure. If the pointer is NULL, it
 *   allocates 0x46 bytes using heap_alloc. It then zero-fills the first 0x2e bytes (23
 *   words) and the last 0x18 bytes (6 words), leaving the bytes at offsets 0x2e through
 *   0x3d uninitialized. The caller is cpucom_cam_cmd_handler_dispatch.
 * @end */
void cpucom_d1_packet_new(CpucomD1Packet *self)
{
  if ((self != NULL) ||
      (self = (CpucomD1Packet *)heap_alloc((void *)sizeof(CpucomD1Packet)), self != NULL)) {
    int i;
    for (i = 0; i < 46; i++) {
      self->tx[i] = 0;
    }
    for (i = 0; i < 24; i++) {
      self->rx[i] = 0;
    }
  }
}

/* @k10d cpucom_d1_packet_delete @ 0x104638d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_delete(CpucomD1Packet *self, uint flags)
{
  if ((self != NULL) && ((flags & 1u) != 0)) {
    heap_free(self);
  }
}

/* @k10d cpucom_d1_packet_set_u16_0 @ 0x104638f0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value from param_2 into param_1 in big-endian byte order.
 * summary:
 *   The function takes a pointer and a 32-bit integer, extracting the upper and lower bytes
 *   of the integer's low 16 bits. It stores the upper byte (param_2 >> 8) at the first
 *   address and the lower byte (param_2) at the second address. This is a standard big-
 *   endian 16-bit store operation, consistent with the FR60Lite architecture.
 * @end */
void cpucom_d1_packet_set_u16_0(CpucomD1Packet *self, uint32_t val)
{
  self->tx[0] = (uint8_t)(val >> 8);
  self->tx[1] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_1 @ 0x104638fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_1(CpucomD1Packet *self, uint32_t val)
{
  self->tx[2] = (uint8_t)(val >> 8);
  self->tx[3] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_2 @ 0x1046390a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_2(CpucomD1Packet *self, uint32_t val)
{
  self->tx[4] = (uint8_t)(val >> 8);
  self->tx[5] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_3 @ 0x10463918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_3(CpucomD1Packet *self, uint32_t val)
{
  self->tx[6] = (uint8_t)(val >> 8);
  self->tx[7] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_4 @ 0x10463926
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_4(CpucomD1Packet *self, uint32_t val)
{
  self->tx[8] = (uint8_t)(val >> 8);
  self->tx[9] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_5 @ 0x10463934
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_5(CpucomD1Packet *self, uint32_t val)
{
  self->tx[10] = (uint8_t)(val >> 8);
  self->tx[11] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_6 @ 0x10463942
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_6(CpucomD1Packet *self, uint32_t val)
{
  self->tx[12] = (uint8_t)(val >> 8);
  self->tx[13] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_7 @ 0x10463950
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_7(CpucomD1Packet *self, uint32_t val)
{
  self->tx[14] = (uint8_t)(val >> 8);
  self->tx[15] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_8 @ 0x1046395e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_8(CpucomD1Packet *self, uint32_t val)
{
  self->tx[16] = (uint8_t)(val >> 8);
  self->tx[17] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_9 @ 0x1046396c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_9(CpucomD1Packet *self, uint32_t val)
{
  self->tx[18] = (uint8_t)(val >> 8);
  self->tx[19] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_10 @ 0x1046397a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_10(CpucomD1Packet *self, uint32_t val)
{
  self->tx[20] = (uint8_t)(val >> 8);
  self->tx[21] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_11 @ 0x10463988
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_11(CpucomD1Packet *self, uint32_t val)
{
  self->tx[22] = (uint8_t)(val >> 8);
  self->tx[23] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_12 @ 0x10463996
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_12(CpucomD1Packet *self, uint32_t val)
{
  self->tx[24] = (uint8_t)(val >> 8);
  self->tx[25] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_13 @ 0x104639a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_13(CpucomD1Packet *self, uint32_t val)
{
  self->tx[26] = (uint8_t)(val >> 8);
  self->tx[27] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u16_14 @ 0x104639b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u16_14(CpucomD1Packet *self, uint32_t val)
{
  self->tx[28] = (uint8_t)(val >> 8);
  self->tx[29] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u32_0 @ 0x104639c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
void cpucom_d1_packet_set_u32_0(CpucomD1Packet *self, uint32_t val)
{
  self->tx[30] = (uint8_t)(val >> 24);
  self->tx[31] = (uint8_t)(val >> 16);
  self->tx[32] = (uint8_t)(val >> 8);
  self->tx[33] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u32_1 @ 0x104639de
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes the four bytes of param_2 into the structure pointed to by param_1 at offsets
 *   0x22 through 0x25.
 * summary:
 *   The function performs a simple big-endian byte decomposition of the 32-bit value in
 *   param_2, storing each byte sequentially into the memory region starting at param_1 +
 *   0x22. It has no callees and no side effects other than these four memory writes. The
 *   specific role of the data at this offset is not determinable from the pseudocode alone.
 * @end */
void cpucom_d1_packet_set_u32_1(CpucomD1Packet *self, uint32_t val)
{
  self->tx[34] = (uint8_t)(val >> 24);
  self->tx[35] = (uint8_t)(val >> 16);
  self->tx[36] = (uint8_t)(val >> 8);
  self->tx[37] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u32_2 @ 0x104639fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value to a struct at offset 0x26 in big-endian byte order.
 * summary:
 *   The function takes a pointer and a 32-bit integer, then stores the integer's bytes into
 *   the memory location at offset 0x26 of the pointed-to structure. The bytes are stored in
 *   big-endian order (most significant byte first), which matches the big-endian
 *   architecture of the Fujitsu FR60Lite processor. No other side effects or callees are
 *   involved.
 * @end */
void cpucom_d1_packet_set_u32_2(CpucomD1Packet *self, uint32_t val)
{
  self->tx[38] = (uint8_t)(val >> 24);
  self->tx[39] = (uint8_t)(val >> 16);
  self->tx[40] = (uint8_t)(val >> 8);
  self->tx[41] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_set_u32_3 @ 0x10463a1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into a struct at byte offset 0x2a in big-endian byte order.
 * summary:
 *   The function takes a pointer (param_1) and a 32-bit value (param_2). It decomposes the
 *   value into four bytes and stores them sequentially at offsets 0x2a, 0x2b, 0x2c, and
 *   0x2d of the pointed-to structure. This is a manual big-endian store operation, likely
 *   used to maintain byte-order consistency on the big-endian FR60Lite processor. No
 *   callees are invoked.
 * @end */
void cpucom_d1_packet_set_u32_3(CpucomD1Packet *self, uint32_t val)
{
  self->tx[42] = (uint8_t)(val >> 24);
  self->tx[43] = (uint8_t)(val >> 16);
  self->tx[44] = (uint8_t)(val >> 8);
  self->tx[45] = (uint8_t)val;
}

/* @k10d cpucom_d1_packet_tx_ptr @ 0x10463a38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint8_t *cpucom_d1_packet_tx_ptr(CpucomD1Packet *self)
{
  return self->tx;
}

/* @k10d cpucom_d1_packet_get_rx_u32_0 @ 0x10463a56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint32_t cpucom_d1_packet_get_rx_u32_0(CpucomD1Packet *self)
{
  return cpucom_d1_packet_pack_u32_be(
      self, self->rx[3], self->rx[2], self->rx[1], self->rx[0]);
}

/* @k10d cpucom_d1_packet_get_rx_u32_1 @ 0x10463a78
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Extracts four consecutive bytes from a struct and passes them to a helper function.
 * summary:
 *   The function reads four bytes from offsets 0x32 through 0x35 of the structure pointed
 *   to by param_1. It passes these bytes, in reverse order (0x35, 0x34, 0x33, 0x32), as
 *   arguments to cpucom_d1_packet_pack_u32_be along with the original pointer. The
 *   return value of the callee is returned directly. The specific role of the data or the
 *   callee is not determinable from the provided information.
 * @end */
uint32_t cpucom_d1_packet_get_rx_u32_1(CpucomD1Packet *self)
{
  return cpucom_d1_packet_pack_u32_be(
      self, self->rx[7], self->rx[6], self->rx[5], self->rx[4]);
}

/* @k10d cpucom_d1_packet_get_rx_u32_2 @ 0x10463a9c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Extracts four consecutive bytes from offsets 0x36-0x39 of a struct and passes them to a
 *   helper.
 * summary:
 *   The function reads four bytes from param_1 at offsets 0x36, 0x37, 0x38, and 0x39. It
 *   passes these bytes as arguments to cpucom_d1_packet_pack_u32_be along with the
 *   original pointer. The return value of the callee is returned directly. The specific
 *   role of the data or the callee is not determinable from the provided context.
 * @end */
uint32_t cpucom_d1_packet_get_rx_u32_2(CpucomD1Packet *self)
{
  return cpucom_d1_packet_pack_u32_be(
      self, self->rx[11], self->rx[10], self->rx[9], self->rx[8]);
}

/* @k10d cpucom_d1_packet_get_rx_u32_3 @ 0x10463ac0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Passes four consecutive bytes from a structure to a callee and returns its result.
 * summary:
 *   The function reads four bytes at offsets 0x3a-0x3d from the object pointed to by
 *   param_1 and forwards them as arguments to cpucom_d1_packet_pack_u32_be. It
 *   returns the callee's return value unchanged. No other side effects or memory writes are
 *   visible in this function.
 * @end */
uint32_t cpucom_d1_packet_get_rx_u32_3(CpucomD1Packet *self)
{
  return cpucom_d1_packet_pack_u32_be(
      self, self->rx[15], self->rx[14], self->rx[13], self->rx[12]);
}

/* @k10d cpucom_d1_packet_get_rx_u32_4 @ 0x10463ae4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Reads four consecutive bytes from a struct and passes them to a helper function.
 * summary:
 *   The function takes a pointer in param_1, reads four bytes at offsets 0x41, 0x40, 0x3f,
 *   and 0x3e, and passes them as arguments to cpucom_d1_packet_pack_u32_be. It
 *   returns the result of that call. The specific role of the data or the helper is not
 *   determinable from the pseudocode alone.
 * @end */
uint32_t cpucom_d1_packet_get_rx_u32_4(CpucomD1Packet *self)
{
  return cpucom_d1_packet_pack_u32_be(
      self, self->rx[19], self->rx[18], self->rx[17], self->rx[16]);
}

/* @k10d cpucom_d1_packet_get_rx_u32_5 @ 0x10463b08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Reads four consecutive bytes from an object and passes them to a helper function.
 * summary:
 *   The function extracts four bytes from offsets 0x42 through 0x45 of the object pointed
 *   to by param_1. It passes the object pointer and these four bytes as arguments to
 *   cpucom_d1_packet_pack_u32_be and returns the result. The specific role of the
 *   helper and the data structure is not determinable from the provided context.
 * @end */
uint32_t cpucom_d1_packet_get_rx_u32_5(CpucomD1Packet *self)
{
  return cpucom_d1_packet_pack_u32_be(
      self, self->rx[23], self->rx[22], self->rx[21], self->rx[20]);
}

/* @k10d cpucom_d1_packet_rx_ptr @ 0x10463b5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint8_t *cpucom_d1_packet_rx_ptr(CpucomD1Packet *self)
{
  return self->rx;
}

/* @k10d cpucom_d1_packet_pack_u32_be @ 0x10463b64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint cpucom_d1_packet_pack_u32_be(CpucomD1Packet *self, uint b0, int b1, int b2, uint8_t b3)
{
  (void)self;
  return ((uint)b3 << 24) | ((uint)b2 << 16) | ((uint)b1 << 8) | b0;
}
