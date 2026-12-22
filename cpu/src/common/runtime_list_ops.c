/* RuntimeListOps (18 C-runtime buffer-pool/linked-list helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_list_ops.h"

/* @k10d parse_lens_fw_update_format @ 0x10546086
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Parses a single format specifier from a lens firmware update string, converting it to a
 *   value in the output buffer.
 * summary:
 *   The function implements a custom printf-like parser for the lens firmware update
 *   module. It handles standard specifiers like %d, %x, %s, and %f, as well as custom ones
 *   like %c and %n, using a lookup table at 0x106220f1 to identify character types. It
 *   calls parse_float_string_to_fixed to parse floating-point values and memcpy_bytes to
 *   copy strings, updating the input pointers and writing the resulting value to the
 *   destination buffer.
 * @end */
#include "runtime_lib_ops.h"

/* WARNING: Instruction at (ram,0x1054615a) overlaps instruction at (ram,0x10546158)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t parse_lens_fw_update_format(void *param_1_p,void *param_2_p,void *param_3_p)

{
  int *param_1 = param_1_p;
  int *param_2 = param_2_p;
  uint32_t *param_3 = param_3_p;
  uint *puVar1;
  uint32_t *puVar2;
  int iVar3;
  byte bVar5;
  byte *pbVar4;
  uint uVar6;
  uint64_t d_pf;
  uint32_t uVar7;
  byte *pbVar8;
  byte *pbVar9;
  uint caller_r9 = 0;
  uint uVar10;
  byte *pbVar11;
  bool bVar12;
  byte local_254 [512];
  uint *puStack_54 = (uint *)0x0;
  byte *pbStack_50;
  byte *pbStack_4c;
  int iStack_48;
  byte *pbStack_44;
  uint uStack_40;
  uint uStack_3c;
  uint uStack_38;
  uint uStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  
  pbVar11 = (byte *)(*param_2 + 1);
  pbVar9 = (byte *)*param_1;
  bVar5 = *pbVar11;
  if (bVar5 == 0x2a) {
    pbVar11 = (byte *)(*param_2 + 2);
  }
  uStack_24 = (uint)(bVar5 == 0x2a);
  if ((DAT_106220f1[*pbVar11] & 0x20) == 0) {
    iStack_2c = 0;
  }
  else {
    caller_r9 = 0;
    do {
      caller_r9 = (caller_r9 * 10 + (uint)*pbVar11) - 0x30;
      pbVar11 = pbVar11 + 1;
    } while ((DAT_106220f1[*pbVar11] & 0x20) != 0);
    iStack_2c = 1;
    if (caller_r9 == 0) {
      return 0xffffffff;
    }
  }
  uStack_28 = (uint)*pbVar11;
  if ((*pbVar11 == 0x68) || (bVar12 = uStack_28 == 0x6c, uStack_28 = (uint)*pbVar11, bVar12)) {
LAB_1054610e:
    pbVar11 = pbVar11 + 1;
  }
  else {
    if (uStack_28 == 0x4c) {
      uStack_28 = (uint)*pbVar11;
      goto LAB_1054610e;
    }
    uStack_28 = 0;
  }
  if ((uStack_24 == 0) && (*pbVar11 != 0x25)) {
    puVar2 = (uint32_t *)*param_3;
    *param_3 = (uintptr_t)(puVar2 + 1);
    puStack_54 = (uint *)*puVar2;
  }
  bVar5 = *pbVar11;
  if (bVar5 == 0x66) {
LAB_1054621c:
    uStack_3c = 4;
  }
  else if (bVar5 < 0x67) {
    if (bVar5 == 0x58) goto LAB_10546210;
    if (bVar5 < 0x59) {
      if (bVar5 != 0x25) {
        if ((bVar5 != 0x45) && (bVar5 != 0x47)) {
          return 0xffffffff;
        }
        goto LAB_1054621c;
      }
      uStack_3c = 0;
      if (*pbVar9 != 0x25) {
        return 0xfffffffe;
      }
      pbVar9 = pbVar9 + 1;
    }
    else if (bVar5 == 0x5b) {
      uStack_3c = 2;
      pbStack_44 = pbVar11 + 1;
      bVar5 = *pbStack_44;
      if (bVar5 == 0x5e) {
        pbStack_44 = pbVar11 + 2;
      }
      uStack_40 = (uint)(bVar5 == 0x5e);
      pbVar11 = pbStack_44;
      if (*pbStack_44 != 0x5d) goto LAB_105462cc;
      pbVar11 = pbStack_44 + 1;
      bVar5 = *pbVar11;
      while ((bVar5 != 0 && (*pbVar11 != 0x5d))) {
        pbVar11 = pbVar11 + 1;
LAB_105462cc:
        bVar5 = *pbVar11;
      }
      if ((pbStack_44 == pbVar11) || (pbStack_50 = pbVar9, *pbVar11 == 0)) {
        return 0xffffffff;
      }
      while ((pbStack_4c = pbStack_50, *pbStack_50 != 0 &&
             (uVar6 = check_value_in_range_list(*pbStack_50,pbStack_44,pbVar11), uStack_40 != uVar6))) {
        pbStack_50 = pbStack_4c + 1;
      }
      pbStack_50 = (byte *)((int)pbStack_50 - (int)pbVar9);
      if ((iStack_2c == 0) || ((uint32_t)(pbStack_50) < caller_r9)) {
        caller_r9 = (uint)pbStack_50;
      }
    }
    else if (bVar5 == 99) {
      uStack_3c = 1;
      if (iStack_2c == 0) {
        caller_r9 = 1;
      }
      pbStack_50 = (byte *)count_string_bytes((char *)pbVar9);
      if ((uint32_t)(pbStack_50) < caller_r9) {
        return 0xffffffff;
      }
    }
    else {
      if (bVar5 != 100) {
        if (bVar5 != 0x65) {
          return 0xffffffff;
        }
        goto LAB_1054621c;
      }
LAB_105461f8:
      uStack_3c = 10;
    }
  }
  else if (bVar5 == 0x6f) {
    uStack_3c = 8;
  }
  else if (bVar5 < 0x70) {
    if (bVar5 == 0x67) goto LAB_1054621c;
    if (bVar5 == 0x69) {
      uStack_3c = 5;
    }
    else {
      if (bVar5 != 0x6e) {
        return 0xffffffff;
      }
      uStack_3c = 3;
      uStack_30 = *(uint *)_DAT_80014a6c/*SDRAM*/;
    }
  }
  else {
    if (bVar5 != 0x70) {
      if (bVar5 == 0x73) {
        uStack_3c = 2;
        while (pbStack_50 = pbVar9, (DAT_106220f1[*pbVar9] & 4) != 0) {
          pbVar9 = pbVar9 + 1;
        }
        for (; ((DAT_106220f1[*pbStack_50] & 4) == 0 && (*pbStack_50 != 0));
            pbStack_50 = pbStack_50 + 1) {
        }
        pbStack_50 = (byte *)((int)pbStack_50 - (int)pbVar9);
        if ((iStack_2c == 0) || ((uint32_t)(pbStack_50) < caller_r9)) {
          caller_r9 = (uint)pbStack_50;
        }
        goto LAB_1054636a;
      }
      if (bVar5 == 0x75) goto LAB_105461f8;
      if (bVar5 != 0x78) {
        return 0xffffffff;
      }
    }
LAB_10546210:
    uStack_3c = 0x10;
  }
