#ifndef K10D_EXIF_TAG_ENTRY_H
#define K10D_EXIF_TAG_ENTRY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifTagEntry {
    uint16_t tag_id;          /* +0x00 */
    uint16_t type;            /* +0x02 (TIFF type: 1=BYTE, 2=ASCII, 3=SHORT, 4=LONG, 5=RATIONAL, ...) */
    uint32_t count;           /* +0x04 */
    uint32_t value_or_offset; /* +0x08 (inline 4B value if ext_data==NULL, else TIFF stream offset) */
    void *ext_data;           /* +0x0c (pool-2 buffer when type_size * count > 4, else NULL) */
    uint32_t vtable;          /* +0x10 (&DAT_105b6a30) */
} ExifTagEntry;

_Static_assert(sizeof(ExifTagEntry) == 0x14, "ExifTagEntry size");
_Static_assert(offsetof(ExifTagEntry, type) == 0x02, "ExifTagEntry.type");
_Static_assert(offsetof(ExifTagEntry, count) == 0x04, "ExifTagEntry.count");
_Static_assert(offsetof(ExifTagEntry, value_or_offset) == 0x08, "ExifTagEntry.value_or_offset");
_Static_assert(offsetof(ExifTagEntry, ext_data) == 0x0c, "ExifTagEntry.ext_data");
_Static_assert(offsetof(ExifTagEntry, vtable) == 0x10, "ExifTagEntry.vtable");

ExifTagEntry *exif_tag_entry_new(ExifTagEntry *self, uint16_t param_2, uint16_t param_3, uint32_t param_4, uint32_t param_5);
void exif_tag_entry_delete(ExifTagEntry *self, uint param_2);
void exif_tag_entry_set_u8(ExifTagEntry *self, int param_2, uint8_t param_3);
void exif_tag_entry_set_u16(ExifTagEntry *self, int param_2, uint16_t param_3);
void exif_tag_entry_set_u32(ExifTagEntry *self, int param_2, uint32_t param_3);
void exif_tag_entry_set_bytes(ExifTagEntry *self, void *param_2, uint32_t param_3);
uint8_t exif_tag_entry_get_u8(ExifTagEntry *self, int param_2);
uint16_t exif_tag_entry_get_u16(ExifTagEntry *self, int param_2);
uint32_t exif_tag_entry_get_u32(ExifTagEntry *self, int param_2);
void *exif_tag_entry_get_data_ptr(ExifTagEntry *self);
int exif_tag_entry_get_byte_size(ExifTagEntry *self);
void exif_tag_entry_clear_data(ExifTagEntry *self);
uint32_t exif_tag_entry_read(ExifTagEntry *self, int *param_2, int param_3);
uint32_t exif_tag_entry_write(ExifTagEntry *self, int *param_2, int param_3);
uint32_t exif_tag_entry_pool_alloc(void *param_1);
void exif_tag_entry_pool_free(void *param_1);
void exif_tag_entry_pool_alloc_v(void *param_1);
void exif_tag_entry_pool_free_v(void *param_1);
uint32_t exif_tag_entry_read_payload(ExifTagEntry *self, int *param_2, uint32_t param_3, uint32_t param_4);
uint32_t exif_tag_entry_write_payload(ExifTagEntry *self, int *param_2, uint32_t param_3, uint32_t param_4);
bool exif_tag_entry_is_external(ExifTagEntry *self);
void exif_tag_entry_alloc_ext_buf(ExifTagEntry *self, void *param_2);
void exif_tag_entry_init_statics(void);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint16_t * construct_object_with_vtable(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4,
            uint32_t param_5);
void release_object_and_free_payload(void *param_1,uint param_2);
void write_byte_to_struct_offset_104a8be2(int param_1,int param_2,uint8_t param_3);
void write_word_to_dynamic_array(int param_1,int param_2,uint16_t param_3);
void write_to_dynamic_array(int param_1,int param_2,uint32_t param_3);
void copy_bytes_to_struct_field(int param_1,void *param_2,uint32_t param_3);
uint8_t read_byte_from_struct_offset_104a8c54(int param_1,int param_2);
uint16_t read_u16_from_struct_array(int param_1,int param_2);
uint32_t read_table_entry_by_index(void *param_1,int param_2);
int compute_weighted_value(int param_1);
void clear_or_reset_object_field(int param_1);
uint32_t dispatch_three_virtual_writes(int param_1,int *param_2,int param_3);
uint32_t dispatch_three_virtual_calls_104a8d94(int param_1,int *param_2,int param_3);
uint32_t get_pool2_block(void *param_1);
void release_mempool_block_104a8e60(void *param_1);
void get_block_from_pool_two(void *param_1);
void release_mempool_block_104a8e92(void *param_1);
uint32_t dispatch_virtual_by_type(int param_1,int *param_2,uint32_t param_3,uint32_t param_4);
uint32_t dispatch_virtual_method_by_type(int param_1,int *param_2,uint32_t param_3,uint32_t param_4);
bool check_product_exceeds_threshold(void *param_1);
void allocate_and_init_buffer_104a906e(void *param_1,void *param_2);
void initialize_heap_pointers(void);

#endif /* K10D_EXIF_TAG_ENTRY_H */
