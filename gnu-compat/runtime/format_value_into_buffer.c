/* @k10d format_value_into_buffer @ 0x105454b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Parses a printf-style format string and writes the formatted result into a caller-
 *   provided buffer.
 * summary:
 *   The function implements a subset of printf, supporting flags (-, +, 0, space, #),
 *   width, precision, and conversion specifiers for integers (d, u, x, X, o), floating-
 *   point (f, e, g), characters (c), and strings (s). It uses helper functions for division
 *   and string length, and writes the final output via memcpy_bytes (likely a memcpy or
 *   similar). The return value is the number of characters written.
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
#include "runtime_lib_ops.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

/* WARNING: Instruction at (ram,0x105456ba) overlaps instruction at (ram,0x105456b8)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int format_value_into_buffer(uint8_t *param_1,void *param_2_p,void *param_3_p,int param_4)

{
  uint32_t *param_2 = param_2_p;
  int *param_3 = param_3_p;
  byte bVar1;
  bool bVar2;
  int *piVar3;
  uint32_t *puVar4;
  uint *puVar5;
  char cVar7;
  int iVar6;
  byte bVar8;
  byte *pbVar9;
  byte *pbVar10;
  byte *pbVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  uint8_t *puVar15;
  /* stock frame offsets 0x250..0x28: local_250[510] MUST immediately precede local_52[6]
   * because %d/%u/%x/%X/%o/%p write digits backwards from (local_52 + 1) down into local_250[509..0]
   * (caught live by b19_sysparam_shoot_adccalib_afe: -1736977024 smashed local_28 & caller stack). */
  struct {
    byte local_250[510];
    byte local_52[6];
    uint auStack_4c[2];
    uint* puStack_44;
    byte* pbStack_40;
    uint uStack_3c;
    int iStack_38;
    int iStack_34;
    byte* pbStack_30;
    byte* pbStack_2c;
  } frame_;
  uint32_t local_28;

  pbVar11 = (byte *)0x0;
  local_28 = 0;
  frame_.iStack_34 = 0;
  frame_.local_52[2] = frame_.local_52[2] & 7;
  frame_.local_52[1] = 0;
  frame_.pbStack_40 = frame_.local_52 + 1;
  pbVar10 = (byte *)*param_2;
  while( true ) {
    while( true ) {
      while( true ) {
        while( true ) {
          while (pbVar9 = pbVar10 + 1, *pbVar9 == 0x2d) {
            frame_.local_52[2] = frame_.local_52[2] & 0xdf | 0x80;
            pbVar10 = pbVar9;
          }
          if (*pbVar9 != 0x2b) break;
          frame_.local_52[2] = frame_.local_52[2] & 0xef | 0x40;
          local_28 = 0x2b0000;
          pbVar10 = pbVar9;
        }
        if (*pbVar9 != 0x30) break;
        pbVar10 = pbVar9;
        if ((frame_.local_52[2] & 0x80) == 0) {
          frame_.local_52[2] = frame_.local_52[2] | 0x20;
        }
      }
      if (*pbVar9 != 0x20) break;
      pbVar10 = pbVar9;
      if ((frame_.local_52[2] & 0x40) == 0) {
        frame_.local_52[2] = frame_.local_52[2] | 0x10;
        local_28 = 0x200000;
      }
    }
    if (*pbVar9 != 0x23) break;
    frame_.local_52[2] = frame_.local_52[2] | 8;
    pbVar10 = pbVar9;
  }
  if ((DAT_106220f1[*pbVar9] & 0x20) == 0) {
    if (*pbVar9 == 0x2a) {
      piVar3 = (int *)*param_3;
      pbVar9 = pbVar10 + 2;
      *param_3 = (int)(piVar3 + 1);
      frame_.iStack_34 = *piVar3;
      if (frame_.iStack_34 < 0) {
        frame_.iStack_34 = -frame_.iStack_34;
        frame_.local_52[2] = frame_.local_52[2] & 0xdf | 0x80;
      }
    }
  }
  else {
    frame_.iStack_34 = 0;
    do {
      frame_.iStack_34 = frame_.iStack_34 * 10 + (uint)*pbVar9 + -0x30;
      pbVar9 = pbVar9 + 1;
    } while ((DAT_106220f1[*pbVar9] & 0x20) != 0);
  }
  if (*pbVar9 == 0x2e) {
    pbVar10 = pbVar9 + 1;
    if ((DAT_106220f1[*pbVar10] & 0x20) == 0) {
      if (*pbVar10 == 0x2a) {
        puVar4 = (uint32_t *)*param_3;
        *param_3 = (int)(puVar4 + 1);
        pbVar11 = (byte *)*puVar4;
        pbVar10 = pbVar9 + 2;
      }
    }
    else {
      do {
        pbVar11 = (byte *)((int)pbVar11 * 10 + (uint)*pbVar10 + -0x30);
        pbVar10 = pbVar10 + 1;
      } while ((DAT_106220f1[*pbVar10] & 0x20) != 0);
    }
    uVar13 = 0;
    pbVar9 = pbVar10;
    if ((int)pbVar11 < 0) {
      pbVar11 = (byte *)0x0;
      uVar13 = 7;
    }
  }
  else {
    uVar13 = 7;
  }
  if (((*pbVar9 == 0x68) || (*pbVar9 == 0x6c)) || (*pbVar9 == 0x4c)) {
    bVar8 = *pbVar9;
    pbVar9 = pbVar9 + 1;
  }
  else {
    bVar8 = 0;
  }
  bVar1 = *pbVar9;
  frame_.pbStack_2c = frame_.pbStack_40;
  if (bVar1 != 0x66) {
    if (bVar1 < 0x67) {
      if (bVar1 != 0x58) {
        if (bVar1 < 0x59) {
          if (bVar1 == 0x25) {
            frame_.local_52[2] = frame_.local_52[2] & 0xdf;
            frame_.pbStack_2c = frame_.local_52;
            frame_.local_52[0] = *pbVar9;
            frame_.pbStack_30 = (byte *)0x1;
            goto LAB_10545db2;
          }
          if ((bVar1 != 0x45) && (bVar1 != 0x47)) {
LAB_10545d7a:
            pbVar9 = pbVar9 + ((uint)(*pbVar9 != 0) - (int)*param_2);
            if ((param_4 != 0) && (0x200 < (int)pbVar9)) {
              pbVar9 = (byte *)0x200;
            }
            memcpy_bytes(param_1,(void *)*param_2,(int)pbVar9);
            return 1;
          }
        }
        else {
          if (bVar1 == 99) {
            frame_.local_52[2] = frame_.local_52[2] & 0xdf;
            frame_.pbStack_2c = frame_.local_52;
            puVar4 = (uint32_t *)*param_3;
            *param_3 = (int)(puVar4 + 1);
            frame_.local_52[0] = (byte)*puVar4;
            frame_.pbStack_30 = (byte *)0x1;
            goto LAB_10545db2;
          }
          if (bVar1 == 100) goto LAB_1054577e;
          if (bVar1 != 0x65) goto LAB_10545d7a;
        }
        goto LAB_10545962;
      }
    }
    else if (bVar1 != 0x6f) {
      if (bVar1 < 0x70) {
        if (bVar1 == 0x67) goto LAB_10545962;
        if (bVar1 != 0x69) {
          if (bVar1 == 0x6e) {
            puVar4 = (uint32_t *)*param_3;
            if (bVar8 == 0x68) {
              *param_3 = (int)(puVar4 + 1);
              *(short *)*puVar4 = (short)*(uint *)_DAT_80014a6c/*SDRAM*/;
            }
            else {
              *param_3 = (int)(puVar4 + 1);
              *(uint32_t *)*puVar4 = *(uint *)_DAT_80014a6c/*SDRAM*/;
            }
            *param_2 = (uintptr_t)(pbVar9);
            return 0;
          }
          goto LAB_10545d7a;
        }
      }
      else {
        if (bVar1 == 0x70) {
          frame_.local_52[2] = frame_.local_52[2] & 0xdf;
          puVar5 = (uint *)*param_3;
          *param_3 = (int)(puVar5 + 1);
          frame_.auStack_4c[0] = *puVar5;
          frame_.pbStack_30 = (byte *)0x8;
          for (iVar6 = 8; 0 < iVar6; iVar6 = iVar6 + -1) {
            frame_.pbStack_2c = frame_.pbStack_2c + -1;
            if ((frame_.auStack_4c[0] & 0xf) < 10) {
              cVar7 = '0';
            }
            else {
              cVar7 = '7';
            }
            *frame_.pbStack_2c = (char)(frame_.auStack_4c[0] & 0xf) + cVar7;
            frame_.auStack_4c[0] = frame_.auStack_4c[0] >> 4;
          }
          local_28 = 0x2307800;
          goto LAB_10545db2;
        }
        if (bVar1 == 0x73) {
          frame_.local_52[2] = frame_.local_52[2] & 0xdf;
          puVar4 = (uint32_t *)*param_3;
          *param_3 = (int)(puVar4 + 1);
          frame_.pbStack_2c = (byte *)*puVar4;
          frame_.pbStack_30 = (byte *)count_string_bytes((char *)frame_.pbStack_2c);
          if (0x1ff < (int)frame_.pbStack_30) {
            frame_.pbStack_30 = (byte *)0x1ff;
          }
          if (uVar13 == 0) {
            if (0x1ff < (int)pbVar11) {
              pbVar11 = (byte *)0x1ff;
            }
            FUN_1054534e((int)(frame_.local_250), (int)(frame_.pbStack_2c), (int)(pbVar11));
            if ((int)pbVar11 < (int)frame_.pbStack_30) {
              frame_.pbStack_30 = pbVar11;
            }
          }
          else if (frame_.pbStack_30 == (byte *)0x1ff) {
            FUN_1054534e((int)(frame_.local_250), (int)(frame_.pbStack_2c), (int)(0x1ff));
          }
          else {
            copy_null_terminated_string(frame_.local_250,frame_.pbStack_2c);
          }
          frame_.pbStack_2c = frame_.local_250;
          goto LAB_10545db2;
        }
        if (bVar1 != 0x75) {
          if (bVar1 != 0x78) goto LAB_10545d7a;
          goto LAB_1054585c;
        }
      }
LAB_1054577e:
      puVar5 = (uint *)*param_3;
      *param_3 = (int)(puVar5 + 1);
      frame_.auStack_4c[0] = *puVar5;
      if (*pbVar9 == 0x75) {
        if (bVar8 == 0x68) {
          frame_.auStack_4c[0] = frame_.auStack_4c[0] & 0xffff;
        }
      }
      else {
        if (bVar8 == 0x68) {
          frame_.auStack_4c[0] = (uint)(short)frame_.auStack_4c[0];
        }
        if ((int)frame_.auStack_4c[0] < 0) {
          local_28 = 0x12d0000;
          frame_.auStack_4c[0] = -frame_.auStack_4c[0];
        }
        else if (((frame_.local_52[2] & 0x40) != 0) || ((frame_.local_52[2] & 0x10) != 0)) {
          local_28 = local_28 | 0x1000000;
        }
      }
      uVar12 = (uint)pbVar11 | uVar13 & 1;
      if (uVar13 == 0) {
        frame_.local_52[2] = frame_.local_52[2] & 0xdf;
      }
      if (0x1ff < (int)uVar12) {
        uVar12 = 0x1ff;
      }
      for (; (frame_.auStack_4c[0] != 0 || (0 < (int)uVar12)); uVar12 = uVar12 - 1) {
        frame_.pbStack_2c = frame_.pbStack_2c + -1;
        uVar13 = compute_modulo_10544c28(frame_.auStack_4c[0],10);
        *frame_.pbStack_2c = (char)uVar13 + 0x30;
        frame_.auStack_4c[0] = unsigned_divide(frame_.auStack_4c[0],10);
      }
      if (*frame_.pbStack_2c == 0) {
        local_28 = 0;
        frame_.local_52[2] = frame_.local_52[2] & 0xdf;
      }
      frame_.pbStack_30 = frame_.pbStack_40 + -(int)frame_.pbStack_2c;
      goto LAB_10545db2;
    }
LAB_1054585c:
    puVar5 = (uint *)*param_3;
    *param_3 = (int)(puVar5 + 1);
    frame_.auStack_4c[0] = *puVar5;
    if (bVar8 == 0x68) {
      frame_.auStack_4c[0] = frame_.auStack_4c[0] & 0xffff;
    }
    uVar12 = (uint)pbVar11 | uVar13 & 1;
    if (uVar13 == 0) {
      frame_.local_52[2] = frame_.local_52[2] & 0xdf;
    }
    if (*pbVar9 == 0x6f) {
      if (0x1ff < (int)uVar12) {
        uVar12 = 0x1ff;
      }
      for (; (frame_.auStack_4c[0] != 0 || (0 < (int)uVar12)); uVar12 = uVar12 - 1) {
        frame_.pbStack_2c = frame_.pbStack_2c + -1;
        *frame_.pbStack_2c = ((byte)frame_.auStack_4c[0] & 7) + 0x30;
        frame_.auStack_4c[0] = frame_.auStack_4c[0] >> 3;
      }
      if (((frame_.local_52[2] & 8) != 0) && (*frame_.pbStack_2c != 0x30)) {
        local_28 = 0x1300000;
      }
    }
    else {
      if (frame_.auStack_4c[0] == 0) {
        frame_.local_52[2] = frame_.local_52[2] & 0xf7;
      }
      if (0x1fe < (int)uVar12) {
        uVar12 = 0x1fe;
      }
      for (; (frame_.auStack_4c[0] != 0 || (0 < (int)uVar12)); uVar12 = uVar12 - 1) {
        frame_.pbStack_2c = frame_.pbStack_2c + -1;
        if ((frame_.auStack_4c[0] & 0xf) < 10) {
          cVar7 = '0';
        }
        else {
          cVar7 = *pbVar9 - 0x21;
        }
        *frame_.pbStack_2c = (char)(frame_.auStack_4c[0] & 0xf) + cVar7;
        frame_.auStack_4c[0] = frame_.auStack_4c[0] >> 4;
      }
      if (((frame_.local_52[2] & 8) != 0) && (*frame_.pbStack_2c != 0)) {
        local_28 = CONCAT22(0x230,(ushort)*pbVar9 << 8);
      }
    }
    frame_.pbStack_30 = frame_.pbStack_40 + -(int)frame_.pbStack_2c;
    goto LAB_10545db2;
  }