LAB_1054636a:
  puVar1 = puStack_54;
  if (3 < (int)uStack_3c) {
    bVar5 = *pbVar9;
    while ((DAT_106220f1[bVar5] & 4) != 0) {
      pbVar9 = pbVar9 + 1;
      bVar5 = *pbVar9;
    }
    iStack_48 = 0;
    if (*pbVar9 == 0x2d) {
      iStack_48 = 1;
    }
    else if (*pbVar9 != 0x2b) goto LAB_105463ba;
    if ((iStack_2c == 1) && (caller_r9 == 1)) {
      return 0xfffffffe;
    }
    pbVar9 = pbVar9 + 1;
    caller_r9 = caller_r9 - 1;
  }
LAB_105463ba:
  if (uStack_3c == 4) {
    if ((iStack_2c == 0) || (0x1ff < caller_r9)) {
      caller_r9 = 0x1ff;
    }
    if (caller_r9 == 0) {
      return 0xffffffff;
    }
    bVar5 = *pbVar9;
    pbVar4 = local_254;
    if ((DAT_106220f1[*pbVar9] & 0x20) == 0) {
      local_254[0] = *pbVar9;
      if (bVar5 != 0x2e) {
        if (local_254[0] != 0) {
          return 0xfffffffe;
        }
        return 0xffffffff;
      }
      pbVar9 = pbVar9 + 1;
      caller_r9 = caller_r9 - 1;
      if ((DAT_106220f1[*pbVar9] & 0x20) == 0) {
        uVar6 = (uint)*pbVar9;
      }
      else {
        uVar6 = (uint)*pbVar9;
        pbVar4 = local_254 + 1;
        if (caller_r9 != 0) goto LAB_105466b2;
      }
      if (uVar6 != 0) {
        return 0xfffffffe;
      }
      return 0xffffffff;
    }
    do {
      pbStack_50 = pbVar4;
      uVar10 = caller_r9;
      pbVar8 = pbVar9;
      pbVar9 = pbVar8 + 1;
      *pbStack_50 = bVar5;
      pbVar4 = pbStack_50 + 1;
      caller_r9 = uVar10 - 1;
      if ((DAT_106220f1[*pbVar9] & 0x20) == 0) {
        bVar5 = *pbVar9;
        break;
      }
      bVar5 = *pbVar9;
    } while (caller_r9 != 0);
    if (bVar5 == 0x2e) {
      bVar5 = *pbVar9;
      uVar6 = (uint)bVar5;
      if (caller_r9 == 0) goto LAB_105466b2;
      pbVar9 = pbVar8 + 2;
      *pbVar4 = bVar5;
      caller_r9 = uVar10 - 2;
      pbVar4 = pbStack_50 + 2;
    }
    while( true ) {
      pbStack_50 = pbVar4;
      uVar6 = (uint)*pbVar9;
      pbVar4 = pbStack_50;
LAB_105466b2:
      pbStack_50 = pbVar4;
      if ((DAT_106220f1[uVar6] & 0x20) == 0) break;
      bVar5 = *pbVar9;
      if (caller_r9 == 0) goto code_r0x105466c4;
      pbVar9 = pbVar9 + 1;
      *pbStack_50 = bVar5;
      caller_r9 = caller_r9 - 1;
      pbVar4 = pbStack_50 + 1;
    }
    bVar5 = *pbVar9;
code_r0x105466c4:
    if (((bVar5 == 0x65) || (*pbVar9 == 0x45)) && (caller_r9 != 0)) {
      pbVar4 = pbVar9 + 1;
      *pbStack_50 = *pbVar9;
      pbVar8 = pbStack_50 + 1;
      iVar3 = caller_r9 - 1;
      if (((*pbVar4 == 0x2d) || (*pbVar4 == 0x2b)) && (iVar3 != 0)) {
        *pbVar8 = *pbVar4;
        iVar3 = caller_r9 - 2;
        pbVar4 = pbVar9 + 2;
        pbVar8 = pbStack_50 + 2;
      }
      pbStack_50 = pbVar8;
      pbVar9 = pbVar4;
      if ((DAT_106220f1[*pbVar9] & 0x20) == 0) {
        bVar5 = *pbVar9;
code_r0x10546716:
        if (bVar5 != 0) {
          return 0xfffffffe;
        }
        return 0xffffffff;
      }
      bVar5 = *pbVar9;
      if (iVar3 == 0) goto code_r0x10546716;
      while( true ) {
        pbVar9 = pbVar9 + 1;
        *pbStack_50 = bVar5;
        pbStack_50 = pbStack_50 + 1;
        iVar3 = iVar3 + -1;
        if (((DAT_106220f1[*pbVar9] & 0x20) == 0) || (iVar3 == 0)) break;
        bVar5 = *pbVar9;
      }
    }
    *pbStack_50 = 0;
    if (uStack_24 == 0) {
      d_pf = rt_parse_float_string_to_fixed(local_254);
      uStack_38 = (uint)(d_pf >> 32);
      if (iStack_48 != 0) {
        uStack_38 = uStack_38 ^ 0x80000000/*SDRAM*/;
      }
      if ((uStack_28 == 0x6c) || (uStack_28 == 0x4c)) {
        *puStack_54 = uStack_38;
        puStack_54[1] = (uint)d_pf;
      }
      else {
        uVar6 = encode_float32_to_fixed_point(uStack_38,(uint)d_pf);
        *puStack_54 = uVar6;
      }
    }
    goto LAB_105467a0;
  }
  if ((int)uStack_3c < 5) {
    if ((uStack_3c == 1) || (uStack_3c == 2)) {
      if (caller_r9 == 0) {
        if ((uStack_3c == 2) && (*pbVar9 != 0)) {
          return 0xfffffffe;
        }
        return 0xffffffff;
      }
      if ((uStack_24 == 0) && (memcpy_bytes(puStack_54,pbVar9,caller_r9), uStack_3c == 2)) {
        *(uint8_t *)(caller_r9 + (int)puVar1) = 0;
      }
      pbVar9 = pbVar9 + caller_r9;
      goto LAB_105467a0;
    }
    if (uStack_3c != 3) goto LAB_105467a0;
  }
  else {
    if (uStack_3c == 5) {
      if (*pbVar9 == 0x30) {
        if ((pbVar9[1] == 0x78) || (pbVar9[1] == 0x58)) {
          uStack_3c = 0x10;
        }
        else {
          uStack_3c = 8;
        }
      }
      else {
        uStack_3c = 10;
      }
LAB_1054648e:
      if ((*pbVar9 == 0x30) && ((pbVar9[1] == 0x78 || (pbVar9[1] == 0x58)))) {
        if ((iStack_2c == 0) || (2 < caller_r9)) {
          pbVar9 = pbVar9 + 2;
          caller_r9 = caller_r9 - 2;
        }
        else if (caller_r9 == 2) {
          if (*pbVar9 != 0) {
            return 0xfffffffe;
          }
          return 0xffffffff;
        }
      }
    }
    else if ((uStack_3c != 8) && (uStack_3c != 10)) {
      if (uStack_3c != 0x10) goto LAB_105467a0;
      goto LAB_1054648e;
    }
    if ((DAT_106220f1[*pbVar9] & 0x30) == 0) {
      if (*pbVar9 != 0) {
        return 0xfffffffe;
      }
      return 0xffffffff;
    }
    uVar6 = *pbVar9 & 0xdf;
    if (uVar6 < 0x41) {
      uVar6 = (uint)*pbVar9;
      iVar3 = 0x30;
    }
    else {
      iVar3 = 0x37;
    }
    uStack_30 = uVar6 - iVar3;
    if (uStack_3c <= uStack_30) {
      return 0xfffffffe;
    }
    if (iStack_2c == 1) {
      caller_r9 = caller_r9 - 1;
    }
    while (((pbVar9 = pbVar9 + 1, iStack_2c == 0 || (caller_r9 != 0)) &&
           ((DAT_106220f1[*pbVar9] & 0x30) != 0))) {
      if ((*pbVar9 & 0xdf) < 0x41) {
        pbStack_50 = (byte *)(*pbVar9 - 0x30);
      }
      else {
        pbStack_50 = (byte *)((*pbVar9 & 0xdf) - 0x37);
      }
      if (uStack_3c <= (uint32_t)(pbStack_50)) break;
      uStack_30 = uStack_30 * uStack_3c + (int)pbStack_50;
      caller_r9 = caller_r9 - 1;
    }
    if (iStack_48 != 0) {
      uStack_30 = -uStack_30;
    }
  }
  if (uStack_24 == 0) {
    if (uStack_28 == 0x68) {
      *(short *)puStack_54 = (short)uStack_30;
    }
    else {
      *puStack_54 = uStack_30;
    }
  }
