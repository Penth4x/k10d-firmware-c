/* Target #142 Phase A: AeEvOffsetCtrl (266_ae_ev_offset_control) verbatim consolidation (77 -> 1).
 * 0x10501e12..0x10506174 consolidated from cpu/src/266_ae_ev_offset_control/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "imgp_engine_scheduler.h"
#include "prime_isp_sub_2820_driver.h"
#include "event_dispatcher_ops.h"
#include "prime_isp_sub_28b4_driver.h"
#include "prime_isp_sub_27a8_driver.h"
#include "ae_ev_offset_control_ops.h"
#include "prime_ccd_dma_driver.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "rtos_semaphore.h"
#include "service_registry.h"

/* @k10d configure_peripheral_via_function_pointers @ 0x10501e12
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of functions stored in a structure to reset and enable a peripheral.
 * summary:
 *   The function extracts a pointer from offset 0x14 of the input structure and uses it to
 *   call a series of functions located at 0x10453xxx-0x10454xxx. It first calls six
 *   functions with a parameter of 0, then conditionally calls four functions with a
 *   parameter of 1 and one with 0x8001131c if a flag at offset 0xc is non-zero. Finally, it
 *   calls seven more functions with parameters 1 or 2. The specific peripheral or subsystem
 *   is not identifiable from the provided code or callees.
 * @end */

void configure_peripheral_via_function_pointers(int param_1)

