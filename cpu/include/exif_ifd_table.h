#ifndef K10D_EXIF_IFD_TABLE_H
#define K10D_EXIF_IFD_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "ptr_vec.h"
#include "exif_ifd_vec_alloc.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifIfdTable {
    ExifIfdVecAlloc alloc;         /* +0x00 (4 B, vtable 0x105b6a10) */
    PtrVec entries;                /* +0x04..+0x1b (0x18 B: begin@+0x04, end@+0x08, ...) */
    void **iter;                   /* +0x1c */
    uint32_t ifd_type;             /* +0x20 (init -1) */
    uint32_t ifd_index;            /* +0x24 (init 0) */
    uint32_t base_offset;          /* +0x28 (init 0) */
    struct ExifIfdTable *next_ifd; /* +0x2c (init 0) */
    uint32_t field_30;             /* +0x30 (init 0) */
    uint32_t vtable;               /* +0x34 (0x105b6a00) */
} ExifIfdTable;

_Static_assert(sizeof(ExifIfdTable) == 0x38, "ExifIfdTable size");
_Static_assert(offsetof(ExifIfdTable, entries) == 0x04, "ExifIfdTable.entries");
_Static_assert(offsetof(ExifIfdTable, iter) == 0x1c, "ExifIfdTable.iter");
_Static_assert(offsetof(ExifIfdTable, ifd_type) == 0x20, "ExifIfdTable.ifd_type");
_Static_assert(offsetof(ExifIfdTable, ifd_index) == 0x24, "ExifIfdTable.ifd_index");
_Static_assert(offsetof(ExifIfdTable, base_offset) == 0x28, "ExifIfdTable.base_offset");
_Static_assert(offsetof(ExifIfdTable, next_ifd) == 0x2c, "ExifIfdTable.next_ifd");
_Static_assert(offsetof(ExifIfdTable, field_30) == 0x30, "ExifIfdTable.field_30");
_Static_assert(offsetof(ExifIfdTable, vtable) == 0x34, "ExifIfdTable.vtable");

ExifIfdTable *exif_ifd_table_new(ExifIfdTable *self, uint32_t param_2);
void exif_ifd_table_delete(ExifIfdTable *self, uint param_2);
void exif_ifd_table_add_entry(ExifIfdTable *self, uint32_t param_2);
uint32_t exif_ifd_table_first(ExifIfdTable *self);
uint32_t exif_ifd_table_next(ExifIfdTable *self);
ushort *exif_ifd_table_find_tag(ExifIfdTable *self, uint param_2);
int exif_ifd_table_get_tag_entry_offset(ExifIfdTable *self, uint param_2);
void exif_ifd_table_destroy_entries(ExifIfdTable *self);
int exif_ifd_table_get_total_size(ExifIfdTable *self);
bool exif_ifd_table_write(ExifIfdTable *self, int *param_2, int param_3);
void exif_ifd_table_layout_offsets(ExifIfdTable *self);
uint32_t exif_ifd_table_pool_alloc(void *param_1);
void exif_ifd_table_pool_free(void *param_1);
void exif_ifd_table_pool_alloc_v(void *param_1);
void exif_ifd_table_pool_free_v(void *param_1);
int exif_ifd_table_get_dir_bytes(ExifIfdTable *self);
int exif_ifd_table_get_ext_data_bytes(ExifIfdTable *self);
uint exif_ifd_table_ext_data_size(ExifIfdTable *self, uint param_2);

#endif /* K10D_EXIF_IFD_TABLE_H */
