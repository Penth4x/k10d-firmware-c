/* RuntimeLibOps (19 flat C runtime helpers: math, parsing, string, memory, decoding, checksum, lookup) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_lib_ops.h"

/* @k10d rt_abs_int @ 0x10546eaa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Returns the absolute value of a signed integer parameter.
 * summary:
 *   The function takes a single integer argument, negates it if it is negative, and returns
 *   the result. It is a simple utility function with no side effects or external
 *   dependencies. It is called by rt_normalize_fixed_point_value_10546d6a within the lens
 *   firmware update module.
 * @end */

__attribute__((noinline)) int rt_abs_int(int param_1)

{
  if (param_1 < 0) {
    param_1 = -param_1;
  }
  return param_1;
}

/* @k10d rt_abs_uint32 @ 0x1054494a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Computes the absolute value of a 32-bit signed integer and returns it as an unsigned
 *   value.
 * summary:
 *   The function implements a standard absolute value operation using bit manipulation to
 *   avoid branching. It calls compute_lens_fw_crc32 with the computed absolute value as an
 *   argument, likely for logging or side effects, before returning the result. The source
 *   module context suggests this utility is used within the lens firmware update process.
 * @end */

uint64_t rt_abs_uint32(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint64_t d;
  
  uVar1 = (int)param_1 >> 0x1f;
  uVar2 = uVar1 << 0x1f;
  d = compute_lens_fw_crc32((param_1 ^ uVar1) - uVar1);
  return d | ((uint64_t)uVar2 << 32);
}

/* @k10d rt_integer_divide @ 0x10546cce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Performs integer division of param_1 by param_2 and returns the quotient.
 * summary:
 *   A simple arithmetic helper that divides the first argument by the second. It is called
 *   from format_value_into_buffer within the lens_firmware_update module, likely to compute
 *   a progress percentage or block count for the lens CPU firmware update process. No other
 *   side effects or memory accesses are present.
 * @end */

int rt_integer_divide(int param_1,int param_2)

{
  return param_1 / param_2;
}

/* @k10d rt_negate_signed_integer @ 0x10544964
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Computes the two's-complement negation of a signed 32-bit integer.
 * summary:
 *   Extracts the sign bit of param_1, computes the absolute value via (param_1 ^ sign) -
 *   sign, calls compute_log2_index on that magnitude, and then re-applies the original sign
 *   to the result. The code is a standard idiom for negating a signed value while
 *   delegating the magnitude transformation to a helper, likely used for signed arithmetic
 *   in the lens firmware update module.
 * @end */

uint rt_negate_signed_integer(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (int)param_1 >> 0x1f;
  uVar2 = uVar1 << 0x1f;
  uVar1 = compute_log2_index((param_1 ^ uVar1) - uVar1);
  return uVar1 | uVar2;
}

/* @k10d rt_log10_10544eca @ 0x10544eca
 * name: rt_log10_10544eca(identified from the code: Cody-Waite log10; replaces softfloat_poly, a decompile of the
 *       same function from 4 bytes into it, 0x10544ece)
 * unit: 294_runtime_lib_fatfs_lens_update
 * purpose:
 * Base-10 logarithm of a double. Not lib911's log10 (the code differs); the firmware's own, sitting next to the
 * library in stock and using the library's errno and double arithmetic (__muld, __addd, ...).
 * summary:
 * NaN / +inf return the argument (a negative infinity becomes NaN, errno 0x1d); zero returns -inf (errno 0x21);
 * a negative or denormal argument returns NaN (errno 0x1d). Otherwise x = 2^n * m, m in [sqrt(1/2), sqrt(2));
 * z = (m-1)/(m+1), w = z*z; ln(m) = (p(w)*w*z - (m-1)*z) + (m-1) with p the series 2/3, 2/5, ... (table at
 * 0x106221fc in stock ROM, highest coefficient first at +0x30); log10(x) = ln(m)*log10(e) + n*log10(2), each
 * constant split into a high and a low part. Every operation is written in stock's order, so fcc emits the
 * same library calls on the same operands and the result is bit-identical.
 * @end
 */

extern int errno;                       /* lib911's errno (0x80014a70, placed where stock linked it) */