LAB_105467a0:
  *(uint *)_DAT_80014a6c/*SDRAM*/ = (uint)(pbVar9 + (*(uint *)_DAT_80014a6c/*SDRAM*/ - *param_1));
  *param_1 = (int)pbVar9;
  *param_2 = (int)(pbVar11 + 1);
  if (((uStack_24 == 1) || (*pbVar11 == 0x6e)) || (*pbVar11 == 0x25)) {
    uVar7 = 0;
  }
  else {
    uVar7 = 1;
  }
  return uVar7;
}

/* @k10d check_value_in_range_list @ 0x105467ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t __attribute__((noinline, noipa)) check_value_in_range_list(uint param_1,byte *param_2,byte *param_3)

{
  byte *pbVar1;
  
  do {
    pbVar1 = param_2 + 1;
    if ((*pbVar1 == 0x2d) && (param_2 + 2 < param_3)) {
      if ((*param_2 <= param_1) && (param_1 <= param_2[2])) {
        return 1;
      }
      pbVar1 = param_2 + 3;
    }
    else if (*param_2 == param_1) {
      return 1;
    }
    param_2 = pbVar1;
    if (param_3 <= pbVar1) {
      return 0;
    }
  } while( true );
}

/* @k10d dispatch_lens_update_callback @ 0x10546eb8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Invokes a lens firmware update callback with adjusted pointers or a fallback routine.
 * summary:
 *   The function selects between three execution paths based on the callback pointer and a
 *   flag. If the callback is null, it calls heap_free_2 with an offset-adjusted first
 *   argument. If the flag is zero, it calls the callback with adjusted arguments;
 *   otherwise, it calls the callback with no arguments. The module context indicates this
 *   is part of the lens firmware update process.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __attribute__((noinline, noipa)) dispatch_lens_update_callback(int param_1,int param_2,code *param_3,int param_4)

{
  if (param_3 == (code *)0x0) {
    heap_free_2((void *)(uintptr_t)(param_1 - _DAT_80014a74/*SDRAM*/));
  }
  else if (param_4 == 0) {
    (*param_3)(param_1 - _DAT_80014a74/*SDRAM*/,param_2 + _DAT_80014a74/*SDRAM*/);
  }
  else {
    (*param_3)();
  }
  return;
}

