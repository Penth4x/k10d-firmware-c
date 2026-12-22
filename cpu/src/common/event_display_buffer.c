#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "event_display_buffer.h"
#include "display_state_alloc.h"
#include "event_queue_mgr_285.h"
#include "camera_model_info.h"

/* @k10d cls_105f9250_delete @ 0x10527c3a
 * name: verified (structural evidence: stores vtable 0x105f9250 to *this; heap_free(this) under (param_2 & 1))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9250 (vtable 0x105f9250): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9250 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f9250_delete(cls_105f9250 *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != (cls_105f9250 *)0x0) {
    param_1->field_0x208 = (uint32_t)&DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_10527b60,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)&param_1->field_0x8,0x10,0x10,(void *)free_heap_if_flag_set_10527b20,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d sum_loop_over_struct_array @ 0x10527ca4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of pointers stored in a struct and sums the results of calling a
 *   helper on each.
 * summary:
 *   Reads a count from offset 0x210 of the input struct. If the count is positive, it loops
 *   that many times, reading a pointer from the struct at offset 0x214 plus the loop index,
 *   and calls the function at 0x10526df0 with that pointer and the struct base as
 *   arguments. It accumulates the integer return values into a total and returns that sum.
 *   The callee at 0x10526df0 is not identified in the database.
 * @end */