LAB_10545962:
  puVar5 = (uint *)*param_3;
  *param_3 = (int)(puVar5 + 2);
  uVar12 = *puVar5;
  frame_.auStack_4c[1] = puVar5[1];
  frame_.auStack_4c[0] = (frame_.auStack_4c[0] & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)((ushort)(uVar12 >> 0x10))) & ((uint64_t)0xffff)) << 16);
  if ((uVar12 & 0x80000000/*SDRAM*/) == 0) {
LAB_105459ba:
    frame_.auStack_4c[0] = uVar12;
    if (((frame_.local_52[2] & 0x40) != 0) || ((frame_.local_52[2] & 0x10) != 0)) {
      local_28 = local_28 | 0x1000000;
    }
  }
  else {
    bVar2 = false;
    if (((((uint16_t)((uint64_t)(frame_.auStack_4c[0]) >> 16)) & 0x7ff0) == 0x7ff0) && (((uVar12 & 0xfffff) != 0 || (frame_.auStack_4c[1] != 0)))) {
      bVar2 = true;
    }
    if (bVar2) goto LAB_105459ba;
    local_28 = 0x12d0000;
    frame_.auStack_4c[0] = uVar12 ^ 0x80000000/*SDRAM*/;
  }
  if ((((uint16_t)((uint64_t)(frame_.auStack_4c[0]) >> 16)) & 0x7ff0) == 0x7ff0) {
    if (((frame_.auStack_4c[0] & 0xfffff) == 0) && (frame_.auStack_4c[1] == 0)) {
      frame_.pbStack_2c = &DAT_10622234;
    }
    else {
      frame_.pbStack_2c = &DAT_10622238;
    }
    frame_.pbStack_30 = (byte *)0x3;
    goto LAB_10545db2;
  }
  frame_.puStack_44 = &frame_.auStack_4c[0];
  frame_.iStack_38 = rt_normalize_fixed_point_value_10546d6a(frame_.puStack_44);
  uVar13 = (uint)pbVar11 | uVar13 & 6;
  iVar6 = frame_.iStack_38;
  if (*pbVar9 == 0x66) {
    frame_.uStack_3c = 0;
  }
  else {
    frame_.uStack_3c = (uint)*pbVar9;
    if (*pbVar9 != 0x65) {
      if (frame_.uStack_3c != 0x45) {
        if (uVar13 == 0) {
          uVar13 = 1;
        }
        if ((frame_.iStack_38 < -4) || ((int)uVar13 <= frame_.iStack_38)) {
          frame_.uStack_3c = *pbVar9 - 2;
          uVar13 = uVar13 - 1;
          iVar6 = 0;
        }
        else {
          frame_.uStack_3c = 0;
          uVar13 = (uVar13 - frame_.iStack_38) - 1;
        }
        goto LAB_10545a80;
      }
      frame_.uStack_3c = (uint)*pbVar9;
    }
    iVar6 = 0;
  }
