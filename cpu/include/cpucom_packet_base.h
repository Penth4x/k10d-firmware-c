/* cpucom_packet_base.h - Unit 200 Batch 1 Phase B
 * Typed CpucomPacketBase struct (cls_105b5264, 0x04 bytes).
 */

#ifndef __UNIT200_CPUCOM_PACKET_BASE__
#define __UNIT200_CPUCOM_PACKET_BASE__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct CpucomPacketBase {
  uint32_t vtable;        /* +0x00: vtable (0x105b5264) */
} CpucomPacketBase;

_Static_assert(sizeof(CpucomPacketBase) == 0x04, "CpucomPacketBase must be 0x04 bytes");
_Static_assert(offsetof(CpucomPacketBase, vtable) == 0x00, "vtable at +0x00");

void cpucom_packet_base_new(CpucomPacketBase *self);
CpucomPacketBase * cpucom_packet_base_delete(CpucomPacketBase *self,uint param_2);
ushort cpucom_packet_pack_u16(CpucomPacketBase *self,ushort param_2,short param_3);
uint cpucom_packet_pack_u32(CpucomPacketBase *self,uint param_2,int param_3,int param_4,byte param_5);

#endif /* __UNIT200_CPUCOM_PACKET_BASE__ */