int sum_loop_over_struct_array(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = FUN_10526df0
                        (*(uint32_t *)((int)param_1->field_0x214 + iVar2),param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  return iVar4;
}

/* @k10d sum_call_results_over_array @ 0x10527ce6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of pointers and sums the return values of a helper called on
 *   each.
 * summary:
 *   Reads a count from param_1[0x83]. If positive, loops that many times, calling the
 *   function at 0x10526e72 with each 4-byte entry from param_1+0x214 and param_1[0] as
 *   arguments. Accumulates and returns the sum of the helper's return values. No camera-
 *   specific subsystem is identifiable from the code alone.
 * @end */

int sum_call_results_over_array(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = FUN_10526e72
                        (*(uint32_t *)((int)param_1->field_0x214 + iVar2),param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  return iVar4;
}

/* @k10d sum_pointer_table_entries @ 0x10527d28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

int sum_pointer_table_entries(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = FUN_10526eec
                        (*(uint32_t *)((int)param_1->field_0x214 + iVar2),param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  return iVar4;
}

/* @k10d sum_pointer_array_entries @ 0x10527d6a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Iterates over a count-sized array of pointers and sums the results of calling a helper
 *   on each.
 * summary:
 *   Reads a count from offset 0x20c of the object in param_1. If the count is positive, it
 *   loops that many times, stepping through a 4-byte-aligned array starting at offset
 *   0x214. For each entry, it calls the function at 0x10526f6e with the entry value and the
 *   object pointer, accumulating the return values into a total. Returns the accumulated
 *   sum.
 * @end */

int sum_pointer_array_entries(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = FUN_10526f6e
                        (*(uint32_t *)((int)param_1->field_0x214 + iVar2),param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  return iVar4;
}

/* @k10d sum_virtual_method_results @ 0x10527dac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

int sum_virtual_method_results(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = *(int *)((int)param_1->field_0x214 + iVar2);
      iVar5 = *(int *)(iVar1 + 0x208);
      iVar1 = (((vtbl_entry*)(iVar5))[11].fn)(iVar1 + ((vtbl_entry*)(iVar5))[11].adj,param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  return iVar4;
}

/* @k10d compute_weighted_virtual_sum @ 0x10527dfc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Iterates over a count of object pointers, calls a virtual method on each, sums the
 *   results, and scales by a factor.
 * summary:
 *   The function reads a count from offset 0x20c of the input structure. It loops through
 *   an array of pointers starting at offset 0x214. For each pointer, it performs a virtual
 *   call (slot 12) passing the object and the first field of the input structure. It
 *   accumulates the return values into a sum. Finally, it multiplies the sum by the value
 *   at offset 0x210 and right-shifts by 8 bits to return the result.
 * @end */

uint compute_weighted_virtual_sum(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = *(int *)((int)param_1->field_0x214 + iVar2);
      iVar5 = *(int *)(iVar1 + 0x208);
      iVar1 = (((vtbl_entry*)(iVar5))[12].fn)(iVar1 + ((vtbl_entry*)(iVar5))[12].adj,param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  return (uint)(iVar4 * param_1->field_0x210) >> 8;
}

/* @k10d accumulate_virtual_call_results_10527e56 @ 0x10527e56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

int accumulate_virtual_call_results_10527e56(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = *(int *)((int)param_1->field_0x214 + iVar2);
      iVar5 = *(int *)(iVar1 + 0x208);
      iVar1 = (((vtbl_entry*)(iVar5))[13].fn)(iVar1 + ((vtbl_entry*)(iVar5))[13].adj,param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  iVar4 = iVar4 * param_1->field_0x210;
  return (int)(((uint)(iVar4 >> 7) >> 0x18) + iVar4) >> 8;
}

/* @k10d accumulate_virtual_call_results_10527eb8 @ 0x10527eb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

int accumulate_virtual_call_results_10527eb8(cls_105f9250 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  iVar4 = 0;
  if (0 < (int)param_1->field_0x20c) {
    iVar2 = 0;
    do {
      iVar1 = *(int *)((int)param_1->field_0x214 + iVar2);
      iVar5 = *(int *)(iVar1 + 0x208);
      iVar1 = (((vtbl_entry*)(iVar5))[14].fn)(iVar1 + ((vtbl_entry*)(iVar5))[14].adj,param_1->field_0x0);
      iVar2 = iVar2 + 4;
      iVar4 = iVar1 + iVar4;
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)param_1->field_0x20c);
  }
  iVar4 = iVar4 * param_1->field_0x210;
  return (int)(((uint)(iVar4 >> 7) >> 0x18) + iVar4) >> 8;
}

/* @k10d append_to_bounded_array @ 0x10527f1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

void append_to_bounded_array(void *container, int value)

{
  uint32_t *arr;

  arr = (uint32_t *)container;
  if ((int)arr[0x83] < 0x10 && value != 0) {
    arr[0x85 + arr[0x83]] = value;
    arr[0x83] = arr[0x83] + 1;
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_10527f40 @ 0x10527f40
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   This is virtual slot 1 of cls_105f9304. It stores the constant 0x105d9168 (a vtable
 *   pointer) into the first word of the object pointed to by param_1. If param_2 has bit 0
 *   set, it calls heap_free on the object, which matches the C++ operator delete idiom of
 *   storing a vtable before freeing a heap block. The function returns void.
 * @end */

void store_vtable_and_free_if_flagged_10527f40(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d9168/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d calculate_white_balance_gains @ 0x10527f60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Computes white balance gain coefficients by averaging valid pixel values from sensor
 *   data.
 * summary:
 *   The function iterates through sensor data pointers (param_2 + 0x20..0x2c) to sum pixel
 *   values that exceed a threshold (0x80). It calculates averages for three channels and
 *   derives gain factors using reference values from param_2. The results are written to
 *   param_3 if they fall within a valid range (0x581), setting a validity flag at param_3 +
 *   0x1026. This behavior is consistent with auto white balance (AWB) gain calculation.
 * @end */

/* WARNING: Instruction at (ram,0x10527fd6) overlaps instruction at (ram,0x10527fd4)
    */

void calculate_white_balance_gains(int param_1,void *param_2,uint16_t *param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  ushort uVar3;
  uint16_t uVar4;
  uint16_t uVar5;
  uint16_t uVar6;
  uint16_t uVar7;
  uint16_t uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint16_t uVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  int iVar21;
  uint uStack_50;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  
  iVar12 = *(int *)((int)param_2 + 0x20);
  iVar13 = *(int *)((int)param_2 + 0x24);
  iVar14 = *(int *)((int)param_2 + 0x28);
  iVar21 = *(int *)((int)param_2 + 0x2c);
  uVar1 = *(uint16_t *)((int)param_2 + 0x1a);
  uVar2 = *(uint16_t *)((int)param_2 + 0x1c);
  uVar3 = *(ushort *)((int)param_2 + 0x1e);
  uVar4 = param_3[4];
  uVar5 = param_3[5];
  uVar6 = param_3[6];
  uVar7 = param_3[7];
  iVar9 = *(int *)((int)param_2 + 0x10);
  uVar20 = 0;
  iVar11 = iVar9 * *(int *)((int)param_2 + 0x14);
  uStack_50 = 0;
  uVar19 = 0;
  if (*(char *)(param_1 + 4) == '\0') {
    uVar18 = 0;
    if (0 < iVar11) {
      iVar11 = iVar11 + -3;
      iVar9 = 0;
      if (2 < iVar11) {
        do {
          if (((0x80 < *(ushort *)(iVar9 + iVar12)) || (0x80 < *(ushort *)(iVar9 + iVar13))) ||
             ((0x80 < *(ushort *)(iVar9 + iVar14) || (0x80 < *(ushort *)(iVar9 + iVar21))))) {
            uVar20 = uVar20 + *(ushort *)(iVar9 + iVar12);
            uVar18 = *(ushort *)(iVar9 + iVar13) + uVar18 + (uint)*(ushort *)(iVar9 + iVar14);
            uVar19 = uVar19 + *(ushort *)(iVar9 + iVar21);
            uStack_50 = uStack_50 + 1 & 0xffff;
          }
          iVar17 = iVar9 + 2;
          if (((0x80 < *(ushort *)(iVar17 + iVar12)) || (0x80 < *(ushort *)(iVar17 + iVar13))) ||
             ((0x80 < *(ushort *)(iVar17 + iVar14) || (0x80 < *(ushort *)(iVar17 + iVar21))))) {
            uVar20 = uVar20 + *(ushort *)(iVar17 + iVar12);
            uVar18 = *(ushort *)(iVar17 + iVar13) + uVar18 + (uint)*(ushort *)(iVar17 + iVar14);
            uVar19 = uVar19 + *(ushort *)(iVar17 + iVar21);
            uStack_50 = uStack_50 + 1 & 0xffff;
          }
          iVar17 = iVar9 + 4;
          if ((((0x80 < *(ushort *)(iVar17 + iVar12)) || (0x80 < *(ushort *)(iVar17 + iVar13))) ||
              (0x80 < *(ushort *)(iVar17 + iVar14))) || (0x80 < *(ushort *)(iVar17 + iVar21))) {
            uVar20 = uVar20 + *(ushort *)(iVar17 + iVar12);
            uVar18 = *(ushort *)(iVar17 + iVar13) + uVar18 + (uint)*(ushort *)(iVar17 + iVar14);
            uVar19 = uVar19 + *(ushort *)(iVar17 + iVar21);
            uStack_50 = uStack_50 + 1 & 0xffff;
          }
          iVar11 = iVar11 + -3;
          iVar9 = iVar9 + 6;
        } while (-1 < iVar11);
      }
      for (iVar11 = iVar11 + 2; -1 < iVar11; iVar11 = iVar11 + -1) {
        if (((0x80 < *(ushort *)(iVar9 + iVar12)) || (0x80 < *(ushort *)(iVar9 + iVar13))) ||
           ((0x80 < *(ushort *)(iVar9 + iVar14) || (0x80 < *(ushort *)(iVar9 + iVar21))))) {
          uVar20 = uVar20 + *(ushort *)(iVar9 + iVar12);
          uVar18 = *(ushort *)(iVar9 + iVar13) + uVar18 + (uint)*(ushort *)(iVar9 + iVar14);
          uVar19 = uVar19 + *(ushort *)(iVar9 + iVar21);
          uStack_50 = uStack_50 + 1 & 0xffff;
        }
        iVar9 = iVar9 + 2;
      }
    }
    if (uStack_50 < 0x79) {
      uVar20 = 0;
      uVar18 = 0;
      uVar19 = 0;
    }
    else {
      uVar20 = uVar20 / uStack_50;
      uVar18 = uVar18 / (uStack_50 << 1);
      uVar19 = uVar19 / uStack_50;
    }
  }
  else {
    uVar18 = 0;
    iStack_38 = 0;
    iStack_34 = (*(int *)((int)param_2 + 0x70) * iVar9 + *(int *)((int)param_2 + 0x6c)) * 2;
    do {
      iStack_3c = 1;
      iVar11 = iStack_34;
      iVar17 = iStack_38;
      do {
        if ((((0x80 < *(ushort *)(iVar11 + iVar12)) || (0x80 < *(ushort *)(iVar11 + iVar13))) ||
            (0x80 < *(ushort *)(iVar11 + iVar14))) || (0x80 < *(ushort *)(iVar11 + iVar21))) {
          uVar15 = (uint)*(byte *)(iVar17 + 0x105f92e2/*ROM*/);
          uVar20 = uVar15 * *(ushort *)(iVar11 + iVar12) + uVar20;
          uVar18 = uVar15 * *(ushort *)(iVar11 + iVar13) + uVar18 +
                   uVar15 * *(ushort *)(iVar11 + iVar14);
          uVar19 = uVar15 * *(ushort *)(iVar11 + iVar21) + uVar19;
          uStack_50 = uStack_50 + 1 & 0xffff;
        }
        iVar10 = iVar11 + 2;
        if (((0x80 < *(ushort *)(iVar10 + iVar12)) || (0x80 < *(ushort *)(iVar10 + iVar13))) ||
           ((0x80 < *(ushort *)(iVar10 + iVar14) || (0x80 < *(ushort *)(iVar10 + iVar21))))) {
          uVar15 = (uint)*(byte *)(iVar17 + 0x105f92ea/*ROM*/);
          uVar20 = uVar15 * *(ushort *)(iVar10 + iVar12) + uVar20;
          uVar18 = uVar15 * *(ushort *)(iVar10 + iVar13) + uVar18 +
                   uVar15 * *(ushort *)(iVar10 + iVar14);
          uVar19 = uVar15 * *(ushort *)(iVar10 + iVar21) + uVar19;
          uStack_50 = uStack_50 + 1 & 0xffff;
        }
        iVar10 = iVar11 + 4;
        if (((0x80 < *(ushort *)(iVar10 + iVar12)) || (0x80 < *(ushort *)(iVar10 + iVar13))) ||
           ((0x80 < *(ushort *)(iVar10 + iVar14) || (0x80 < *(ushort *)(iVar10 + iVar21))))) {
          uVar15 = (uint)*(byte *)(iVar17 + 0x105f92f2/*ROM*/);
          uVar20 = uVar15 * *(ushort *)(iVar10 + iVar12) + uVar20;
          uVar18 = uVar15 * *(ushort *)(iVar10 + iVar13) + uVar18 +
                   uVar15 * *(ushort *)(iVar10 + iVar14);
          uVar19 = uVar15 * *(ushort *)(iVar10 + iVar21) + uVar19;
          uStack_50 = uStack_50 + 1 & 0xffff;
        }
        iVar10 = iVar11 + 6;
        if ((((0x80 < *(ushort *)(iVar10 + iVar12)) || (0x80 < *(ushort *)(iVar10 + iVar13))) ||
            (0x80 < *(ushort *)(iVar10 + iVar14))) || (0x80 < *(ushort *)(iVar10 + iVar21))) {
          uVar15 = (uint)*(byte *)(iVar17 + 0x105f92fa/*ROM*/);
          uVar20 = uVar15 * *(ushort *)(iVar10 + iVar12) + uVar20;
          uVar18 = uVar15 * *(ushort *)(iVar10 + iVar13) + uVar18 +
                   uVar15 * *(ushort *)(iVar10 + iVar14);
          uVar19 = uVar15 * *(ushort *)(iVar10 + iVar21) + uVar19;
          uStack_50 = uStack_50 + 1 & 0xffff;
        }
        iVar17 = iVar17 + 0x20;
        iVar11 = iVar11 + 8;
        iStack_3c = iStack_3c + -1;
      } while (-1 < iStack_3c);
      iStack_38 = iStack_38 + 1;
      iStack_34 = iStack_34 + iVar9 * 2;
    } while (iStack_38 < 4);
    if (uStack_50 < 0x11) {
      uVar20 = 0;
      uVar18 = 0;
      uVar19 = 0;
    }
    else {
      uVar20 = uVar20 / uStack_50;
      uVar18 = uVar18 / (uStack_50 << 1);
      uVar19 = uVar19 / uStack_50;
    }
  }
  if (((uVar20 == 0) || (uVar19 == 0)) || (uVar18 == 0)) {
    param_3[4] = uVar4;
    param_3[5] = uVar5;
    param_3[6] = uVar6;
    param_3[7] = uVar7;
    *(uint8_t *)(param_3 + 0x1026) = 0;
  }
  else {
    uVar8 = (uint16_t)((*(ushort *)((int)param_2 + 0x18) * uVar18) / uVar20);
    param_3[4] = uVar8;
    param_3[5] = uVar1;
    param_3[6] = uVar2;
    uVar19 = (uVar3 * uVar18) / uVar19;
    uVar16 = (uint16_t)uVar19;
    param_3[7] = uVar16;
    if (((((ushort)param_3[4] < 0x581) && ((ushort)param_3[5] < 0x581)) &&
        ((ushort)param_3[6] < 0x581)) && ((uVar19 & 0xffff) < 0x581)) {
      *param_3 = uVar8;
      param_3[1] = uVar1;
      param_3[2] = uVar2;
      param_3[3] = uVar16;
      *(uint8_t *)(param_3 + 0x1026) = 1;
    }
    else {
      *(uint8_t *)(param_3 + 0x1026) = 0;
      param_3[4] = uVar4;
      param_3[5] = uVar5;
      param_3[6] = uVar6;
      param_3[7] = uVar7;
    }
  }
  *(uint8_t *)(param_1 + 4) = 0;
  return;
}

/* @k10d cls_105f91c0_new @ 0x105285a8
 * name: verified (structural evidence: heap_alloc(0x20c) when NULL; stores vtable 0x105f91c0; returns param_1)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f91c0 (vtable 0x105f91c0, 0x20c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20c) when NULL; stores vtable 0x105f91c0; returns param_1
 * @end */

cls_105f91c0 * cls_105f91c0_new(cls_105f91c0 *param_1)

{
  if ((param_1 != (cls_105f91c0 *)0x0) ||
     (param_1 = (cls_105f91c0 *)heap_alloc((void *)0x20c), param_1 != (cls_105f91c0 *)0x0)) {
    param_1->field_0x208 = (uint32_t)&DAT_105f91c0/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    get_lens_fw_update_status((char *)param_1 + 8, 0x10, 0x10, (vec_ctor_fn)alloc_and_zero_16_bytes_10528678);
    get_lens_fw_update_status((char *)param_1 + 0x108, 0x10, 0x10, (vec_ctor_fn)alloc_and_zero_16_bytes_105286ba);
  }
  return param_1;
}

/* @k10d cls_105f91c0_delete_6 @ 0x1052860e
 * name: verified (structural evidence: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f91c0 (vtable 0x105f91c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f91c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f91c0_delete_6(int param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_18[2];
  
  puVar1 = &auStack_18[0];
  if (param_1 != 0) {
    *(void **)(param_1 + 0x208) = &DAT_105f91c0/*ROM*/;
    auStack_18[0] = 0;
    auStack_18[1] = 0;
    lens_fw_update_teardown(0x108 + (uint32_t)param_1,0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(param_1 + 8,0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d alloc_and_zero_16_bytes_10528678 @ 0x10528678
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

void alloc_and_zero_16_bytes_10528678(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_105286a2 @ 0x105286a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_105286a2(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_16_bytes_105286ba @ 0x105286ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

void alloc_and_zero_16_bytes_105286ba(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_105286e2 @ 0x105286e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_105286e2(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d initialize_seven_subobject_container @ 0x105286fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Allocates a large object and initializes seven embedded sub-objects with virtual calls
 *   and helper setup.
 * summary:
 *   The function allocates a 0x311c byte object and a 4-byte pointer, initializing seven
 *   sub-objects at specific offsets using cls_105f9250_new. It performs virtual calls on
 *   these sub-objects and calls append_to_bounded_array multiple times with various offsets
 *   to configure them. The caller is a constructor for a 0x3130 byte object, indicating
 *   this is part of a larger system initialization.
 * @end */

/* WARNING: Instruction at (ram,0x10528720) overlaps instruction at (ram,0x1052871e)
    */

uint32_t * initialize_seven_subobject_container(uint32_t *param_1)

{
  cls_105f9250 *pcVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  uint32_t *puVar5;
  uint32_t *puVar6;
  uint32_t *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint32_t *puStack_5c;
  int iStack_28;
  int iStack_24;
  
  puStack_5c = param_1;
  if ((param_1 != (uint32_t *)0x0) ||
     (puStack_5c = (uint32_t *)heap_alloc((void *)0x311c), puStack_5c != (uint32_t *)0x0)) {
    puVar7 = puStack_5c;
    if ((puStack_5c != (uint32_t *)0x0) ||
       (puVar7 = (uint32_t *)heap_alloc((void *)4), puVar7 != (uint32_t *)0x0)) {
      *puVar7 = 0x105d9168/*ROM*/;
    }
    *puStack_5c = 0x105f9a44/*ROM*/;
    puStack_5c[1] = 0;
    pcVar1 = (cls_105f9250 *)(puStack_5c + 2);
    cls_105f9250_new(pcVar1);
    cls_105f9250_new((cls_105f9250 *)(puStack_5c + 0x97));
    cls_105f9250_new((cls_105f9250 *)(puStack_5c + 300));
    cls_105f9250_new((cls_105f9250 *)(puStack_5c + 0x1c1));
    cls_105f9250_new((cls_105f9250 *)(puStack_5c + 0x256));
    cls_105f9250_new((cls_105f9250 *)(puStack_5c + 0x2eb));
    cls_105f9250_new((cls_105f9250 *)(puStack_5c + 0x380));
    get_lens_fw_update_status((char *)puStack_5c + 0x1054, 0x10, 0x20c, (vec_ctor_fn)cls_105f91c0_new);
    *(uint8_t *)(puStack_5c + 0xc45) = 0;
    puStack_5c[0xc46] = 0;
    iVar9 = 0;
    iStack_28 = 3;
    iVar8 = 0;
    do {
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x125c);
      (((vtbl_entry*)(iVar10))[15].fn)
                ((int)puStack_5c + ((vtbl_entry*)(iVar10))[15].adj + iVar8 + 0x1054,iVar9);
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x125c);
      (((vtbl_entry*)(iVar10))[17].fn)((int)puStack_5c + ((vtbl_entry*)(iVar10))[17].adj + iVar8 + 0x1054);
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x1468);
      (((vtbl_entry*)(iVar10))[15].fn)
                ((int)puStack_5c + (int)((vtbl_entry*)(iVar10))[15].adj + iVar8 + 0x20c + 0x1054,iVar9 + 1
                );
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x1468);
      (((vtbl_entry*)(iVar10))[17].fn)
                ((int)puStack_5c + (int)((vtbl_entry*)(iVar10))[17].adj + iVar8 + 0x20c + 0x1054);
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x1674);
      (((vtbl_entry*)(iVar10))[15].fn)
                ((int)puStack_5c + (int)((vtbl_entry*)(iVar10))[15].adj + iVar8 + 0x418 + 0x1054,iVar9 + 2
                );
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x1674);
      (((vtbl_entry*)(iVar10))[17].fn)
                ((int)puStack_5c + (int)((vtbl_entry*)(iVar10))[17].adj + iVar8 + 0x418 + 0x1054);
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x1880);
      (((vtbl_entry*)(iVar10))[15].fn)
                ((int)puStack_5c + (int)((vtbl_entry*)(iVar10))[15].adj + iVar8 + 0x624 + 0x1054,iVar9 + 3
                );
      iVar10 = *(int *)((int)puStack_5c + iVar8 + 0x1880);
      (((vtbl_entry*)(iVar10))[17].fn)
                ((int)puStack_5c + (int)((vtbl_entry*)(iVar10))[17].adj + iVar8 + 0x624 + 0x1054);
      iVar9 = iVar9 + 4;
      iVar8 = iVar8 + 0x830;
      iStack_28 = iStack_28 + -1;
    } while (-1 < iStack_28);
    (((vtbl_entry*)(puStack_5c[0x84]))[15].fn)
              ((int)&pcVar1->field_0x0 + (int)((vtbl_entry*)(puStack_5c[0x84]))[15].adj,1);
    (((vtbl_entry*)(puStack_5c[0x243]))[15].fn)
              ((int)&((cls_105f9250 *)(puStack_5c + 0x1c1))->field_0x0 +
               (int)((vtbl_entry*)(puStack_5c[0x243]))[15].adj,2);
    (((vtbl_entry*)(puStack_5c[0x2d8]))[15].fn)
              ((int)&((cls_105f9250 *)(puStack_5c + 0x256))->field_0x0 +
               (int)((vtbl_entry*)(puStack_5c[0x2d8]))[15].adj,3);
    (((vtbl_entry*)(puStack_5c[0x36d]))[15].fn)
              ((int)&((cls_105f9250 *)(puStack_5c + 0x2eb))->field_0x0 +
               (int)((vtbl_entry*)(puStack_5c[0x36d]))[15].adj,4);
    (((vtbl_entry*)(puStack_5c[0x119]))[15].fn)
              ((int)&((cls_105f9250 *)(puStack_5c + 0x97))->field_0x0 +
               (int)((vtbl_entry*)(puStack_5c[0x119]))[15].adj,5);
    (((vtbl_entry*)(puStack_5c[0x1ae]))[15].fn)
              ((int)&((cls_105f9250 *)(puStack_5c + 300))->field_0x0 +
               (int)((vtbl_entry*)(puStack_5c[0x1ae]))[15].adj,6);
    (((vtbl_entry*)(puStack_5c[0x402]))[15].fn)
              ((int)&((cls_105f9250 *)(puStack_5c + 0x380))->field_0x0 +
               (int)((vtbl_entry*)(puStack_5c[0x402]))[15].adj,7);
    iStack_24 = 3;
    iVar8 = 0;
    do {
      iVar9 = (int)puStack_5c + iVar8 + 0x1054;
      append_to_bounded_array(pcVar1,iVar9);
      puVar7 = puStack_5c + 0x1c1;
      append_to_bounded_array(puVar7,iVar9);
      puVar2 = puStack_5c + 0x256;
      append_to_bounded_array(puVar2,iVar9);
      puVar3 = puStack_5c + 0x2eb;
      append_to_bounded_array(puVar3,iVar9);
      puVar4 = puStack_5c + 0x97;
      append_to_bounded_array(puVar4,iVar9);
      puVar5 = puStack_5c + 300;
      append_to_bounded_array(puVar5,iVar9);
      puVar6 = puStack_5c + 0x380;
      append_to_bounded_array(puVar6,iVar9);
      iVar9 = (int)puStack_5c + iVar8 + 0x1260;
      append_to_bounded_array(pcVar1,iVar9);
      append_to_bounded_array(puVar7,iVar9);
      append_to_bounded_array(puVar2,iVar9);
      append_to_bounded_array(puVar3,iVar9);
      append_to_bounded_array(puVar4,iVar9);
      append_to_bounded_array(puVar5,iVar9);
      append_to_bounded_array(puVar6,iVar9);
      iVar9 = (int)puStack_5c + iVar8 + 0x146c;
      append_to_bounded_array(pcVar1,iVar9);
      append_to_bounded_array(puVar7,iVar9);
      append_to_bounded_array(puVar2,iVar9);
      append_to_bounded_array(puVar3,iVar9);
      append_to_bounded_array(puVar4,iVar9);
      append_to_bounded_array(puVar5,iVar9);
      append_to_bounded_array(puVar6,iVar9);
      iVar9 = (int)puStack_5c + iVar8 + 0x1678;
      append_to_bounded_array(pcVar1,iVar9);
      append_to_bounded_array(puVar7,iVar9);
      append_to_bounded_array(puVar2,iVar9);
      append_to_bounded_array(puVar3,iVar9);
      append_to_bounded_array(puVar4,iVar9);
      append_to_bounded_array(puVar5,iVar9);
      append_to_bounded_array(puVar6,iVar9);
      iVar8 = iVar8 + 0x830;
      iStack_24 = iStack_24 + -1;
    } while (-1 < iStack_24);
  }
  return puStack_5c;
}

/* @k10d cls_105f9a44_delete @ 0x10528ba2
 * name: verified (structural evidence: stores vtable 0x105f9a44 to *this; heap_free(this) under (param_2 & 1))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9a44 (vtable 0x105f9a44): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9a44 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Instruction at (ram,0x10528bb8) overlaps instruction at (ram,0x10528bb6)
    */

void cls_105f9a44_delete(uint32_t *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_30[2];
  
  puVar1 = &auStack_30[0];
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105f9a44/*ROM*/;
    auStack_30[0] = 0;
    auStack_30[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x415),0x10,0x20c,(void *)cls_105f91c0_delete_6,0x0);
    param_1[0x402] = (uintptr_t)(&DAT_105f9250/*ROM*/);
    param_1[0x402] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x3c2),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x382),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x36d] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x32d),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x2ed),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x2d8] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x298),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 600),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x243] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x203),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x1c3),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x1ae] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x16e),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x12e),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x119] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0xd9),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x99),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    param_1[0x84] = (uintptr_t)(&DAT_105f91c0/*ROM*/);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 0x44),0x10,0x10,(void *)free_heap_if_flag_set_105286e2,0x0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)(param_1 + 4),0x10,0x10,(void *)free_heap_if_flag_set_105286a2,0x0);
    *param_1 = 0x105d9168/*ROM*/;
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d compute_awb_gain_and_status @ 0x10528dc4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1052912a) overlaps instruction at (ram,0x10529128)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_awb_gain_and_status(int param_1,int *param_2,void *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint16_t uVar5;
  void *puVar6;
  uint uVar7;
  uint16_t uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  void *pvVar17;
  int iVar18;
  int iVar19;
  int *piVar20;
  bool bVar21;
  bool bVar22;
  uint8_t local_64 [12];
  struct {   /* stock frame layout: the callee reads past auStack_1c */
    int auStack_1c[3];
    uint16_t uStack_10;
  
  uint8_t tail_[5];
} _cfg_1c;
  uint8_t uStack_9;
  
  piVar20 = (int *)local_64;
  invoke_virtual_slot2_on_four_objects_105294d2(param_1);
  _cfg_1c.auStack_1c[0] = 0;
  _cfg_1c.auStack_1c[1] = 0;
  _cfg_1c.auStack_1c[2] = 0;
  _cfg_1c.uStack_10 = 0;
  bVar21 = false;
  bVar22 = false;
  iVar16 = (param_2[0x10] + *param_2) * 0x20;
  if (((iVar16 == -0x880) || (iVar14 = (param_2[0x11] + param_2[1]) * 0x20, iVar14 == -0x880)) ||
     (*(char *)((int)param_2 + 0x79) != '\0')) {
    *(uint8_t *)(param_1 + 0x3114) = 1;
  }
  else {
    iVar16 = iVar16 + iVar14 + (param_2[0x12] + param_2[2]) * -0x20 + 0x500;
    *(int *)(param_1 + 4) = (int)(((uint)(iVar16 >> 7) >> 0x18) + iVar16) >> 8;
  }
  iVar16 = param_2[8];
  iVar14 = param_2[9];
  iVar9 = param_2[10];
  iVar10 = param_2[0xb];
  iVar11 = param_2[0xe];
  iVar12 = param_2[0xf];
  camera_model_info_new((int)&uStack_9);
  pvVar17 = (void *)camera_model_info_get_maker_corp((uint32_t)(&uStack_9));
  iVar18 = compare_buffer_bytes(pvVar17,&DAT_105f9a5c/*ROM*/,6);
  if (iVar18 == 0) {
    puVar6 = &DAT_105e9180/*ROM*/;
  }
  else {
    puVar6 = &DAT_105d9180/*ROM*/;
  }
  *(void **)(param_1 + 0x3118) = puVar6;
  iVar18 = 0;
  if (0 < param_2[4] * param_2[5]) {
    iVar19 = 0;
    do {
      iVar18 = iVar18 + 1;
      iVar1 = (uint)*(ushort *)(iVar16 + iVar19) * (uint)*(ushort *)(param_2 + 6);
      iVar2 = (uint)*(ushort *)(iVar14 + iVar19) * (uint)*(ushort *)((int)param_2 + 0x1a);
      iVar3 = (uint)*(ushort *)(iVar9 + iVar19) * (uint)*(ushort *)(param_2 + 7);
      iVar4 = (uint)*(ushort *)(iVar10 + iVar19) * (uint)*(ushort *)((int)param_2 + 0x1e);
      uVar8 = *(uint16_t *)(iVar19 + iVar11);
      uVar5 = *(uint16_t *)(iVar19 + iVar12);
      *piVar20 = (int)(((uint)(iVar4 >> 7) >> 0x18) + iVar4) >> 8;
      *(uint16_t *)((int)piVar20 + 6) = uVar8;
      *(uint16_t *)((int)piVar20 + 10) = uVar5;
      compute_and_dispatch_metering_zone(param_1,(int)(((uint)(iVar1 >> 7) >> 0x18) + iVar1) >> 8,
                   (int)(((uint)(iVar2 >> 7) >> 0x18) + iVar2) >> 8,
                   (int)(((uint)(iVar3 >> 7) >> 0x18) + iVar3) >> 8,*piVar20,
                   *(short *)((int)piVar20 + 6),*(short *)((int)piVar20 + 10));
      iVar19 = iVar19 + 2;
    } while (iVar18 < param_2[4] * param_2[5]);
  }
  if (*(char *)((int)param_2 + 0x79) == '\0') {
    if (*(char *)(param_1 + 0x3114) == '\0') {
      iVar16 = evaluate_weighted_threshold(param_1,&DAT_105f9a24/*ROM*/,0x100);
      if (iVar16 == 0) {
        uVar7 = sum_virtual_method_results((cls_105f9250 *)(param_1 + 0x4b0));
        if (250000 < uVar7) {
          *(uint32_t *)(param_1 + 0x914) = 0x40;
          *(uint32_t *)(param_1 + 0x46c) = 0;
          *(uint32_t *)(param_1 + 0x6c0) = 0;
          *(uint32_t *)(param_1 + 0xdbc) = 0;
        }
      }
      else {
        *(uint32_t *)(param_1 + 0x46c) = 0xa0;
        *(uint32_t *)(param_1 + 0x6c0) = 0xa0;
        *(uint32_t *)(param_1 + 0xdbc) = 0xa0;
      }
    }
    iVar16 = return_zero_stub_105295be(param_1);
    bVar21 = iVar16 != 0;
    iVar16 = check_value_above_threshold(param_1);
    bVar22 = iVar16 != 0;
    if (bVar22) {
      *(uint32_t *)(param_1 + 0x46c) = 0;
      *(uint32_t *)(param_1 + 0x6c0) = 0;
      *(uint32_t *)(param_1 + 0x914) = 0;
      *(uint32_t *)(param_1 + 0xb68) = 0;
      *(uint32_t *)(param_1 + 0xdbc) = 0;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x46c) = 0x40;
    *(uint32_t *)(param_1 + 0x914) = 0x40;
    *(uint32_t *)(param_1 + 0x6c0) = 0;
    *(uint32_t *)(param_1 + 0xb68) = 0;
    *(uint32_t *)(param_1 + 0xdbc) = 0;
  }
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 8);
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 0x704);
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 0x958);
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 0xbac);
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 0x25c);
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 0x4b0);
  accumulate_three_virtual_offsets(param_1,&_cfg_1c.auStack_1c[0],param_1 + 0xe00);
  uVar15 = (uint)(_DAT_105f9784/*ROM*/ * _cfg_1c.auStack_1c[0] + _DAT_105f9788/*ROM*/ * _cfg_1c.auStack_1c[1] + _DAT_105f978c/*ROM*/ * _cfg_1c.auStack_1c[2])
           >> 8;
  uVar7 = (uint)(_DAT_105f9790/*ROM*/ * _cfg_1c.auStack_1c[0] + _DAT_105f9794/*ROM*/ * _cfg_1c.auStack_1c[1] + _DAT_105f9798/*ROM*/ * _cfg_1c.auStack_1c[2])
          >> 8;
  uVar13 = (uint)(_DAT_105f979c/*ROM*/ * _cfg_1c.auStack_1c[0] + _DAT_105f97a0/*ROM*/ * _cfg_1c.auStack_1c[1] + _DAT_105f97a4/*ROM*/ * _cfg_1c.auStack_1c[2])
           >> 8;
  if (((uVar15 == 0) || (uVar7 == 0)) || (uVar13 == 0)) {
    *(uint16_t *)((int)param_3 + 8) = *(uint16_t *)(param_2 + 6);
    *(uint16_t *)((int)param_3 + 10) = *(uint16_t *)((int)param_2 + 0x1a);
    *(uint16_t *)((int)param_3 + 0xc) = *(uint16_t *)(param_2 + 7);
    *(uint16_t *)((int)param_3 + 0xe) = *(uint16_t *)((int)param_2 + 0x1e);
    uVar8 = 0xfffe;
  }
  else {
    *(short *)((int)param_3 + 8) = (short)((*(ushort *)(param_2 + 6) * uVar7) / uVar15);
    *(uint16_t *)((int)param_3 + 10) = *(uint16_t *)((int)param_2 + 0x1a);
    *(uint16_t *)((int)param_3 + 0xc) = *(uint16_t *)(param_2 + 7);
    *(short *)((int)param_3 + 0xe) = (short)((*(ushort *)((int)param_2 + 0x1e) * uVar7) / uVar13);
    uVar15 = (uVar15 << 8) / uVar7 & 0xffff;
    uVar7 = (uVar13 << 8) / uVar7 & 0xffff;
    iVar16 = _DAT_105f9760/*ROM*/ * uVar15 + _DAT_105f9764/*ROM*/ * 0x100 + _DAT_105f9768/*ROM*/ * uVar7;
    iVar9 = (int)(((uint)(iVar16 >> 0xb) >> 0x14) + iVar16) >> 0xc;
    iVar16 = _DAT_105f976c/*ROM*/ * uVar15 + _DAT_105f9770/*ROM*/ * 0x100 + _DAT_105f9774/*ROM*/ * uVar7;
    iVar14 = _DAT_105f9778/*ROM*/ * uVar15 + _DAT_105f977c/*ROM*/ * 0x100 + _DAT_105f9780/*ROM*/ * uVar7;
    uVar8 = (uint16_t)
            *(uint32_t *)
             (DAT_105f99a8/*ROM*/ +
             (uint)*(byte *)(*(int *)(param_1 + 0x3118) +
                            (((int)(((uint)(iVar16 >> 0xb) >> 0x14) + iVar16) >> 0xc) * 0x36) /
                            iVar9 + ((((int)(((uint)(iVar14 >> 0xb) >> 0x14) + iVar14) >> 0xc) *
                                     0x36) / iVar9) * 0x100 + 0x8080) * 4);
  }
  *(uint16_t *)((int)param_3 + 0x10) = uVar8;
  if (bVar21) {
    *(uint16_t *)((int)param_3 + 0x10) = 6;
  }
  else if (bVar22) {
    *(uint16_t *)((int)param_3 + 0x10) = 0;
  }
  camera_model_info_delete(&uStack_9,2);
  return;
}