LAB_10545a80:
  frame_.local_250[0] = 0;
  frame_.pbStack_2c = frame_.local_250 + 1;
  iVar6 = increment_decimal_string(&frame_.pbStack_2c,frame_.puStack_44,iVar6,uVar13);
  if (iVar6 != 0) {
    if (frame_.uStack_3c == 0) {
      if (((*pbVar9 == 0x67) || (*pbVar9 == 0x47)) && (frame_.pbStack_2c[-1] == 0x30)) {
        frame_.pbStack_2c = frame_.pbStack_2c + -1;
      }
      if (iVar6 == 1) {
        frame_.local_250[0] = 0x31;
      }
    }
    else {
      frame_.local_250[1] = 0x31;
      frame_.iStack_38 = frame_.iStack_38 + 1;
    }
  }
  if ((frame_.local_52[2] & 8) == 0) {
    frame_.pbStack_2c = frame_.pbStack_2c + -1;
    if ((*pbVar9 == 0x67) || (*pbVar9 == 0x47)) {
      bVar8 = *frame_.pbStack_2c;
      while (bVar8 == 0x30) {
        frame_.pbStack_2c = frame_.pbStack_2c + -1;
        bVar8 = *frame_.pbStack_2c;
      }
    }
    if (*frame_.pbStack_2c != 0x2e) {
      frame_.pbStack_2c = frame_.pbStack_2c + 1;
    }
  }
  if (frame_.uStack_3c != 0) {
    *frame_.pbStack_2c = (byte)frame_.uStack_3c;
    frame_.pbStack_2c = frame_.pbStack_2c + 1;
    if (frame_.iStack_38 < 0) {
      *frame_.pbStack_2c = 0x2d;
      frame_.iStack_38 = -frame_.iStack_38;
    }
    else {
      *frame_.pbStack_2c = 0x2b;
    }
    iVar6 = frame_.iStack_38;
    frame_.pbStack_2c = frame_.pbStack_2c + 1;
    if (99 < frame_.iStack_38) {
      cVar7 = rt_integer_divide(frame_.iStack_38,100);
      *frame_.pbStack_2c = cVar7 + 0x30;
      frame_.pbStack_2c = frame_.pbStack_2c + 1;
      frame_.iStack_38 = rt_compute_modulo_10546d1c(iVar6,100);
    }
    iVar6 = frame_.iStack_38;
    cVar7 = rt_integer_divide(frame_.iStack_38,10);
    *frame_.pbStack_2c = cVar7 + 0x30;
    frame_.pbStack_2c = frame_.pbStack_2c + 1;
    cVar7 = rt_compute_modulo_10546d1c(iVar6,10);
    *frame_.pbStack_2c = cVar7 + 0x30;
    frame_.pbStack_2c = frame_.pbStack_2c + 1;
  }
  *frame_.pbStack_2c = 0;
  if (frame_.local_250[0] == 0) {
    frame_.pbStack_30 = frame_.pbStack_2c + (-1 - (int)frame_.local_250);
    frame_.pbStack_2c = frame_.local_250 + 1;
  }
  else {
    frame_.pbStack_30 = frame_.pbStack_2c + -(int)frame_.local_250;
    frame_.pbStack_2c = frame_.local_250;
  }
