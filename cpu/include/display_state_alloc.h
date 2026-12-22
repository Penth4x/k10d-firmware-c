/* Target #198 Phase B: DisplayStateAlloc (cpu/src/common/display_state_alloc.c) declarations.
 * 34 prototypes moved verbatim from cpu/include/funcs.h.
 * Also fixes undersized cls_105f9250 in structs.h (0x214 -> 0x254 B per stock ctor 0x10527b78).
 */
#ifndef K10D_DISPLAY_STATE_ALLOC_H
#define K10D_DISPLAY_STATE_ALLOC_H

#include "frv_intrinsics.h"

#include "structs.h"

_Static_assert(sizeof(cls_105f9250) == 0x254, "cls_105f9250 size matches ctor 0x10527b78");

void cls_105f91c0_delete_5(cls_105f91c0 *param_1,uint param_2);
void store_value_to_pointer_10527820(cls_105f91c0 *param_1,uint32_t param_2);
void fill_struct_from_lookup_table(cls_105f9250 *param_1);
void accumulate_four_counters(int param_1,int param_2,int param_3,int param_4,int param_5,ushort param_6);
bool compare_field_with_virtual_result(int param_1);
void alloc_and_zero_16_bytes_10527a6c(uint32_t *param_1);
void free_heap_if_flag_set_10527a96(int param_1,uint param_2);
void alloc_and_zero_sixteen_bytes_10527aae(uint32_t *param_1);
void free_heap_if_flag_set_10527ad6(int param_1,uint param_2);
void store_value_to_pointer_10527aee(cls_105f9250 *param_1,uint32_t param_2);
void alloc_and_zero_16_bytes_10527af6(uint32_t *param_1);
void free_heap_if_flag_set_10527b20(int param_1,uint param_2);
void alloc_zeroed_16_byte_block(uint32_t *param_1);
void free_heap_if_flag_set_10527b60(int param_1,uint param_2);
cls_105f9250 * cls_105f9250_new(cls_105f9250 *obj);
void FUN_10526428(int param_1);
uint FUN_105270e2(int param_1,int param_2);
int FUN_10526df0(int param_1,int param_2);
int FUN_10526e72(int param_1,int param_2);
int FUN_10526eec(int param_1,int param_2);
int FUN_10526f6e(int param_1,int param_2);
int FUN_1052648e(int param_1);
int FUN_105264e8(int param_1);
int FUN_10526528(int param_1);
int FUN_10526582(int param_1);
int FUN_105265dc(int param_1);
int FUN_105267ba(int param_1);
int FUN_1052697e(int param_1);
int FUN_10526bbe(int param_1);
uint FUN_10526ff0(int param_1,int param_2);
uint32_t FUN_10527824(uint32_t *param_1);
uint32_t FUN_10527af2(uint32_t *param_1);
int FUN_105271cc(int param_1,int param_2);
int FUN_105274fa(int param_1,int param_2);

#endif /* K10D_DISPLAY_STATE_ALLOC_H */
