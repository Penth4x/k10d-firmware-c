#ifndef K10D_CONFIG_MGR_OPS_H
#define K10D_CONFIG_MGR_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * ConfigMgrOps (12 flat C config manager field read/write helpers).
 * Consolidated from cpu/src/228_config_manager/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

int cm_FUN_104c284c(int param_1,int param_2);
uint32_t cm_FUN_104c285c(int param_1,int param_2);
uint32_t cm_FUN_104c286c(int param_1,int param_2);
uint32_t cm_FUN_104c287e(int param_1,int param_2);
void cm_copy_14_word_block(int param_1,int param_2,int param_3);
void cm_copy_string_with_offset(int param_1,char *param_2);
void cm_initialize_large_struct(uint32_t *param_1);
uint8_t cm_read_byte_at_offset_104c2842(void *param_1,int param_2);
void cm_write_byte_to_struct_offset_104c27c8(int param_1,int param_2,uint8_t param_3);
void cm_write_field_at_offset_0x1cc(int param_1,uint16_t *param_2);
void cm_write_field_at_offset_0x20(int param_1,uint16_t *param_2);
void cm_write_field_at_offset_104c281e(int param_1,int param_2,uint32_t param_3);

#endif /* K10D_CONFIG_MGR_OPS_H */