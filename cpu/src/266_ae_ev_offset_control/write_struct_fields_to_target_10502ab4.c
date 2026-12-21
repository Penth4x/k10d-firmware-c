/* @k10d write_struct_fields_to_target_10502ab4 @ 0x10502ab4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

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
