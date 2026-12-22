#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_isp_sub_2524_driver.h"
#include "ae_ev_offset_control_ops.h"
#include "prime_jpeg_codec_driver.h"
#include "async_listener_slot.h"
#include "object_base.h"
#include "cpucom_poll_timeout.h"
#include "irq_dispatcher.h"
#include "rtos_semaphore.h"
#include "service_registry.h"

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

uint32_t configure_sensor_readout_sequence(int param_1,void *param_2,uint32_t *param_3)

{
  int iVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  *(uint32_t *)(param_1 + 0x3c) = 2;
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452ce6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452f4a((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452e22((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452d86((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452eae((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff2,0x4000);
  prime_jpeg_dma_10453098((PrimeJpegCodecDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)),((uint)param_3[4] >> 9 & 0xffff) + 1 & 0xffff);
  prime_jpeg_dma_104530cc((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(*param_3));
  prime_jpeg_dma_10452f92((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_dma_10452fb4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_dma_10452fd6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_dma_10452ff8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(0));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 != 0) {
    iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x10),1);
  iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 == 0) {
    iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_104531a2((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  prime_jpeg_core_104534a8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_104533bc((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_104533f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_10453384((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff0,0xcc);
  prime_jpeg_core_1045342e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453698((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(2));
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0xa000);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0x33);
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),1);
  return 0;
}

/* @k10d init_object_and_dispatch_mode @ 0x10501252
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object's sub-structure and flag, then invokes a series of methods on a
 *   sub-object and dispatches a mode value based on input parameters.
 * summary:
 *   The function calls set_pointer_and_clear_flag to initialize a sub-structure at offset
 *   0x1c, sets a flag at offset 0x3c to 1, and then invokes six functions at fixed
 *   addresses using the pointer at offset 0x14 as the first argument. It evaluates fields
 *   at offsets 0x20 and 0x18 of param_3 to determine a mode value (0, 1, or 2) which is
 *   passed to a function at 0x10452bc4. Finally, it calls
 *   configure_and_start_sensor_readout with the original parameters. The pattern suggests a
 *   state machine or object initialization sequence.
 * @end */

uint32_t init_object_and_dispatch_mode(int param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  *(uint32_t *)(param_1 + 0x3c) = 1;
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452ce6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452f4a((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452e22((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452d86((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_dma_10452eae((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  if (*(int *)((int)param_3 + 0x20) == 1) {
    if (*(int *)((int)param_3 + 0x18) == 1) {
      prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
      uVar1 = 1;
    }
    else {
      if (*(int *)((int)param_3 + 0x18) != 2) goto LAB_1050132a;
      prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(3));
      uVar1 = 1;
    }
  }
  else {
    if ((*(int *)((int)param_3 + 0x20) != 2) || (*(int *)((int)param_3 + 0x18) != 2)) {
LAB_1050132a:
      toggle_pointer_field_flags(param_1);
      return 0;
    }
    prime_jpeg_dma_10452c52((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
    uVar1 = 2;
  }
  prime_jpeg_dma_10452bc4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(uVar1));
  configure_and_start_sensor_readout(param_1,param_3);
  return 0;
}

/* @k10d configure_and_start_sensor_readout @ 0x1050133c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Configures sensor/AFE parameters from a struct, toggles control lines, waits for ready,
 *   and initiates readout.
 * summary:
 *   The function writes a series of configuration values from param_2 into an object
 *   pointed to by *(param_1+0x14) via a sequence of setter calls. It then manipulates
 *   control signals on *(param_1+0x14)+0x10 and +0x11, including toggling bits and polling
 *   status functions (0x1045318c, 0x1045312e) in loops until specific conditions are met.
 *   Finally, it calls set_irq_enable_bit and set_irq_mask_by_channel with various
 *   constants, likely setting up DMA or interrupt contexts, and ends with a final enable
 *   call. The pattern of configuring parameters, waiting for hardware readiness, and
 *   starting a process is consistent with initiating a sensor readout or similar hardware
 *   operation.
 * @end */

void configure_and_start_sensor_readout(int param_1,uint32_t *param_2)

{
  int iVar1;
  
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff2,0x4000);
  prime_jpeg_dma_10453098((PrimeJpegCodecDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)),((uint)param_2[4] >> 9 & 0xffff) + 1 & 0xffff);
  prime_jpeg_dma_104530cc((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(*param_2));
  prime_jpeg_dma_1045302c((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[1]));
  prime_jpeg_dma_10453050((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[2]));
  prime_jpeg_dma_10453074((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (uint)(param_2[3]));
  prime_jpeg_dma_10452f92((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 5)));
  prime_jpeg_dma_10452fb4((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)((int)(uint)*(ushort *)(param_2 + 5) >> 1));
  prime_jpeg_dma_10452fd6((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)(param_2 + 5)));
  prime_jpeg_dma_10452ff8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (ushort)(*(uint16_t *)((int)param_2 + 0x16)));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(1));
  prime_jpeg_if_10453156((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 != 0) {
    iVar1 = prime_jpeg_if_1045318c((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x10),1);
  iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  while (iVar1 == 0) {
    iVar1 = prime_jpeg_if_1045312e((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)));
  }
  prime_jpeg_if_104531a2((PrimeJpegIfCtrl *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x10)), (int)(0));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  prime_jpeg_core_104534a8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_104533bc((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_104533f4((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_10453384((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(0));
  prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_1045342e((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_core_10453698((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(2));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffff0,0xe0);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff2,0xa000);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x3c);
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff0,0x1f);
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),1);
  return;
}

/* @k10d call_virtual_slot_2_with_offset @ 0x1050157e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of an object pointed to by param_1, passing a pointer offset by
 *   0x11.
 * summary:
 *   The function performs a Cfront-style virtual call. It dereferences the vtable pointer
 *   at offset 0x14 of the object in param_1, retrieves the function pointer for slot 2
 *   (offset 0x10 in the vtable), and calls it with the object pointer adjusted by the this-
 *   adjustment value stored at offset 0x10 (0x14 - 4). The return value of the virtual call
 *   is returned directly. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */

uint32_t call_virtual_slot_2_with_offset(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = prime_jpeg_core_1045365a((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)));
  return uVar1;
}

/* @k10d call_function_with_offset_0x14 @ 0x10501594
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

void call_function_with_offset_0x14(int param_1)

{
  prime_jpeg_dma_104530a8((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))));
  return;
}

/* @k10d map_status_code_to_index @ 0x105015a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t map_status_code_to_index(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = prime_jpeg_core_104536d8((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)));
  if (iVar1 == 1) {
    uVar2 = 0;
  }
  else if (iVar1 == 2) {
    uVar2 = 1;
  }
  else if (iVar1 == 4) {
    uVar2 = 2;
  }
  else {
    uVar2 = 3;
    if (iVar1 != 8) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d clamp_index_to_fifteen_105015dc @ 0x105015dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t clamp_index_to_fifteen_105015dc(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = prime_jpeg_core_10453676((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else if (iVar1 == 1) {
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    uVar2 = 2;
  }
  else if (iVar1 == 3) {
    uVar2 = 3;
  }
  else if (iVar1 == 4) {
    uVar2 = 4;
  }
  else if (iVar1 == 5) {
    uVar2 = 5;
  }
  else if (iVar1 == 6) {
    uVar2 = 6;
  }
  else if (iVar1 == 7) {
    uVar2 = 7;
  }
  else if (iVar1 == 8) {
    uVar2 = 8;
  }
  else if (iVar1 == 9) {
    uVar2 = 9;
  }
  else if (iVar1 == 10) {
    uVar2 = 10;
  }
  else if (iVar1 == 0xb) {
    uVar2 = 0xb;
  }
  else if (iVar1 == 0xc) {
    uVar2 = 0xc;
  }
  else if (iVar1 == 0xd) {
    uVar2 = 0xd;
  }
  else {
    uVar2 = 0xe;
    if (iVar1 != 0xe) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d FUN_1050166a @ 0x1050166a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 265_settings_context_manager (address-natural: after clamp_index_to_fifteen_105015dc 0x105015dc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1050166a(int param_1,uint16_t *param_2,uint16_t *param_3,uint32_t *param_4)

{
  *param_3 = *(uint16_t *)(param_1 + 0x36);
  *param_2 = *(uint16_t *)(param_1 + 0x34);
  *param_4 = *(uint32_t *)(param_1 + 0x38);
  return;
}

/* @k10d reset_object_fields_and_call_vtable @ 0x1050167e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Resets specific fields of an object and invokes several helper functions on its sub-
 *   objects.
 * summary:
 *   The function takes a pointer to an object and performs a sequence of operations. It
 *   first calls set_irq_mask_by_channel with a value from offset 0x18. It then calls a
 *   function at 0x10453492 using a value from offset 0x14 plus 0x11. It calls a function at
 *   0x10452b14 with the value at offset 0x14. It calls set_ram_flag_40030001 and
 *   set_bit_14_in_ram40030400 with values derived from offset 0x14. Finally, it calls
 *   delete_signal_semaphore with a pointer to offset 0x1c. The specific roles of these
 *   callees are unknown, but the pattern suggests a cleanup or reset operation on a
 *   structured object.
 * @end */

void reset_object_fields_and_call_vtable(int param_1)

{
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffff1,0x80);
  prime_jpeg_core_10453492((PrimeJpegCore *)(void *)(uintptr_t)((uint32_t)(*(int *)(param_1 + 0x14) + 0x11)), (int)(1));
  prime_jpeg_dma_10452b14((PrimeJpegCodecDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x14))), (int)(0));
  prime_jpeg_core_set_start_flag((PrimeJpegCore *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x11),0);
  prime_jpeg_if_set_bit14((PrimeJpegIfCtrl *)(void *)(uintptr_t)(*(int *)(param_1 + 0x14) + 0x10),0);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c));
  return;
}

/* @k10d cls_105d4ce8_new @ 0x105016ec
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105d4ce8; returns param_1)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4ce8 (vtable 0x105d4ce8, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105d4ce8; returns param_1
 * @end */

uint32_t * cls_105d4ce8_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105d4ce8/*ROM*/;
    param_1[1] = 0;
  }
  return param_1;
}

/* @k10d cls_105d4ce8_delete @ 0x10501726
 * name: verified (structural evidence: stores vtable 0x105d4ce8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4ce8 (vtable 0x105d4ce8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4ce8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d4ce8_delete(cls_105d4ce8 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4ce8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4ce8/*ROM*/);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_one_stub_1050175c @ 0x1050175c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t return_one_stub_1050175c(void)

{
  return 1;
}

/* @k10d return_one_stub_10501760 @ 0x10501760
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t return_one_stub_10501760(void)

{
  return 1;
}

/* @k10d empty_stub_10501764 @ 0x10501764
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 265_settings_context_manager (address-natural: after return_one_stub_10501760 0x10501760)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10501764(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d release_object_at_offset_four_10501766 @ 0x10501766
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

void release_object_at_offset_four_10501766(int param_1)

{
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 4)));
  return;
}

/* @k10d wait_cpucom_line_clear_10501778 @ 0x10501778
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void wait_cpucom_line_clear_10501778(int param_1)

{
  cpucom_wait_line_clear((CpucomPollTimeout *)(uintptr_t)((char *)(*(uint32_t *)(param_1 + 4))), (int)(_DAT_105a7de4/*ROM*/));
  return;
}

/* @k10d call_helper_with_global_arg @ 0x10501792
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper passing a pointer from the first argument and a global
 *   constant.
 * summary:
 *   The function takes a single pointer argument, dereferences the second word (offset +4)
 *   of the object pointed to by param_1, and passes it along with the global constant
 *   _DAT_105a7de4 to the callee cpucom_wait_line_set. It is called from
 *   execute_capture_sequence, suggesting it is part of the capture task's setup or
 *   teardown, but the specific role of the callee and the global constant is not
 *   determinable from this snippet alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void call_helper_with_global_arg(int param_1)

{
  cpucom_wait_line_set((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 4)), _DAT_105a7de4/*ROM*/);
  return;
}