/* @k10d alloc_and_init_lens_fw_buffer @ 0x10546eea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __attribute__((noinline, noipa)) alloc_and_init_lens_fw_buffer(int buf_addr,int entry_count,int entry_stride,vec_ctor_fn init_fn,code *alloc_fn,int use_custom_alloc)

{
  int alloc_size;
  int i;

  if ((buf_addr == 0) || (use_custom_alloc != 0)) {
    if (buf_addr == 0) {
      alloc_size = entry_count * entry_stride + _DAT_80014a74/*SDRAM*/;
      if (alloc_fn == (code *)0x0) {
        buf_addr = heap_alloc_2(alloc_size);
      }
      else {
        buf_addr = (*alloc_fn)(alloc_size);
      }
      if (buf_addr != 0) {
        buf_addr = buf_addr + _DAT_80014a74/*SDRAM*/;
      }
      if (buf_addr == 0) {
        return 0;
      }
    }
    *(int *)(buf_addr - _DAT_80014a74/*SDRAM*/) = entry_count;
  }
  if ((init_fn != (vec_ctor_fn)0x0) && (i = 0, 0 < entry_count)) {
    do {
      ((void (*)(void *))init_fn)((void *)(buf_addr + i * entry_stride));
      i = i + 1;
    } while (i < entry_count);
  }
  return buf_addr;
}

