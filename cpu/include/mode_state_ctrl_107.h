/* ---------------------------------------------------------------------------
 * mode_state_ctrl_107.h — NvMainSettingsBlock & NV camera settings store
 * accessors (Target #189 Phase B, 65 functions in
 * cpu/src/common/mode_state_ctrl_107.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_MODE_STATE_CTRL_107_H
#define K10D_MODE_STATE_CTRL_107_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "nv_settings_block_base.h"

/* NvMainSettingsBlock (cls_1059e508, 0x04 bytes; vtable 0x1059e508,
 * ctor @ 0x10429898, singleton @ 0x8004887c, ROM defaults @ 0x10004000/0x1000bfc8) */
typedef struct NvMainSettingsBlock {
    NvSettingsBlockBase base; /* +0x00..+0x03: vtable &DAT_1059e508 */
} NvMainSettingsBlock;
_Static_assert(sizeof(NvMainSettingsBlock) == 0x04, "NvMainSettingsBlock size");
_Static_assert(offsetof(NvMainSettingsBlock, base) == 0x00, "NvMainSettingsBlock.base");

/* NvMainSettingsBlock (3 methods) */
NvSettingsBlockBase *nv_main_settings_block_new(NvMainSettingsBlock *self);
void                 nv_main_settings_block_delete(NvMainSettingsBlock *self, uint32_t flags);
void                 nv_main_settings_block_validate(void);

/* NV main settings block getters/setters & field copies (62 functions) */
void virtual_destructor_free_10428222(void *param_1,uint param_2);
uint32_t settings_block_valid(int *block);
void write_fill_pattern_word_104282a4(uint32_t *param_1,int param_2);
void write_magic_to_offset_0x340(int param_1,int param_2);
void write_field_at_offset_four_104282f8(int param_1,uint32_t param_2);
uint32_t get_field_at_offset_four_104282fe(int param_1);
void init_magic_set_8(int param_1,int param_2);
void init_magic_set_c(int param_1,int param_2);
void init_magic_set_10(int param_1,int param_2);
void init_magic_set_14(int param_1,int param_2);
void write_two_bytes_to_offset_0x18_10428364(int param_1,uint16_t param_2);
void store_value_at_offset_1042836a(int param_1,uint32_t param_2,int param_3);
void store_value_at_offset_1042837e(int param_1,uint32_t param_2,int param_3);
void store_value_at_offset_10428394(int param_1,uint32_t param_2,int param_3);
bool is_init_magic_8(int param_1);
bool is_init_magic_c(int param_1);
bool is_init_magic_10(int param_1);
bool is_init_magic_14(int param_1);
uint16_t read_offset_0x18_field(int param_1);
uint32_t get_field_by_index(int param_1,int param_2);
uint32_t get_field_by_flag_10428420(int param_1,int param_2);
uint32_t get_field_by_flag_10428436(int param_1,int param_2);
void write_two_byte_field(int param_1,int param_2,int param_3,uint16_t param_4);
void copy_words_to_struct_offset_10428474(int param_1,int param_2,int param_3,int param_4);
uint16_t read_two_byte_from_struct(int param_1,int param_2,int param_3);
int compute_struct_offset_10428532(int param_1,int param_2);
int compute_struct_field_offset_1042853e(void *param_1,int param_2);
void write_u16_to_indexed_table(int param_1,int param_2,int param_3,uint16_t param_4,int param_5);
void copy_words_to_struct_offset_10428576(int param_1,int param_2,int param_3,int param_4,int param_5);
uint16_t read_structured_field(int param_1,int param_2,int param_3,int param_4);
void copy_structured_field_array(void *param_1,int param_2,void *param_3,int param_4,int param_5);
int compute_struct_field_offset_104288de(void *param_1,int param_2,int param_3);
void field_setter(int param_1,int param_2,uint8_t param_3);
void copy_bytes_to_offset_0x98(int param_1,int param_2,int param_3);
void copy_bytes_to_struct_offset_10428a0e(int param_1,int param_2,int param_3,int param_4);
void copy_bytes_to_struct_offset_10428b80(int param_1,void *param_2,int param_3,int param_4);
uint8_t settings_getter(int param_1,int param_2);
uint8_t read_byte_from_offset(int param_1,int param_2);
int add_offset_to_pointer_10428d5c(void *param_1);
uint8_t read_byte_from_three_buffers(int param_1,int param_2,int param_3);
void copy_channel_bytes_from_struct(void *param_1,void *param_2,int param_3,int param_4);
void copy_rgb_triplets_from_struct(uint8_t *rgb_row_base, uint8_t *channel_out, int row_count, int channel_sel);
void copy_struct_fields_to_buffer_10429056(int param_1,int param_2);
void copy_struct_fields_and_call_helpers(int param_1,int param_2);
void copy_structured_data_to_buffer(int param_1,int *param_2);
uint32_t copy_structured_data_blocks(int param_1,int *param_2);
void FUN_10428458(int param_1,uint16_t param_2);
uint16_t FUN_1042845e(int param_1);
void FUN_104283aa(int param_1,uint16_t param_2,int param_3);
bool FUN_104282d0(int *param_1);
bool FUN_104282e2(int param_1);
uint16_t FUN_1042844c(int param_1,int param_2);
void FUN_104284dc(int param_1,int param_2,int param_3,int param_4);
int FUN_104288bc(int param_1,int param_2,int param_3);
void FUN_104289aa(int param_1,int param_2,uint8_t param_3,int param_4);
void FUN_10428b2c(int param_1,int param_2,uint8_t param_3,int param_4);
void FUN_10428d0e(int param_1,int param_2,int param_3);
int FUN_10428d54(int param_1);
uint8_t FUN_10428ee4(int param_1,int param_2,int param_3);
void FUN_10429806(int param_1,int param_2,int param_3);
uint32_t FUN_1042984e(int param_1,int param_2,int param_3);
void FUN_10429916(void);

#endif /* K10D_MODE_STATE_CTRL_107_H */