/* @k10d invoke_virtual_method_on_indexed_object_10529454 @ 0x10529454
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Bounds-checks an index and invokes a virtual method on an object stored in a fixed-
 *   stride array.
 * summary:
 *   The function validates that param_2 is less than 0x10 (16). If valid, it calculates an
 *   offset into an array of 0x20c-byte structures starting at param_1 + 0x1054. It
 *   retrieves a pointer to the object at that index and performs a virtual call to slot 3
 *   (offset 0x1c) of the object's vtable. The 'this' pointer is adjusted by the short value
 *   at offset 0x18 of the object. If the index is out of bounds, it returns -1
 *   (0xffffffff).
 * @end */

uint32_t invoke_virtual_method_on_indexed_object_10529454(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  if (param_2 < 0x10) {
    iVar1 = *(int *)(param_1 + 0x1054 + param_2 * 0x20c + 0x208);
    uVar2 = (((vtbl_entry*)(iVar1))[3].fn)
                      (param_1 + 0x1054 + (int)((vtbl_entry*)(iVar1))[3].adj + param_2 * 0x20c);
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

/* @k10d invoke_virtual_method_on_indexed_object_10529494 @ 0x10529494
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 3 of an object found in a table indexed by param_2, passing a
 *   computed pointer as the first argument.
 * summary:
 *   The function checks if param_2 is less than 0x10. If so, it loads a pointer from a
 *   table at offset 0x1054 + param_2 * 0x20c + 0x208 within the object pointed to by
 *   param_1. It then performs a virtual call to slot 3 (offset 0x1c) of that object,
 *   passing a pointer calculated as param_1 + 0x1054 + this_adjustment + param_2 * 0x20c.
 *   If param_2 is out of range, it returns 0.
 * @end */

uint32_t invoke_virtual_method_on_indexed_object_10529494(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  if (param_2 < 0x10) {
    iVar1 = *(int *)(param_1 + 0x1054 + param_2 * 0x20c + 0x208);
    uVar2 = (((vtbl_entry*)(iVar1))[3].fn)
                      (param_1 + 0x1054 + (int)((vtbl_entry*)(iVar1))[3].adj + param_2 * 0x20c);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d invoke_virtual_slot2_on_four_objects_105294d2 @ 0x105294d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

void invoke_virtual_slot2_on_four_objects_105294d2(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int uStack_10;
  
  uStack_10 = 3;
  iVar1 = 0;
  do {
    iVar2 = param_1 + 0x1054;
    iVar3 = *(int *)(iVar2 + iVar1 + 0x208);
    (((vtbl_entry*)(iVar3))[2].fn)(((vtbl_entry*)(iVar3))[2].adj + iVar1 + iVar2);
    iVar3 = *(int *)(iVar2 + iVar1 + 0x20c + 0x208);
    (((vtbl_entry*)(iVar3))[2].fn)((int)((vtbl_entry*)(iVar3))[2].adj + iVar1 + 0x20c + iVar2);
    iVar3 = *(int *)(iVar2 + iVar1 + 0x418 + 0x208);
    (((vtbl_entry*)(iVar3))[2].fn)((int)((vtbl_entry*)(iVar3))[2].adj + iVar1 + 0x418 + iVar2);
    iVar3 = *(int *)(iVar2 + iVar1 + 0x624 + 0x208);
    (((vtbl_entry*)(iVar3))[2].fn)(iVar2 + (int)((vtbl_entry*)(iVar3))[2].adj + iVar1 + 0x624);
    iVar1 = iVar1 + 0x830;
    uStack_10 = uStack_10 + -1;
  } while (-1 < uStack_10);
  *(uint32_t *)(param_1 + 0x218) = 0x100;
  *(uint32_t *)(param_1 + 0x46c) = 0x100;
  *(uint32_t *)(param_1 + 0x6c0) = 0x100;
  *(uint32_t *)(param_1 + 0x914) = 0x100;
  *(uint32_t *)(param_1 + 0xb68) = 0x100;
  *(uint32_t *)(param_1 + 0xdbc) = 0x100;
  *(uint32_t *)(param_1 + 0x1010) = 0x100;
  return;
}

/* @k10d return_zero_stub_105295be @ 0x105295be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_105295be(uint32_t param_x0)

{
  return 0;
}

/* @k10d compare_two_offsets @ 0x105295c2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Reads two values from offsets in a struct and returns whether the first exceeds 130000.
 * summary:
 *   Calls sum_virtual_method_results twice with param_1+0x4b0 and param_1+0x25c. Stores the
 *   first result in uVar1 and discards the second. Returns true if uVar1 is greater than
 *   130000 (0x1f900). The role of sum_virtual_method_results and the struct at param_1 are
 *   unknown.
 * @end */

bool compare_two_offsets(int param_1)

{
  uint uVar1;
  
  uVar1 = sum_virtual_method_results((cls_105f9250 *)(param_1 + 0x4b0));
  sum_virtual_method_results((cls_105f9250 *)(param_1 + 0x25c));
  return 130000 < uVar1;
}

/* @k10d check_value_above_threshold @ 0x105295f8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * purpose:
 *   Returns true if a value read from an object offset exceeds a fixed threshold.
 * summary:
 *   Calls sum_virtual_method_results with param_1 + 0xe00 to retrieve an integer value.
 *   Performs a scaled comparison (value * 256 / 0x4b0000 > 3) to determine if the value
 *   exceeds a specific limit. The caller is a virtual method slot 2 of an unknown class.
 * @end */

bool check_value_above_threshold(int param_1)

{
  int iVar1;
  
  iVar1 = sum_virtual_method_results((cls_105f9250 *)(param_1 + 0xe00));
  return 3 < (uint)(iVar1 << 8) / 0x4b0000;
}