/* @k10d release_object_at_offset_four_105017ac @ 0x105017ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

void release_object_at_offset_four_105017ac(int param_1)

{
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 4)));
  return;
}

/* @k10d wait_cpucom_line_clear_105017be @ 0x105017be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void wait_cpucom_line_clear_105017be(int param_1)

{
  cpucom_wait_line_clear((CpucomPollTimeout *)(uintptr_t)((char *)(*(uint32_t *)(param_1 + 4))), (int)(_DAT_105a7de4/*ROM*/));
  return;
}

/* @k10d call_with_second_field @ 0x105017d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Extracts the second int field of a struct and passes it to a helper, returning the
 *   helper's result.
 * summary:
 *   The function reads the 32-bit value at offset 4 of the object pointed to by param_1 and
 *   passes it as the sole argument to cpucom_poll_timeout_rdy_is_low. It returns whatever
 *   cpucom_poll_timeout_rdy_is_low returns. No other side effects or globals are touched.
 * @end */

uint32_t call_with_second_field(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)(*(int *)(param_1 + 4)));
  return uVar1;
}

/* @k10d cls_105d4d10_new @ 0x105017ea
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105d4d10; returns param_1)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4d10 (vtable 0x105d4d10, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105d4d10; returns param_1
 * @end */

uint32_t * cls_105d4d10_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d4d10/*ROM*/;
    param_1[1] = 0x105d4d40/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 5)));
  }
  return param_1;
}