typedef union { double d; uint16_t h[4]; uint32_t w[2]; } dbits;

static double from_bits(uint32_t hi, uint32_t lo) { dbits u; u.w[0] = hi; u.w[1] = lo; return u.d; }

double rt_log10_10544eca(double x)
{
  const double *coef = (const double *)0x106221fc/*ROM: series coefficients 2/3 .. 2/15*/;
  const double sqrt_half = *(const double *)0x106221f4/*ROM*/;
  dbits u;
  int e, n, k;
  double t, a, z, w, p, y, acc;

  u.d = x;
  e = (int16_t)u.h[0];
  if ((e & 0x7ff0) == 0x7ff0) {                /* NaN or infinity */
    if (e > 0) return x;
    errno = 0x1d;
    u.h[0] = (uint16_t)(u.h[0] | 8);
    return u.d;
  }
  if (e < 0x10) {                              /* zero, denormal, or negative */
    if ((e & 0x7ff0) == 0) {
      errno = 0x21;
      u.w[0] = 0xfff00000; u.w[1] = 0;         /* -inf */
      return u.d;
    }
    errno = 0x1d;
    u.h[0] = 0x7ff8;                           /* NaN */
    return u.d;
  }
  n = (e >> 4) - 0x3ff;
  u.h[0] = (uint16_t)((e & 0xf) + 0x3fe0);     /* m in [0.5, 1) */
  if (u.d < sqrt_half)
    u.h[0] = (uint16_t)(u.h[0] + 0x10);        /* m *= 2 */
  else
    n = n + 1;
  t = (double)n;
  a = u.d - 1.0;
  z = a / (u.d + 1.0);
  w = z * z;
  p = coef[6];
  for (k = 5; k >= 0; k--)
    p = p * w + coef[k];
  y = (p * w * z - a * z) + a;                 /* ln(m) */
  acc = y * from_bits(0x3ccc654d, 0x56eaabeb) + t * from_bits(0x3d0fde62, 0x3e2566b0);  /* low parts */
  acc = acc + y * from_bits(0x3fdbcb7b, 0x1526e500);                                    /* log10(e) high */
  return t * from_bits(0x3fd34413, 0x509f7900) + acc;                                   /* log10(2) high */
}

/* @k10d rt_log2_of_power_of_two @ 0x10537996
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Returns the index of the lowest set bit in param_1, or 0xffffffff if param_1 is zero.
 * summary:
 *   Iterates through bits 0-31 of param_1, checking if the value equals a single-bit mask
 *   (1 << i). Returns the index i if a match is found, indicating param_1 is a power of
 *   two. Returns 0xffffffff if no single bit is set (i.e., param_1 is 0 or has multiple
 *   bits set). No side effects or external calls.
 * @end */

uint rt_log2_of_power_of_two(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  while( true ) {
    uVar2 = 1 << ((byte)uVar1 & 0xf);
    if (param_1 < uVar2) {
      return 0xffffffff;
    }
    if (param_1 == uVar2) break;
    uVar1 = uVar1 + 1;
    if (0x1f < uVar1) {
      return 0xffffffff;
    }
  }
  return uVar1;
}