{
  prime_ccd_dma_reg_c014_403a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_3fee((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_411e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_40d2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_4086((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  if (*(char *)(param_1 + 0xc) != '\0') {
    prime_ccd_dma_reg_c014_40d2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    prime_ccd_dma_reg_c014_4086((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    prime_ccd_dma_reg_e000((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0x8001131c/*SDRAM*/));
    prime_ccd_dma_reg_c014_3fee((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    prime_ccd_dma_reg_c014((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
  }
  prime_ccd_dma_reg_c014_416a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c014_4192((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c014_41ba((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c014_41e2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(1));
  prime_ccd_dma_reg_c012_3f6e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(1));
  prime_ccd_dma_reg_c012_3efc((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c012_3f36((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(2));
  prime_ccd_dma_reg_c012((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(2));
  return;
}

/* @k10d dispatch_seven_byte_command @ 0x10501f34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Sends a 7-byte command sequence to two subsystems via a series of single-byte write
 *   calls.
 * summary:
 *   The function reads a 7-byte array from param_2 and dispatches each byte to two
 *   different target objects. It calls seven distinct functions at 0x10453xxx, passing the
 *   object pointer from *(param_1 + 0x14) and each byte of param_2. It then calls two
 *   additional functions at 0x104fa8xx, passing the object pointer from *(param_1 + 0x10)
 *   and the first two bytes of param_2. The specific roles of the target objects and the
 *   meaning of the command bytes are not determinable from the pseudocode alone.
 * @end */

void dispatch_seven_byte_command(int param_1,uint8_t *param_2)

{
  prime_ccd_dma_reg_c010_3dea((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(param_2[2]));
  prime_ccd_dma_reg_c010_3e32((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(param_2[2]));
  prime_ccd_dma_reg_c010_3e7a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(param_2[2]));
  prime_ccd_dma_reg_c010((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(*param_2));
  prime_ccd_dma_reg_c010_3d0e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(param_2[1]));
  prime_ccd_dma_reg_c010_3d5a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(param_2[3]));
  prime_ccd_dma_reg_c010_3da2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(param_2[4]));
  edsp_invoke_vtable_slot_by_flag_104fa86a(*(uint32_t *)(param_1 + 0x10),*param_2);
  edsp_invoke_vtable_slot_by_flag_104fa8a0(*(uint32_t *)(param_1 + 0x10),param_2[1]);
  return;
}

/* @k10d apply_struct_fields_via_setters @ 0x10501fce
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Reads fields from a struct and passes them to a series of setter functions at
 *   0x10456xxx.
 * summary:
 *   The function extracts values from the struct pointed to by param_3, including specific
 *   mappings for fields at offsets 0xc and 8, and calls a sequence of functions in the
 *   0x10456xxx range. It passes 16-bit and 32-bit values from various struct offsets to
 *   these individual setter functions. The target of these setters is not identified in the
 *   provided context.
 * @end */

void apply_struct_fields_via_setters(uint32_t param_1,uint32_t param_2,uint8_t *param_3)

{
  uint8_t uVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = *(int *)(param_3 + 0xc);
  if (iVar2 == 0) {
    uVar3 = 0;
LAB_10501ffc:
    prime_ccd_ch_reg_40_68a6((int *)(param_2), (short)(uVar3));
  }
  else {
    if (iVar2 == 1) {
      uVar3 = 1;
      goto LAB_10501ffc;
    }
    if (iVar2 == 2) {
      uVar3 = 2;
      goto LAB_10501ffc;
    }
    if (iVar2 == 3) {
      uVar3 = 3;
      goto LAB_10501ffc;
    }
  }
  iVar2 = *(int *)(param_3 + 8);
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else if (iVar2 == 4) {
    uVar3 = 4;
  }
  else if (iVar2 == 8) {
    uVar3 = 8;
  }
  else {
    if (iVar2 != 0xc) {
      uVar1 = *param_3;
      goto LAB_10502038;
    }
    uVar3 = 0xc;
  }
  prime_ccd_ch_reg_40_69e0((int *)(param_2), (ushort)(uVar3));
  uVar1 = *param_3;
LAB_10502038:
  prime_ccd_ch_reg_40_6860((int *)(param_2), (int)(uVar1));
  prime_ccd_ch_reg_40_68dc((int *)(param_2), (int)(param_3[1]));
  prime_ccd_ch_reg_40_691c((int *)(param_2), (int)(param_3[2]));
  prime_ccd_ch_reg_40_695c((int *)(param_2), (int)(param_3[3]));
  prime_ccd_ch_reg_40_699e((int *)(param_2), (int)(param_3[4]));
  prime_ccd_ch_reg_40_6a10((int *)(param_2), (int)(param_3[0x2c]));
  prime_ccd_ch_reg_42_6a52((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x12)));
  prime_ccd_ch_reg_44_6a70((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x10)));
  prime_ccd_ch_reg_48_6a8e((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x20)));
  prime_ccd_ch_reg_4c_6aae((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x16)));
  prime_ccd_ch_reg_4e_6acc((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x14)));
  prime_ccd_ch_reg_50_6aea((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x18)));
  prime_ccd_ch_reg_74_6b08((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x1c)));
  prime_ccd_ch_reg_54_6b24((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x2e)), (ushort)(*(uint16_t *)(param_3 + 0x30)));
  prime_ccd_ch_reg_56_6b64((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x32)), (ushort)(*(uint16_t *)(param_3 + 0x34)));
  prime_ccd_ch_reg_5a_6b96((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x36)), (ushort)(*(uint16_t *)(param_3 + 0x38)));
  prime_ccd_ch_reg_5c_6bd6((int *)(param_2), (uint32_t *)(param_3 + 0x3c), (uint32_t)(*(uint32_t *)(param_3 + 0x44)));
  prime_ccd_ch_reg_68_6c10((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x24)));
  prime_ccd_ch_reg_6c_6c30((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x28)));
  return;
}

/* @k10d apply_pipeline_config_to_channels @ 0x10502154
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes a series of configuration parameters from a struct into image pipeline channel
 *   objects.
 * summary:
 *   The function reads a sequence of integer and byte fields from the struct pointed to by
 *   param_3 and passes them to a series of setter functions (0x104545a8 through 0x10454aa0)
 *   operating on the object in param_2. It validates specific bit patterns for the first
 *   four integer fields before passing them, and finally sets the 14-bit saturation to full
 *   scale (0x3fff) and calls edsp_invoke_vtable_slot_by_flag_104fa86a with a pointer from
 *   param_1 and a byte from param_3.
 * @end */

void apply_pipeline_config_to_channels(int param_1,int *param_2,int *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *param_3;
  if (iVar1 == 0x8000) {
    uVar2 = 0x8000;
LAB_10502194:
    prime_ccd_ch_op_45a8((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (iVar1 == 0x4000) {
      uVar2 = 0x4000;
      goto LAB_10502194;
    }
    if (iVar1 == 0) {
      uVar2 = 0;
      goto LAB_10502194;
    }
    if (iVar1 == 0xc000) {
      uVar2 = 0xc000;
      goto LAB_10502194;
    }
  }
  iVar1 = param_3[1];
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_105021d6:
    prime_ccd_ch_op_4692((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (iVar1 == 0x400) {
      uVar2 = 0x400;
      goto LAB_105021d6;
    }
    if (iVar1 == 0x600) {
      uVar2 = 0x600;
      goto LAB_105021d6;
    }
    if (iVar1 == 0x200) {
      uVar2 = 0x200;
      goto LAB_105021d6;
    }
  }
  iVar1 = param_3[2];
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_10502206:
    prime_ccd_ch_op_4796((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (iVar1 == 0x8000) {
      uVar2 = 0x8000;
      goto LAB_10502206;
    }
    if (iVar1 == 0xc000) {
      uVar2 = 0xc000;
      goto LAB_10502206;
    }
  }
  iVar1 = param_3[3];
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_10502232:
    prime_ccd_ch_op_493e((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (iVar1 == 0x80) {
      uVar2 = 0x80;
      goto LAB_10502232;
    }
    if (iVar1 == 0xc0) {
      uVar2 = 0xc0;
      goto LAB_10502232;
    }
  }
  if (param_3[4] == 0) {
    uVar2 = 0;
  }
  else {
    if (param_3[4] != 1) goto LAB_1050225e;
    uVar2 = 1;
  }
  prime_ccd_ch_reg_c_49be((int *)(param_2), (int)(uVar2));
LAB_1050225e:
  prime_ccd_ch_op_4842((int *)(param_2), (int)(*(uint8_t *)((int)param_3 + 0x19)));
  prime_ccd_ch_op_4880((int *)(param_2), (int)(*(uint8_t *)((int)param_3 + 0x1a)));
  prime_ccd_ch_op_45cc((int *)(param_2), (int)(0));
  prime_ccd_ch_op_460e((int *)(param_2), (int)(0));
  prime_ccd_ch_op_4650((int *)(param_2), (int)(0));
  prime_ccd_ch_op_47c2((int *)(param_2), (int)(*(uint8_t *)((int)param_3 + 0x17)));
  prime_ccd_ch_op_4802((int *)(param_2), (int)(*(uint8_t *)(param_3 + 6)));
  prime_ccd_ch_op_48be((int *)(param_2), (int)(*(uint8_t *)((int)param_3 + 0x1b)));
  prime_ccd_ch_op_4968((int *)(param_2), (int)(*(uint8_t *)((int)param_3 + 0x1d)));
  prime_ccd_ch_reg_c_4a2c(param_2,*(uint8_t *)((int)param_3 + 0x1f));
  prime_ccd_ch_reg_c_49f2(param_2,*(uint8_t *)((int)param_3 + 0x1e));
  prime_ccd_ch_reg_c_4a66(param_2,*(uint8_t *)(param_3 + 8));
  prime_ccd_ch_reg_c_4aa0(param_2,*(uint8_t *)((int)param_3 + 0x21));
  prime_ccd_ch_reg_318a_5034(param_2,0x3fff);
  edsp_invoke_vtable_slot_by_flag_104fa86a(*(uint32_t *)(param_1 + 0x10),*(uint8_t *)((int)param_3 + 0x19));
  return;
}

/* @k10d dispatch_seven_param_updates @ 0x10502330
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Invokes seven distinct handler functions with a shared object pointer and varying
 *   fields from a parameter struct.
 * summary:
 *   The function extracts a pointer from offset 0x18 of param_1 and uses it as the first
 *   argument for seven sequential calls to functions at fixed addresses (0x10454290 through
 *   0x104543e6). It passes different fields from param_2 (bytes, shorts, and a 3-short
 *   tuple) to these callees, suggesting a batch update or configuration sequence for a
 *   subsystem object. No specific camera subsystem is identifiable from the mechanical
 *   pattern alone.
 * @end */

void dispatch_seven_param_updates(int param_1,uint8_t *param_2)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  uint32_t uVar4;
  
  prime_ccd_dma_reg_c100((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(*param_2));
  prime_ccd_dma_reg_c102_430c((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[2]));
  prime_ccd_dma_reg_c102_434a((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[3]));
  prime_ccd_dma_reg_c104((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 4)));
  prime_ccd_dma_reg_c106((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (ushort)(*(uint16_t *)(param_2 + 6)));
  prime_ccd_dma_reg_c102((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(param_2[8]));
  uVar4 = *(uint32_t *)(param_1 + 0x18);
  uVar1 = *(uint16_t *)(param_2 + 10);
  uVar2 = *(uint16_t *)(param_2 + 0xc);
  uVar3 = *(uint16_t *)(param_2 + 0xe);
  prime_ccd_dma_reg_c108((uint32_t)(uVar4), (ushort)(uVar1), (ushort)(uVar2), (ushort)(uVar3), (ushort)(*(uint16_t *)(param_2 + 0x10)));
  return;
}

/* @k10d write_fourteen_mmio_values @ 0x105023c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes 14 consecutive 16-bit values from a parameter array to a fixed block of MMIO
 *   addresses.
 * summary:
 *   The function iterates through 14 specific addresses in the 0x10454b00-0x10454c70 range,
 *   writing 16-bit values derived from param_3 to each. The first 8 values are written
 *   directly, while the last 6 are right-shifted by 5 bits and masked to 16 bits. No
 *   callees are identified, and the specific hardware block or camera subsystem is not
 *   determinable from the provided pseudocode.
 * @end */

void write_fourteen_mmio_values(uint32_t param_1,uint32_t param_2,uint16_t *param_3)

{
  prime_ccd_ch_reg_d2_4b0a((int *)(param_2), (ushort)(*param_3));
  prime_ccd_ch_reg_104_4b20((int *)(param_2), (ushort)(param_3[1]));
  prime_ccd_ch_reg_106_4b38((int *)(param_2), (ushort)(param_3[2]));
  prime_ccd_ch_reg_108_4b50((int *)(param_2), (ushort)(param_3[3]));
  prime_ccd_ch_op_4bae((int *)(param_2), (ushort)(param_3[4]));
  prime_ccd_ch_reg_ca_4bc4((int *)(param_2), (ushort)(param_3[5]));
  prime_ccd_ch_reg_cc_4bda((int *)(param_2), (ushort)(param_3[6]));
  prime_ccd_ch_reg_ce_4bf0((int *)(param_2), (ushort)(param_3[7]));
  prime_ccd_ch_reg_d4_4c46((int *)(param_2), (ushort)(*(uint *)(param_3 + 8) >> 5 & 0xffff));
  prime_ccd_ch_reg_d6_4c54((int *)(param_2), (ushort)(*(uint *)(param_3 + 10) >> 5 & 0xffff));
  prime_ccd_ch_reg_d8_4c62((int *)(param_2), (ushort)(*(uint *)(param_3 + 0xc) >> 5 & 0xffff));
  prime_ccd_ch_reg_da_4c70((int *)(param_2), (ushort)(*(uint *)(param_3 + 0xe) >> 5 & 0xffff));
  return;
}

/* @k10d write_parameter_block_to_mmio @ 0x10502484
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes a 16-word parameter block to a device via a series of MMIO register writes.
 * summary:
 *   The function takes a base address (param_2 + 4) and a pointer to a 16-word array
 *   (param_3). It iterates through the array, calling a sequence of 16 distinct functions
 *   (0x104550ca through 0x104554f0) to write each word to a specific register offset. One
 *   call (0x10455192) takes three words from the array as arguments. The specific device
 *   and register map are not identified in the provided context.
 * @end */

void write_parameter_block_to_mmio(uint32_t param_1,int param_2,uint16_t *param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  
  param_2 = param_2 + 4;
  prime_ccd_ch_reg_12_50ca((int *)(param_2), (ushort)(*param_3));
  prime_ccd_ch_reg_10_50e8((int *)(param_2), (ushort)(param_3[1]));
  prime_ccd_ch_reg_16_5106((int *)(param_2), (ushort)(param_3[2]));
  prime_ccd_ch_reg_14_5120((int *)(param_2), (ushort)(param_3[3]));
  prime_ccd_ch_reg_18_513a((int *)(param_2), (ushort)(param_3[4]));
  prime_ccd_ch_reg_18_5164((int *)(param_2), (short)(param_3[5]));
  prime_ccd_ch_reg_1e0_5200((int *)(param_2), (ushort)(param_3[6]));
  prime_ccd_ch_reg_1e0_522e((int *)(param_2), (short)(param_3[7]));
  prime_ccd_ch_reg_1e2_5260((int *)(param_2), (ushort)(param_3[8]));
  prime_ccd_ch_reg_1e2_528e((int *)(param_2), (short)(param_3[9]));
  uVar1 = param_3[10];
  uVar2 = param_3[0xb];
  uVar3 = param_3[0xc];
  prime_ccd_ch_reg_1a_5192((int *)(param_2), (uint)(uVar1), (uint)(uVar2), (uint)(uVar3), (ushort)(param_3[0xd]));   /* stack arg: stock stores it at @(r15+2, halfword at +0x1a) */
  prime_ccd_ch_reg_38_54c6((int *)(param_2), (ushort)(param_3[0xe]));
  prime_ccd_ch_reg_3a_54d4((int *)(param_2), (ushort)(param_3[0xf]));
  prime_ccd_ch_reg_3c_54e2((int *)(param_2), (ushort)(param_3[0x10]));
  prime_ccd_ch_reg_3e_54f0((int *)(param_2), (ushort)(param_3[0x11]));
  return;
}

/* @k10d populate_struct_from_array @ 0x10502578
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Copies 14 fields from a source array into a destination struct via individual setter
 *   calls.
 * summary:
 *   The function takes a destination pointer (param_2) and a source array of 16-bit values
 *   (param_3). It calls 12 distinct helper functions
 *   (write_masked_word_to_object_offset_104555da through
 *   write_masked_word_to_object_offset_10455726) to write specific fields into the struct
 *   at param_2+2. Two of the source fields (indices 4 and 10) are passed through switch
 *   statements that validate the value is within a specific range (0-10 and 0-8
 *   respectively) before being passed to the corresponding setter; if out of range, the
 *   setter is skipped. The remaining fields are copied directly.
 * @end */

void populate_struct_from_array(uint32_t param_1,int *param_2,uint16_t *param_3)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = param_2 + 2;
  prime_ccd_ch_reg_3000_55da(piVar1,*param_3);
  prime_ccd_ch_reg_3002_561e(piVar1,param_3[1]);
  prime_ccd_ch_reg_3004_5662(piVar1,param_3[2]);
  prime_ccd_ch_reg_3006_56a6(piVar1,param_3[3]);
  switch(*(uint32_t *)(param_3 + 4)) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    uVar2 = 2;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
    break;
  case 6:
    uVar2 = 6;
    break;
  case 7:
    uVar2 = 7;
    break;
  case 8:
    uVar2 = 8;
    break;
  case 9:
    uVar2 = 9;
    break;
  case 10:
    uVar2 = 10;
    break;
  default:
    goto switchD_105025ca_default;
  }
  prime_ccd_ch_reg_3010_56e6(piVar1,uVar2);
switchD_105025ca_default:
  prime_ccd_ch_reg_3008_55ea(piVar1,param_3[6]);
  prime_ccd_ch_reg_300a_562e(piVar1,param_3[7]);
  prime_ccd_ch_reg_300c_5672(piVar1,param_3[8]);
  prime_ccd_ch_reg_300e_56b6(piVar1,param_3[9]);
  switch(*(uint32_t *)(param_3 + 10)) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    uVar2 = 2;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
    break;
  case 6:
    uVar2 = 6;
    break;
  case 7:
    uVar2 = 7;
    break;
  case 8:
    uVar2 = 8;
    break;
  default:
    goto switchD_1050264a_default;
  }
  prime_ccd_ch_reg_3012_56fe(piVar1,uVar2);
switchD_1050264a_default:
  prime_ccd_ch_reg_3014_5716(piVar1,param_3[0xc]);
  prime_ccd_ch_reg_3016_5726(piVar1,param_3[0xd]);
  return;
}

/* @k10d read_structured_fields_via_getters @ 0x1050269a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Calls a series of getter functions to populate an output buffer with 8 32-bit and 4
 *   16-bit values.
 * summary:
 *   The function takes a base pointer (param_1, unused in body) and an offset (param_2). It
 *   adds 8 to the offset and passes the result to 12 distinct code pointers located in the
 *   0x1045575a-0x104557c8 range. The return values are stored sequentially into the memory
 *   pointed to by param_3. The first 8 calls return 32-bit values, and the last 4 return
 *   16-bit values. The specific data retrieved depends on the unknown functions at those
 *   addresses.
 * @end */

void read_structured_fields_via_getters(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  uint16_t uVar2;
  
  param_2 = param_2 + 8;
  uVar1 = prime_ccd_ch_reg_3018_575a((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_301c_5764((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_3020_576e((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_3024_5778((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_3028_5782((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_302c_578c((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_3030_5796((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_3034_57a0((int *)(param_2));
  param_3[7] = uVar1;
  uVar2 = prime_ccd_ch_reg_3038_57aa((int *)(param_2));
  *(uint16_t *)(param_3 + 8) = uVar2;
  uVar2 = prime_ccd_ch_reg_303a_57b4((int *)(param_2));
  *(uint16_t *)(param_3 + 8) = uVar2;
  uVar2 = prime_ccd_ch_reg_303c_57be((int *)(param_2));
  *(uint16_t *)(param_3 + 8) = uVar2;
  uVar2 = prime_ccd_ch_reg_303e_57c8((int *)(param_2));
  *(uint16_t *)(param_3 + 8) = uVar2;
  return;
}

/* @k10d write_validated_params_to_rom_block @ 0x10502750
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes validated fields from a parameter structure to a sequence of addresses in the
 *   ROM region.
 * summary:
 *   The function takes a parameter structure (param_3) and writes its fields to a sequence
 *   of addresses starting at 0x104560d0. It validates specific fields against known sets of
 *   values (e.g., 0x000-0xd00, 0-3, 0x0000-0x3000) before writing them. The base address
 *   0x104560d0 is within the ROM region (0x10000000..0x105fffff), which is unusual for a
 *   control register block, and no camera-specific subsystem is identifiable from the code
 *   or callees.
 * @end */

void write_validated_params_to_rom_block(uint32_t param_1,int param_2,uint16_t *param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  param_2 = param_2 + 0x10;
  prime_ccd_ch_reg_28_60d0((int *)(param_2), (ushort)(param_3[1]));
  prime_ccd_ch_reg_2a_60ee((int *)(param_2), (ushort)(*param_3));
  prime_ccd_ch_reg_2c_610c((int *)(param_2), (ushort)(param_3[3]));
  prime_ccd_ch_reg_36_612a((int *)(param_2), (ushort)(param_3[2]));
  iVar1 = *(int *)(param_3 + 4);
  if (iVar1 == 0x600) {
    uVar2 = 0x600;
LAB_1050286c:
    prime_ccd_ch_reg_2e_6148((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (0x600 < iVar1) {
      if (iVar1 == 0xa00) {
        uVar2 = 0xa00;
      }
      else if (iVar1 < 0xa01) {
        if (iVar1 == 0x700) {
          uVar2 = 0x700;
        }
        else if (iVar1 == 0x800) {
          uVar2 = 0x800;
        }
        else {
          if (iVar1 != 0x900) goto LAB_10502878;
          uVar2 = 0x900;
        }
      }
      else if (iVar1 == 0xb00) {
        uVar2 = 0xb00;
      }
      else if (iVar1 == 0xc00) {
        uVar2 = 0xc00;
      }
      else {
        if (iVar1 != 0xd00) goto LAB_10502878;
        uVar2 = 0xd00;
      }
      goto LAB_1050286c;
    }
    if (iVar1 == 0x200) {
      uVar2 = 0x200;
      goto LAB_1050286c;
    }
    if (0x200 < iVar1) {
      if (iVar1 == 0x300) {
        uVar2 = 0x300;
      }
      else if (iVar1 == 0x400) {
        uVar2 = 0x400;
      }
      else {
        if (iVar1 != 0x500) goto LAB_10502878;
        uVar2 = 0x500;
      }
      goto LAB_1050286c;
    }
    if (iVar1 == 0) {
      uVar2 = 0;
      goto LAB_1050286c;
    }
    if (iVar1 == 0x100) {
      uVar2 = 0x100;
      goto LAB_1050286c;
    }
  }
LAB_10502878:
  prime_ccd_ch_reg_2e_616c((int *)(param_2), (int)(*(uint8_t *)(param_3 + 0xc)));
  iVar1 = *(int *)(param_3 + 0xe);
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_105028aa:
    prime_ccd_ch_reg_58_61a8((int *)(param_2), (short)(uVar2));
  }
  else {
    if (iVar1 == 1) {
      uVar2 = 1;
      goto LAB_105028aa;
    }
    if (iVar1 == 2) {
      uVar2 = 2;
      goto LAB_105028aa;
    }
    if (iVar1 == 3) {
      uVar2 = 3;
      goto LAB_105028aa;
    }
  }
  iVar1 = *(int *)(param_3 + 0x10);
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_105028da:
    prime_ccd_ch_reg_58_61bc((int *)(param_2), (short)(uVar2));
  }
  else {
    if (iVar1 == 1) {
      uVar2 = 1;
      goto LAB_105028da;
    }
    if (iVar1 == 2) {
      uVar2 = 2;
      goto LAB_105028da;
    }
    if (iVar1 == 3) {
      uVar2 = 3;
      goto LAB_105028da;
    }
  }
  iVar1 = *(int *)(param_3 + 0x12);
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_1050290a:
    prime_ccd_ch_reg_58_61d0((int *)(param_2), (short)(uVar2));
  }
  else {
    if (iVar1 == 1) {
      uVar2 = 1;
      goto LAB_1050290a;
    }
    if (iVar1 == 2) {
      uVar2 = 2;
      goto LAB_1050290a;
    }
    if (iVar1 == 3) {
      uVar2 = 3;
      goto LAB_1050290a;
    }
  }
  iVar1 = *(int *)(param_3 + 0x14);
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_1050293a:
    prime_ccd_ch_reg_58_61e4((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (iVar1 == 1) {
      uVar2 = 1;
      goto LAB_1050293a;
    }
    if (iVar1 == 2) {
      uVar2 = 2;
      goto LAB_1050293a;
    }
    if (iVar1 == 3) {
      uVar2 = 3;
      goto LAB_1050293a;
    }
  }
  iVar1 = *(int *)(param_3 + 8);
  if (iVar1 == 0) {
    uVar2 = 0;
LAB_1050297c:
    prime_ccd_ch_reg_10a_6226((int *)(param_2), (ushort)(uVar2));
  }
  else {
    if (iVar1 == 0x1000) {
      uVar2 = 0x1000;
      goto LAB_1050297c;
    }
    if (iVar1 == 0x2000) {
      uVar2 = 0x2000;
      goto LAB_1050297c;
    }
    if (iVar1 == 0x3000) {
      uVar2 = 0x3000;
      goto LAB_1050297c;
    }
  }
  iVar1 = *(int *)(param_3 + 6);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else if (iVar1 == 0x1000) {
    uVar2 = 0x1000;
  }
  else if (iVar1 == 0x2000) {
    uVar2 = 0x2000;
  }
  else {
    if (iVar1 != 0x3000) goto LAB_105029ca;
    uVar2 = 0x3000;
  }
  prime_ccd_ch_reg_10c_624c((int *)(param_2), (ushort)(uVar2));
LAB_105029ca:
  prime_ccd_ch_reg_10a_6272((int *)(param_2), (ushort)(param_3[0xb]));
  prime_ccd_ch_reg_10c_6298((int *)(param_2), (ushort)(param_3[10]));
  return;
}

/* @k10d call_subroutine_with_offset_arg_105029ea @ 0x105029ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void call_subroutine_with_offset_arg_105029ea(uint32_t param_1,int param_2)

{
  prime_ccd_ch_reg_2000_62be((int *)(param_2 + 0x10));
  return;
}

/* @k10d write_ten_mmio_registers @ 0x105029fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes ten consecutive values from a memory buffer to a fixed set of MMIO addresses.
 * summary:
 *   The function reads ten values (mix of bytes, halfwords, and words) from the buffer
 *   pointed to by param_3 and writes them to ten hardcoded addresses in the 0x10456xxx
 *   range. It passes param_2 as the first argument to each write operation. The specific
 *   hardware block or subsystem controlled by these addresses is not identifiable from the
 *   pseudocode alone.
 * @end */

void write_ten_mmio_registers(uint32_t param_1,uint32_t param_2,uint8_t *param_3)

{
  prime_ccd_ch_reg_20_6d4c((int *)(param_2), (int)(*param_3));
  prime_ccd_ch_reg_20_6d8c((int *)(param_2), (int)(param_3[1]));
  prime_ccd_ch_reg_20_6dc6((int *)(param_2), (int)(param_3[2]));
  prime_ccd_ch_reg_22_6e00((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 4)));
  prime_ccd_ch_reg_24_6e1e((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x12)));
  prime_ccd_ch_reg_26_6e3c((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x10)));
  prime_ccd_ch_reg_28_6e5a((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x16)));
  prime_ccd_ch_reg_2a_6e78((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x14)));
  prime_ccd_ch_reg_2c_6e96((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0xc)));
  prime_ccd_ch_reg_30_6eb6((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 8)));
  return;
}

/* @k10d call_single_argument_helper_10502a94 @ 0x10502a94
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Invokes an external function at 0x10456ed6 with the second parameter as its sole
 *   argument.
 * summary:
 *   This function acts as a thin wrapper or trampoline. It takes two parameters but only
 *   forwards the second one (param_2) to the function located at 0x10456ed6. The first
 *   parameter (param_1) is ignored. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */

void call_single_argument_helper_10502a94(uint32_t param_1,uint32_t param_2)

{
  prime_ccd_ch_reg_34_6ed6((int *)(param_2));
  return;
}

/* @k10d call_single_argument_helper_10502aa4 @ 0x10502aa4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Invokes a single function pointer at 0x10456ee6 with param_2 as its argument.
 * summary:
 *   This function acts as a thin wrapper or thunk. It takes two parameters but only
 *   forwards the second one (param_2) to a function located at 0x10456ee6. The first
 *   parameter (param_1) is unused. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */

void call_single_argument_helper_10502aa4(uint32_t param_1,uint32_t param_2)

{
  prime_ccd_ch_reg_38_6ee6((int *)(param_2));
  return;
}

/* @k10d write_struct_fields_to_target_10502ab4 @ 0x10502ab4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void write_struct_fields_to_target_10502ab4(uint32_t param_1,int param_2,ushort *param_3)

{
  int iVar1;
  
  iVar1 = param_2 + 0xc;
  prime_ccd_ch_reg_e_4ada((int *)param_2, (ushort)(0x3d3d), (ushort)(*param_3 | param_3[1] | param_3[2] | param_3[3] | param_3[4] | param_3[5]));
  prime_ccd_ch_reg_60_582e((int *)(iVar1), (ushort)(param_3[0x11]));
  prime_ccd_ch_reg_6a_598c((int *)(iVar1), (ushort)(param_3[6]));
  prime_ccd_ch_reg_62_583c((int *)(iVar1), (ushort)(param_3[0x12]));
  prime_ccd_ch_reg_6c_599a((int *)(iVar1), (ushort)(param_3[7]));
  prime_ccd_ch_op_584a((int *)(iVar1), (ushort)(param_3[0x13]));
  prime_ccd_ch_reg_6e_59a8((int *)(iVar1), (ushort)(param_3[8]));
  prime_ccd_ch_reg_66_5858((int *)(iVar1), (ushort)(param_3[0x14]));
  prime_ccd_ch_reg_70_59b6((int *)(iVar1), (ushort)(param_3[9]));
  prime_ccd_ch_reg_68_5866((int *)(iVar1), (ushort)(param_3[0x15]));
  prime_ccd_ch_reg_72_59c4((int *)(iVar1), (ushort)(param_3[10]));
  prime_ccd_ch_reg_120_5874((int *)(iVar1), (ushort)(param_3[0x16]));
  prime_ccd_ch_reg_12a_59d2((int *)(iVar1), (ushort)(param_3[0xb]));
  prime_ccd_ch_reg_122_5884((int *)(iVar1), (ushort)(param_3[0x17]));
  prime_ccd_ch_op_59e2((int *)(iVar1), (ushort)(param_3[0xc]));
  prime_ccd_ch_reg_124_5894((int *)(iVar1), (ushort)(param_3[0x18]));
  prime_ccd_ch_reg_12e_59f2((int *)(iVar1), (ushort)(param_3[0xd]));
  prime_ccd_ch_reg_126_58a4((int *)(iVar1), (ushort)(param_3[0x19]));
  prime_ccd_ch_reg_130_5a02((int *)(iVar1), (ushort)(param_3[0xe]));
  prime_ccd_ch_reg_128_58b4((int *)(iVar1), (ushort)(param_3[0x1a]));
  prime_ccd_ch_reg_132_5a12((int *)(iVar1), (ushort)(param_3[0xf]));
  prime_ccd_ch_reg_5a_58c4((int *)(iVar1), (ushort)(param_3[0x1b]));
  prime_ccd_ch_reg_5c_5a22((int *)(iVar1), (ushort)(param_3[0x10]));
  prime_ccd_ch_reg_74_5aea((int *)(iVar1), (ushort)(param_3[0x1d]));
  prime_ccd_ch_reg_86_5b04((int *)(iVar1), (ushort)(param_3[0x1c]));
  prime_ccd_ch_reg_134_5b1e((int *)(iVar1), (ushort)(param_3[0x1f]));
  prime_ccd_ch_reg_146_5b3c((int *)(iVar1), (ushort)(param_3[0x1e]));
  prime_ccd_ch_reg_5e_5b5a((int *)(iVar1), (short)(param_3[0x21]));
  prime_ccd_ch_reg_5e_5b80((int *)(iVar1), (ushort)(param_3[0x20]));
  prime_ccd_ch_reg_76_5ba6((int *)(iVar1), (ushort)(param_3[0x22]));
  prime_ccd_ch_reg_78_5bde((int *)(iVar1), (ushort)(param_3[0x24]));
  prime_ccd_ch_reg_136_5bc0((int *)(iVar1), (ushort)(param_3[0x23]));
  prime_ccd_ch_reg_138_5bf4((int *)(iVar1), (ushort)(param_3[0x25]));
  prime_ccd_ch_reg_82_5cde((int *)(iVar1), (ushort)(param_3[0x26]));
  prime_ccd_ch_reg_84_5d0e((int *)(iVar1), (short)(param_3[0x28]));
  prime_ccd_ch_reg_84_5d2a((int *)(iVar1), (ushort)(param_3[0x28]));
  prime_ccd_ch_reg_142_5cf4((int *)(iVar1), (ushort)(param_3[0x27]));
  prime_ccd_ch_reg_144_5d4a((int *)(iVar1), (short)(param_3[0x29]));
  prime_ccd_ch_reg_144_5d6a((int *)(iVar1), (ushort)(param_3[0x29]));
  prime_ccd_ch_reg_19a_5e92((int *)(iVar1), (ushort)(param_3[0x2a]));
  prime_ccd_ch_reg_19c_5ec6((int *)(iVar1), (ushort)(param_3[0x2c]));
  prime_ccd_ch_reg_1a8_5eac((int *)(iVar1), (ushort)(param_3[0x2b]));
  prime_ccd_ch_reg_1aa_5ee0((int *)(iVar1), (ushort)(param_3[0x2d]));
  prime_ccd_ch_reg_7a_5c0e((int *)(iVar1), (ushort)(param_3[0x2e]));
  prime_ccd_ch_reg_7c_5c46((int *)(iVar1), (ushort)(param_3[0x2f]));
  prime_ccd_ch_reg_7e_5c76((int *)(iVar1), (ushort)(param_3[0x30]));
  prime_ccd_ch_reg_80_5cae((int *)(iVar1), (ushort)(param_3[0x31]));
  prime_ccd_ch_reg_13a_5c28((int *)(iVar1), (ushort)(param_3[0x32]));
  prime_ccd_ch_reg_13c_5c5c((int *)(iVar1), (ushort)(param_3[0x33]));
  prime_ccd_ch_reg_13e_5c90((int *)(iVar1), (ushort)(param_3[0x34]));
  prime_ccd_ch_reg_140_5cc4((int *)(iVar1), (ushort)(param_3[0x35]));
  prime_ccd_ch_op_5d8e((int *)(iVar1), (ushort)(param_3[0x36]));
  prime_ccd_ch_reg_192_5d9a((int *)(iVar1), (ushort)(param_3[0x37]));
  prime_ccd_ch_reg_194_5da6((int *)(iVar1), (ushort)(param_3[0x38]));
  prime_ccd_ch_reg_196_5db2((int *)(iVar1), (ushort)(param_3[0x39]));
  prime_ccd_ch_reg_198_5dbe((int *)(iVar1), (ushort)(param_3[0x3a]));
  prime_ccd_ch_reg_19e_5dca((int *)(iVar1), (ushort)(param_3[0x3b]));
  prime_ccd_ch_reg_1a0_5dd6((int *)(iVar1), (ushort)(param_3[0x3c]));
  prime_ccd_ch_reg_1a2_5de2((int *)(iVar1), (ushort)(param_3[0x3d]));
  prime_ccd_ch_reg_1a4_5dee((int *)(iVar1), (ushort)(param_3[0x3e]));
  prime_ccd_ch_reg_1a6_5dfa((int *)(iVar1), (ushort)(param_3[0x3f]));
  return;
}

/* @k10d read_ten_words_via_indirect_calls_10502e3c @ 0x10502e3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void read_ten_words_via_indirect_calls_10502e3c(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_88_5efa((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_8c_5f02((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_90_5f0a((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_94_5f12((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_98_5f1a((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_148_5f22((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_14c_5f2c((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_150_5f36((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_154_5f40((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_158_5f4a((int *)(param_2));
  param_3[9] = uVar1;
  return;
}

/* @k10d copy_ten_values_via_function_pointers_10502ed6 @ 0x10502ed6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void copy_ten_values_via_function_pointers_10502ed6(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_9c_5f54((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_a0_5f5c((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_a4_5f64((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_a8_5f6c((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_ac_5f74((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_15c_5f7c((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_160_5f86((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_164_5f90((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_168_5f9a((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_16c_5fa4((int *)(param_2));
  param_3[9] = uVar1;
  return;
}

/* @k10d copy_ten_values_via_function_pointers_10502f70 @ 0x10502f70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void copy_ten_values_via_function_pointers_10502f70(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_1b0_5fae((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_1b4_5fb8((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_1b8_5fc2((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_1bc_5fcc((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_1c0_5fd6((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_1c4_5fe0((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_1c8_5fea((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_1cc_5ff4((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_1d0_5ffe((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_1d4_6008((int *)(param_2));
  param_3[9] = uVar1;
  return;
}

/* @k10d read_ten_words_via_indirect_calls_1050300a @ 0x1050300a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void read_ten_words_via_indirect_calls_1050300a(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  param_2 = param_2 + 0xc;
  uVar1 = prime_ccd_ch_reg_b4_601a((int *)(param_2));
  *param_3 = uVar1;
  uVar1 = prime_ccd_ch_reg_b8_6022((int *)(param_2));
  param_3[1] = uVar1;
  uVar1 = prime_ccd_ch_reg_bc_602a((int *)(param_2));
  param_3[2] = uVar1;
  uVar1 = prime_ccd_ch_reg_c0_6032((int *)(param_2));
  param_3[3] = uVar1;
  uVar1 = prime_ccd_ch_reg_c4_603a((int *)(param_2));
  param_3[4] = uVar1;
  uVar1 = prime_ccd_ch_reg_174_6042((int *)(param_2));
  param_3[5] = uVar1;
  uVar1 = prime_ccd_ch_reg_178_604c((int *)(param_2));
  param_3[6] = uVar1;
  uVar1 = prime_ccd_ch_reg_17c_6056((int *)(param_2));
  param_3[7] = uVar1;
  uVar1 = prime_ccd_ch_reg_180_6060((int *)(param_2));
  param_3[8] = uVar1;
  uVar1 = prime_ccd_ch_reg_184_606a((int *)(param_2));
  param_3[9] = uVar1;
  return;
}

/* @k10d read_word_at_offset @ 0x105030a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void read_word_at_offset(uint32_t param_1,int param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  
  uVar1 = prime_ccd_ch_reg_b0_6012((int *)(param_2 + 0xc));
  *param_3 = uVar1;
  return;
}

/* @k10d reset_object_subsystem_handles @ 0x105030be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Resets multiple handle fields within a struct by calling initialization and
 *   configuration routines on each.
 * summary:
 *   The function takes a struct pointer and a flags word. It iterates through fields at
 *   offsets 0x18 through 0x40, calling specific reset (0x10454290/0x1045460e),
 *   configuration (0x10454650/0x104546c0), and state-setting
 *   (0x104567be/0x10456d0a/0x10456cc8) functions on each handle. The flags (bits 0, 2, 5,
 *   3) determine the arguments passed to these configuration calls, effectively
 *   reinitializing the subsystem components stored in the struct.
 * @end */

void reset_object_subsystem_handles(int param_1,uint param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  
  bVar6 = (param_2 & 1) != 0;
  bVar7 = (param_2 & 0x20) != 0;
  bVar8 = (param_2 & 4) != 0;
  prime_ccd_dma_reg_c100((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  uVar1 = *(uint32_t *)(param_1 + 0x1c);
  prime_ccd_ch_op_46c0((int *)(uVar1), (int)(0), (int)(0), (int)(0), (char)(0));   /* stack args: stock stores them at @(r15+3) */
  uVar1 = *(uint32_t *)(param_1 + 0x20);
  prime_ccd_ch_op_46c0((int *)(uVar1), (int)(bVar6), (int)(bVar7), (int)(0), (char)(0));   /* stack args: stock stores them at @(r15+3) */
  uVar1 = *(uint32_t *)(param_1 + 0x24);
  prime_ccd_ch_op_46c0((int *)(uVar1), (int)(bVar6), (int)(bVar7), (int)(0), (char)(0));   /* stack args: stock stores them at @(r15+3) */
  if (!bVar8) {
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x28)), (int)(bVar6), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x2c)), (int)(bVar6), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x30)), (int)(bVar6), (int)(0));
  }
  else {
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x28)), (int)(0), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x2c)), (int)(0), (int)(0));
    prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x30)), (int)(0), (int)(0));
  }
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x34)), (int)(!bVar8 && bVar6), (int)(0));
  if (bVar8) {
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0x0));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
    iVar2 = prime_ccd_ch_reg_20_6d36((int *)(*(uint32_t *)(param_1 + 0x38)));
    iVar3 = prime_ccd_ch_reg_20_6d36((int *)(*(uint32_t *)(param_1 + 0x3c)));
    iVar4 = prime_ccd_ch_reg_20_6d36((int *)(*(uint32_t *)(param_1 + 0x40)));
    bVar6 = iVar4 == 0 && (iVar3 == 0 && (iVar2 == 0 && bVar8));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(bVar6));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(bVar6));
  }
  else {
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
    prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
    bVar6 = false;
    if ((param_2 & 8) != 0) {
      iVar2 = prime_ccd_ch_reg_20_6cf4((int *)(*(uint32_t *)(param_1 + 0x38)));
      iVar3 = prime_ccd_ch_reg_20_6cf4((int *)(*(uint32_t *)(param_1 + 0x3c)));
      iVar4 = prime_ccd_ch_reg_20_6cf4((int *)(*(uint32_t *)(param_1 + 0x40)));
      bVar6 = iVar4 == 0 && (iVar3 == 0 && iVar2 == 0);
    }
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(bVar6));
    prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(bVar6));
  }
  return;
}

