/* @k10d call_function_on_object_field_104f30ae @ 0x104f30ae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, passes it to a helper with a field from param_1, and
 *   returns the helper's result.
 * summary:
 *   The function allocates a stack object via cpucom_eeprom_dump_pkt_new, calls
 *   cpucom_status_get_pkt_o with the integer at param_1+8 and the new
 *   object, then invokes an unknown function at 0x1045f990 on the object. It cleans up the
 *   object with cpucom_eeprom_dump_pkt_delete and returns the result from the 0x1045f990 call. The
 *   specific subsystem is not identifiable from the available callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_status_channel.h"

uint32_t call_function_on_object_field_104f30ae(int param_1)

{
  uint32_t uVar1;
  cls_105a6c24 acStack_2c [9];
  
  cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)(acStack_2c));
  cpucom_status_get_pkt_o((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_2c);
  uVar1 = (uint32_t)(uintptr_t)cpucom_eeprom_dump_pkt_data_ptr((CpucomEepromDumpPkt *)(acStack_2c));
  cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)(acStack_2c),2);
  return uVar1;
}