/* @k10d rt_compute_modulo_10546d1c @ 0x10546d1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

int rt_compute_modulo_10546d1c(int param_1,int param_2)

{
  return param_1 % param_2;
}

/* @k10d rt_normalize_fixed_point_value_10546d6a @ 0x10546d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

int rt_normalize_fixed_point_value_10546d6a(uint *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint64_t uVar6;
  uint uStack_20;
  uint uStack_1c;
  
  if ((*(ushort *)param_1 & 0x7ff0) == 0) {
    *(uint16_t *)param_1 = 0;
    iVar2 = 0;
  }
  else {
    iVar2 = ((int)((*(ushort *)param_1 & 0x7ff0) - 0x3ff0) >> 4) * 0x4d10 >> 0x10;
    uVar3 = rt_abs_int(iVar2);
    puVar5 = &DAT_1062235c;
    uStack_1c = 0;
    uStack_20 = 0x3ff00000;
    for (; uVar3 != 0; uVar3 = (int)uVar3 >> 1) {
      if ((uVar3 & 1) != 0) {
        uVar6 = (uint64_t)multiply_two_floats(uStack_20,uStack_1c,*puVar5,puVar5[1]);
        uStack_20 = (uint)(uVar6 >> 32);
        uStack_1c = (uint)uVar6;
      }
      puVar5 = puVar5 + 2;
    }
    if (iVar2 < 0) {
      uVar6 = (uint64_t)multiply_two_floats(*param_1,param_1[1],uStack_20,uStack_1c);
    }
    else {
      uVar6 = multiply_fixed_point_values_105445a2(*param_1,param_1[1],uStack_20,uStack_1c);
    }
    uStack_20 = (uStack_20 & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)((ushort)((ulonglong)uVar6 >> 0x30))) & ((uint64_t)0xffff)) << 16);
    if (((uint16_t)((uint64_t)(uStack_20) >> 16)) < 0x4024) {
      while( true ) {
        if (0x3fef < ((uint16_t)((uint64_t)(uStack_20) >> 16))) break;
        uVar6 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar6 >> 0x20),(uint)uVar6,0x40240000,0);
        uStack_20 = (uStack_20 & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)((ushort)((uint)(uVar6 >> 32) >> 0x10))) & ((uint64_t)0xffff)) << 16);
        iVar2 = iVar2 + -1;
      }
    }
    else {
      do {
        uStack_20 = (uint)((ulonglong)uVar6 >> 0x20);
        uStack_1c = (uint)uVar6;
        uVar6 = multiply_fixed_point_values_105445a2(uStack_20,uStack_1c,0x40240000,0);
        uStack_20 = (uStack_20 & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)((ushort)((ulonglong)uVar6 >> 0x30))) & ((uint64_t)0xffff)) << 16);
        iVar2 = iVar2 + 1;
      } while (0x4023 < ((uint16_t)((uint64_t)(uStack_20) >> 16)));
    }
    uStack_20 = (uint)((ulonglong)uVar6 >> 0x20);
    uStack_1c = (uint)uVar6;
    uVar3 = uStack_20 >> 0x10;
    uStack_20 = uStack_20 & 0xfffff | 0x100000;
    iVar4 = ((int)((uVar3 & 0x7ff0) - 0x3ff0) >> 4) + 4;
    bVar1 = (byte)iVar4;
    uStack_20 = uStack_20 << (bVar1 & 0xf);
    *param_1 = uStack_20;
    *param_1 = uStack_20 | uStack_1c >> (0x20U - iVar4 & 0x1f);
    param_1[1] = uStack_1c << (bVar1 & 0xf);
  }
  return iVar2;
}

/* @k10d rt_parse_float_string_to_fixed @ 0x10546978
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10546c1e) overlaps instruction at (ram,0x10546c1c)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong rt_parse_float_string_to_fixed(byte *param_1)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  uint uVar4;
  int iVar5;
  byte bVar7;
  int iVar6;
  uint64_t d1, d2, d3;
  byte *pbVar8;
  ushort uVar9;
  int iVar10;
  short *psVar11;
  uint uVar12;
  bool bVar13;
  int iStack_30;
  uint32_t uStack_28;
  uint uStack_24;
  
  while ((DAT_106220f1[*param_1] & 4) != 0) {
    param_1 = param_1 + 1;
  }
  bVar2 = false;
  if (*param_1 == 0x2d) {
    bVar2 = true;
LAB_105469b2:
    param_1 = param_1 + 1;
    bVar7 = *param_1;
  }
  else {
    if (*param_1 == 0x2b) goto LAB_105469b2;
    bVar7 = *param_1;
  }
  if (((DAT_106220f1[bVar7] & 0x20) != 0) ||
     ((*param_1 == 0x2e && ((DAT_106220f1[param_1[1]] & 0x20) != 0)))) {
    uVar12 = 0;
    uVar4 = 0;
    iStack_30 = 0;
    bVar3 = false;
    for (; *param_1 == 0x30; param_1 = param_1 + 1) {
    }
    iVar10 = 0;
    while (iVar10 < 9) {
      if ((DAT_106220f1[*param_1] & 0x20) == 0) {
        if ((*param_1 != 0x2e) || (bVar3)) break;
        bVar3 = true;
        param_1 = param_1 + 1;
        iStack_30 = iVar10;
        if (iVar10 == 0) {
          bVar3 = true;
          for (; *param_1 == 0x30; param_1 = param_1 + 1) {
            iStack_30 = iStack_30 + -1;
          }
        }
      }
      else {
        uVar12 = (uVar12 * 10 + (uint)*param_1) - 0x30;
        iVar10 = iVar10 + 1;
        param_1 = param_1 + 1;
      }
    }
    do {
      if (0x12 < iVar10) goto LAB_10546ad2;
      if ((DAT_106220f1[*param_1] & 0x20) == 0) {
        if ((*param_1 != 0x2e) || (bVar3)) goto LAB_10546ad2;
        bVar3 = true;
        iStack_30 = iVar10;
      }
      else {
        uVar4 = (uVar4 * 10 + (uVar12 >> 0x1d)) - ((int)uVar12 >> 0x1f);
        uVar1 = uVar12 * 10;
        if (uVar1 <= uVar12 * 8 && uVar12 * -2 != 0) {
          uVar4 = uVar4 + 1;
        }
        uVar12 = (uVar1 + *param_1) - 0x30;
        if (uVar12 < uVar1) {
          uVar4 = uVar4 + 1;
        }
        iVar10 = iVar10 + 1;
      }
      param_1 = param_1 + 1;
    } while( true );
  }
  uStack_28 = 0;
  uStack_24 = 0;
  goto LAB_10546cc6;
LAB_10546ad2:
  bVar7 = 0x30;
  do {
    if ((DAT_106220f1[*param_1] & 0x20) == 0) {
      if ((*param_1 != 0x2e) || (bVar3)) break;
      bVar3 = true;
      iStack_30 = iVar10;
    }
    else {
      iVar10 = iVar10 + 1;
      bVar7 = bVar7 | *param_1;
    }
    param_1 = param_1 + 1;
  } while( true );
  if (bVar7 != 0x30) {
    uVar12 = uVar12 | 1;
  }
  if (uVar4 == 0) {
    d1 = compute_lens_fw_crc32(uVar12);
    uStack_24 = (uint32_t)d1;
    uStack_28 = (uint32_t)(d1 >> 32);
  }
  else {
    d1 = compute_lens_fw_crc32(uVar4);
    uStack_28 = (uint32_t)(d1 >> 32);
    uStack_28 = CONCAT22(((uint16_t)((uint64_t)(uStack_28) >> 16)) + 0x200,((uint16_t)((uint64_t)(uStack_28) >> 0)));
    d2 = compute_lens_fw_crc32(uVar12);
    d3 = add_two_64_bit_integers((uint)(d2 >> 32),(uint)d2,uStack_28,(uint)d1);
    uStack_24 = (uint32_t)d3;
    uStack_28 = (uint32_t)(d3 >> 32);
  }
  uVar12 = 0;
  if ((*param_1 == 0x65) || (*param_1 == 0x45)) {
    pbVar8 = param_1 + 1;
    bVar13 = false;
    if (*pbVar8 == 0x2d) {
      bVar13 = true;
LAB_10546b7c:
      pbVar8 = param_1 + 2;
      bVar7 = *pbVar8;
    }
    else {
      if (*pbVar8 == 0x2b) goto LAB_10546b7c;
      bVar7 = *pbVar8;
    }
    if ((DAT_106220f1[bVar7] & 0x20) == 0) goto LAB_10546bd4;
    uVar12 = *pbVar8 - 0x30;
    do {
      pbVar8 = pbVar8 + 1;
      if ((DAT_106220f1[*pbVar8] & 0x20) == 0) {
        if (bVar13) {
          uVar12 = -uVar12;
        }
        goto LAB_10546bd4;
      }
      uVar12 = (uVar12 * 10 + (uint)*pbVar8) - 0x30;
    } while (uVar12 < 0xccccccd);
LAB_10546c8a:
    _DAT_80014a70/*SDRAM*/ = 0x21;
    if (bVar13) {
      uStack_28 = 0;
      uStack_24 = 0;
    }
    else {
      uStack_28 = 0x7ff00000;
      if (bVar2) {
        uStack_28 = 0xfff00000;
      }
      uStack_24 = 0;
    }
  }
  else {
LAB_10546bd4:
    if (iVar10 != 0) {
      iVar6 = iVar10;
      if (bVar3) {
        iVar6 = iStack_30;
      }
      iVar5 = 0x13;
      if (iVar10 < 0x14) {
        iVar5 = iVar10;
      }
      uVar12 = uVar12 + (iVar6 - iVar5);
      if (uVar12 != 0) {
        uVar9 = 0x3ff0;
        bVar13 = -1 < (int)uVar12;
        if (bVar13) {
          psVar11 = (short *)0x106222a8;
        }
        else {
          uVar12 = -uVar12;
          psVar11 = &DAT_1062223c;
        }
        bVar13 = !bVar13;
        if (0x1ff < uVar12) goto LAB_10546c8a;
        do {
          if ((uVar12 & 1) != 0) {
            d1 = (uint64_t)multiply_two_floats(uStack_28,uStack_24,*(uint *)(psVar11 + 2),*(uint *)(psVar11 + 4));
            uStack_28 = (uStack_28 & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)((short)((uint)(d1 >> 32) >> 0x10))) & ((uint64_t)0xffff)) << 16);
            uVar9 = ((uint16_t)((uint64_t)(uStack_28) >> 16)) + (uVar9 & 0x7ff0) + *psVar11;
            uStack_28 = (uint32_t)(d1 >> 32) & 0x800fffff/*SDRAM*/ | 0x3ff00000;
            if ((0x7fef < uVar9) || (uStack_24 = (uint32_t)d1, uVar9 == 0)) goto LAB_10546c8a;
          }
          uVar12 = uVar12 >> 1;
          psVar11 = psVar11 + 6;
        } while (uVar12 != 0);
        uStack_28 = CONCAT22(uVar9,((uint16_t)((uint64_t)(uStack_28) >> 0)));
      }
    }
    if (bVar2) {
      uStack_28 = uStack_28 ^ 0x80000000/*SDRAM*/;
    }
  }