/* @k10d release_three_resource_groups @ 0x10503330
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void release_three_resource_groups(int param_1)

{
  prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
  prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
  prime_ccd_ch_reg_20_6cc8((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
  prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x38)), (int)(0));
  prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x3c)), (int)(0));
  prime_ccd_ch_reg_20_6d0a((int *)(*(uint32_t *)(param_1 + 0x40)), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x28)), (int)(0), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x2c)), (int)(0), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x30)), (int)(0), (int)(0));
  prime_ccd_ch_reg_40_67be((int *)(*(uint32_t *)(param_1 + 0x34)), (int)(0), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_460e((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x1c)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x20)), (int)(0));
  prime_ccd_ch_op_4650((int *)(*(uint32_t *)(param_1 + 0x24)), (int)(0));
  prime_ccd_ch_op_4728((int *)(*(uint32_t *)(param_1 + 0x1c)));
  prime_ccd_ch_op_4728((int *)(*(uint32_t *)(param_1 + 0x20)));
  prime_ccd_ch_op_4728((int *)(*(uint32_t *)(param_1 + 0x24)));
  prime_ccd_dma_reg_c100((uint32_t)(*(uint32_t *)(param_1 + 0x18)), (int)(0));
  return;
}

/* @k10d cls_105d4e10_new @ 0x10503458
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105d4e10; returns param_1)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4e10 (vtable 0x105d4e10, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105d4e10; returns param_1
 * @end */

uint32_t * cls_105d4e10_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d4e10/*ROM*/;
    param_1[1] = 0x105d4e48/*ROM*/;
    param_1[6] = 0x105d4e60/*ROM*/;
    param_1[9] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 10))));
  }
  return param_1;
}

/* @k10d cls_105d4e10_delete @ 0x105034ca
 * name: verified (structural evidence: stores vtable 0x105d4e10 to *this; heap_free(this) under (param_2 & 1))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4e10 (vtable 0x105d4e10): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4e10 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d4e10_delete(cls_105d4e10 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4e10 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4e10/*ROM*/);
    param_1->field_0x4 = 0x105d4e48/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d4e60/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x28), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_helpers_1050353e @ 0x1050353e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on its fields at offsets 0x28 and
 *   8.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls wait_flg_obj on the field
 *   at offset 0x28 with a zero argument. It then calls rtos_task_alloc_and_create on the
 *   field at offset 8 with arguments 0xf, 0x1000, and 4. It returns 1. The specific roles
 *   of the callees are unknown, so the function is named for its mechanical behavior of
 *   initializing two object fields.
 * @end */

uint32_t init_object_with_two_helpers_1050353e(cls_105d4e10 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x28), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xf,0x1000,4);
  return 1;
}

/* @k10d return_true_stub_1050356e @ 0x1050356e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105d4e10, which derives from cls_1059e4e0. No callees are present, and no
 *   memory accesses or state modifications occur.
 * @end */

uint32_t return_true_stub_1050356e(void)

{
  return 1;
}

/* @k10d empty_stub_10503572 @ 0x10503572
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 266_ae_ev_offset_control (address-natural: after return_true_stub_1050356e 0x1050356e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10503572(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_if_param_is_0x20001 @ 0x10503574
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

uint32_t set_flag_if_param_is_0x20001(cls_105d4e10 *param_1,int param_2)

{
  if (param_2 == 0x20001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x28), 0x1);
  }
  return 0;
}

/* @k10d dispatch_event_by_type_10503594 @ 0x10503594
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Dispatches an event object based on its type field, calling virtual handlers and
 *   updating state fields.
 * summary:
 *   Checks the type field at param_2[2] (1, 2, or 3) to determine the action. For types 1
 *   and 2, it initializes a local structure, calls helper functions to update state, and
 *   writes results back to the event object. For all types, it invokes a virtual method
 *   (slot 2) on the event object with the type as an argument. The function uses a mutex-
 *   like pattern (eventflag_clr_flg/eventflag_wai_flg) around state updates.
 * @end */

/* WARNING: Instruction at (ram,0x105035b0) overlaps instruction at (ram,0x105035ae)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_by_type_10503594(cls_105d4e10 *param_1,int *param_2)

{
  struct {
    uint16_t uStack_b4;
    uint16_t uStack_b2;
    uint16_t uStack_b0;
    uint16_t uStack_ae;
    uint16_t uStack_ac;
    uint16_t uStack_aa;
    uint16_t uStack_a8;
    uint16_t uStack_a6;
    uint16_t uStack_a4;
    uint16_t uStack_a2;
    uint16_t uStack_a0;
    uint16_t uStack_9e;
    uint16_t uStack_9c;
    uint16_t uStack_9a;
    uint16_t uStack_98;
    uint16_t uStack_96;
    uint16_t uStack_94;
    uint16_t uStack_92;
    uint16_t uStack_90;
    uint8_t uStack_8e;
    uint8_t uStack_8d;
    uint8_t uStack_8c;
    uint8_t uStack_8b;
    uint8_t uStack_8a;
    uint8_t uStack_89;
    uint8_t uStack_88;
    uint8_t uStack_87;
    uint8_t uStack_86;
    uint8_t uStack_85;
    uint8_t uStack_84;
    uint8_t uStack_83;
    uint8_t uStack_82;
    uint16_t uStack_80;
    uint16_t uStack_7e;
    uint32_t uStack_7c;
    uint32_t uStack_78;
    uint32_t uStack_74;
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint8_t uStack_64;
    uint8_t _pad_63[3];
    uint16_t uStack_60;
    uint16_t uStack_5e;
    uint16_t uStack_5c;
    uint16_t uStack_5a;
    uint16_t uStack_58;
    uint16_t uStack_56;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint8_t uStack_3a;
    uint8_t uStack_39;
    uint8_t uStack_38;
    uint8_t uStack_37;
    uint8_t uStack_36;
    uint8_t uStack_35;
    uint8_t uStack_34;
    uint8_t uStack_33;
    uint8_t uStack_32;
    uint8_t uStack_31;
    uint8_t uStack_30;
    uint8_t uStack_2f;
    uint8_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint8_t uStack_10;
    uint32_t uStack_c;
  } _cfg_b4;
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint16_t *puVar4;
  if (param_2 != (int *)0x0) {
    iVar1 = param_2[2];
    if (iVar1 == 1) {
      puVar4 = (uint16_t *)param_2[1];
      alloc_and_zero_struct_1050398a(&_cfg_b4.uStack_b4);
      _cfg_b4.uStack_70 = 0;
      _cfg_b4.uStack_6c = 0;
      _cfg_b4.uStack_68 = 0;
      _cfg_b4.uStack_64 = 0;
      _cfg_b4.uStack_74 = *(uint32_t *)(puVar4 + 0x20);
      _cfg_b4.uStack_78 = *(uint32_t *)(puVar4 + 0x1e);
      _cfg_b4.uStack_80 = puVar4[0x1a];
      _cfg_b4.uStack_7e = puVar4[0x1b];
      _cfg_b4.uStack_7c = *(uint32_t *)(puVar4 + 0x1c);
      puVar3 = &param_1->field_0x28;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
      configure_device_from_params_10503b80(param_1->field_0x24,(int)&param_1->field_0x4,&_cfg_b4.uStack_b4);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
      call_two_helpers_on_struct_10503d44(param_1->field_0x24);
      *puVar4 = _cfg_b4.uStack_b4;
      puVar4[1] = _cfg_b4.uStack_b2;
      puVar4[2] = _cfg_b4.uStack_b0;
      puVar4[3] = _cfg_b4.uStack_ae;
      puVar4[4] = _cfg_b4.uStack_ac;
      puVar4[5] = _cfg_b4.uStack_aa;
      puVar4[6] = _cfg_b4.uStack_a8;
      puVar4[7] = _cfg_b4.uStack_a6;
      puVar4[8] = _cfg_b4.uStack_a4;
      puVar4[9] = _cfg_b4.uStack_a2;
      puVar4[10] = _cfg_b4.uStack_a0;
      puVar4[0xb] = _cfg_b4.uStack_9e;
      puVar4[0xc] = _cfg_b4.uStack_9c;
      puVar4[0xd] = _cfg_b4.uStack_9a;
      puVar4[0xe] = _cfg_b4.uStack_98;
      puVar4[0xf] = _cfg_b4.uStack_96;
      puVar4[0x10] = _cfg_b4.uStack_94;
      puVar4[0x11] = _cfg_b4.uStack_92;
      puVar4[0x12] = _cfg_b4.uStack_90;
      *(uint8_t *)(puVar4 + 0x13) = _cfg_b4.uStack_8e;
      *(uint8_t *)((int)puVar4 + 0x27) = _cfg_b4.uStack_8d;
      *(uint8_t *)(puVar4 + 0x14) = _cfg_b4.uStack_8c;
      *(uint8_t *)((int)puVar4 + 0x29) = _cfg_b4.uStack_8b;
      *(uint8_t *)(puVar4 + 0x15) = _cfg_b4.uStack_8a;
      *(uint8_t *)((int)puVar4 + 0x2b) = _cfg_b4.uStack_89;
      *(uint8_t *)(puVar4 + 0x16) = _cfg_b4.uStack_88;
      *(uint8_t *)((int)puVar4 + 0x2d) = _cfg_b4.uStack_87;
      *(uint8_t *)(puVar4 + 0x17) = _cfg_b4.uStack_86;
      *(uint8_t *)((int)puVar4 + 0x2f) = _cfg_b4.uStack_85;
      *(uint8_t *)(puVar4 + 0x18) = _cfg_b4.uStack_84;
      *(uint8_t *)((int)puVar4 + 0x31) = _cfg_b4.uStack_83;
      *(uint8_t *)(puVar4 + 0x19) = _cfg_b4.uStack_82;
      uVar2 = call_subroutine_at_offset_c(param_1->field_0x24);
      *(uint32_t *)(puVar4 + 0x22) = uVar2;
      iVar1 = clamp_status_to_range(param_1->field_0x24);
      if (iVar1 == 0) {
        uVar2 = 0;
      }
      else if (iVar1 == 1) {
        uVar2 = 1;
      }
      else if (iVar1 == 2) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
        if (iVar1 != 3) {
          uVar2 = 0;
        }
      }
      *(uint32_t *)(puVar4 + 0x24) = uVar2;
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,1,param_2[3]);
      free_if_flag_set_10503a22(&_cfg_b4.uStack_b4,2);
    }
    else if (iVar1 == 2) {
      puVar4 = (uint16_t *)param_2[1];
      alloc_and_zero_struct_1050398a(&_cfg_b4.uStack_60);
      _cfg_b4.uStack_1c = 0;
      _cfg_b4.uStack_18 = 0;
      _cfg_b4.uStack_14 = 0;
      _cfg_b4.uStack_20 = *(uint32_t *)(puVar4 + 0x20);
      _cfg_b4.uStack_24 = *(uint32_t *)(puVar4 + 0x1e);
      _cfg_b4.uStack_2c = puVar4[0x1a];
      _cfg_b4.uStack_2a = puVar4[0x1b];
      _cfg_b4.uStack_28 = *(uint32_t *)(puVar4 + 0x1c);
      _cfg_b4.uStack_10 = *(uint8_t *)(puVar4 + 0x28);
      _cfg_b4.uStack_60 = *puVar4;
      _cfg_b4.uStack_5e = puVar4[1];
      _cfg_b4.uStack_5c = puVar4[2];
      _cfg_b4.uStack_5a = puVar4[3];
      _cfg_b4.uStack_58 = puVar4[4];
      _cfg_b4.uStack_56 = puVar4[5];
      _cfg_b4.uStack_54 = puVar4[6];
      _cfg_b4.uStack_52 = puVar4[7];
      _cfg_b4.uStack_50 = puVar4[8];
      _cfg_b4.uStack_4e = puVar4[9];
      _cfg_b4.uStack_4c = puVar4[10];
      _cfg_b4.uStack_4a = puVar4[0xb];
      _cfg_b4.uStack_48 = puVar4[0xc];
      _cfg_b4.uStack_46 = puVar4[0xd];
      _cfg_b4.uStack_44 = puVar4[0xe];
      _cfg_b4.uStack_42 = puVar4[0xf];
      _cfg_b4.uStack_40 = puVar4[0x10];
      _cfg_b4.uStack_3e = puVar4[0x11];
      _cfg_b4.uStack_3c = puVar4[0x12];
      _cfg_b4.uStack_3a = *(uint8_t *)(puVar4 + 0x13);
      _cfg_b4.uStack_39 = *(uint8_t *)((int)puVar4 + 0x27);
      _cfg_b4.uStack_38 = *(uint8_t *)(puVar4 + 0x14);
      _cfg_b4.uStack_37 = *(uint8_t *)((int)puVar4 + 0x29);
      _cfg_b4.uStack_36 = *(uint8_t *)(puVar4 + 0x15);
      _cfg_b4.uStack_35 = *(uint8_t *)((int)puVar4 + 0x2b);
      _cfg_b4.uStack_34 = *(uint8_t *)(puVar4 + 0x16);
      _cfg_b4.uStack_33 = *(uint8_t *)((int)puVar4 + 0x2d);
      _cfg_b4.uStack_32 = *(uint8_t *)(puVar4 + 0x17);
      _cfg_b4.uStack_31 = *(uint8_t *)((int)puVar4 + 0x2f);
      _cfg_b4.uStack_30 = *(uint8_t *)(puVar4 + 0x18);
      _cfg_b4.uStack_2f = *(uint8_t *)((int)puVar4 + 0x31);
      _cfg_b4.uStack_2e = *(uint8_t *)(puVar4 + 0x19);
      puVar3 = &param_1->field_0x28;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
      configure_device_from_params_10503c40(param_1->field_0x24,(int)&param_1->field_0x4,&_cfg_b4.uStack_60);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar3), 1, (uint32_t *)(void *)(&_cfg_b4.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 1);
      call_two_helpers_on_struct_10503d44(param_1->field_0x24);
      uVar2 = call_subroutine_at_offset_c(param_1->field_0x24);
      *(uint32_t *)(puVar4 + 0x22) = uVar2;
      iVar1 = clamp_status_to_range(param_1->field_0x24);
      if (iVar1 == 0) {
        uVar2 = 0;
      }
      else if (iVar1 == 1) {
        uVar2 = 1;
      }
      else if (iVar1 == 2) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
        if (iVar1 != 3) {
          uVar2 = 0;
        }
      }
      *(uint32_t *)(puVar4 + 0x24) = uVar2;
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,2,param_2[3]);
      free_if_flag_set_10503a22(&_cfg_b4.uStack_60,2);
    }
    else if (iVar1 == 3) {
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,3,param_2[3]);
    }
  }
  return;
}

/* @k10d alloc_and_zero_struct_1050398a @ 0x1050398a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_1050398a(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x34), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    *(uint8_t *)(param_1 + 0x13) = 0;
    *(uint8_t *)((int)param_1 + 0x27) = 0;
    *(uint8_t *)(param_1 + 0x14) = 0;
    *(uint8_t *)((int)param_1 + 0x29) = 0;
    *(uint8_t *)(param_1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + 0x2b) = 0;
    *(uint8_t *)(param_1 + 0x16) = 0;
    *(uint8_t *)((int)param_1 + 0x2d) = 0;
    *(uint8_t *)(param_1 + 0x17) = 0;
    *(uint8_t *)((int)param_1 + 0x2f) = 0;
    *(uint8_t *)(param_1 + 0x18) = 0;
    *(uint8_t *)((int)param_1 + 0x31) = 0;
    *(uint8_t *)(param_1 + 0x19) = 0;
  }
  return;
}

/* @k10d free_if_flag_set_10503a22 @ 0x10503a22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void free_if_flag_set_10503a22(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d4e80_new @ 0x10503a3a
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105d4e80; returns param_1)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4e80 (vtable 0x105d4e80, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105d4e80; returns param_1
 * @end */

