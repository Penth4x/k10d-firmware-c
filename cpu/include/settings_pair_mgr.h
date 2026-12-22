/* ---------------------------------------------------------------------------
 * settings_pair_mgr.h — SettingsPairList, NodePoolAlloc12 & exposure/settings
 * lookup helpers (Target #188 Phase B, 74 functions in
 * cpu/src/common/settings_pair_mgr.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_SETTINGS_PAIR_MGR_H
#define K10D_SETTINGS_PAIR_MGR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

/* 12-byte circular doubly-linked list node allocated by NodePoolAlloc12 */
typedef struct SettingsPairNode {
    struct SettingsPairNode *prev;  /* +0x00 */
    struct SettingsPairNode *next;  /* +0x04 */
    uint32_t                 value; /* +0x08 */
} SettingsPairNode;
_Static_assert(sizeof(SettingsPairNode) == 0x0c, "SettingsPairNode size");
_Static_assert(offsetof(SettingsPairNode, prev)  == 0x00, "SettingsPairNode.prev");
_Static_assert(offsetof(SettingsPairNode, next)  == 0x04, "SettingsPairNode.next");
_Static_assert(offsetof(SettingsPairNode, value) == 0x08, "SettingsPairNode.value");

/* NodePoolAlloc12 (cls_105a5bf8, 0x04 bytes; vtable 0x105a5bf8, ctor @ 0x1045b964) */
typedef struct NodePoolAlloc12 {
    uint32_t vtable; /* +0x00: 0x105a5bf8 */
} NodePoolAlloc12;
_Static_assert(sizeof(NodePoolAlloc12) == 0x04, "NodePoolAlloc12 size");
_Static_assert(offsetof(NodePoolAlloc12, vtable) == 0x00, "NodePoolAlloc12.vtable");

/* SettingsPairList (cls_105a5be8, 0x14 bytes; vtable 0x105a5be8 @ +0x10, ctor @ 0x1045b692) */
typedef struct SettingsPairList {
    SettingsPairNode *sentinel;       /* +0x00: circular sentinel node */
    NodePoolAlloc12  *allocator;      /* +0x04: 12-byte node allocator */
    uint32_t          count;          /* +0x08: active element count */
    uint8_t           owns_allocator; /* +0x0c: 1 if allocator allocated internally */
    uint8_t           pad_0d[3];      /* +0x0d..+0x0f */
    uint32_t          vtable;         /* +0x10: 0x105a5be8 */
} SettingsPairList;
_Static_assert(sizeof(SettingsPairList) == 0x14, "SettingsPairList size");
_Static_assert(offsetof(SettingsPairList, sentinel)       == 0x00, "SettingsPairList.sentinel");
_Static_assert(offsetof(SettingsPairList, allocator)      == 0x04, "SettingsPairList.allocator");
_Static_assert(offsetof(SettingsPairList, count)          == 0x08, "SettingsPairList.count");
_Static_assert(offsetof(SettingsPairList, owns_allocator) == 0x0c, "SettingsPairList.owns_allocator");
_Static_assert(offsetof(SettingsPairList, vtable)         == 0x10, "SettingsPairList.vtable");

/* SettingsPairList (4 methods) */
SettingsPairList *settings_pair_list_new(SettingsPairList *self, NodePoolAlloc12 *allocator);
void              settings_pair_list_delete(SettingsPairList *self, uint32_t flags);
void              settings_pair_list_clear(SettingsPairList *self);
void              settings_pair_list_init_sentinel(SettingsPairList *self);

/* NodePoolAlloc12 (4 methods) */
void              node_pool_alloc12_new(NodePoolAlloc12 *self);
void              node_pool_alloc12_delete(NodePoolAlloc12 *self, uint32_t flags);
SettingsPairNode *node_pool_alloc12_alloc(void);
void              node_pool_alloc12_free(NodePoolAlloc12 *self, void *node);