/* @k10d forward_six_args_to_helper_10546f88 @ 0x10546f88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after alloc_and_init_lens_fw_buffer 0x10546eea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int forward_six_args_to_helper_10546f88(int param_1, int param_2, void *param_3, uint32_t param_4, void *param_5)

{
  return alloc_and_init_lens_fw_buffer(0,param_1,param_2,param_3,param_5,0);
}

/* @k10d call_lens_update_helper_10546fa8 @ 0x10546fa8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function (alloc_and_init_lens_fw_buffer) and returns.
 * summary:
 *   This function is a one-line wrapper that calls alloc_and_init_lens_fw_buffer with no
 *   arguments. It resides in the lens_firmware_update module, which handles lens CPU
 *   firmware updates. The specific role of the callee is not provided, so the wrapper's
 *   exact purpose is limited to delegating to that helper.
 * @end */

void call_lens_update_helper_10546fa8(int param_1,int param_2,int param_3,void *param_4)

{
  alloc_and_init_lens_fw_buffer(param_1,param_2,param_3,param_4,(void *)0x0,1);
  return;
}

/* @k10d get_lens_fw_update_status @ 0x10546fbc
 * A thin forwarder to alloc_and_init_lens_fw_buffer. It passes the caller's four register
 * arguments (r4-r7: buffer, count, elem_size, init_fn) straight through and supplies the last
 * two stack arguments itself as 0,0 (the original pushes two zero words before the tail call).
 * The decompiler mistyped it as (void) reading r4_in..r7_in, which dropped every caller's
 * argument setup; the callers have been restored to pass the real arguments explicitly. @end */

int get_lens_fw_update_status(void *buf,int entry_count,int entry_stride,vec_ctor_fn init_fn)
{
  /* Forward the four register args unchanged; the two trailing stack args are the
   * default-allocator pair (alloc_fn = 0, use_custom_alloc = 0). */
  return alloc_and_init_lens_fw_buffer((int)buf,entry_count,entry_stride,init_fn,(code *)0x0,0);
}

/* @k10d iterate_lens_fw_blocks @ 0x10546fce
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over lens firmware data blocks, invoking a per-block callback and a final
 *   processing routine.
 * summary:
 *   The function takes a base pointer (param_1), a count (param_2), and a stride (param_3).
 *   If the count is -1, it derives the count from a value stored at an offset from the base
 *   pointer. It then loops backwards through the blocks, calling the function pointer in
 *   param_4 for each block address. Finally, if param_5 is non-zero, it calls
 *   dispatch_lens_update_callback with the base pointer and the total size (count *
 *   stride). This fits the 'lens_firmware_update' module context, likely preparing or
 *   processing lens firmware data before or after transfer.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __attribute__((noinline, noipa)) iterate_lens_fw_blocks(int param_1,int param_2,int param_3,code *param_4,int param_5,uint32_t param_6,
                 uint32_t param_7)

{
  int iVar1;
  int iVar2;
  uint32_t uStack_24;
  
  uStack_24 = 0;
  if (param_1 != 0) {
    if (param_2 == -1) {
      param_2 = *(int *)(param_1 - _DAT_80014a74/*SDRAM*/);
      uStack_24 = param_2 * param_3;
    }
    if (param_4 != (code *)0x0) {
      iVar1 = 0;
      iVar2 = param_1 + (param_2 + -1) * param_3;
      if (0 < param_2) {
        do {
          (*param_4)(iVar2,2);
          iVar1 = iVar1 + 1;
          iVar2 = iVar2 - param_3;
        } while (iVar1 < param_2);
      }
    }
    if (param_5 != 0) {
      dispatch_lens_update_callback((int)(param_1),(int)(uStack_24),(code *)(param_6),(int)(param_7));
    }
  }
  return;
}