uint32_t * cls_105d4e80_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d4e80/*ROM*/;
    param_1[1] = 0x105d4eb0/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 5)));
  }
  return param_1;
}

/* @k10d cls_105d4e80_delete @ 0x10503a9a
 * name: verified (structural evidence: stores vtable 0x105d4e80 to *this; heap_free(this) under (param_2 & 1))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4e80 (vtable 0x105d4e80): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4e80 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d4e80": ignoring multiple overlapping fields */

void cls_105d4e80_delete(cls_105d4e80 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4e80 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4e80/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d4eb0/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_event_to_object_10503af6 @ 0x10503af6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Retrieves an event ID and dispatches it to a target object via a virtual call.
 * summary:
 *   The function calls get_or_init_sram_buffer_104277bc to obtain a context pointer and
 *   read_table_entry_field to get an event ID (0xca). It stores this ID at offset 0xc of
 *   the input object. It then performs a virtual call (slot 3) on an object pointer found
 *   at offset 0x10+4, passing the input object and a constant 0x80000013. Finally, it calls
 *   forward_three_args_to_helper_10459edc with a pointer to offset 0x18 and returns 1.
 * @end */

/* WARNING: Struct "cls_105d4e80": ignoring multiple overlapping fields */

uint32_t dispatch_event_to_object_10503af6(cls_105d4e80 *param_1)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xca);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[3]);
  iVar3 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar3))[3].fn)((char*)puVar2 + ((vtbl_entry*)(iVar3))[3].adj + 4,&param_1->field_0x4,0x80000013/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x14))[1]), 1, 1);
  return 1;
}

/* @k10d return_constant_one_10503b4e @ 0x10503b4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10503b4e(void)

{
  return 1;
}

/* @k10d empty_stub_10503b52 @ 0x10503b52
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 266_ae_ev_offset_control (address-natural: after return_constant_one_10503b4e 0x10503b4e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10503b52(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_and_write_result @ 0x10503b54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Conditionally calls a helper on param_1 and writes the result to an offset in param_1.
 * summary:
 *   Checks if param_2 equals the constant 0x80000013. If true, it calls
 *   clamp_status_to_range with param_1 and then calls invoke_virtual_slot_two_104272e4 with
 *   param_1+0x14, the constant 0x20001, and the return value from the first call. Returns 0
 *   unconditionally. The specific roles of the callees and the meaning of the constants are
 *   not determinable from the provided information.
 * @end */

/* WARNING: Struct "cls_105d4e80": ignoring multiple overlapping fields */

uint32_t call_helper_and_write_result(cls_105d4e80 *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == -0x7fffffed) {
    uVar1 = clamp_status_to_range((int)param_1);
    async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,0x20001,uVar1);
  }
  return 0;
}

/* @k10d configure_device_from_params_10503b80 @ 0x10503b80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void configure_device_from_params_10503b80(int param_1,int param_2,void *param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),(void *)param_2);
  prime_isp_sub27a8_set_reset((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(1));
  prime_isp_sub27a8_set_reset((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  prime_isp_sub27a8_set_direction((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(1));
  prime_isp_sub27a8_set_width((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*(uint16_t *)((int)param_3 + 0x34)));
  prime_isp_sub27a8_set_height((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*(uint16_t *)((int)param_3 + 0x36)));
  prime_isp_sub27a8_set_src_addr((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x38)));
  prime_isp_sub27a8_set_dst_addr((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x3c)));
  prime_isp_sub27a8_set_max_bytes((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x40)));
  populate_param_block_and_call_driver(param_1,param_3,*(uint8_t *)((int)param_3 + 0x50));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x10),-0x7fffffed,1);
  prime_isp_sub27a8_set_mode_bits((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (short)(1));
  return;
}

/* @k10d configure_device_from_params_10503c40 @ 0x10503c40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void configure_device_from_params_10503c40(int param_1,int param_2,void *param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),(void *)param_2);
  prime_isp_sub27a8_set_reset((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(1));
  prime_isp_sub27a8_set_reset((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  prime_isp_sub27a8_set_direction((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  prime_isp_sub27a8_set_width((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*(uint16_t *)((int)param_3 + 0x34)));
  prime_isp_sub27a8_set_height((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*(uint16_t *)((int)param_3 + 0x36)));
  prime_isp_sub27a8_set_src_addr((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x38)));
  prime_isp_sub27a8_set_dst_addr((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x3c)));
  prime_isp_sub27a8_set_max_bytes((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x40)));
  populate_param_block_and_call_driver(param_1,param_3,*(uint8_t *)((int)param_3 + 0x50));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x10),-0x7fffffed,1);
  prime_isp_sub27a8_set_mode_bits((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (short)(1));
  return;
}

/* @k10d call_subroutine_at_offset_c @ 0x10503d00
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0xc of the object passed in param_1.
 * summary:
 *   The function dereferences the pointer at param_1 + 0xc and invokes it as a subroutine.
 *   It returns the result of that call directly. No other side effects or memory accesses
 *   are visible in the pseudocode.
 * @end */

uint32_t call_subroutine_at_offset_c(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = prime_isp_sub27a8_get_out_bytes((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  return uVar1;
}

/* @k10d clamp_status_to_range @ 0x10503d12
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Clamps the return value of read_watch_counter_low_bits to the range 0-3.
 * summary:
 *   Reads a 32-bit value from offset 0xc of the object pointed to by param_1 and passes it
 *   to read_watch_counter_low_bits. The result is then clamped: values 0, 1, 2, and 3 are
 *   returned as-is, while any other value (including negative or >3) is returned as 0. The
 *   caller context is unknown, so the specific camera subsystem is not determinable.
 * @end */

uint32_t clamp_status_to_range(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = prime_isp_sub27a8_get_status((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else if (iVar1 == 1) {
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    uVar2 = 2;
  }
  else {
    uVar2 = 3;
    if (iVar1 != 3) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d call_two_helpers_on_struct_10503d44 @ 0x10503d44
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using fields at offsets 0xc and 0x14 of the object passed
 *   in param_1.
 * summary:
 *   The function dereferences the object pointer in param_1, passes the 32-bit value at
 *   offset 0xc to the function at 0x10456fbe with a second argument of 0, and then passes
 *   the pointer at offset 0x14 to delete_signal_semaphore. No local computation or state
 *   modification is visible beyond these two calls. The roles of the callees and the object
 *   layout are not provided, so the subsystem cannot be determined.
 * @end */

void call_two_helpers_on_struct_10503d44(int param_1)

{
  prime_isp_sub27a8_set_mode_bits((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (short)(0));
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14));
  return;
}

/* @k10d populate_param_block_and_call_driver @ 0x10503d6a
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes a parameter structure with fixed constants and packed data, then passes it
 *   to two driver functions.
 * summary:
 *   The function writes a set of fixed 16-bit and 8-bit values into the param_2 structure,
 *   including a sequence of hex constants and small integers. It reads a pointer from
 *   param_2[0x1c] and packs four bytes of data from that location into the first few words
 *   of the structure. Finally, it calls two functions at 0x10457110 and 0x10457132, passing
 *   an object pointer from param_1 and the populated parameter block.
 * @end */

void populate_param_block_and_call_driver(int param_1,ushort *param_2,int param_3)

{
  struct {
    ushort uStack_3c;
    ushort uStack_3a;
    ushort uStack_38;
    ushort uStack_36;
    ushort uStack_34;
    ushort uStack_32;
    ushort uStack_30;
    ushort uStack_2e;
    ushort uStack_2c;
    ushort uStack_2a;
    ushort uStack_28;
    ushort uStack_26;
    ushort uStack_24;
    ushort uStack_22;
    ushort uStack_20;
    ushort uStack_1e;
    ushort uStack_1c;
    ushort uStack_1a;
    ushort uStack_18;
    ushort uStack_16;
    ushort uStack_14;
    ushort uStack_12;
    ushort uStack_10;
    ushort uStack_e;
    ushort uStack_c;
    ushort uStack_a;
  } _cfg_3c;
  int iVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte *pbVar7;
  if (param_3 == 0) {
    param_2[6] = 0xf00;
    param_2[7] = 0xc00;
    param_2[8] = 0x800;
    param_2[9] = 0;
    param_2[10] = 0x400;
    param_2[0xb] = 0xa00;
    param_2[0xc] = 0xe00;
    param_2[0xd] = 0xf80;
    param_2[0xe] = 0xfc0;
    param_2[0xf] = 0xfe0;
    param_2[0x10] = 0xff0;
    param_2[0x11] = 0xff8;
    param_2[0x12] = 0xffc;
    *(uint8_t *)(param_2 + 0x13) = 5;
    *(uint8_t *)((int)param_2 + 0x27) = 3;
    *(uint8_t *)(param_2 + 0x14) = 3;
    *(uint8_t *)((int)param_2 + 0x29) = 2;
    *(uint8_t *)(param_2 + 0x15) = 2;
    *(uint8_t *)((int)param_2 + 0x2b) = 3;
    *(uint8_t *)(param_2 + 0x16) = 4;
    *(uint8_t *)((int)param_2 + 0x2d) = 6;
    *(uint8_t *)(param_2 + 0x17) = 7;
    *(uint8_t *)((int)param_2 + 0x2f) = 8;
    *(uint8_t *)(param_2 + 0x18) = 9;
    *(uint8_t *)((int)param_2 + 0x31) = 10;
    *(uint8_t *)(param_2 + 0x19) = 10;
    *param_2 = 0;
    param_2[1] = 0x16;
  }
  pbVar7 = *(byte **)(param_2 + 0x1c);
  bVar2 = pbVar7[1];
  bVar3 = pbVar7[2];
  iVar1 = ((int)(uint)param_2[0x1a] >> 1) * 3;
  bVar4 = pbVar7[iVar1];
  bVar5 = pbVar7[iVar1 + 1];
  bVar6 = pbVar7[iVar1 + 2];
  param_2[2] = (ushort)*pbVar7 << 4 | (ushort)((int)(uint)bVar2 >> 4);
  param_2[3] = (ushort)((bVar2 & 0xf) << 8) | (ushort)bVar3;
  param_2[4] = (ushort)((bVar5 & 0xf) << 8) | (ushort)bVar6;
  param_2[5] = (ushort)bVar4 << 4 | (ushort)((int)(uint)bVar5 >> 4);
  _cfg_3c.uStack_3a = (ushort)*(byte *)(param_2 + 0x13);
  _cfg_3c.uStack_36 = (ushort)*(byte *)((int)param_2 + 0x27);
  _cfg_3c.uStack_32 = (ushort)*(byte *)(param_2 + 0x14);
  _cfg_3c.uStack_2e = (ushort)*(byte *)((int)param_2 + 0x29);
  _cfg_3c.uStack_2a = (ushort)*(byte *)(param_2 + 0x15);
  _cfg_3c.uStack_26 = (ushort)*(byte *)((int)param_2 + 0x2b);
  _cfg_3c.uStack_22 = (ushort)*(byte *)(param_2 + 0x16);
  _cfg_3c.uStack_1e = (ushort)*(byte *)((int)param_2 + 0x2d);
  _cfg_3c.uStack_1a = (ushort)*(byte *)(param_2 + 0x17);
  _cfg_3c.uStack_16 = (ushort)*(byte *)((int)param_2 + 0x2f);
  _cfg_3c.uStack_12 = (ushort)*(byte *)(param_2 + 0x18);
  _cfg_3c.uStack_e = (ushort)*(byte *)((int)param_2 + 0x31);
  _cfg_3c.uStack_a = (ushort)*(byte *)(param_2 + 0x19);
  _cfg_3c.uStack_3c = param_2[6];
  _cfg_3c.uStack_38 = param_2[7];
  _cfg_3c.uStack_34 = param_2[8];
  _cfg_3c.uStack_30 = param_2[9];
  _cfg_3c.uStack_2c = param_2[10];
  _cfg_3c.uStack_28 = param_2[0xb];
  _cfg_3c.uStack_24 = param_2[0xc];
  _cfg_3c.uStack_20 = param_2[0xd];
  _cfg_3c.uStack_1c = param_2[0xe];
  _cfg_3c.uStack_18 = param_2[0xf];
  _cfg_3c.uStack_14 = param_2[0x10];
  _cfg_3c.uStack_10 = param_2[0x11];
  _cfg_3c.uStack_c = param_2[0x12];
  if (0x3ff < *param_2) {
    *param_2 = 0;
  }
  prime_isp_sub27a8_set_table_cfg((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*param_2));
  prime_isp_sub27a8_set_huff_table((PrimeIspSub27a8Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)), (short *)(&_cfg_3c.uStack_3c));
  return;
}

/* @k10d cls_105d4ed8_new @ 0x10503f98
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d4ed8; returns param_1)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4ed8 (vtable 0x105d4ed8, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d4ed8; returns param_1
 * @end */

uint32_t * cls_105d4ed8_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d4ed8/*ROM*/;
    param_1[1] = 0x105d4f10/*ROM*/;
    param_1[6] = 0x105d4f28/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
  }
  return param_1;
}

/* @k10d cls_105d4ed8_delete @ 0x1050400e
 * name: verified (structural evidence: stores vtable 0x105d4ed8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4ed8 (vtable 0x105d4ed8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4ed8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d4ed8_delete(cls_105d4ed8 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4ed8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4ed8/*ROM*/);
    param_1->field_0x4 = 0x105d4f10/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d4f28/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x2c), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_subfields_10504082 @ 0x10504082
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes two sub-fields of an object by calling two helper functions with fixed
 *   parameters.
 * summary:
 *   The function takes an object pointer (param_1) and calls wait_flg_obj on the field at
 *   offset 0x2c with a zero argument. It then calls rtos_task_alloc_and_create on the field
 *   at offset 8 with arguments 0xf, 0x1000, and 4. It returns 1. The specific roles of the
 *   callees and the object fields are not determinable from the provided information.
 * @end */

uint32_t init_object_subfields_10504082(cls_105d4ed8 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xf,0x1000,4);
  return 1;
}

/* @k10d send_message_id_13 @ 0x105040b2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Retrieves a message object and sends message ID 0xd with a zero payload.
 * summary:
 *   Calls get_or_init_singleton_object_1051d40e to obtain a pointer, then passes it to
 *   update_camera_state_flags with arguments 0xd and 0. Returns 1. The specific role of the
 *   message ID or the object type is not determinable from the provided pseudocode and
 *   unnamed callees.
 * @end */

uint32_t send_message_id_13(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0xd,0);
  return 1;
}

/* @k10d empty_stub_105040ce @ 0x105040ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 266_ae_ev_offset_control (address-natural: after send_message_id_13 0x105040b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_105040ce(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_on_param_one @ 0x105040d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x2c of the object pointed to by param_1 if param_2 matches one
 *   of three specific values.
 * summary:
 *   Checks if param_2 is 0x300001, 0x300002, or 0x400001. If so, it calls set_flg_obj on
 *   the memory location at param_1 + 0x2c. Returns 0 unconditionally. The specific meaning
 *   of the flag or the object structure is not determinable from the pseudocode alone.
 * @end */

uint32_t set_flag_on_param_one(cls_105d4ed8 *param_1,int param_2)
{
  uint32_t bit;

  if (param_2 == 0x300001) bit = 1;
  else if (param_2 == 0x300002) bit = 2;
  else if (param_2 == 0x400001) bit = 4;
  else return 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x2c), bit);
  return 0;
}

/* @k10d dispatch_event_by_type_1050411a @ 0x1050411a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Dispatches an event object based on its type field, calling type-specific handlers and
 *   notifying the source.
 * summary:
 *   The function checks param_2[2] for values 0x700001 through 0x700004 and executes a
 *   corresponding block of code. For 0x700003, it performs a complex sequence involving
 *   multiple helper calls (build_and_send_two_param_blocks_105044a6,
 *   send_three_mmio_blocks_10504ad2, compute_centered_range_bounds) and virtual method
 *   invocations. Other types trigger simpler helper calls. Each branch concludes by calling
 *   a virtual method (slot 2) on the event object to signal completion.
 * @end */

