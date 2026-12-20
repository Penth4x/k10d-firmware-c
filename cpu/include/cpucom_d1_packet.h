/* ---------------------------------------------------------------------------
 * cpucom_d1_packet.h — CpucomD1Packet (0x46 B, 30 methods)
 *
 * 70-byte big-endian TX/RX buffer (46B TX + 24B RX) for CPUCOM command 0xd1.
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_D1_PACKET_H
#define CPUCOM_D1_PACKET_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomD1Packet {
  uint8_t tx[46]; /* +0x00..+0x2d: 15x u16 BE (+0x00..+0x1d) + 4x u32 BE (+0x1e..+0x2d) */
  uint8_t rx[24]; /* +0x2e..+0x45: 6x u32 BE response words */
} CpucomD1Packet;

typedef char _d1_pkt_size_check[(sizeof(CpucomD1Packet) == 0x46) ? 1 : -1];
typedef char _d1_pkt_off_rx_check[(offsetof(CpucomD1Packet, rx) == 0x2e) ? 1 : -1];

void     cpucom_d1_packet_new(CpucomD1Packet *self);
void     cpucom_d1_packet_delete(CpucomD1Packet *self, uint flags);
void     cpucom_d1_packet_set_u16_0(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_1(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_2(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_3(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_4(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_5(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_6(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_7(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_8(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_9(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_10(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_11(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_12(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_13(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u16_14(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u32_0(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u32_1(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u32_2(CpucomD1Packet *self, uint32_t val);
void     cpucom_d1_packet_set_u32_3(CpucomD1Packet *self, uint32_t val);
uint8_t *cpucom_d1_packet_tx_ptr(CpucomD1Packet *self);
uint32_t cpucom_d1_packet_get_rx_u32_0(CpucomD1Packet *self);
uint32_t cpucom_d1_packet_get_rx_u32_1(CpucomD1Packet *self);
uint32_t cpucom_d1_packet_get_rx_u32_2(CpucomD1Packet *self);
uint32_t cpucom_d1_packet_get_rx_u32_3(CpucomD1Packet *self);
uint32_t cpucom_d1_packet_get_rx_u32_4(CpucomD1Packet *self);
uint32_t cpucom_d1_packet_get_rx_u32_5(CpucomD1Packet *self);
uint8_t *cpucom_d1_packet_rx_ptr(CpucomD1Packet *self);
uint     cpucom_d1_packet_pack_u32_be(CpucomD1Packet *self, uint b0, int b1, int b2, uint8_t b3);

#endif /* CPUCOM_D1_PACKET_H */
