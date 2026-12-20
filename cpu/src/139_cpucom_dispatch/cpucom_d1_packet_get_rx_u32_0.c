/* @k10d cpucom_d1_packet_get_rx_u32_0 @ 0x10463a56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_d1_packet_get_rx_u32_0(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = cpucom_d1_packet_pack_u32_be(param_1,*(uint8_t *)(param_1 + 0x31),*(uint8_t *)(param_1 + 0x30),
                       *(uint8_t *)(param_1 + 0x2f),*(uint8_t *)(param_1 + 0x2e));
  return uVar1;
}