/* @k10d lens_fw_update_teardown @ 0x10547044
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Invokes a single cleanup routine (iterate_lens_fw_blocks) to tear down lens firmware
 *   update state.
 * summary:
 *   A one-line wrapper that calls iterate_lens_fw_blocks and returns. It is referenced by
 *   several verified deleting destructors of classes in the lens_firmware_update module,
 *   suggesting it performs module-level cleanup or resource release during object
 *   destruction. The specific behavior of iterate_lens_fw_blocks is unknown, so the exact
 *   resources freed are not determinable.
 * @end */

void lens_fw_update_teardown(int r4_in,int r5_in,int r6_in,void *r7_in,int param_5)

{
  
  iterate_lens_fw_blocks(r4_in,r5_in,r6_in,r7_in,param_5,0,0);
  return;
}

/* @k10d call_lens_update_helper_1054705e @ 0x1054705e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after lens_fw_update_teardown 0x10547044)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void call_lens_update_helper_1054705e(int param_1,int param_2,int param_3,void *param_4,uint32_t param_5,
                 uint32_t param_6)

{
  iterate_lens_fw_blocks(param_1,param_2,param_3,param_4,1,param_5,param_6);
  return;
}

/* @k10d initialize_lens_update_object @ 0x1054707a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes a lens firmware update object by delegating to fill_byte_array with a
 *   zeroed middle parameter.
 * summary:
 *   This function is a thin wrapper that calls fill_byte_array with param_1, 0, and
 *   param_2. It is called by constructors of several classes in the lens_firmware_update
 *   module, suggesting it performs standard object initialization for lens firmware update
 *   components. The specific behavior depends on fill_byte_array, which is not yet named.
 * @end */

void initialize_lens_update_object(void *buf, int byte_count)

{
  /* Zero-fill `byte_count` bytes at `buf` via fill_byte_array (fill value = 0). */
  fill_byte_array(buf, 0, byte_count);
  return;
}

/* @k10d call_lens_update_helper_10547090 @ 0x10547090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

void call_lens_update_helper_10547090(void)

{
  call_two_unnamed_helpers_105470e8();
  return;
}

/* @k10d process_pending_update_queue @ 0x105470a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Drains a linked list of pending items, invoking a virtual method on each node to
 *   process or finalize it.
 * summary:
 *   Iterates through a singly linked list pointed to by r8. For each node, it unlinks the
 *   node from the list and calls the virtual method at offset 8. If the node's field at
 *   offset 4 is zero, the method is called with no arguments; otherwise, it is called with
 *   the field value and the constant 2. This pattern is typical for processing a queue of
 *   tasks or events, such as firmware update steps or status notifications.
 * @end */

void process_pending_update_queue(void)

{
  int iVar1;
  int *caller_r8 = (int *)&_DAT_8005b494;
  
  iVar1 = *caller_r8;
  while (iVar1 != 0) {
    iVar1 = *caller_r8;
    *caller_r8 = *(int *)*caller_r8;
    if (*(int *)(iVar1 + 4) == 0) {
      (((vtbl_entry*)(iVar1))[1].fn)();
    }
    else {
      (((vtbl_entry*)(iVar1))[1].fn)(*(int *)(iVar1 + 4),2);
    }
    iVar1 = *caller_r8;
  }
  return;
}

/* @k10d prepend_to_singly_linked_list @ 0x105470da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Inserts a node at the head of a singly-linked list by updating the head pointer and the
 *   node's next field.
 * summary:
 *   The function takes a pointer to a node (param_1), sets its 'next' field to the current
 *   head of the list (stored in _DAT_8005b494), and then updates the head pointer to point
 *   to the new node. This is a standard O(1) prepend operation for a singly-linked list.
 *   The module context suggests this list may be used for managing lens firmware update
 *   states or events, but the mechanical operation is unambiguous.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prepend_to_singly_linked_list(uint32_t *new_node)

{
  /* new_node->next = current head; then head = new_node (delay-slot store) */
  *new_node = _DAT_8005b494;
  _DAT_8005b494 = (uintptr_t)new_node;
}

