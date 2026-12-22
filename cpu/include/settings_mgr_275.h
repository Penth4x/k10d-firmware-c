/* Target #208 Phase B: SettingsMgr275 (cpu/src/settings/settings_mgr_275.c) declarations.
 * 26 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_MGR_275_H
#define K10D_SETTINGS_MGR_275_H

#include "frv_intrinsics.h"

#include "structs.h"

void compute_and_dispatch_pixel_offset(cls_105d6afc *param_1, uint32_t, uint32_t);
void allocate_and_process_buffer(int param_1,int param_2,int param_3);
void copy_buffer_and_dispatch_event_1051bb8e(int param_1,int param_2,int param_3);
void copy_and_swap_image_buffers(int param_1,int param_2,int param_3);
void clear_zero_high_nibble_bytes(void *param_1,int param_2,int param_3);
void initialize_two_sram_objects(void);
int copy_byte_array_with_optional_transform(ushort *param_1,byte *param_2,void *param_3,int param_4);
int copy_bytes_with_optional_fill(uint8_t *param_1,uint16_t *param_2,int param_3,int param_4);
char count_string_length(char *param_1);
char count_shorts_until_zero(short *param_1);
uint16_t swap_byte_order(uint16_t param_1);
uint8_t * allocate_and_init_buffer_struct_1051c0a8(uint8_t *param_1,byte *param_2,void *param_3);
void release_object_and_members(int param_1,uint param_2);
uint16_t * alloc_and_zero_struct_1051c15c(uint16_t *param_1);
void destroy_object_and_free_heap_1051c1ba(uint16_t *param_1,uint param_2);
void encode_two_byte_value(uint16_t *param_1,uint param_2);
void store_computed_value_in_array(int param_1,int param_2,byte *param_3);
int cls_105d6c2c_new(cls_105d6c2c *param_1);
void cls_105d6c2c_delete(cls_105d6c2c *param_1,uint param_2);
uint32_t populate_ui_text_fields(cls_105d6ce0 *param_1);
uint32_t call_helper_and_branch_on_result(cls_105d6c2c *param_1);
void clear_four_word_fields(cls_105d6c2c *param_1);
uint32_t initialize_buffer_offsets(cls_105d6c2c *param_1);
uint32_t dispatch_command_by_id_1051c540(cls_105d6c2c *param_1,ushort *param_2,uint *param_3,int param_4);
uint32_t empty_stub_1051c4d2(uint32_t param_1);
uint32_t return_0_stub_1051c4d4(void);

#endif /* K10D_SETTINGS_MGR_275_H */