/* WARNING: Instruction at (ram,0x10504130) overlaps instruction at (ram,0x1050412e)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_by_type_1050411a(cls_105d4ed8 *param_1,int *param_2)

{
  struct {
    int iStack_30;
    int iStack_2c;
    int iStack_28;
    int iStack_24;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
  
  uint8_t tail_[5];
} _cfg_30;
  struct {
    uint8_t uStack_11;
    uint32_t uStack_10;
    uint16_t uStack_c;
    ushort uStack_a;
  } _cfg_11;
  char cVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  int *piVar5;
  uint32_t *puVar6;
  int *piVar7;
  int *piVar8;
  int *piVar9;
  int *piVar10;
  int *piVar11;
  uint32_t auStack_58[1];   /* grown: written through an alias up to +4 */
  piVar11 = (int *)auStack_58;
  if (param_2 != (int *)0x0) {
    if (param_2[2] == 0x700003) {
      puVar6 = (uint32_t *)param_2[1];
      piVar8 = (int *)*puVar6;
      piVar9 = (int *)puVar6[1];
      piVar7 = (int *)puVar6[2];
      piVar10 = (int *)puVar6[3];
      pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar4,0xd,1);
      if (*(char *)(puVar6 + 4) != '\0') {
        *(uint8_t *)((int)piVar11 + 3) = 1;
        build_and_send_two_param_blocks_105044a6((int)param_1,piVar8,piVar9,0,*(uint8_t *)((int)piVar11 + 3));
      }
      iVar3 = *(int *)*param_2;
      (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x700004,param_2[3]);
      pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar4,0xd,2);
      if (*(char *)((int)puVar6 + 0x11) != '\0') {
        *(uint16_t *)((int)piVar11 + 2) = 0x80;
        send_three_mmio_blocks_10504ad2((int)param_1,(int)piVar7,4,0x80,*(uint16_t *)((int)piVar11 + 2));
        _cfg_30.iStack_2c = 0;
        _cfg_30.iStack_28 = 0;
        _cfg_30.iStack_24 = 0;
        _cfg_30.uStack_1e = 0;
        _cfg_30.uStack_1a = 0;
        _cfg_30.uStack_18 = 0;
        _cfg_30.iStack_30 = *piVar7;
        _cfg_30.uStack_20 = *(uint16_t *)(piVar7 + 4);
        _cfg_30.uStack_1c = *(uint16_t *)(piVar7 + 5);
        _cfg_11.uStack_c = 0;
        _cfg_11.uStack_a = 0;
        piVar5 = piVar8;
        if (*(char *)(puVar6 + 4) != '\0') {
          piVar5 = piVar9;
        }
        *piVar11 = (int)&_cfg_11.uStack_c;
        compute_centered_range_bounds(&_cfg_11.uStack_11,(int)piVar5,(int)piVar7,(short *)&_cfg_11.uStack_a,(short *)*piVar11);
        _cfg_30.uStack_1e = _cfg_11.uStack_c;
        uVar2 = (uint)_cfg_11.uStack_a;
        _cfg_30.iStack_2c = piVar7[1] + uVar2 * *(ushort *)(piVar7 + 5);
        _cfg_30.iStack_28 = piVar7[2] + (int)(uVar2 * *(ushort *)(piVar7 + 5)) / 2;
        _cfg_30.iStack_24 = piVar7[3] + (int)(uVar2 * *(ushort *)(piVar7 + 5)) / 2;
        piVar5 = piVar8;
        if (*(char *)(puVar6 + 4) != '\0') {
          piVar5 = piVar9;
        }
        *(uint8_t *)((int)piVar11 + 3) = 1;
        build_and_send_two_param_blocks_105044a6((int)param_1,piVar5,&_cfg_30.iStack_30,0,*(uint8_t *)((int)piVar11 + 3));
        send_three_parameter_blocks((int)param_1,&_cfg_30.iStack_30,(int)&_cfg_30.iStack_30);
      }
      iVar3 = *(int *)*param_2;
      (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x700005,param_2[3]);
      pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar4,0xd,3);
      if (*(char *)((int)puVar6 + 0x12) != '\0') {
        if (*(char *)((int)puVar6 + 0x11) == '\0') {
          cVar1 = *(char *)(puVar6 + 4);
          *(uint8_t *)((int)piVar11 + 3) = 1;
          if (cVar1 != '\0') {
            piVar8 = piVar9;
          }
        }
        else {
          *(uint8_t *)((int)piVar11 + 3) = 1;
          piVar8 = piVar7;
        }
        build_and_send_two_param_blocks_105044a6((int)param_1,piVar8,piVar10,0,*(uint8_t *)((int)piVar11 + 3));
        pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
        update_camera_state_flags(pvVar4,0xd,4);
        if (*(char *)(puVar6 + 6) != '\0') {
          build_and_send_command_packet_10504730((int)param_1,piVar10,puVar6[5]);
        }
      }
      if (*(char *)(puVar6 + 8) != '\0') {
        send_three_mmio_blocks_10504c18((int)(param_1),(int)(puVar6[2]),(int)(puVar6[7]));
      }
      iVar3 = *(int *)*param_2;
      (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x700003,param_2[3]);
      pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar4,0xd,0);
    }
    else if (param_2[2] == 0x700001) {
      iVar3 = param_2[1];
      puVar6 = &param_1->field_0x2c;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      build_sensor_readout_params((int)(param_1->field_0x24),(int)(0),(void *)(&param_1->field_0x4),(int *)(iVar3));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar6), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      configure_timer_channel_state(param_1->field_0x24,0);
      iVar3 = *(int *)*param_2;
      (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x700001,param_2[3]);
    }
    else if (param_2[2] == 0x700002) {
      build_and_send_two_param_blocks_105044a6((int)param_1,*(int **)param_2[1],(int *)((uint32_t *)param_2[1])[1],0,0);
      iVar3 = *(int *)*param_2;
      (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x700002,param_2[3]);
    }
    else if (param_2[2] == 0x700004) {
      build_and_send_command_packet_10504730((int)param_1,*(void **)param_2[1],((uint32_t *)param_2[1])[1]);
      iVar3 = *(int *)*param_2;
      (((vtbl_entry*)(iVar3))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar3))[2].adj,0x700006,param_2[3]);
    }
  }
  return;
}

/* @k10d build_and_send_two_param_blocks_105044a6 @ 0x105044a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs two parameter structures from input pointers and sends them via helper
 *   functions.
 * summary:
 *   The function initializes two large stack structures (_cfg_84.uStack_84 and _cfg_84.uStack_48) by
 *   copying fields from param_2 and param_3, applying conditional shifts based on the first
 *   byte of each input. It then calls build_sensor_readout_params twice with these
 *   structures, passing indices 0 and 1 respectively. It also invokes eventflag_clr_flg and
 *   eventflag_wai_flg on a pointer derived from param_1, and finally calls
 *   configure_timer_channel_state twice with indices 0 and 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void build_and_send_two_param_blocks_105044a6(int param_1,int *param_2,int *param_3,int param_4,uint8_t param_5)

{
  struct {
    uint32_t uStack_84;
    int iStack_80;
    uint16_t uStack_7c;
    uint16_t uStack_7a;
    uint16_t uStack_78;
    int iStack_74;
    uint16_t uStack_70;
    uint16_t uStack_6e;
    uint16_t uStack_6c;
    uint16_t uStack_6a;
    uint16_t uStack_68;
    uint16_t uStack_66;
    uint16_t uStack_64;
    uint16_t uStack_62;
    uint8_t uStack_60;
    uint8_t uStack_5f;
    uint32_t uStack_5c;
    uint8_t uStack_58;
    uint8_t uStack_57;
    uint8_t uStack_56;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint8_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint32_t uStack_48;
    int iStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    int iStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint32_t uStack_20;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint8_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint32_t uStack_c;
  } _cfg_84;
  int iVar1;
  uint32_t *puVar2;
  _cfg_84.uStack_5c = 0;
  _cfg_84.uStack_58 = 0;
  _cfg_84.uStack_57 = 0;
  _cfg_84.uStack_56 = 0;
  _cfg_84.uStack_54 = 0;
  _cfg_84.uStack_52 = 0;
  _cfg_84.uStack_50 = 0;
  _cfg_84.uStack_4e = 0;
  _cfg_84.uStack_4c = 0;
  if (param_4 == 0) {
    _cfg_84.uStack_84 = 0;
  }
  else {
    _cfg_84.uStack_84 = 3;
  }
  _cfg_84.iStack_80 = param_2[1];
  _cfg_84.uStack_7c = *(uint16_t *)(param_2 + 5);
  _cfg_84.uStack_7a = *(uint16_t *)(param_2 + 4);
  _cfg_84.uStack_78 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_84.iStack_74 = param_3[1];
  _cfg_84.uStack_70 = *(uint16_t *)(param_3 + 5);
  _cfg_84.uStack_6e = *(uint16_t *)(param_3 + 4);
  _cfg_84.uStack_6c = *(uint16_t *)((int)param_3 + 0x12);
  _cfg_84.uStack_6a = *(uint16_t *)((int)param_2 + 0x16);
  _cfg_84.uStack_68 = *(uint16_t *)(param_2 + 6);
  _cfg_84.uStack_66 = *(uint16_t *)((int)param_3 + 0x16);
  _cfg_84.uStack_64 = *(uint16_t *)(param_3 + 6);
  _cfg_84.uStack_20 = 0;
  _cfg_84.uStack_62 = 0;
  _cfg_84.uStack_1c = 0;
  _cfg_84.uStack_5f = 0;
  _cfg_84.uStack_1b = 0;
  _cfg_84.uStack_1a = 0;
  _cfg_84.uStack_18 = 0;
  _cfg_84.uStack_60 = param_5;
  _cfg_84.uStack_16 = 0;
  _cfg_84.uStack_14 = 0;
  _cfg_84.uStack_12 = 0;
  _cfg_84.uStack_10 = 0;
  if (param_4 == 0) {
    _cfg_84.uStack_48 = 0;
  }
  else {
    _cfg_84.uStack_48 = 3;
  }
  _cfg_84.iStack_44 = param_2[2];
  _cfg_84.uStack_40 = (uint16_t)((int)(uint)*(ushort *)(param_2 + 5) >> 1);
  _cfg_84.uStack_3e = (uint16_t)((int)(uint)*(ushort *)(param_2 + 4) >> 1);
  if (*param_2 == 1) {
    _cfg_84.uStack_3c = *(uint16_t *)((int)param_2 + 0x12);
  }
  else {
    _cfg_84.uStack_3c = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x12) >> 1);
  }
  _cfg_84.iStack_38 = param_3[2];
  _cfg_84.uStack_34 = (uint16_t)((int)(uint)*(ushort *)(param_3 + 5) >> 1);
  _cfg_84.uStack_32 = (uint16_t)((int)(uint)*(ushort *)(param_3 + 4) >> 1);
  if (*param_3 == 1) {
    _cfg_84.uStack_30 = *(uint16_t *)((int)param_3 + 0x12);
  }
  else {
    _cfg_84.uStack_30 = (uint16_t)((int)(uint)*(ushort *)((int)param_3 + 0x12) >> 1);
  }
  _cfg_84.uStack_2e = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x16) >> 1);
  if (*param_2 == 1) {
    _cfg_84.uStack_2c = *(uint16_t *)(param_2 + 6);
  }
  else {
    _cfg_84.uStack_2c = (uint16_t)((int)(uint)*(ushort *)(param_2 + 6) >> 1);
  }
  _cfg_84.uStack_2a = (uint16_t)((int)(uint)*(ushort *)((int)param_3 + 0x16) >> 1);
  if (*param_3 == 1) {
    _cfg_84.uStack_28 = *(uint16_t *)(param_3 + 6);
  }
  else {
    _cfg_84.uStack_28 = (uint16_t)((int)(uint)*(ushort *)(param_3 + 6) >> 1);
  }
  _cfg_84.uStack_26 = 0x80;
  _cfg_84.uStack_24 = param_5;
  puVar2 = (uint32_t *)(param_1 + 0x2c);
  _cfg_84.uStack_23 = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 3);
  iVar1 = param_1 + 4;
  build_sensor_readout_params((int)(*(uint32_t *)(param_1 + 0x24)),(int)(0),(void *)(iVar1),(int *)(&_cfg_84.uStack_84));
  build_sensor_readout_params((int)(*(uint32_t *)(param_1 + 0x24)),(int)(1),(void *)(iVar1),(int *)(&_cfg_84.uStack_48));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 2, (uint32_t *)(void *)(&_cfg_84.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 2);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),1);
  _cfg_84.iStack_44 = param_2[3];
  _cfg_84.iStack_38 = param_3[3];
  build_sensor_readout_params((int)(*(uint32_t *)(param_1 + 0x24)),(int)(1),(void *)(iVar1),(int *)(&_cfg_84.uStack_48));
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar2), 3, (uint32_t *)(void *)(&_cfg_84.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 3);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),0);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),1);
  return;
}

/* @k10d build_and_send_command_packet_10504730 @ 0x10504730
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void build_and_send_command_packet_10504730(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    uint32_t uStack_74;
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    short sStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t * puStack_2c;
    uint8_t uStack_28;
    uint8_t uStack_27;
    uint8_t uStack_26;
    uint8_t uStack_25;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_74;
  uint32_t *puVar1;
  uint16_t auStack_8c[12];
  _cfg_74.uStack_64 = 0;
  _cfg_74.uStack_5c = 0;
  _cfg_74.uStack_58 = 0;
  _cfg_74.uStack_54 = 0;
  _cfg_74.uStack_25 = 0;
  _cfg_74.uStack_1e = 0;
  _cfg_74.uStack_1c = 0;
  _cfg_74.uStack_18 = 0;
  _cfg_74.uStack_14 = 0;
  _cfg_74.uStack_10 = 0;
  _cfg_74.uStack_74 = 4;
  _cfg_74.uStack_70 = *(uint32_t *)((int)param_2 + 4);
  _cfg_74.uStack_6c = *(uint32_t *)((int)param_2 + 8);
  _cfg_74.uStack_68 = *(uint32_t *)((int)param_2 + 0xc);
  _cfg_74.uStack_50 = *(uint16_t *)((int)param_2 + 0x14);
  _cfg_74.uStack_4e = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x14) >> 1);
  _cfg_74.sStack_4c = *(short *)((int)param_2 + 0x10) * 3;
  _cfg_74.uStack_4a = 0;
  _cfg_74.uStack_48 = *(uint16_t *)((int)param_2 + 0x10);
  _cfg_74.uStack_46 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_74.uStack_44 = *(uint16_t *)((int)param_2 + 0x16);
  _cfg_74.uStack_42 = *(uint16_t *)((int)param_2 + 0x18);
  _cfg_74.uStack_30 = 2;
  _cfg_74.uStack_20 = 2;
  _cfg_74.uStack_32 = 1;
  _cfg_74.uStack_22 = 1;
  _cfg_74.uStack_40 = 0;
  _cfg_74.uStack_3e = 0;
  _cfg_74.uStack_34 = 0;
  _cfg_74.uStack_2e = 0;
  _cfg_74.uStack_28 = 0;
  _cfg_74.uStack_27 = 0;
  _cfg_74.uStack_26 = 0;
  _cfg_74.uStack_24 = 0;
  auStack_8c[0] = 0x100;
  auStack_8c[1] = 0;
  auStack_8c[2] = 0x167;
  auStack_8c[3] = 0xfe99;
  auStack_8c[4] = 0x100;
  auStack_8c[5] = 0xffa8;
  auStack_8c[6] = 0xff49;
  auStack_8c[7] = 0x10f;
  auStack_8c[8] = 0x100;
  auStack_8c[9] = 0x1c6;
  auStack_8c[10] = 0;
  auStack_8c[11] = 0xfe3a;
  _cfg_74.puStack_2c = &auStack_8c[0];
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  _cfg_74.uStack_3c = 0;
  _cfg_74.uStack_3a = 0;
  _cfg_74.uStack_38 = 0;
  _cfg_74.uStack_36 = 0;
  _cfg_74.uStack_c = 0;
  _cfg_74.uStack_60 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  build_and_send_structured_packet((int)(*(uint32_t *)(param_1 + 0x24)),(int)(0),(char *)(param_1 + 4),(uint32_t *)(&_cfg_74.uStack_74));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_74.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),0);
  return;
}

/* @k10d send_three_parameter_blocks @ 0x105048c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs and transmits three sequential data blocks derived from two source
 *   structures via a helper routine.
 * summary:
 *   The function builds a local stack buffer containing fields from param_2 and param_3,
 *   then calls build_and_send_param_struct_1050584a three times to transmit these blocks.
 *   Between transmissions, it calls eventflag_clr_flg and eventflag_wai_flg, likely for
 *   synchronization or status checking, and finally calls configure_timer_channel_state.
 *   The data fields are shifted or copied from specific offsets in the input structures.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void send_three_parameter_blocks(int param_1,void *param_2,int param_3)

{
  struct {
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint16_t uStack_30;
    uint32_t uStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t * puStack_18;
    uint16_t uStack_14;
    uint8_t uStack_12;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_38;
  int iVar1;
  uint32_t *puVar2;
  uint16_t auStack_4a[9];
  _cfg_38.uStack_12 = 0;
  _cfg_38.uStack_38 = 0;
  _cfg_38.uStack_10 = 0;
  auStack_4a[0] = 0x10;
  auStack_4a[1] = 0x10;
  auStack_4a[2] = 0x10;
  auStack_4a[3] = 0x10;
  auStack_4a[4] = 0x80;
  auStack_4a[5] = 0x10;
  auStack_4a[6] = 0x10;
  auStack_4a[7] = 0x10;
  auStack_4a[8] = 0x10;
  _cfg_38.uStack_34 = *(uint32_t *)((int)param_2 + 4);
  _cfg_38.uStack_30 = *(uint16_t *)((int)param_2 + 0x14);
  _cfg_38.uStack_2c = *(uint32_t *)(param_3 + 4);
  _cfg_38.uStack_28 = *(uint16_t *)(param_3 + 0x14);
  _cfg_38.uStack_26 = *(uint16_t *)((int)param_2 + 0x10);
  _cfg_38.uStack_24 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_38.uStack_22 = *(uint16_t *)((int)param_2 + 0x16);
  _cfg_38.uStack_20 = *(uint16_t *)((int)param_2 + 0x18);
  _cfg_38.uStack_1e = *(uint16_t *)(param_3 + 0x16);
  _cfg_38.uStack_1c = *(uint16_t *)(param_3 + 0x16);
  _cfg_38.puStack_18 = &auStack_4a[0];
  puVar2 = (uint32_t *)(param_1 + 0x2c);
  _cfg_38.uStack_14 = 0;
  _cfg_38.uStack_c = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  iVar1 = param_1 + 4;
  build_and_send_param_struct_1050584a((int)(*(uint32_t *)(param_1 + 0x24)),(int)(0),(void *)(iVar1),(int *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),0);
  _cfg_38.uStack_34 = *(uint32_t *)((int)param_2 + 8);
  _cfg_38.uStack_30 = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x14) >> 1);
  _cfg_38.uStack_2c = *(uint32_t *)(param_3 + 8);
  _cfg_38.uStack_28 = (uint16_t)((int)(uint)*(ushort *)(param_3 + 0x14) >> 1);
  _cfg_38.uStack_26 = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x10) >> 1);
  _cfg_38.uStack_24 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_38.uStack_22 = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x16) >> 1);
  _cfg_38.uStack_20 = *(uint16_t *)((int)param_2 + 0x18);
  _cfg_38.uStack_1e = (uint16_t)((int)(uint)*(ushort *)(param_3 + 0x16) >> 1);
  _cfg_38.uStack_1c = *(uint16_t *)(param_3 + 0x16);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  build_and_send_param_struct_1050584a((int)(*(uint32_t *)(param_1 + 0x24)),(int)(0),(void *)(iVar1),(int *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),0);
  _cfg_38.uStack_34 = *(uint32_t *)((int)param_2 + 0xc);
  _cfg_38.uStack_2c = *(uint32_t *)(param_3 + 0xc);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  build_and_send_param_struct_1050584a((int)(*(uint32_t *)(param_1 + 0x24)),(int)(0),(void *)(iVar1),(int *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  configure_timer_channel_state(*(uint32_t *)(param_1 + 0x24),0);
  return;
}

/* @k10d send_three_mmio_blocks_10504ad2 @ 0x10504ad2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Transmits three 4-byte data blocks from param_2 to a device via a control object in
 *   param_1.
 * summary:
 *   The function iterates three times, each time loading a 4-byte value from param_2
 *   (offsets 4, 8, 12) and a 2-byte tag from param_3/4/5. It calls
 *   imgp_b_program_and_start_104fe680 to prepare the data, eventflag_wai_flg to transmit
 *   it, and imgp_a_stop_and_reset to finalize. The first block's data is halved before
 *   transmission. The control object at param_1+0x28 is used for all operations.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void send_three_mmio_blocks_10504ad2(int param_1,int param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5)

{
  struct {
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_1c;
  int iVar1;
  uint32_t *puVar2;
  _cfg_1c.uStack_12 = 0;
  _cfg_1c.uStack_10 = 0;
  _cfg_1c.uStack_18 = *(uint16_t *)(param_2 + 0x10);
  _cfg_1c.uStack_14 = *(uint16_t *)(param_2 + 0x14);
  _cfg_1c.uStack_1c = *(uint32_t *)(param_2 + 4);
  _cfg_1c.uStack_16 = *(uint16_t *)(param_2 + 0x12);
  puVar2 = (uint32_t *)(param_1 + 0x2c);
  _cfg_1c.uStack_e = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  iVar1 = param_1 + 4;
  imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x28))),(void *)(iVar1),(uint32_t *)(&_cfg_1c.uStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  _cfg_1c.uStack_18 = (uint16_t)((int)(uint)*(ushort *)(param_2 + 0x10) >> 1);
  _cfg_1c.uStack_14 = (uint16_t)((int)(uint)*(ushort *)(param_2 + 0x14) >> 1);
  _cfg_1c.uStack_1c = *(uint32_t *)(param_2 + 8);
  _cfg_1c.uStack_e = param_4;
  imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x28))),(void *)(iVar1),(uint32_t *)(&_cfg_1c.uStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  _cfg_1c.uStack_1c = *(uint32_t *)(param_2 + 0xc);
  _cfg_1c.uStack_e = param_5;
  imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x28))),(void *)(iVar1),(uint32_t *)(&_cfg_1c.uStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  return;
}

/* @k10d send_three_mmio_blocks_10504c18 @ 0x10504c18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs and transmits three sequential data blocks via a helper function using
 *   fields from two parameter structs.
 * summary:
 *   The function extracts specific 16-bit and 32-bit fields from param_2 and param_3,
 *   packing them into local stack buffers. It then calls imgp_c_program_and_start_104fe5ce
 *   and imgp_a_program_and_start_104fe526 three times, each preceded by a call to
 *   eventflag_clr_flg and followed by eventflag_wai_flg and imgp_a_stop_and_reset,
 *   suggesting a repeated send/acknowledge pattern over a communication channel. The data
 *   includes values shifted right by 1 bit and constants like 0x20 and 0xffffffff.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void send_three_mmio_blocks_10504c18(int param_1,int param_2,int param_3)

{
  struct {
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_50;
  int iVar1;
  uint32_t *puVar2;
  _cfg_50.uStack_40 = 0;
  _cfg_50.uStack_3e = 0;
  _cfg_50.uStack_3c = 0;
  _cfg_50.uStack_3a = 0;
  _cfg_50.uStack_50 = *(uint32_t *)(param_2 + 4);
  _cfg_50.uStack_4c = *(uint32_t *)(param_3 + 4);
  _cfg_50.uStack_48 = *(uint16_t *)(param_3 + 0x10);
  _cfg_50.uStack_46 = *(uint16_t *)(param_3 + 0x12);
  _cfg_50.uStack_44 = *(uint16_t *)(param_2 + 0x14);
  _cfg_50.uStack_42 = *(uint16_t *)(param_3 + 0x14);
  puVar2 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  iVar1 = param_1 + 4;
  imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x28))),(void *)(iVar1),(uint32_t *)(&_cfg_50.uStack_50));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)(&_cfg_50.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  _cfg_50.uStack_38 = 1;
  _cfg_50.uStack_34 = *(uint32_t *)(param_2 + 8);
  _cfg_50.uStack_30 = *(uint32_t *)(param_3 + 8);
  _cfg_50.uStack_2c = (uint16_t)((int)(uint)*(ushort *)(param_3 + 0x10) >> 1);
  _cfg_50.uStack_2a = (uint16_t)((int)(uint)*(ushort *)(param_3 + 0x12) >> 1);
  _cfg_50.uStack_28 = (uint16_t)((int)(uint)*(ushort *)(param_2 + 0x14) >> 1);
  _cfg_50.uStack_24 = 0;
  _cfg_50.uStack_26 = (uint16_t)((int)(uint)*(ushort *)(param_3 + 0x14) >> 1);
  _cfg_50.uStack_22 = 0;
  _cfg_50.uStack_20 = 0;
  _cfg_50.uStack_1e = 0;
  _cfg_50.uStack_1c = 0;
  _cfg_50.uStack_1a = 0x20;
  _cfg_50.uStack_18 = 0x20;
  _cfg_50.uStack_14 = 0xffffffff;
  _cfg_50.uStack_10 = 0xaaaaaaaa;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x28))),(void *)(iVar1),(uint32_t *)(&_cfg_50.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)(&_cfg_50.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  _cfg_50.uStack_34 = *(uint32_t *)(param_2 + 0xc);
  _cfg_50.uStack_30 = *(uint32_t *)(param_3 + 0xc);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x28))),(void *)(iVar1),(uint32_t *)(&_cfg_50.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 4, (uint32_t *)(void *)(&_cfg_50.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 4);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  return;
}

/* @k10d cls_105d4f74_new @ 0x10504df6
 * name: verified (structural evidence: heap_alloc(0x50) when NULL; stores vtable 0x105d4f74; returns param_1)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4f74 (vtable 0x105d4f74, 0x50 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x50) when NULL; stores vtable 0x105d4f74; returns param_1
 * @end */