/* Exposure compensation, mode mapping, date/time & pair helpers (66 functions) */
int lookup_exposure_compensation_table(uint32_t param_1,uint param_2,int param_3);
uint32_t map_mode_index_to_code_1045b524(uint32_t param_1,uint32_t param_2);
uint32_t map_index_to_code_1045b55e(uint32_t param_1,uint32_t param_2);
uint clamp_byte_plus_one(uint32_t param_1,int param_2);
uint32_t map_mode_code_to_index_1045b5a6(uint32_t param_1,uint param_2);
uint16_t read_two_byte_table_entry(uint32_t param_1,int param_2);
char find_index_in_sorted_table(uint32_t param_1,int param_2);
void loop_until_flag_then_lookup(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint param_5);
void copy_field_and_call_helper(int *param_1,int *param_2);
void call_helper_with_object_and_field_1045b75a(int *param_1);
void copy_first_word_and_call_helper(uint32_t *param_1,int *param_2);
void call_helper_with_first_word_1045b792(uint32_t *param_1);
bool insert_node_at_head(void *param_1,uint32_t *param_2,int *param_3);
void unlink_and_copy_pointer(uint32_t *param_1,void *param_2,uint32_t *param_3);
void advance_pointer_to_next_1045b9d8(int *param_1);
void swap_first_word_and_call_helper_1045b9e2(uint32_t *param_1, uint32_t *param_2, uint32_t param_x2);
uint32_t * dereference_first_pointer_1045ba02(uint32_t *param_1);
void swap_first_word_and_call_helper_1045ba0c(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
int get_pointer_offset_eight_1045ba2a(int *param_1);
void copy_single_word_to_heap_1045ba30(uint32_t *param_1,uint32_t *param_2);
void advance_pointer_to_next_1045ba52(int *param_1);
void swap_and_call_helper_1045ba5e(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
void dereference_first_pointer_1045ba7c(uint32_t *param_1);
void swap_first_word_and_call_helper_1045ba86(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
int get_pointer_offset_eight_1045baa4(int *param_1);
void copy_single_word_to_heap_1045baaa(uint32_t *param_1,uint32_t *param_2);
uint32_t * call_helper_and_return_param_1045bacc(uint32_t *param_1);
void swap_and_call_helper_1045bade(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
void * call_helper_and_return_param_1045bafc(void *param_1);
void swap_and_call_helper_1045bb0e(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
void call_two_helpers_with_param_1045bb2c(uint32_t *param_1);
void * call_helper_and_return_param_1045bb42(void *param_1);
void swap_and_call_helper_1045bb54(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
void * call_helper_and_return_param_1045bb72(void *param_1);
void swap_first_word_and_call_helper_1045bb84(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t *param_5);
void call_two_helpers_with_param_1045bba2(uint32_t *param_1);
int update_min_max_bounds(int param_1);
uint32_t return_zero_stub_1045bc04(uint32_t param_x0);
uint32_t return_zero_stub_1045bc08(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2);
uint32_t empty_noop_function_1045bc0c(uint32_t param_1);
void copy_four_words_to_param1(int param_1,uint32_t param_2);
void forward_two_args_to_helper_1045c0e4(uint32_t *param_1,uint32_t param_2);
uint32_t call_single_helper_1045c0f2(uint32_t *param_1);
void call_single_helper_1045c100(void *param_1,uint32_t param_2);
uint32_t call_single_helper_with_param_1045c10e(int param_1);
void subtract_and_write_offset(uint32_t *param_1,int param_2);
int sum_two_struct_fields(uint32_t *param_1);
void adjust_field_by_delta(void *param_1,int param_2);
int sum_two_object_fields(void *param_1);
uint32_t read_field_at_offset_8_1045c1b4(int param_1);
int increment_callee_result_1045c1c4(int r4_in);
uint32_t call_helper_with_offset_pointer_1045c1ce(int param_1);
int increment_callee_result_1045c1de(void *param_1);
void compute_and_store_two_offsets(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 int param_5);
uint32_t compute_min_of_four_values(uint32_t *param_1,uint32_t *param_2,uint32_t *param_3);
uint32_t pick_min_of_four_fields(uint32_t *param_1,uint32_t *param_2,uint32_t *param_3);
uint16_t read_first_word_1045c66c(uint16_t *param_1);
uint8_t read_byte_at_offset_two(void *param_1);
uint8_t read_byte_at_offset_three(void *param_1);
uint compute_checksum_byte(ushort *param_1);
uint8_t read_byte_at_offset_5(void *param_1);
uint8_t read_byte_at_offset_six(void *param_1);
uint8_t read_byte_at_offset_seven(void *param_1);
byte FUN_1045c808(int param_1);
void FUN_1045c290(int param_1,int param_2);
bool FUN_1045c816(int param_1);

#endif /* K10D_SETTINGS_PAIR_MGR_H */
