/* @k10d cpucom_pkt_z_get_field @ 0x10460ea8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects a 2-byte pair from a buffer based on an index and passes it to a helper
 *   function.
 * summary:
 *   The function branches on param_2 to select two bytes from the object pointed to by
 *   param_1. For indices 0, 1, and 3, it reads a specific byte pair and calls
 *   pack_two_byte_value_10496952. For index 2, it reads four bytes and calls
 *   pack_bytes_into_uint32. The return value is the result of the called helper function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint cpucom_pkt_z_get_field(cls_105a70ec *param_1,int param_2)

{
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  
  if (param_2 == 0) {
    uVar2 = (ushort)param_1->field_0x5;
    uVar3 = (ushort)param_1->field_0x4;
  }
  else if (param_2 == 1) {
    uVar2 = (ushort)param_1->field_0x7;
    uVar3 = (ushort)param_1->field_0x6;
  }
  else {
    if (param_2 == 2) {
      uVar1 = pack_bytes_into_uint32(param_1,(uint)param_1->field_0x7,(uint)param_1->field_0x6,
                           (uint)param_1->field_0x5,param_1->field_0x4);
      return uVar1;
    }
    if (param_2 != 3) {
      return 0;
    }
    uVar2 = (ushort)param_1->field_0x9;
    uVar3 = (ushort)param_1->field_0x8;
  }
  uVar2 = pack_two_byte_value_10496952(param_1,uVar2,uVar3);
  return (uint)uVar2;
}