uint32_t * cls_105d4f74_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x50), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d4f74/*ROM*/;
    param_1[1] = 0x105d4fa4/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 8)));
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 0xe)));
  }
  return param_1;
}

/* @k10d cls_105d4f74_delete @ 0x10504e6e
 * name: verified (structural evidence: stores vtable 0x105d4f74 to *this; heap_free(this) under (param_2 & 1))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4f74 (vtable 0x105d4f74): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4f74 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d4f74": ignoring multiple overlapping fields */

void cls_105d4f74_delete(cls_105d4f74 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4f74 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4f74/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d4fa4/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x38,2);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x20,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_lookup_table @ 0x10504ed8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Populates object fields from a lookup table and triggers two virtual callbacks.
 * summary:
 *   The function retrieves a pointer via get_or_init_sram_buffer_104277bc and uses
 *   read_table_entry_field to fetch four values (indices 0xc3-0xc6) into the object at
 *   offsets 0xc-0x18. It then performs two virtual calls on an object referenced at offset
 *   0x1c, passing 0x80000011 and 0x80000012 as arguments. Finally, it calls
 *   forward_three_args_to_helper_10459edc on two sub-objects at offsets 0x24 and 0x3c. The
 *   specific camera subsystem is not identifiable from the provided callees or constants.
 * @end */

/* WARNING: Struct "cls_105d4f74": ignoring multiple overlapping fields */

uint32_t initialize_object_from_lookup_table(cls_105d4f74 *param_1)

{
  void *pvVar1;
  void *puVar2;
  uint32_t uVar3;
  int iVar4;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xc3);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)service_registry_lookup(pvVar1,0xc4);
  ((uint32_t *)&(param_1->field_0x4))[3] = (uint32_t)(puVar2);
  uVar3 = service_registry_lookup(pvVar1,0xc5);
  param_1->field_0x14 = uVar3;
  uVar3 = service_registry_lookup(pvVar1,0xc6);
  param_1->field_0x18 = uVar3;
  iVar4 = *(int *)(param_1->field_0x1c + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x1c + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,&param_1->field_0x4,0x80000011/*SDRAM*/)
  ;
  iVar4 = *(int *)(param_1->field_0x1c + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x1c + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,&param_1->field_0x4,0x80000012/*SDRAM*/)
  ;
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x20))[1]), 1, 1);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x38))[1]), 1, 1);
  return 1;
}

/* @k10d virtual_slot3_init @ 0x10504f94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Calls a helper to obtain a pointer, passes it to a second helper with constants 4 and
 *   0, and returns 1.
 * summary:
 *   This function is virtual method slot 3 of class cls_105d4f74. It calls
 *   get_or_init_singleton_object_1051d40e to retrieve a pointer, then calls
 *   update_camera_state_flags with that pointer and the integer arguments 4 and 0. It
 *   unconditionally returns 1. The specific roles of the callees are unknown, so the
 *   behavior is described mechanically.
 * @end */

uint32_t virtual_slot3_init(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,4,0);
  return 1;
}

/* @k10d invoke_virtual_slot_4_on_nested_object_10504fb0 @ 0x10504fb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d4f74": ignoring multiple overlapping fields */

void invoke_virtual_slot_4_on_nested_object_10504fb0(cls_105d4f74 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x1c + 4);
  (((vtbl_entry*)(iVar1))[4].fn)
            (param_1->field_0x1c + 4 + (int)((vtbl_entry*)(iVar1))[4].adj,&param_1->field_0x4);
  return;
}

/* @k10d rescon_done_to_events @ 0x10504fd4
 * name: verified (structural evidence: d313: decompile; runtime 4 calls with the model, waking task 14)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Turn resolution-converter events into client events: 0x80000011 bit 0x8000 -> 0x300001,
 *   0x80000012 bit 0x8000 -> 0x300002.
 * summary:
 *   VERIFIED: d313: decompile; runtime 4 calls with the model, waking task 14
 * @end */

/* WARNING: Struct "cls_105d4f74": ignoring multiple overlapping fields */

uint32_t rescon_done_to_events(cls_105d4f74 *param_1,int param_2,uint param_3)

{
  if (param_2 == -0x7fffffef) {
    if ((param_3 & 0x8000) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)&param_1->field_0x20,0x300001,0);
    }
  }
  else if ((param_2 == -0x7fffffee) && ((param_3 & 0x8000) != 0)) {
    async_listener_slot_notify((AsyncListenerSlot *)(void *)&param_1->field_0x38,0x300002,0);
  }
  return 0;
}

/* @k10d configure_sensor_readout_params_10505030 @ 0x10505030
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void configure_sensor_readout_params_10505030(int param_1,int param_2,void *param_3,uint32_t *param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  int iVar9;
  uint32_t uVar10;
  int iVar11;
  int iVar12;
  uint16_t *puVar13_h;
  uint32_t auStack_2c[1];
  
  
  puVar13_h = (uint16_t *)auStack_2c;
  iVar7 = read_struct_field_by_flag_10506006(param_1,param_2);
  uVar8 = read_struct_field_by_flag_10506012(param_1,param_2);
  uVar10 = 2;
  iVar12 = 0;
  switch(*param_4) {
  case 0:
    uVar10 = 0;
    iVar12 = 0x80;
    goto switchD_1050506e_default;
  case 1:
    uVar10 = 0;
    iVar12 = 0xc0;
    goto switchD_1050506e_default;
  case 2:
    uVar10 = 2;
    iVar12 = 0;
    goto switchD_1050506e_default;
  case 3:
    uVar10 = 4;
    iVar12 = 2;
    goto switchD_1050506e_default;
  case 4:
    uVar10 = 4;
    iVar12 = 4;
    goto switchD_1050506e_default;
  case 5:
    uVar10 = 4;
    iVar12 = 5;
    goto switchD_1050506e_default;
  case 6:
    uVar10 = 6;
    iVar12 = 3;
    goto switchD_1050506e_default;
  case 7:
    uVar10 = 6;
    iVar12 = 1;
    goto switchD_1050506e_default;
  case 8:
    uVar10 = 0x28;
    break;
  case 9:
    uVar10 = 0x48;
    break;
  case 10:
    uVar10 = 0x68;
    goto LAB_105050e8;
  case 0xb:
    uVar10 = 0x38;
    break;
  case 0xc:
    uVar10 = 0x58;
    break;
  case 0xd:
    uVar10 = 0x78;
    goto LAB_105050e8;
  case 0xe:
    uVar10 = 0x2a;
    break;
  case 0xf:
    uVar10 = 0x4a;
    break;
  case 0x10:
    uVar10 = 0x6a;
    goto LAB_105050e8;
  case 0x11:
    uVar10 = 0x3a;
    break;
  case 0x12:
    uVar10 = 0x5a;
    break;
  case 0x13:
    uVar10 = 0x7a;
    goto LAB_105050e8;
  case 0x14:
    uVar10 = 0x2c;
    break;
  case 0x15:
    uVar10 = 0x4c;
    break;
  case 0x16:
    uVar10 = 0x6c;
    goto LAB_105050e8;
  case 0x17:
    uVar10 = 0x3c;
    break;
  case 0x18:
    uVar10 = 0x5c;
    break;
  case 0x19:
    uVar10 = 0x7c;
LAB_105050e8:
    iVar12 = 7;
  default:
    goto switchD_1050506e_default;
  }
  iVar12 = 6;
switchD_1050506e_default:
  prime_isp_sub2820_set_mode_bits((PrimeIspSub2820Driver *)(uintptr_t)iVar7,uVar10);
  prime_isp_sub28b4_set_mode_bits((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),iVar12);
  prime_isp_sub2820_set_ctrl_bit0((PrimeIspSub2820Driver *)(uintptr_t)iVar7,*(uint8_t *)(param_4 + 1));
  prime_isp_sub2820_set_stride_dim0((PrimeIspSub2820Driver *)(uintptr_t)iVar7,*(uint16_t *)((int)param_4 + 10),*(uint16_t *)(param_4 + 3));
  prime_isp_sub2820_set_stride_dim1((PrimeIspSub2820Driver *)(uintptr_t)iVar7,*(uint16_t *)((int)param_4 + 6),*(uint16_t *)(param_4 + 2));
  prime_isp_sub2820_set_addr0_lo((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[8]);
  prime_isp_sub2820_set_addr1_lo((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[9]);
  prime_isp_sub2820_set_addr2_lo((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[10]);
  prime_isp_sub2820_set_addr3_lo((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[0xb]);
  prime_isp_sub2820_set_addr0_hi((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[4]);
  prime_isp_sub2820_set_addr1_hi((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[5]);
  prime_isp_sub2820_set_addr2_hi((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[6]);
  prime_isp_sub2820_set_addr3_hi((PrimeIspSub2820Driver *)(uintptr_t)iVar7,param_4[7]);
  prime_isp_sub28b4_set_ctrl_bit5((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),0);
  prime_isp_sub28b4_set_reg_02((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x32));
  prime_isp_sub28b4_set_reg_04((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)(param_4 + 0xc));
  prime_isp_sub28b4_set_reg_06((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x36));
  prime_isp_sub28b4_set_reg_08((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)(param_4 + 0xd));
  prime_isp_sub28b4_set_reg_0a((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x3a));
  prime_isp_sub28b4_set_reg_0c((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)(param_4 + 0xe));
  prime_isp_sub28b4_set_ch0_mode_16((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint8_t *)(param_4 + 0xf),*(uint16_t *)(param_4 + 0x10));
  prime_isp_sub28b4_set_ch1_mode_16((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint8_t *)((int)param_4 + 0x3d),*(uint16_t *)((int)param_4 + 0x42));
  prime_isp_sub28b4_set_ch2_mode_16((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint8_t *)((int)param_4 + 0x3e),*(uint16_t *)(param_4 + 0x11));
  prime_isp_sub28b4_set_ch3_mode_16((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint8_t *)((int)param_4 + 0x3f),*(uint16_t *)((int)param_4 + 0x46));
  iVar11 = param_4[0x12];
  if (iVar11 != 0) {
    iVar9 = prime_isp_sub28b4_lut_addr_400((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8));
    iVar4 = 0;
    iVar6 = 0x3f;
    do {
      *(uint8_t *)(iVar4 + iVar9) = *(uint8_t *)(iVar4 + iVar11);
      *(uint8_t *)(iVar4 + 1 + iVar9) = *(uint8_t *)(iVar4 + 1 + iVar11);
      iVar5 = iVar4 + 3;
      *(uint8_t *)(iVar4 + 2 + iVar9) = *(uint8_t *)(iVar4 + 2 + iVar11);
      iVar4 = iVar4 + 4;
      iVar6 = iVar6 + -1;
      *(uint8_t *)(iVar5 + iVar9) = *(uint8_t *)(iVar5 + iVar11);
    } while (-1 < iVar6);
  }
  iVar11 = param_4[0x13];
  if (iVar11 != 0) {
    iVar9 = prime_isp_sub28b4_lut_addr_500((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8));
    iVar4 = 0;
    iVar6 = 0x3f;
    do {
      *(uint8_t *)(iVar4 + iVar9) = *(uint8_t *)(iVar4 + iVar11);
      *(uint8_t *)(iVar4 + 1 + iVar9) = *(uint8_t *)(iVar4 + 1 + iVar11);
      iVar5 = iVar4 + 3;
      *(uint8_t *)(iVar4 + 2 + iVar9) = *(uint8_t *)(iVar4 + 2 + iVar11);
      iVar4 = iVar4 + 4;
      iVar6 = iVar6 + -1;
      *(uint8_t *)(iVar5 + iVar9) = *(uint8_t *)(iVar5 + iVar11);
    } while (-1 < iVar6);
  }
  iVar11 = param_4[0x14];
  if (iVar11 != 0) {
    iVar9 = prime_isp_sub28b4_lut_addr_600((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8));
    iVar4 = 0;
    iVar6 = 0x3f;
    do {
      *(uint8_t *)(iVar4 + iVar9) = *(uint8_t *)(iVar4 + iVar11);
      *(uint8_t *)(iVar4 + 1 + iVar9) = *(uint8_t *)(iVar4 + 1 + iVar11);
      iVar5 = iVar4 + 3;
      *(uint8_t *)(iVar4 + 2 + iVar9) = *(uint8_t *)(iVar4 + 2 + iVar11);
      iVar4 = iVar4 + 4;
      iVar6 = iVar6 + -1;
      *(uint8_t *)(iVar5 + iVar9) = *(uint8_t *)(iVar5 + iVar11);
    } while (-1 < iVar6);
  }
  iVar11 = param_4[0x15];
  if (iVar11 != 0) {
    iVar9 = prime_isp_sub28b4_lut_addr_700((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8));
    iVar4 = 0;
    iVar6 = 0x3f;
    do {
      *(uint8_t *)(iVar4 + iVar9) = *(uint8_t *)(iVar4 + iVar11);
      *(uint8_t *)(iVar4 + 1 + iVar9) = *(uint8_t *)(iVar4 + 1 + iVar11);
      iVar5 = iVar4 + 3;
      *(uint8_t *)(iVar4 + 2 + iVar9) = *(uint8_t *)(iVar4 + 2 + iVar11);
      iVar4 = iVar4 + 4;
      iVar6 = iVar6 + -1;
      *(uint8_t *)(iVar5 + iVar9) = *(uint8_t *)(iVar5 + iVar11);
    } while (-1 < iVar6);
  }
  prime_isp_sub28b4_set_reg_28((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)(param_4 + 0x16));
  prime_isp_sub28b4_set_reg_20((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x5a));
  prime_isp_sub28b4_set_reg_22((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)(param_4 + 0x17));
  prime_isp_sub28b4_set_reg_24((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x5e));
  prime_isp_sub28b4_set_reg_26((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)(param_4 + 0x18));
  prime_isp_sub28b4_set_pair_30((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x62),*(uint16_t *)(param_4 + 0x19));
  prime_isp_sub28b4_set_pair_34((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x66),*(uint16_t *)(param_4 + 0x1a));
  prime_isp_sub28b4_set_reg_58((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),*(uint16_t *)((int)param_4 + 0x6a));
  uVar1 = *(ushort *)(param_4 + 0x1b);
  uVar2 = *(ushort *)((int)param_4 + 0x6e);
  uVar3 = *(ushort *)(param_4 + 0x1c);
  puVar13_h[1] = *(uint16_t *)((int)param_4 + 0x72);
  prime_isp_sub2820_set_plane_sel((PrimeIspSub2820Driver *)(uintptr_t)iVar7,uVar1,uVar2,uVar3,puVar13_h[1]);
  /* stock: jump table 0x105d5034 indexed by iVar12 - 2; every case then joins the common tail */
  if (param_4[0x1d] != 0) {
    switch (iVar12) {
    case 2:
    case 4:
    case 5:
      prime_isp_sub28b4_set_matrix_9((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),(ushort *)param_4[0x1d]);
      break;
    case 6:
      prime_isp_sub28b4_set_matrix_12((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),(ushort *)param_4[0x1d]);
      break;
    case 3:
    case 7:
      prime_isp_sub28b4_set_matrix_16((PrimeIspSub28b4Driver *)(uintptr_t)(uVar8),(ushort *)param_4[0x1d]);
      break;
    default:
      break;
    }
  }
  set_object_mode_flags((int)(param_1),(int)(param_2),(uint32_t)(param_3));
  return;
}