LAB_10546cc6:
  return ((uint64_t)uStack_28 << 32) | (uint64_t)uStack_24;   /* stock 0x10546cc0..0x10546cc4: r4=uStack_28 (hi), r5=uStack_24 (lo) */
}

/* @k10d rt_parse_integer_token @ 0x10546824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint rt_parse_integer_token(uint32_t *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  uint uStack_24;
  
  pbVar5 = (byte *)*param_1;
  while ((DAT_106220f1[*pbVar5] & 4) != 0) {
    pbVar5 = pbVar5 + 1;
  }
  uStack_24 = 0;
  if (*pbVar5 == 0x2d) {
    uStack_24 = 1;
  }
  else if (*pbVar5 != 0x2b) goto LAB_10546868;
  pbVar5 = pbVar5 + 1;
LAB_10546868:
  if (param_2 == 0) {
    if (*pbVar5 == 0x30) {
      if ((pbVar5[1] == 0x78) || (pbVar5[1] == 0x58)) {
        param_2 = 0x10;
        pbVar5 = pbVar5 + 2;
      }
      else {
        param_2 = 8;
      }
    }
    else {
      param_2 = 10;
    }
  }
  else if (((param_2 == 0x10) && (*pbVar5 == 0x30)) && ((pbVar5[1] == 0x78 || (pbVar5[1] == 0x58))))
  {
    pbVar5 = pbVar5 + 2;
  }
  uVar1 = unsigned_divide(0xffffffff,param_2);
  uVar2 = 0;
  *param_1 = (uintptr_t)(pbVar5);
  uVar4 = 0;
  while ((DAT_106220f1[*pbVar5] & 0xe0) != 0) {
    if ((DAT_106220f1[*pbVar5] & 0x20) == 0) {
      iVar3 = 0x57;
      if ((DAT_106220f1[*pbVar5] & 0x40) == 0) {
        iVar3 = 0x37;
      }
    }
    else {
      iVar3 = 0x30;
    }
    iVar3 = (uint)*pbVar5 - iVar3;
    if ((int)param_2 <= iVar3) break;
    if ((uVar1 - 1 < uVar2) && (uVar4 == 0)) {
      if ((uVar1 < uVar2) || (-iVar3 - 1U <= uVar2 * param_2 && uVar2 * param_2 - (-iVar3 - 1U) != 0)) {
        uVar4 = 2;
      }
    }
    uVar2 = uVar2 * param_2 + iVar3;
    pbVar5 = pbVar5 + 1;
  }
  if (uStack_24 != 0) {
    uVar2 = -uVar2;
  }
  *param_3 = uVar2;
  if (pbVar5 == (byte *)*param_1) {
    uStack_24 = 0xffffffff;
  }
  else {
    *param_1 = (uintptr_t)(pbVar5);
    uStack_24 = uStack_24 | uVar4;
  }
  return uStack_24;
}

/* @k10d rt_convert_uint_to_hex_string @ 0x10545e76
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

int rt_convert_uint_to_hex_string(char *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  int iVar6;
  
  pcVar5 = param_1;
  if (1 < (int)param_3) {
    for (iVar6 = (int)param_3 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
      *pcVar5 = *(char *)param_2 + '0';
      *(uint8_t *)param_2 = 0;
      uVar1 = *param_2;
      uVar4 = param_2[1];
      uVar2 = param_2[1];
      uVar3 = *param_2;
      *param_2 = uVar3 << 2;
      *param_2 = uVar3 << 2 | param_2[1] >> 0x1e;
      param_2[1] = param_2[1] << 2;
      *param_2 = *param_2 + (uVar1 << 4 | uVar4 >> 0x1c);
      uVar1 = param_2[1] + uVar2 * 0x10;
      param_2[1] = uVar1;
      if (uVar1 < uVar2 * 0x10) {
        *param_2 = *param_2 + 1;
      }
      pcVar5[1] = (char)((int)(uint)*(byte *)param_2 >> 1) + '0';
      *(byte *)param_2 = *(byte *)param_2 & 0xf1;
      *(byte *)param_2 = *(byte *)param_2 & 0xf;
      pcVar5 = pcVar5 + 2;
      uVar1 = param_2[1];
      *param_2 = *param_2 + (*param_2 << 2 | param_2[1] >> 0x1e);
      uVar2 = param_2[1] + uVar1 * 4;
      param_2[1] = uVar2;
      if (uVar2 < uVar1 * 4) {
        *param_2 = *param_2 + 1;
      }
    }
    param_3 = param_3 & 1;
  }
  if (param_3 == 1) {
    *pcVar5 = *(char *)param_2 + '0';
    *(uint8_t *)param_2 = 0;
    uVar2 = *param_2;
    uVar4 = param_2[1];
    uVar3 = param_2[1];
    uVar1 = *param_2;
    *param_2 = uVar1 << 1;
    *param_2 = uVar1 << 1 | param_2[1] >> 0x1f;
    param_2[1] = param_2[1] << 1;
    *param_2 = *param_2 + (uVar2 << 3 | uVar4 >> 0x1d);
    uVar1 = param_2[1] + uVar3 * 8;
    param_2[1] = uVar1;
    pcVar5 = pcVar5 + 1;
    if (uVar1 < uVar3 * 8) {
      *param_2 = *param_2 + 1;
    }
  }
  return (int)pcVar5 - (int)param_1;
}

/* @k10d rt_validate_ascii_char @ 0x10543a20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t rt_validate_ascii_char(int param_1)

{
  uint32_t uVar1;
  
  if (((param_1 < 0x20) || (0x7e < param_1)) && ((param_1 < 0xa1 || (0xdf < param_1)))) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d rt_append_dot_to_buffer @ 0x1053f24a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Appends a '.' character to a buffer if the current character at offset 8 is not a
 *   space.
 * summary:
 *   Calls copy_lens_fw_field to obtain a base pointer, then checks if the byte at param_1+8
 *   is not a space. If so, it writes 0x2e ('.') to the calculated offset and calls
 *   copy_three_char_field with the next offset. The module context is lens firmware update,
 *   but the specific role of this string manipulation is unclear without more context on
 *   the buffer contents.
 * @end */
