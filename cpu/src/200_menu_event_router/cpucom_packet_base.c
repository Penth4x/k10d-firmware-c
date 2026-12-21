#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"

/* @k10d cpucom_packet_base_new @ 0x10496912
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b5264; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5264 (vtable 0x105b5264, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b5264; returns param_1
 * @end */

void cpucom_packet_base_new(CpucomPacketBase *self)

{
  if ((self != 0) ||
     (self = (CpucomPacketBase *)heap_alloc((void *)4), self != 0)) {
    self->vtable = (uint32_t)&DAT_105b5264/*ROM*/;
  }
  return;
}

/* @k10d cpucom_packet_base_delete @ 0x10496932
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

CpucomPacketBase * cpucom_packet_base_delete(CpucomPacketBase *self,uint param_2)

{
  
  if ((self != (CpucomPacketBase *)0x0) && (self->vtable = (uint32_t)&DAT_105b5264/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return self;
}

/* @k10d cpucom_packet_pack_u16 @ 0x10496952
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Combines a high byte and a low byte into a 16-bit value.
 * summary:
 *   The function takes a high byte (param_3) and a low byte (param_2) and returns their
 *   concatenation as a 16-bit unsigned integer. It is called as virtual method slot 2 by
 *   several classes, suggesting it implements a standard interface for retrieving a packed
 *   16-bit property or state. No other side effects or memory accesses are present.
 * @end */

ushort cpucom_packet_pack_u16(CpucomPacketBase *self,ushort param_2,short param_3)

{
  return param_3 << 8 | param_2;
}

/* @k10d cpucom_packet_pack_u32 @ 0x10496964
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Packs four byte-sized values into a single 32-bit integer in big-endian order.
 * summary:
 *   The function takes four parameters (param_2 through param_5) and combines them into a
 *   32-bit value where param_5 is the most significant byte and param_2 is the least
 *   significant byte. It is called as virtual method slot 2 by several classes, suggesting
 *   it is part of a common interface for data serialization or packet construction. No
 *   other callees are present.
 * @end */

uint cpucom_packet_pack_u32(CpucomPacketBase *self,uint param_2,int param_3,int param_4,byte param_5)

{
  return (uint)param_5 << 0x18 | param_4 << 0x10 | param_3 << 8 | param_2;
}