LAB_10545db2:
  if ((param_4 != 0) && (0x1ff < frame_.iStack_34)) {
    frame_.iStack_34 = 0x1ff;
  }
  iVar6 = (frame_.iStack_34 - (int)frame_.pbStack_30) - (uint)((uint8_t)((uint64_t)(local_28) >> 24));
  puVar15 = param_1;
  if (((frame_.local_52[2] & 0x20) == 0) && (iVar14 = iVar6, (frame_.local_52[2] & 0x80) == 0)) {
    while (iVar6 = iVar14 + -1, 0 < iVar14) {
      *puVar15 = 0x20;
      iVar14 = iVar6;
      puVar15 = puVar15 + 1;
    }
  }
  if (((uint8_t)((uint64_t)(local_28) >> 24)) != 0) {
    memcpy_bytes(puVar15,(char *)((int)&local_28 + 1),(uint)((uint8_t)((uint64_t)(local_28) >> 24)));
    puVar15 = puVar15 + (local_28 >> 0x18);
  }
  pbVar10 = frame_.pbStack_30;
  iVar14 = iVar6;
  if ((frame_.local_52[2] & 0x20) != 0) {
    while (iVar6 = iVar14 + -1, 0 < iVar14) {
      *puVar15 = 0x30;
      puVar15 = puVar15 + 1;
      iVar14 = iVar6;
    }
  }
  memcpy_bytes(puVar15,frame_.pbStack_2c,(int)frame_.pbStack_30);
  puVar15 = puVar15 + (int)pbVar10;
  if ((frame_.local_52[2] & 0x80) != 0) {
    while (0 < iVar6) {
      *puVar15 = 0x20;
      puVar15 = puVar15 + 1;
      iVar6 = iVar6 + -1;
    }
  }
  *param_2 = (uintptr_t)(pbVar9);
  return (int)puVar15 - (int)param_1;
}