#include "path_str_utils.h"

void rt_append_dot_to_buffer(void *param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = copy_lens_fw_field((int)param_1,param_2);
  if (*(char *)((int)param_1 + 8) != ' ') {
    *(uint8_t *)(iVar1 + (int)param_2) = 0x2e;
    copy_three_char_field((int)param_1,iVar1 + 1 + (int)param_2);
  }
  return;
}

/* @k10d rt_format_string_to_buffer_1054542a @ 0x1054542a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int rt_format_string_to_buffer_1054542a(uint8_t *param_1,char *param_2,void *param_3)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  /* stock frame offsets 0x8..0x0: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char* pcStack_8;
    void* pvStack_4;
  } frame_;
  iVar2 = 0;
  frame_.pcStack_8 = param_2;
  frame_.pvStack_4 = param_3;
  do {
    pcVar1 = frame_.pcStack_8;
    *(uint *)_DAT_80014a6c/*SDRAM*/ = iVar2;
    if (*frame_.pcStack_8 == '\0') {
      *param_1 = 0;
      return *(uint *)_DAT_80014a6c/*SDRAM*/;
    }
    if (*frame_.pcStack_8 == '%') {
      iVar3 = format_value_into_buffer(param_1,&frame_.pcStack_8,&frame_.pvStack_4,0);
      frame_.pcStack_8 = frame_.pcStack_8 + 1;
    }
    else {
      do {
        frame_.pcStack_8 = frame_.pcStack_8 + 1;
        if (*frame_.pcStack_8 == '%') break;
      } while (*frame_.pcStack_8 != '\0');
      iVar3 = (int)frame_.pcStack_8 - (int)pcVar1;
      memcpy_bytes(param_1,pcVar1,iVar3);
    }
    iVar2 = *(uint *)_DAT_80014a6c/*SDRAM*/ + iVar3;
    param_1 = param_1 + iVar3;
  } while( true );
}

