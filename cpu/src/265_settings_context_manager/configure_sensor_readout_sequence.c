/* @k10d configure_sensor_readout_sequence @ 0x10500fe4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Initializes and sequences sensor/AFE control registers with timed delays and status
 *   polling.
 * summary:
 *   The function writes to a control block at param_1+0x1c, sets a state flag at
 *   param_1+0x3c, and then issues a long sequence of calls to functions in the
 *   0x10452xxx-0x10453xxx range using pointers from param_1+0x14 and param_1+0x18. It
 *   intersperses these with calls to set_irq_enable_bit and set_irq_mask_by_channel (likely
 *   delay or wait primitives) and includes polling loops on status functions (0x1045318c,
 *   0x1045312e). The pattern of register writes, delays, and status checks is
 *   characteristic of configuring a sensor or AFE readout pipeline.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "async_listener_slot.h"

uint32_t configure_sensor_readout_sequence(int param_1,void *param_2,uint32_t *param_3)

{
  int iVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  *(uint32_t *)(param_1 + 0x3c) = 2;
  FUN_10452b14((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10452ce6((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10452f4a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10452e22((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10452d86((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10452eae((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff2,0x4000);
  FUN_10453098
            (*(uint32_t *)(param_1 + 0x14),((uint)param_3[4] >> 9 & 0xffff) + 1 & 0xffff);
  FUN_104530cc((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (uint)(*param_3));
  FUN_10452f92((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(0));
  FUN_10452fb4((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(0));
  FUN_10452fd6((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(0));
  FUN_10452ff8((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(0));
  FUN_10453156((uint32_t)(*(int *)(param_1 + 0x14) + 0x10), (int)(1));
  FUN_10453156((uint32_t)(*(int *)(param_1 + 0x14) + 0x10), (int)(0));
  iVar1 = FUN_1045318c((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  while (iVar1 != 0) {
    iVar1 = FUN_1045318c((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  }
  set_bit_14_in_ram40030400(*(int *)(param_1 + 0x14) + 0x10,1);
  iVar1 = FUN_1045312e((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  while (iVar1 == 0) {
    iVar1 = FUN_1045312e((uint32_t)(*(int *)(param_1 + 0x14) + 0x10));
  }
  FUN_104531a2((uint32_t)(*(int *)(param_1 + 0x14) + 0x10), (int)(0));
  set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  FUN_104534a8((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  FUN_104533bc((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(0));
  FUN_104533f4((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(0));
  FUN_10453384((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(0));
  FUN_10453492((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff0,0xcc);
  FUN_1045342e((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(1));
  FUN_10453698((uint32_t)(*(int *)(param_1 + 0x14) + 0x11), (int)(2));
  set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0xa000);
  set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0x33);
  FUN_10452b14((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
  set_ram_flag_40030001(*(int *)(param_1 + 0x14) + 0x11,1);
  return 0;
}
