#ifndef K10D_IO_CTRL_HELPERS_H
#define K10D_IO_CTRL_HELPERS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #218 IoCtrlHelpers (24 IO control driver helpers from 111_/112_): clean Phase-A consolidation
 * Consolidated from 111_menu_status_manager, 112_settings_menu_init (24 functions).
 * VA range: 0x1042ecc0..0x1042f67a.
 */

uint32_t dispatch_display_mode_command(int param_1,uint32_t param_2,int param_3);
uint32_t build_status_word_from_flags(int param_1,uint32_t *param_2);
int serialize_object_fields_to_buffer(int param_1,uint32_t *param_2);
void init_64_byte_struct(void *param_1);
void free_heap_if_flagged_1042f144(void *param_1,uint param_2);
void copy_twelve_words(int param_1,int param_2);
void copy_48_bytes(int param_1,int param_2);
void invert_twelve_words_in_place(int param_1);
void mask_fourteen_words_with_mask(int param_1,uint param_2);
void set_bits_in_four_structs(int param_1,uint param_2);
void add_scalar_to_four_ints(int param_1,int param_2);
void subtract_scalar_from_four_ints(int param_1,int param_2);
void free_object_if_flag_set_1042f318(int param_1,uint param_2);
void free_object_if_flag_set_1042f33a(int param_1,uint param_2);
cls_1059ef7c * cls_1059ef7c_new(cls_1059ef7c *param_1,uint32_t param_2,uint32_t param_3);
void cls_1059ef7c_delete(int param_1,uint param_2);
int cls_1059ef8c_new(cls_1059ef8c *param_1,uint32_t param_2,uint32_t param_3);
void cls_1059ef8c_delete(cls_1059ef8c *param_1,uint param_2);
void deallocate_object_if_flagged_1042f45e(int param_1,uint param_2);
uint32_t * cls_1059efac_new(uint32_t *param_1);
void cls_1059efac_delete(cls_1059efac *param_1,uint param_2);
uint32_t init_object_fields_with_helpers_1042f636(cls_1059efac *param_1);
uint32_t return_true_stub_1042f676(void);
uint32_t empty_stub_1042f67a(uint32_t param_1);

#endif /* K10D_IO_CTRL_HELPERS_H */