/* @k10d call_two_unnamed_helpers_105470e8 @ 0x105470e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Sequentially invokes two unnamed helper functions with no arguments.
 * summary:
 *   The function contains no local logic and simply calls iterate_lens_fw_update_entries
 *   followed by empty_noop_function_1045bc0c. Both callees are unnamed, so their specific
 *   roles are unknown. The source module is lens_firmware_update, but the function's own
 *   code does not reveal specific lens-update behavior.
 * @end */
#include "settings_pair_mgr.h"

void __attribute__((noinline, noipa)) call_two_unnamed_helpers_105470e8(void)

{
  iterate_lens_fw_update_entries();
  empty_noop_function_1045bc0c(0);
  return;
}

/* @k10d iterate_lens_fw_update_entries @ 0x105470fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over a fixed-size array of lens firmware update records and invokes a handler
 *   for each valid entry.
 * summary:
 *   The function walks an array of 0x18-byte structures starting at DAT_80014a6c+8, using
 *   the count at DAT_80014a6c+4. For each entry, it checks if the first field is non-
 *   negative and calls poll_transfer_state with a pointer to that entry. The module context
 *   indicates this is part of the lens firmware update process.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __attribute__((noinline, noipa)) iterate_lens_fw_update_entries(void)

{
  int *piVar1;
  
  for (piVar1 = *(int **)(_DAT_80014a6c/*SDRAM*/ + 8);
      piVar1 <= (int *)(*(int *)(_DAT_80014a6c/*SDRAM*/ + 8) + *(int *)(_DAT_80014a6c/*SDRAM*/ + 4) * 0x18 + -0x18);
      piVar1 = piVar1 + 6) {
    if (-1 < *piVar1) {
      poll_transfer_state(piVar1);
    }
  }
  return;
}

/* @k10d poll_transfer_state @ 0x10547144
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Polls a transfer state structure, advances progress counters based on callee results,
 *   and resets the structure to idle upon completion.
 * summary:
 *   The function operates on a state structure where the first field is a handle (-1
 *   indicates idle) and fields 2-5 track progress. It calls return_zero_stub_1045bc08 to
 *   check for progress; if incomplete, it updates counters and calls
 *   copy_bytes_forward_or_backward. If return_zero_stub_1045bc04 indicates completion (high
 *   word is 0), it optionally calls insert_into_sorted_block_list and resets the structure
 *   to idle. The module context suggests a firmware update, but the function itself only
 *   manages generic state transitions.
 * @end */
#include "settings_pair_mgr.h"
#include "runtime_lib_ops.h"

uint32_t __attribute__((noinline, noipa)) poll_transfer_state(int *param_1)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  if (*param_1 == -1) {
    uVar1 = 0xffffffff;
  }
  else {
    if ((*(byte *)(param_1 + 1) & 0x10) == 0) {
      iVar3 = param_1[4] - param_1[2];
      if (0 < iVar3) {
        iVar2 = return_zero_stub_1045bc08(*param_1,param_1[2],iVar3);
        if (iVar2 < iVar3) {
          if (iVar2 < 1) {
            if (iVar2 < 0) {
              *(byte *)(param_1 + 1) = *(byte *)(param_1 + 1) | 4;
            }
          }
          else {
            rt_copy_bytes_forward_or_backward(param_1[2],param_1[2] + iVar2,iVar3 - iVar2);
            param_1[4] = param_1[4] - iVar2;
            param_1[5] = param_1[5] + iVar2;
          }
          return 0xffffffff;
        }
        param_1[4] = param_1[2];
        param_1[5] = param_1[3];
      }
    }
    uVar4 = return_zero_stub_1045bc04(*param_1);
    if (uVar4 == 0) {
      if ((*(byte *)(param_1 + 1) & 0x20) != 0) {
        insert_into_sorted_block_list((int *)param_1[2],(int *)uVar4);
      }
      *param_1 = -1;
      param_1[4] = 0;
      param_1[2] = 0;
      *(uint8_t *)(param_1 + 1) = 0;
      param_1[3] = 0;
      param_1[5] = 0;
      uVar1 = 0;
    }
    else {
      uVar1 = 0xffffffff;
    }
  }
  return uVar1;
}