/* @k10d cls_105d4d10_delete @ 0x1050184a
 * name: verified (structural evidence: stores vtable 0x105d4d10 to *this; heap_free(this) under (param_2 & 1))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4d10 (vtable 0x105d4d10): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4d10 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d4d10": ignoring multiple overlapping fields */

void cls_105d4d10_delete(cls_105d4d10 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4d10 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4d10/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d4d40/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_event @ 0x105018a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object stored in the struct and updates a status field.
 * summary:
 *   Retrieves a pointer via get_or_init_sram_buffer_104277bc and calls
 *   read_table_entry_field with argument 0xc9, storing the result at offset 0xc. It then
 *   performs a virtual call (slot 3) on the object at offset 0x10, passing the current
 *   struct and constant 0x80000016. Finally, it calls forward_three_args_to_helper_10459edc
 *   with the pointer at offset 0x18 and returns 1.
 * @end */

/* WARNING: Struct "cls_105d4d10": ignoring multiple overlapping fields */

uint32_t dispatch_virtual_event(cls_105d4d10 *param_1)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xc9);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[3]);
  iVar3 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar3))[3].fn)((char*)puVar2 + ((vtbl_entry*)(iVar3))[3].adj + 4,&param_1->field_0x4,0x80000016/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x14))[1]), 1, 1);
  return 1;
}

