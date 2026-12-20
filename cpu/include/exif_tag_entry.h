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

#endif /* K10D_EXIF_TAG_ENTRY_H */