/* @k10d insert_into_sorted_block_list @ 0x10547218
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Inserts a block descriptor into a sorted linked list, coalescing adjacent blocks and
 *   freeing merged memory.
 * summary:
 *   The function manipulates a global list structure at _DAT_80014b18, which tracks memory
 *   blocks defined by a pointer and a size field. It inserts the block pointed to by
 *   param_1 into the list in sorted order. If the new block is adjacent to an existing
 *   block, it merges them by updating the size and pointer, and calls update_min_max_bounds
 *   to free the combined region. This behavior is characteristic of a memory allocator's
 *   free-list management, specifically the coalescing of adjacent free blocks.
 * @end */
#include "settings_pair_mgr.h"

/* WARNING: Instruction at (ram,0x10547308) overlaps instruction at (ram,0x10547306)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __attribute__((noinline, noipa)) insert_into_sorted_block_list(int *param_1,int *param_2)

{
  uint32_t *puVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  
  if (param_1 != (int *)0x0) {
    piVar6 = param_1 + -1;
    if (((uint32_t *)_DAT_80014b18)/*SDRAM*/[2] == 0) {
      *param_1 = (int)piVar6;
      ((uint32_t *)_DAT_80014b18)/*SDRAM*/[2] = (uintptr_t)(piVar6);
      puVar1 = (uint32_t *)((uintptr_t)(_DAT_80014b18/*SDRAM*/));
      *(uint32_t *)_DAT_80014b18/*SDRAM*/ = (uintptr_t)(piVar6);
      puVar1[3] = (uintptr_t)(piVar6);
    }
    else {
      piVar3 = (int *)((int *)*(uint32_t *)_DAT_80014b18/*SDRAM*/)[1];
      param_2 = (int *)*(uint32_t *)_DAT_80014b18/*SDRAM*/;
      do {
        piVar2 = piVar3;
        piVar3 = piVar2;
        if (piVar6 < piVar2) break;
        piVar3 = (int *)piVar2[1];
        param_2 = piVar2;
      } while (piVar2 < piVar3);
      *param_1 = (int)piVar3;
      param_2[1] = (int)piVar6;
      if (piVar6 < (int *)((uint32_t *)_DAT_80014b18)/*SDRAM*/[2]) {
        ((uint32_t *)_DAT_80014b18)/*SDRAM*/[2] = (uintptr_t)(piVar6);
      }
      if (piVar3 == (int *)(*piVar6 + 4 + (int)piVar6)) {
        *param_1 = piVar3[1];
        *piVar6 = *piVar6 + *piVar3 + 4;
        ((uint32_t *)_DAT_80014b18)/*SDRAM*/[3] = (uintptr_t)(piVar6);
      }
      if (param_2 == (int *)((int)param_1 + (-8 - *param_2))) {
        param_2[1] = *param_1;
        *param_2 = *param_2 + *piVar6 + 4;
        ((uint32_t *)_DAT_80014b18)/*SDRAM*/[3] = (uintptr_t)(param_2);
        piVar6 = param_2;
      }
      if (piVar6[1] == (int)((uint32_t *)_DAT_80014b18)/*SDRAM*/[2]) {
        *(uint32_t *)_DAT_80014b18/*SDRAM*/ = (uintptr_t)(piVar6);
      }
    }
    if (*piVar6 + 4 + (int)piVar6 == (int)((uint32_t *)_DAT_80014b18)/*SDRAM*/[1]) {
      piVar3 = (int *)((uint32_t *)_DAT_80014b18)/*SDRAM*/[2];
      if (piVar3 == piVar6) {
        ((uint32_t *)_DAT_80014b18)/*SDRAM*/[2] = 0;
      }
      else {
        piVar2 = piVar3;
        if (piVar6 == param_2) {
          while (piVar4 = piVar2, param_2 = piVar3, piVar4 < piVar6) {
            piVar3 = piVar4;
            piVar2 = (int *)piVar4[1];
          }
        }
        param_2[1] = piVar6[1]; // NOLINT(clang-analyzer-core.NullDereference) — stock has same unguarded access; param_2 always valid here (set from _DAT_80014b18 or loop)
        *(uint32_t *)_DAT_80014b18/*SDRAM*/ = (uintptr_t)(param_2);
        if (piVar6 <= (int *)((uint32_t *)_DAT_80014b18)/*SDRAM*/[3]) {
          ((uint32_t *)_DAT_80014b18)/*SDRAM*/[3] = ((uint32_t *)_DAT_80014b18)/*SDRAM*/[2];
        }
      }
      iVar5 = update_min_max_bounds(-(*piVar6 + 4));
      if (iVar5 != -1) {
        ((uint32_t *)_DAT_80014b18)/*SDRAM*/[1] = (uintptr_t)(piVar6);
      }
    }
  }
  return;
}