/* @k10d return_constant_one_105018fe @ 0x105018fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_105018fe(void)

{
  return 1;
}

/* @k10d empty_stub_10501902 @ 0x10501902
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 265_settings_context_manager (address-natural: after return_constant_one_105018fe 0x105018fe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10501902(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_10501904 @ 0x10501904
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 265_settings_context_manager (address-natural: after return_constant_one_105018fe 0x105018fe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10501904(void)

{
  return 0;
}

/* @k10d configure_object_via_pointer_table @ 0x10501908
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

void configure_object_via_pointer_table(int param_1,void *param_2,uint8_t *param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),param_2);
  prime_isp_sub2524_set_reset((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(1));
  prime_isp_sub2524_set_reset((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  prime_isp_sub2524_set_ctrl_bit0_inv((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(param_3[1]));
  prime_isp_sub2524_set_ctrl_bit1_inv((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(param_3[2]));
  prime_isp_sub2524_set_ctrl_bit8_inv((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(*param_3));
  return;
}

/* @k10d collect_fourteen_property_values @ 0x1050196c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */

void collect_fourteen_property_values(int param_1,uint8_t *param_2)

{
  uint8_t uVar2;
  uint16_t uVar1;
  
  uVar2 = prime_isp_sub2524_get_stat0_hi((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  *param_2 = uVar2;
  uVar2 = prime_isp_sub2524_get_stat0_lo((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[1] = uVar2;
  uVar2 = prime_isp_sub2524_get_stat1_hi((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[2] = uVar2;
  uVar2 = prime_isp_sub2524_get_stat1_lo((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[3] = uVar2;
  uVar2 = prime_isp_sub2524_get_stat2_hi((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[4] = uVar2;
  uVar2 = prime_isp_sub2524_get_stat2_lo((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[5] = uVar2;
  uVar2 = prime_isp_sub2524_get_stat3_hi((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[6] = uVar2;
  uVar2 = prime_isp_sub2524_get_stat3_lo((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  param_2[7] = uVar2;
  uVar1 = prime_isp_sub2524_get_val0((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  *(uint16_t *)(param_2 + 8) = uVar1;
  uVar1 = prime_isp_sub2524_get_val1((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  *(uint16_t *)(param_2 + 10) = uVar1;
  uVar1 = prime_isp_sub2524_get_val2((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  *(uint16_t *)(param_2 + 0xc) = uVar1;
  uVar1 = prime_isp_sub2524_get_val3((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  *(uint16_t *)(param_2 + 0xe) = uVar1;
  return;
}

/* @k10d invoke_callback_and_process_field @ 0x10501a36
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer with a field value and 2, then processes another field.
 * summary:
 *   The function dereferences a pointer at offset 0xc of the input structure and calls it
 *   with the value at offset 0xc and the constant 2. It then calls delete_signal_semaphore
 *   with the pointer at offset 0x14 of the input structure. The specific roles of the
 *   structure fields and the callees are not determinable from the provided information.
 * @end */

void invoke_callback_and_process_field(int param_1)

{
  prime_isp_sub2524_set_mode_bits((PrimeIspSub2524Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (short)(2));
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14));
  return;
}