/* @k10d rt_copy_bytes_forward_or_backward @ 0x1054734a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1054735a) overlaps instruction at (ram,0x10547358)
    */

void rt_copy_bytes_forward_or_backward(int param_1,int param_2,int param_3)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = -1;
  bVar2 = false;
  if (param_1 <= param_2) {
    while (iVar1 = iVar1 + 1, !(bool)(bVar2 ^ param_3 < 0) && param_3 != 0) {
      *(uint8_t *)(iVar1 + param_1) = *(uint8_t *)(iVar1 + param_2);
      bVar2 = SCARRY4(param_3,-1);
      param_3 = param_3 + -1;
    }
    return;
  }
  if (0 < param_3) {
    do {
      iVar1 = param_3 + -1;
      bVar2 = 0 < param_3;
      *(uint8_t *)(iVar1 + param_1) = *(uint8_t *)(iVar1 + param_2);
      param_3 = iVar1;
    } while (bVar2 && iVar1 != 0);
  }
  return;
}

/* @k10d rt_decode_length_prefixed_byte_stream @ 0x105438c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Decodes a length-prefixed byte stream into a normalized byte sequence, returning the
 *   count of transformed tokens.
 * summary:
 *   Iterates through param_1 using a lookup table at DAT_10621ff0 to determine token
 *   lengths. It normalizes character codes (shifting ranges 0x60-0x7a and 0x8280-0x829a)
 *   and writes the resulting bytes to param_2, terminating with a null byte. The function
 *   returns the number of tokens that required multi-byte expansion or transformation. It
 *   is part of the lens firmware update module.
 * @end */

