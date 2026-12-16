/* @k10d build_lens_update_packet_10544cd0 @ 0x10544cd0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Constructs a firmware update command packet for the lens CPU based on the requested
 *   operation type.
 * summary:
 *   The function takes an operation code in the upper 16 bits of param_1 and a data pointer
 *   in param_2. It branches on the code to either set a simple status (0x1d or 0x21) in
 *   DAT_80014a70 for small values, or for larger values, it calls
 *   compute_lens_fw_block_offset_10544502 and abs_uint32 to prepare data, then uses
 *   compare_64_bit_integers, add_two_64_bit_integers, and multiply_two_floats to assemble a
 *   multi-word packet structure in memory. The module context 'lens_firmware_update'
 *   confirms this is part of the lens communication protocol.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint64_t build_lens_update_packet_10544cd0(uint param_1,void *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  int cmp_res;
  uint64_t uVar7;
  uint64_t uVar8;
  uint64_t d_sub, d_add, d_z2, d_p, d_t1, d_t2, d_t3, d_t4, d_res;
  uint32_t uStack_8;
  uint uStack_4;
  
  uStack_8 = param_1;
  uStack_4 = (uint)param_2;
  uVar1 = param_1 >> 16;
  if ((uVar1 & 0x7ff0) == 0x7ff0) {
    if ((int)(short)uVar1 < 1) {
      _DAT_80014a70/*SDRAM*/ = 0x1d;
      uStack_8 = param_1 | 0x80000;
    }
    return ((uint64_t)uStack_8 << 32) | (uint64_t)uStack_4;
  }
  else if ((int)(short)uVar1 < 0x10) {
    if ((uVar1 & 0x7ff0) == 0) {
      _DAT_80014a70/*SDRAM*/ = 0x21;
      uStack_8 = 0xfff00000;
      uStack_4 = 0;
    }
    else {
      _DAT_80014a70/*SDRAM*/ = 0x1d;
      uStack_8 = CONCAT22(0x7ff8,(uint16_t)uStack_8);
    }
    return ((uint64_t)uStack_8 << 32) | (uint64_t)uStack_4;
  }
  else {
    iVar4 = ((int)(short)uVar1 >> 4) + -0x3ff;
    uStack_8 = (param_1 & 0xfffff) | 0x3fe00000;
    extern int soft_double_compare4(uint, uint, uint, uint);
    cmp_res = soft_double_compare4(uStack_8, uStack_4, DAT_106221f4, DAT_106221f8);
    if (cmp_res < 0) {
      uStack_8 = uStack_8 + 0x100000;
    }
    else {
      iVar4 = iVar4 + 1;
    }
    uVar7 = abs_uint32(iVar4);
    uVar1 = (uint)(uVar7 >> 32);
    d_sub = compare_64_bit_integers(uStack_8,(void *)uStack_4,0x3ff00000,0);
    d_add = add_two_64_bit_integers(uStack_8,(void *)uStack_4,0x3ff00000,0);
    uVar8 = multiply_fixed_point_values_105445a2((uint)(d_sub >> 32),(uint)d_sub,(uint)(d_add >> 32),(uint)d_add);
    uVar2 = (uint)(uVar8 >> 32);
    uVar3 = (uint)uVar8;
    d_z2 = (uint64_t)multiply_two_floats(uVar2,uVar3,uVar2,uVar3);
    uStack_8 = DAT_1062222c;
    uStack_4 = DAT_10622230;
    for (puVar5 = &DAT_10622224; (uint *)((int)&DAT_106221f8 + 3) < puVar5; puVar5 = puVar5 + -2) {
      d_p = (uint64_t)multiply_two_floats(uStack_8,uStack_4,(uint)(d_z2 >> 32),(uint)d_z2);
      d_p = add_two_64_bit_integers((uint)(d_p >> 32),(void *)(uint)d_p,*puVar5,puVar5[1]);
      uStack_8 = (uint)(d_p >> 32);
      uStack_4 = (uint)d_p;
    }
    d_p = (uint64_t)multiply_two_floats(uStack_8,uStack_4,(uint)(d_z2 >> 32),(uint)d_z2);
    d_t1 = (uint64_t)multiply_two_floats((uint)(d_p >> 32),(uint)d_p,uVar2,uVar3);
    d_t2 = (uint64_t)multiply_two_floats((uint)(d_sub >> 32),(uint)d_sub,uVar2,uVar3);
    d_t3 = compare_64_bit_integers((uint)(d_t1 >> 32),(void *)(uint)d_t1,(uint)(d_t2 >> 32),(uint)d_t2);
    d_t4 = (uint64_t)multiply_two_floats(uVar1,(uint)uVar7,0x3d53de6a,0xf278ece6);
    d_t3 = add_two_64_bit_integers((uint)(d_t3 >> 32),(void *)(uint)d_t3,(uint)(d_t4 >> 32),(uint)d_t4);
    d_t3 = add_two_64_bit_integers((uint)(d_t3 >> 32),(void *)(uint)d_t3,(uint)(d_sub >> 32),(uint)d_sub);
    d_t4 = (uint64_t)multiply_two_floats(uVar1,(uint)uVar7,0x3fe62e42,0xfefa3000);
    d_res = add_two_64_bit_integers((uint)(d_t4 >> 32),(void *)(uint)d_t4,(uint)(d_t3 >> 32),(uint)d_t3);
    return d_res;
  }
}