/* @k10d build_sensor_readout_params @ 0x10505428
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Computes sensor readout geometry (start offsets, dimensions, stride) from a config
 *   struct and passes it to a readout driver.
 * summary:
 *   The function branches on param_2 to select a base offset (0x20 or 0x38) and a flag bit
 *   (1 or 2) for a companion chip command via update_camera_state_flags. It then parses
 *   param_4 to calculate horizontal and vertical start positions, dimensions, and stride
 *   values, applying clamping logic based on a mode flag (iVar4==3). The resulting
 *   parameters are packed into a stack structure and passed to
 *   configure_sensor_readout_params_10505030, which likely initiates the sensor readout or
 *   configuration.
 * @end */

void build_sensor_readout_params(int param_1,int param_2,void *param_3,int *param_4)

{
  struct {
    uint32_t uStack_80;
    uint8_t uStack_7c;
    uint16_t uStack_7a;
    uint16_t uStack_78;
    uint16_t uStack_76;
    uint16_t uStack_74;
    int iStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    int iStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint8_t uStack_44;
    uint8_t uStack_43;
    uint8_t uStack_42;
    uint8_t uStack_41;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    int iStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    short sStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_80;
  bool bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  void *pvVar5;
  uint uVar6;
  uint uVar7;
  uint uStack_90;
  uint uStack_8c;
  if (param_2 == 0) {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x20),param_3);
    pvVar5 = (void *)get_or_init_singleton_object_1051d40e();
    uVar6 = read_bounded_array_element_1051d696(pvVar5,4);
    uVar6 = uVar6 | 1;
  }
  else {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x38),param_3);
    pvVar5 = (void *)get_or_init_singleton_object_1051d40e();
    uVar6 = read_bounded_array_element_1051d696(pvVar5,4);
    uVar6 = uVar6 | 2;
  }
  update_camera_state_flags(pvVar5,4,uVar6);
  iVar4 = *param_4;
  bVar1 = false;
  if (iVar4 == 1) {
    _cfg_80.uStack_80 = 0;
  }
  else if (iVar4 == 2) {
    _cfg_80.uStack_80 = 1;
  }
  else if (iVar4 == 3) {
    _cfg_80.uStack_80 = 7;
    bVar1 = true;
  }
  else {
    _cfg_80.uStack_80 = 2;
  }
  _cfg_80.uStack_7c = 0;
  _cfg_80.uStack_7a = *(uint16_t *)(param_4 + 2);
  _cfg_80.uStack_78 = 0;
  _cfg_80.uStack_76 = *(uint16_t *)(param_4 + 5);
  _cfg_80.uStack_74 = 0;
  _cfg_80.uStack_6c = 0;
  _cfg_80.iStack_70 = (uint)*(ushort *)(param_4 + 2) * (uint)*(ushort *)(param_4 + 7) + param_4[1] +
              (uint)*(ushort *)((int)param_4 + 0x1a);
  _cfg_80.uStack_68 = 0;
  _cfg_80.uStack_64 = 0;
  _cfg_80.uStack_5c = 0;
  _cfg_80.uStack_58 = 0;
  _cfg_80.iStack_60 = (uint)*(ushort *)(param_4 + 5) * (uint)*(ushort *)(param_4 + 8) + param_4[4] +
              (uint)*(ushort *)((int)param_4 + 0x1e);
  _cfg_80.uStack_54 = 0;
  if (bVar1) {
    uStack_90 = 0x100;
    uStack_8c = 0x100;
  }
  else {
    uStack_90 = 0;
    uStack_8c = 0;
  }
  uVar6 = (uint)*(ushort *)(param_4 + 2) * (uint)*(ushort *)(param_4 + 7) + param_4[1] +
          (uint)*(ushort *)((int)param_4 + 0x1a);
  uVar6 = uVar6 - (uVar6 & 0xfffffff0);
  if (uVar6 != 0) {
    uStack_90 = (uVar6 & 0xff) << 8;
  }
  if (*(char *)(param_4 + 0xb) != '\0') {
    uStack_90 = uStack_90 + 0x80;
  }
  if (*(char *)((int)param_4 + 0x2d) != '\0') {
    uStack_8c = uStack_8c + 0x80;
  }
  if (bVar1) {
    if (uStack_8c < 0x100) {
      uStack_8c = 0x100;
    }
    else if (0x1ff < uStack_8c) {
      uStack_8c = 0x1ff;
    }
    if (uStack_90 < 0x100) {
      uStack_90 = 0x100;
    }
    else if (0xfff < uStack_90) {
      uStack_90 = 0xfff;
    }
  }
  else {
    if (0xff < uStack_8c) {
      uStack_8c = 0xff;
    }
    if (0xfff < uStack_90) {
      uStack_90 = 0xfff;
    }
  }
  _cfg_80.uStack_50 = (uint16_t)uStack_90;
  _cfg_80.uStack_4e = (uint16_t)uStack_8c;
  _cfg_80.uStack_4c = *(uint16_t *)((int)param_4 + 0x16);
  _cfg_80.uStack_4a = *(uint16_t *)(param_4 + 6);
  uVar6 = ((uint)*(ushort *)((int)param_4 + 10) << 8) / (uint)*(ushort *)((int)param_4 + 0x16);
  uVar7 = ((uint)*(ushort *)(param_4 + 3) << 8) / (uint)*(ushort *)(param_4 + 6);
  if (bVar1) {
    iVar4 = 0x180;
  }
  else {
    iVar4 = 0;
  }
  while (uVar6 = uVar6 & 0xffff,
        (uint)*(ushort *)((int)param_4 + 10) <=
        uVar6 * (*(ushort *)((int)param_4 + 0x16) - 1) + uStack_90 + iVar4 >> 8) {
    uVar6 = uVar6 - 1;
  }
  while (uVar7 = uVar7 & 0xffff,
        (uint)*(ushort *)(param_4 + 3) <=
        uVar7 * (*(ushort *)(param_4 + 6) - 1) + uStack_8c + iVar4 >> 8) {
    uVar7 = uVar7 - 1;
  }
  uVar3 = uVar6;
  if ((*(char *)(param_4 + 9) != '\0') && (uVar3 = uVar7, uVar6 < uVar7)) {
    uVar7 = uVar6;
    uVar3 = uVar6;
  }
  _cfg_80.uStack_48 = (uint16_t)uVar3;
  _cfg_80.uStack_46 = (uint16_t)uVar7;
  if (*(char *)((int)param_4 + 0x2e) == '\0') {
    *(uint16_t *)(param_4 + 0xc) = _cfg_80.uStack_50;
    *(uint16_t *)((int)param_4 + 0x32) = _cfg_80.uStack_4e;
  }
  else {
    _cfg_80.uStack_50 = *(uint16_t *)(param_4 + 0xc);
    _cfg_80.uStack_4e = *(uint16_t *)((int)param_4 + 0x32);
  }
  if (*(char *)(param_4 + 0xd) == '\0') {
    *(uint16_t *)((int)param_4 + 0x36) = _cfg_80.uStack_48;
    *(uint16_t *)(param_4 + 0xe) = _cfg_80.uStack_46;
  }
  else {
    _cfg_80.uStack_48 = *(uint16_t *)((int)param_4 + 0x36);
    _cfg_80.uStack_46 = *(uint16_t *)(param_4 + 0xe);
  }
  _cfg_80.uStack_44 = *(uint8_t *)((int)param_4 + 0x25);
  _cfg_80.uStack_43 = 0;
  _cfg_80.uStack_42 = 0;
  _cfg_80.uStack_41 = 0;
  _cfg_80.uStack_40 = 0;
  _cfg_80.uStack_3e = 0;
  _cfg_80.uStack_3c = 0;
  _cfg_80.uStack_3a = 0;
  _cfg_80.iStack_38 = param_4[10];
  _cfg_80.uStack_34 = 0;
  _cfg_80.uStack_30 = 0;
  _cfg_80.uStack_2c = 0;
  uVar2 = *(short *)(param_4 + 5) * *(short *)(param_4 + 8) + (short)param_4[4] +
          *(short *)((int)param_4 + 0x1e);
  _cfg_80.sStack_28 = uVar2 - (uVar2 & 0xfff0);
  _cfg_80.uStack_26 = *(uint16_t *)((int)param_4 + 0x22);
  _cfg_80.uStack_24 = 0;
  _cfg_80.uStack_22 = 0;
  _cfg_80.uStack_20 = 0;
  _cfg_80.uStack_1e = 0;
  _cfg_80.uStack_1c = 0;
  _cfg_80.uStack_1a = 0;
  _cfg_80.uStack_18 = 0;
  _cfg_80.uStack_16 = 0;
  _cfg_80.uStack_14 = 0;
  _cfg_80.uStack_12 = 0;
  _cfg_80.uStack_10 = 0;
  _cfg_80.uStack_e = 0;
  _cfg_80.uStack_c = 0;
  configure_sensor_readout_params_10505030(param_1,param_2,param_3,&_cfg_80.uStack_80);
  return;
}

/* @k10d build_and_send_param_struct_1050584a @ 0x1050584a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs a large stack-allocated structure from input parameters and passes it to a
 *   helper function.
 * summary:
 *   The function calculates an offset based on param_2 and calls set_pointer_and_clear_flag
 *   to initialize a header at that location. It then populates a stack structure with
 *   values derived from param_4, including arithmetic operations on short integers and
 *   direct copies. Finally, it passes this structure to
 *   configure_sensor_readout_params_10505030 along with the original parameters.
 * @end */

void build_and_send_param_struct_1050584a(int param_1,int param_2,void *param_3,int *param_4)

{
  struct {
    uint32_t uStack_80;
    uint8_t uStack_7c;
    uint16_t uStack_7a;
    uint16_t uStack_78;
    uint16_t uStack_76;
    uint16_t uStack_74;
    int iStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    int iStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint8_t uStack_44;
    uint8_t uStack_43;
    uint8_t uStack_42;
    uint8_t uStack_41;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    int iStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    short sStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    int iStack_c;
  } _cfg_80;
  ushort uVar1;
  int iVar2;
  if (param_2 == 0) {
    iVar2 = 0x20;
  }
  else {
    iVar2 = 0x38;
  }
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(iVar2 + param_1),param_3);
  if (*param_4 == 0) {
    _cfg_80.uStack_80 = 3;
  }
  else {
    _cfg_80.uStack_80 = 6;
  }
  _cfg_80.uStack_7c = 0;
  _cfg_80.uStack_7a = *(uint16_t *)(param_4 + 2);
  _cfg_80.uStack_78 = 0;
  _cfg_80.uStack_76 = *(uint16_t *)(param_4 + 4);
  _cfg_80.uStack_74 = 0;
  _cfg_80.uStack_6c = 0;
  _cfg_80.iStack_70 = (uint)*(ushort *)(param_4 + 2) * (uint)*(ushort *)(param_4 + 6) + param_4[1] +
              (uint)*(ushort *)((int)param_4 + 0x16);
  _cfg_80.uStack_68 = 0;
  _cfg_80.uStack_64 = 0;
  _cfg_80.uStack_5c = 0;
  _cfg_80.iStack_60 = (uint)*(ushort *)(param_4 + 4) * (uint)*(ushort *)(param_4 + 7) + param_4[3] +
              (uint)*(ushort *)((int)param_4 + 0x1a);
  _cfg_80.uStack_58 = 0;
  _cfg_80.uStack_54 = 0;
  if (*param_4 == 0) {
    if ((*(short *)((int)param_4 + 0x12) == *(short *)(param_4 + 2)) &&
       (*(short *)((int)param_4 + 0x12) == *(short *)(param_4 + 4))) {
      _cfg_80.uStack_50 = 0;
      _cfg_80.uStack_4e = 0;
    }
    else {
      _cfg_80.uStack_50 = 0x100;
      _cfg_80.uStack_4e = 0x100;
    }
  }
  else {
    _cfg_80.uStack_50 = 0x180;
    _cfg_80.uStack_4e = 0x180;
  }
  _cfg_80.uStack_4c = *(uint16_t *)((int)param_4 + 0x12);
  _cfg_80.uStack_4a = *(uint16_t *)(param_4 + 5);
  _cfg_80.uStack_48 = 0x100;
  _cfg_80.uStack_46 = 0x100;
  _cfg_80.uStack_44 = *(uint8_t *)((int)param_4 + 0x26);
  _cfg_80.uStack_43 = 0;
  _cfg_80.uStack_42 = 0;
  _cfg_80.uStack_41 = 0;
  _cfg_80.uStack_40 = 0;
  _cfg_80.uStack_3e = 0;
  _cfg_80.uStack_3c = 0;
  _cfg_80.uStack_3a = 0;
  _cfg_80.iStack_38 = param_4[10];
  _cfg_80.uStack_34 = 0;
  _cfg_80.uStack_30 = 0;
  _cfg_80.uStack_2c = 0;
  uVar1 = *(short *)(param_4 + 4) * *(short *)(param_4 + 7) + (short)param_4[3] +
          *(short *)((int)param_4 + 0x1a);
  _cfg_80.sStack_28 = uVar1 - (uVar1 & 0xfff0);
  _cfg_80.uStack_26 = *(uint16_t *)(param_4 + 9);
  _cfg_80.uStack_24 = 0;
  _cfg_80.uStack_22 = 0;
  _cfg_80.uStack_20 = 0;
  _cfg_80.uStack_1e = 0;
  _cfg_80.uStack_1c = 0;
  _cfg_80.uStack_1a = 0;
  _cfg_80.uStack_18 = 0;
  _cfg_80.uStack_16 = 0;
  _cfg_80.uStack_14 = 0;
  _cfg_80.uStack_12 = 0;
  _cfg_80.uStack_10 = 0;
  _cfg_80.uStack_e = 0;
  _cfg_80.iStack_c = param_4[8];
  configure_sensor_readout_params_10505030(param_1,param_2,param_3,&_cfg_80.uStack_80);
  return;
}

/* @k10d build_and_send_param_struct_10505a10 @ 0x10505a10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs a large stack-based parameter structure from input fields and passes it to a
 *   helper function.
 * summary:
 *   The function calculates a size offset (0x20 or 0x38) based on param_2 and calls
 *   set_pointer_and_clear_flag with a pointer to param_1 plus that offset. It then
 *   populates a large local structure (starting at _cfg_80.uStack_80) with values derived from
 *   param_4, including arithmetic operations on 16-bit fields (likely dimensions or
 *   offsets) and direct copies of other fields. Finally, it calls
 *   configure_sensor_readout_params_10505030 with param_1, param_2, param_3, and a pointer
 *   to this constructed structure. The specific camera subsystem is not identifiable from
 *   the mechanical operations alone.
 * @end */

void build_and_send_param_struct_10505a10(int param_1,int param_2,void *param_3,int *param_4)

{
  struct {
    uint32_t uStack_80;
    uint8_t uStack_7c;
    uint16_t uStack_7a;
    uint16_t uStack_78;
    uint16_t uStack_76;
    uint16_t uStack_74;
    int iStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    int iStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint8_t uStack_44;
    uint8_t uStack_43;
    uint8_t uStack_42;
    uint8_t uStack_41;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    int iStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    short sStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    int iStack_c;
  } _cfg_80;
  ushort uVar1;
  int iVar2;
  if (param_2 == 0) {
    iVar2 = 0x20;
  }
  else {
    iVar2 = 0x38;
  }
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(iVar2 + param_1),param_3);
  if (*param_4 == 0) {
    _cfg_80.uStack_80 = 4;
  }
  else {
    _cfg_80.uStack_80 = 5;
  }
  _cfg_80.uStack_7c = 0;
  _cfg_80.uStack_7a = *(uint16_t *)(param_4 + 2);
  _cfg_80.uStack_78 = 0;
  _cfg_80.uStack_76 = *(uint16_t *)(param_4 + 4);
  _cfg_80.uStack_74 = 0;
  _cfg_80.uStack_6c = 0;
  _cfg_80.iStack_70 = (uint)*(ushort *)(param_4 + 2) * (uint)*(ushort *)(param_4 + 6) + param_4[1] +
              (uint)*(ushort *)((int)param_4 + 0x16);
  _cfg_80.uStack_68 = 0;
  _cfg_80.uStack_64 = 0;
  _cfg_80.iStack_60 = (uint)*(ushort *)(param_4 + 4) * (uint)*(ushort *)(param_4 + 7) + param_4[3] +
              (uint)*(ushort *)((int)param_4 + 0x1a);
  _cfg_80.uStack_5c = 0;
  _cfg_80.uStack_58 = 0;
  _cfg_80.uStack_54 = 0;
  _cfg_80.uStack_50 = 0x100;
  _cfg_80.uStack_4e = 0x100;
  if (((*param_4 == 0) &&
      (_cfg_80.uStack_50 = 0x100, _cfg_80.uStack_4e = 0x100,
      *(short *)((int)param_4 + 0x12) == *(short *)(param_4 + 2))) &&
     (*(short *)((int)param_4 + 0x12) == *(short *)(param_4 + 4))) {
    _cfg_80.uStack_50 = 0;
    _cfg_80.uStack_4e = 0;
  }
  _cfg_80.uStack_4c = *(uint16_t *)((int)param_4 + 0x12);
  _cfg_80.uStack_4a = *(uint16_t *)(param_4 + 5);
  _cfg_80.uStack_48 = 0x100;
  _cfg_80.uStack_46 = 0x100;
  _cfg_80.uStack_44 = *(uint8_t *)(param_4 + 0xc);
  _cfg_80.uStack_43 = 0;
  _cfg_80.uStack_42 = 0;
  _cfg_80.uStack_41 = 0;
  _cfg_80.uStack_40 = 0;
  _cfg_80.uStack_3e = 0;
  _cfg_80.uStack_3c = 0;
  _cfg_80.uStack_3a = 0;
  _cfg_80.iStack_38 = param_4[0xd];
  _cfg_80.uStack_34 = 0;
  _cfg_80.uStack_30 = 0;
  _cfg_80.uStack_2c = 0;
  uVar1 = *(short *)(param_4 + 4) * *(short *)(param_4 + 7) + (short)param_4[3] +
          *(short *)((int)param_4 + 0x1a);
  _cfg_80.sStack_28 = uVar1 - (uVar1 & 0xfff0);
  _cfg_80.uStack_26 = *(uint16_t *)(param_4 + 9);
  _cfg_80.uStack_24 = 0;
  _cfg_80.uStack_22 = 0;
  _cfg_80.uStack_20 = 0;
  _cfg_80.uStack_1e = *(uint16_t *)((int)param_4 + 0x26);
  _cfg_80.uStack_1c = *(uint16_t *)(param_4 + 10);
  _cfg_80.uStack_1a = *(uint16_t *)((int)param_4 + 0x2a);
  _cfg_80.uStack_18 = *(uint16_t *)(param_4 + 0xb);
  _cfg_80.uStack_16 = *(uint16_t *)((int)param_4 + 0x2e);
  _cfg_80.uStack_14 = 0;
  _cfg_80.uStack_12 = 0;
  _cfg_80.uStack_10 = 0;
  _cfg_80.uStack_e = 0;
  _cfg_80.iStack_c = param_4[8];
  configure_sensor_readout_params_10505030(param_1,param_2,param_3,&_cfg_80.uStack_80);
  return;
}

/* @k10d build_and_send_structured_packet @ 0x10505be0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs a 0x80-byte packet from a source struct and sends it via a helper function.
 * summary:
 *   The function initializes a local stack buffer with a command ID derived from *param_4
 *   (mapping 0-17 to 8-25). It populates the buffer with fields from param_4, including
 *   calculated offsets and copied values. It calls set_pointer_and_clear_flag to initialize
 *   part of the structure at param_1 + offset, then calls
 *   configure_sensor_readout_params_10505030 with the base address, size/type, context, and
 *   the constructed buffer.
 * @end */

void build_and_send_structured_packet(int param_1,int param_2,void *param_3,uint32_t *param_4)