int rt_decode_length_prefixed_byte_stream(byte *param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iStack_10;
  
  iStack_10 = 0;
  while (*param_1 != 0) {
    uVar2 = (uint)(byte)(DAT_10621ff0)[*param_1];
    uVar5 = (uint)*param_1;
    if (1 < uVar2) {
      uVar5 = (uint)CONCAT11(*param_1,param_1[1]);
    }
    uVar3 = uVar5;
    if ((0x60 < uVar5) && (uVar5 < 0x7b)) {
      uVar3 = uVar5 - 0x20;
    }
    if ((0x8280 < uVar3) && (uVar3 < 0x829b)) {
      uVar3 = uVar3 - 0x21;
    }
    if (uVar5 == uVar3) {
      for (iVar4 = 0; iVar4 < (int)uVar2; iVar4 = iVar4 + 1) {
        bVar1 = *param_1;
        param_1 = param_1 + 1;
        *param_2 = bVar1;
        param_2 = param_2 + 1;
      }
    }
    else {
      if (1 < uVar2) {
        param_2[1] = (byte)uVar3;
        uVar3 = uVar3 >> 8;
      }
      *param_2 = (byte)uVar3;
      iStack_10 = iStack_10 + 1;
      param_1 = param_1 + uVar2;
      param_2 = param_2 + uVar2;
    }
  }
  *param_2 = 0;
  return iStack_10;
}