{
  struct {
    uint32_t uStack_80;
    uint8_t uStack_7c;
    uint16_t uStack_7a;
    uint16_t uStack_78;
    uint16_t uStack_76;
    uint16_t uStack_74;
    int iStack_70;
    int iStack_6c;
    int iStack_68;
    int iStack_64;
    int iStack_60;
    int iStack_5c;
    int iStack_58;
    int iStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint8_t uStack_44;
    uint8_t uStack_43;
    uint8_t uStack_42;
    uint8_t uStack_41;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    short sStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_80;
  ushort uVar1;
  int iVar2;
  if (param_2 == 0) {
    iVar2 = 0x20;
  }
  else {
    iVar2 = 0x38;
  }
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(iVar2 + param_1),param_3);
  _cfg_80.uStack_80 = 2;
  switch(*param_4) {
  case 0:
    _cfg_80.uStack_80 = 8;
    break;
  case 1:
    _cfg_80.uStack_80 = 9;
    break;
  case 2:
    _cfg_80.uStack_80 = 10;
    break;
  case 3:
    _cfg_80.uStack_80 = 0xb;
    break;
  case 4:
    _cfg_80.uStack_80 = 0xc;
    break;
  case 5:
    _cfg_80.uStack_80 = 0xd;
    break;
  case 6:
    _cfg_80.uStack_80 = 0xe;
    break;
  case 7:
    _cfg_80.uStack_80 = 0xf;
    break;
  case 8:
    _cfg_80.uStack_80 = 0x10;
    break;
  case 9:
    _cfg_80.uStack_80 = 0x11;
    break;
  case 10:
    _cfg_80.uStack_80 = 0x12;
    break;
  case 0xb:
    _cfg_80.uStack_80 = 0x13;
    break;
  case 0xc:
    _cfg_80.uStack_80 = 0x14;
    break;
  case 0xd:
    _cfg_80.uStack_80 = 0x15;
    break;
  case 0xe:
    _cfg_80.uStack_80 = 0x16;
    break;
  case 0xf:
    _cfg_80.uStack_80 = 0x17;
    break;
  case 0x10:
    _cfg_80.uStack_80 = 0x18;
    break;
  case 0x11:
    _cfg_80.uStack_80 = 0x19;
  }
  _cfg_80.uStack_7c = 0;
  _cfg_80.uStack_7a = *(uint16_t *)(param_4 + 9);
  _cfg_80.uStack_78 = *(uint16_t *)((int)param_4 + 0x26);
  _cfg_80.uStack_76 = *(uint16_t *)(param_4 + 10);
  _cfg_80.uStack_74 = *(uint16_t *)((int)param_4 + 0x2a);
  _cfg_80.iStack_70 = (uint)*(ushort *)(param_4 + 9) * (uint)*(ushort *)((int)param_4 + 0x32) + param_4[1] +
              (uint)*(ushort *)(param_4 + 0xc);
  _cfg_80.iStack_6c = (uint)*(ushort *)(param_4 + 9) * (uint)*(ushort *)((int)param_4 + 0x32) + param_4[2] +
              (uint)*(ushort *)(param_4 + 0xc);
  _cfg_80.iStack_68 = (uint)*(ushort *)(param_4 + 9) * (uint)*(ushort *)((int)param_4 + 0x32) + param_4[3] +
              (uint)*(ushort *)(param_4 + 0xc);
  _cfg_80.iStack_64 = (uint)*(ushort *)(param_4 + 9) * (uint)*(ushort *)((int)param_4 + 0x32) + param_4[4] +
              (uint)*(ushort *)(param_4 + 0xc);
  _cfg_80.iStack_60 = (uint)*(ushort *)(param_4 + 10) * (uint)*(ushort *)((int)param_4 + 0x36) + param_4[5]
              + (uint)*(ushort *)(param_4 + 0xd);
  _cfg_80.iStack_5c = (uint)*(ushort *)(param_4 + 10) * (uint)*(ushort *)((int)param_4 + 0x36) + param_4[6]
              + (uint)*(ushort *)(param_4 + 0xd);
  _cfg_80.iStack_58 = (uint)*(ushort *)(param_4 + 10) * (uint)*(ushort *)((int)param_4 + 0x36) + param_4[7]
              + (uint)*(ushort *)(param_4 + 0xd);
  _cfg_80.uStack_50 = 0;
  _cfg_80.iStack_54 = (uint)*(ushort *)(param_4 + 10) * (uint)*(ushort *)((int)param_4 + 0x36) + param_4[8]
              + (uint)*(ushort *)(param_4 + 0xd);
  _cfg_80.uStack_4e = 0;
  _cfg_80.uStack_4c = *(uint16_t *)(param_4 + 0xb);
  _cfg_80.uStack_4a = *(uint16_t *)((int)param_4 + 0x2e);
  _cfg_80.uStack_48 = 0x100;
  _cfg_80.uStack_46 = 0x100;
  _cfg_80.uStack_44 = *(uint8_t *)(param_4 + 0x13);
  _cfg_80.uStack_43 = *(uint8_t *)((int)param_4 + 0x4d);
  _cfg_80.uStack_42 = *(uint8_t *)((int)param_4 + 0x4e);
  _cfg_80.uStack_41 = *(uint8_t *)((int)param_4 + 0x4f);
  _cfg_80.uStack_40 = *(uint16_t *)(param_4 + 0x14);
  _cfg_80.uStack_3e = *(uint16_t *)((int)param_4 + 0x52);
  _cfg_80.uStack_3c = *(uint16_t *)(param_4 + 0x15);
  _cfg_80.uStack_3a = *(uint16_t *)((int)param_4 + 0x56);
  _cfg_80.uStack_38 = param_4[0x16];
  _cfg_80.uStack_34 = param_4[0x17];
  _cfg_80.uStack_30 = param_4[0x18];
  _cfg_80.uStack_2c = param_4[0x19];
  uVar1 = *(short *)(param_4 + 10) * *(short *)((int)param_4 + 0x36) + (short)param_4[5] +
          *(short *)(param_4 + 0xd);
  _cfg_80.sStack_28 = uVar1 - (uVar1 & 0xfff0);
  _cfg_80.uStack_26 = *(uint16_t *)(param_4 + 0xe);
  _cfg_80.uStack_24 = *(uint16_t *)((int)param_4 + 0x3a);
  _cfg_80.uStack_22 = *(uint16_t *)(param_4 + 0xf);
  _cfg_80.uStack_20 = *(uint16_t *)((int)param_4 + 0x3e);
  _cfg_80.uStack_1e = 0;
  _cfg_80.uStack_1c = 0;
  _cfg_80.uStack_1a = 0;
  _cfg_80.uStack_18 = 0;
  _cfg_80.uStack_16 = 0;
  _cfg_80.uStack_14 = *(uint16_t *)(param_4 + 0x10);
  _cfg_80.uStack_12 = *(uint16_t *)((int)param_4 + 0x42);
  _cfg_80.uStack_10 = *(uint16_t *)(param_4 + 0x11);
  _cfg_80.uStack_e = *(uint16_t *)((int)param_4 + 0x46);
  _cfg_80.uStack_c = param_4[0x12];
  configure_sensor_readout_params_10505030(param_1,param_2,param_3,&_cfg_80.uStack_80);
  return;
}

/* @k10d configure_timer_channel_state @ 0x10505ed8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Sets timer control flags and clears associated registers based on a mode parameter.
 * summary:
 *   The function branches on param_2 to select one of two configurations. It calls
 *   set_irq_mask_by_channel to write a specific control value (differing by 1 bit) to a
 *   register at offset 0x1c of the object in param_1. It then clears two registers at
 *   offsets 0xc/0x10 or 0x14/0x18 using set_flag_bit_in_object_field_10457502 and
 *   set_flag_bit_in_word. Finally, it retrieves a handle via
 *   get_or_init_singleton_object_1051d40e, reads a value via
 *   read_bounded_array_element_1051d696, masks it, and writes it back via
 *   update_camera_state_flags, before calling delete_signal_semaphore on a pointer offset
 *   by 0x20 or 0x38.
 * @end */

void configure_timer_channel_state(int param_1,int param_2)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  
  if (param_2 == 0) {
    aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x1c),-0x7fffffef,0x8000);
    prime_isp_sub2820_set_run((PrimeIspSub2820Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0);
    prime_isp_sub28b4_set_ctrl_bit3((PrimeIspSub28b4Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0);
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    uVar2 = read_bounded_array_element_1051d696(pvVar1,4);
    update_camera_state_flags(pvVar1,4,uVar2 & 0xfffffffe);
    iVar3 = 0x20;
  }
  else {
    aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x1c),-0x7fffffee,0x8000);
    prime_isp_sub2820_set_run((PrimeIspSub2820Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)),0);
    prime_isp_sub28b4_set_ctrl_bit3((PrimeIspSub28b4Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)),0);
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    uVar2 = read_bounded_array_element_1051d696(pvVar1,4);
    update_camera_state_flags(pvVar1,4,uVar2 & 0xfffffffd);
    iVar3 = 0x38;
  }
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(iVar3 + param_1));
  return;
}

/* @k10d set_object_mode_flags @ 0x10505fa4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Sets three flags on an object based on a mode parameter, using different offsets for
 *   each mode.
 * summary:
 *   The function branches on param_2. If zero, it calls set_irq_enable_bit with a specific
 *   constant, sets a flag at offset 0xc via set_flag_bit_in_object_field_10457502, and sets
 *   a flag at offset 0x10 via set_flag_bit_in_word. If non-zero, it calls
 *   set_irq_enable_bit with a different constant, sets a flag at offset 0x14 via
 *   set_flag_bit_in_object_field_10457502, and sets a flag at offset 0x18 via
 *   set_flag_bit_in_word. The callees appear to be generic flag or state setters.
 * @end */

void set_object_mode_flags(int param_1, int param_2, uint32_t param_x2)

{
  int iVar1;
  
  if (param_2 == 0) {
    aeev_set_irq_enable_bit(*(int *)(param_1 + 0x1c),-0x7fffffef,0x8000);
    prime_isp_sub2820_set_run((PrimeIspSub2820Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),1);
    iVar1 = 0x10;
  }
  else {
    aeev_set_irq_enable_bit(*(int *)(param_1 + 0x1c),-0x7fffffee,0x8000);
    prime_isp_sub2820_set_run((PrimeIspSub2820Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)),1);
    iVar1 = 0x18;
  }
  prime_isp_sub28b4_set_ctrl_bit3((PrimeIspSub28b4Driver *)(uintptr_t)(*(uint32_t *)(iVar1 + param_1)),1);
  return;
}

/* @k10d read_struct_field_by_flag_10506006 @ 0x10506006
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

uint32_t read_struct_field_by_flag_10506006(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xc;
  if (param_2 != 0) {
    iVar1 = 0x14;
  }
  return *(uint32_t *)(iVar1 + param_1);
}

/* @k10d read_struct_field_by_flag_10506012 @ 0x10506012
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Returns a 4-byte field from a structure at an offset determined by a boolean flag.
 * summary:
 *   The function takes a base pointer (param_1) and a flag (param_2). If the flag is non-
 *   zero, it reads the 32-bit value at offset 0x18 from the base pointer; otherwise, it
 *   reads the value at offset 0x10. It returns this value. No other side effects or callees
 *   are present.
 * @end */

uint32_t read_struct_field_by_flag_10506012(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x10;
  if (param_2 != 0) {
    iVar1 = 0x18;
  }
  return *(uint32_t *)(iVar1 + param_1);
}

/* @k10d cls_105d5094_new @ 0x1050601e
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105d5094; returns param_1)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5094 (vtable 0x105d5094, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105d5094; returns param_1
 * @end */

uint32_t * cls_105d5094_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d5094/*ROM*/;
    param_1[1] = 0x105d50cc/*ROM*/;
    param_1[6] = 0x105d50e4/*ROM*/;
    param_1[9] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 10))));
  }
  return param_1;
}

/* @k10d cls_105d5094_delete @ 0x10506090
 * name: verified (structural evidence: stores vtable 0x105d5094 to *this; heap_free(this) under (param_2 & 1))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5094 (vtable 0x105d5094): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5094 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5094_delete(cls_105d5094 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5094 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5094/*ROM*/);
    param_1->field_0x4 = 0x105d50cc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d50e4/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x28), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_helpers_10506104 @ 0x10506104
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on its fields at offsets 8 and
 *   0x28.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs two initialization
 *   steps. It first calls wait_flg_obj on the field at offset 0x28 with a zero argument. It
 *   then calls rtos_task_alloc_and_create on the field at offset 8 with arguments 0xf,
 *   0x1000, and 4. Finally, it returns 1. The specific roles of the callees are unknown, so
 *   the function is named for its mechanical behavior of initializing object fields.
 * @end */

uint32_t init_object_with_two_helpers_10506104(cls_105d5094 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x28), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xf,0x1000,4);
  return 1;
}

/* @k10d get_and_set_value_0x15 @ 0x10506134
 * name: model (proposed by the local model from the decompile, confidence 0.30)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Retrieves a value from an unknown source and passes it with constants 0x15 and 0 to a
 *   setter function.
 * summary:
 *   Calls get_or_init_singleton_object_1051d40e to obtain a pointer or value, then calls
 *   update_camera_state_flags with that result, the constant 0x15, and 0. Returns 1
 *   unconditionally. The specific subsystem or data type is not determinable from the
 *   available information.
 * @end */

uint32_t get_and_set_value_0x15(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x15,0);
  return 1;
}

/* @k10d empty_stub_10506150 @ 0x10506150
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 266_ae_ev_offset_control (address-natural: after get_and_set_value_0x15 0x10506134)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10506150(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_if_param2_is_0x400002 @ 0x10506152
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */

uint32_t set_flag_if_param2_is_0x400002(cls_105d5094 *param_1,int param_2)

{
  if (param_2 == 0x400002) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x28), 0x1);
  }
  return 0;
}

/* @k10d dispatch_b00001_event @ 0x10506174
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Processes a specific event type (0xb00001) by executing a sequence of helper calls and
 *   invoking a virtual method.
 * summary:
 *   The function checks if the second argument's third field equals 0xb00001. If so, it
 *   calls update_camera_state_flags with arguments 0x15 and 1, then performs a complex
 *   sequence of operations involving eventflag_clr_flg, imgp_b_program_and_start,
 *   eventflag_wai_flg, and imgp_b_start_and_notify. It manipulates local stack variables
 *   based on values from pointers in param_2. Finally, it invokes a virtual function (slot
 *   2) on the object pointed to by param_2[0] with the event ID and param_2[3]. If the
 *   event ID does not match, it calls update_camera_state_flags with 0x15 and 0.
 * @end */

/* WARNING: Instruction at (ram,0x10506190) overlaps instruction at (ram,0x1050618e)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_b00001_event(cls_105d5094 *param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_28;
    int iStack_24;
    int iStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_28;
  int iVar1;
  void *pvVar2;
  uint32_t *puVar3;
  int *piVar4;
  int *piVar5;
  uint32_t *puVar6;
  int *piVar7;
  if (param_2 != (uint32_t *)0x0) {
    if (param_2[2] == 0xb00001) {
      pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar2,0x15,1);
      piVar7 = (int *)param_2[1];
      piVar4 = (int *)piVar7[1];
      piVar5 = (int *)piVar7[2];
      _cfg_28.uStack_28 = 0;
      iVar1 = *piVar7;
      if (iVar1 == 0) {
        _cfg_28.uStack_28 = 0;
      }
      else if (iVar1 == 1) {
        _cfg_28.uStack_28 = 3;
      }
      else if (iVar1 == 2) {
        _cfg_28.uStack_28 = 0xc;
      }
      _cfg_28.iStack_24 = piVar4[1];
      _cfg_28.iStack_20 = piVar5[1];
      _cfg_28.uStack_1c = *(uint16_t *)(piVar4 + 4);
      _cfg_28.uStack_1a = *(uint16_t *)((int)piVar4 + 0x12);
      _cfg_28.uStack_18 = *(uint16_t *)(piVar4 + 5);
      puVar6 = &param_1->field_0x28;
      _cfg_28.uStack_16 = *(uint16_t *)(piVar5 + 5);
      _cfg_28.uStack_14 = *(uint16_t *)((int)piVar4 + 0x16);
      _cfg_28.uStack_12 = *(uint16_t *)(piVar4 + 6);
      _cfg_28.uStack_10 = *(uint16_t *)((int)piVar5 + 0x16);
      _cfg_28.uStack_e = *(uint16_t *)(piVar5 + 6);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      puVar3 = &param_1->field_0x4;
      imgp_sched_b_start((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24),puVar3,&_cfg_28.uStack_28);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar6), 1, (uint32_t *)(void *)(&_cfg_28.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      imgp_sched_b_stop((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24));
      iVar1 = *piVar7;
      if (iVar1 == 2) {
        _cfg_28.uStack_28 = 0xc;
      }
      else if (*piVar4 == 1) {
        if (iVar1 != 0) {
          _cfg_28.uStack_28 = 4;
        }
        else {
          _cfg_28.uStack_28 = 1;
        }
      }
      else if (*piVar5 == 1) {
        if (iVar1 != 0) {
          _cfg_28.uStack_28 = 5;
        }
        else {
          _cfg_28.uStack_28 = 2;
        }
      }
      else {
        _cfg_28.uStack_28 = 0;
        if (iVar1 != 0) {
          _cfg_28.uStack_28 = 3;
        }
      }
      _cfg_28.iStack_24 = piVar4[2];
      _cfg_28.iStack_20 = piVar5[2];
      _cfg_28.uStack_1c = (uint16_t)((int)(uint)*(ushort *)(piVar4 + 4) >> 1);
      if (*piVar4 == 1) {
        _cfg_28.uStack_1a = *(uint16_t *)((int)piVar4 + 0x12);
      }
      else {
        _cfg_28.uStack_1a = (uint16_t)((int)(uint)*(ushort *)((int)piVar4 + 0x12) >> 1);
      }
      _cfg_28.uStack_18 = (uint16_t)((int)(uint)*(ushort *)(piVar4 + 5) >> 1);
      _cfg_28.uStack_16 = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 5) >> 1);
      _cfg_28.uStack_14 = (uint16_t)((int)(uint)*(ushort *)((int)piVar4 + 0x16) >> 1);
      if (*piVar4 == 1) {
        _cfg_28.uStack_12 = *(uint16_t *)(piVar4 + 6);
      }
      else {
        _cfg_28.uStack_12 = (uint16_t)((int)(uint)*(ushort *)(piVar4 + 6) >> 1);
      }
      _cfg_28.uStack_10 = (uint16_t)((int)(uint)*(ushort *)((int)piVar5 + 0x16) >> 1);
      if (*piVar5 == 1) {
        _cfg_28.uStack_e = *(uint16_t *)(piVar5 + 6);
      }
      else {
        _cfg_28.uStack_e = (uint16_t)((int)(uint)*(ushort *)(piVar5 + 6) >> 1);
      }
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      imgp_sched_b_start((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24),puVar3,&_cfg_28.uStack_28);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar6), 1, (uint32_t *)(void *)(&_cfg_28.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      imgp_sched_b_stop((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24));
      _cfg_28.iStack_24 = piVar4[3];
      _cfg_28.iStack_20 = piVar5[3];
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      imgp_sched_b_start((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24),puVar3,&_cfg_28.uStack_28);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar6), 1, (uint32_t *)(void *)(&_cfg_28.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar6), 1);
      imgp_sched_b_stop((ImgpEngineScheduler *)(uintptr_t)(param_1->field_0x24));
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)((int)*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,0xb00001,param_2[3])
      ;
    }
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar2,0x15,0);
  }
  return;
}