/* @k10d rt_decode_packed_nibble_value @ 0x1053b70a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Decodes a value from a packed nibble stream and validates it against a range.
 * summary:
 *   The function iterates up to param_3 times, reading packed 4-bit values from a buffer
 *   pointed to by *(param_2 + 0xc). It accumulates these nibbles into a 16-bit value
 *   (uVar5) using a specific bit-shifting pattern. It then checks if this decoded value
 *   falls within a range defined by fields at param_1+0x4c and param_1+0x50. If valid, it
 *   stores the iteration count and the decoded value into param_4 and returns 0; otherwise,
 *   it returns an error code (0xfffffc70).
 * @end */

uint32_t rt_decode_packed_nibble_value(int param_1,void *param_2,uint param_3,uint *param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  int iVar6;
  uint uStack_10;
  
  iVar6 = *(int *)((int)param_2 + 0xc);
  uStack_10 = 0;
  uVar2 = *param_4;
  do {
    uStack_10 = uStack_10 + 1;
    iVar3 = uVar2 + (uVar2 >> 1);
    if ((uVar2 & 1) == 0) {
      uVar5 = (uint)*(byte *)(iVar3 + iVar6);
      uVar1 = (*(byte *)(iVar3 + 1 + iVar6) & 0xf) << 8;
    }
    else {
      uVar1 = (int)(*(byte *)(iVar3 + iVar6) & 0xf0) >> 4;
      uVar5 = (uint)*(byte *)(iVar3 + 1 + iVar6) << 4;
    }
    uVar5 = uVar5 | uVar1;
  } while ((uVar2 + 1 == uVar5) && (uVar2 = uVar5, uStack_10 < param_3));
  if ((uVar5 < 2) || ((*(uint *)(param_1 + 0x4c) < uVar5 && (uVar5 <= *(uint *)(param_1 + 0x50)))))
  {
    uVar4 = 0xfffffc70;
  }
  else {
    param_4[1] = uStack_10;
    param_4[2] = uVar5;
    uVar4 = 0;
  }
  return uVar4;
}

/* @k10d rt_compute_byte_checksum @ 0x1053a6be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint rt_compute_byte_checksum(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  for (iVar3 = 0xb; 0 < iVar3; iVar3 = iVar3 + -1) {
    bVar1 = *param_1;
    param_1 = param_1 + 1;
    uVar2 = ((int)uVar2 >> 1) + (uVar2 & 1) * 0x80 + (uint)bVar1 & 0xff;
  }
  return uVar2;
}

/* @k10d rt_compute_indexed_lookup_value @ 0x10542e4a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Computes a linear index from two coordinates and a stride, passes it to a helper, and
 *   stores the resulting value in an output pointer.
 * summary:
 *   Reads a stride from offset 0x14 and a base from offset 0x38 of the context object. It
 *   calculates an index as base + (param_3[0] - 2) * stride + param_3[1] * stride, passes
 *   this to transfer_data_via_virtual_method, and then passes the result from
 *   transfer_data_via_virtual_method (via uStack_1c) along with the stride to
 *   unsigned_divide. The final result is written to *param_4, and the return value of
 *   transfer_data_via_virtual_method is returned.
 * @end */

int rt_compute_indexed_lookup_value(int param_1,int param_2,int *param_3,uint *param_4)

{
  int iVar1;
  uint uVar2;
  uint uStack_1c;
  
  uVar2 = *(uint *)(param_1 + 0x14);
  iVar1 = transfer_data_via_virtual_method(param_1,*(int *)(param_1 + 0x38) + (*param_3 + -2) * uVar2,param_3[1] * uVar2
                       ,param_2,(int *)&uStack_1c);
  uVar2 = unsigned_divide(uStack_1c,uVar2);
  *param_4 = uVar2;
  return iVar1;
}
