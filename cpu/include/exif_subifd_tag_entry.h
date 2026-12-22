#ifndef K10D_EXIF_SUBIFD_TAG_ENTRY_H
#define K10D_EXIF_SUBIFD_TAG_ENTRY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_tag_entry.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifSubIfdTagEntry {
    ExifTagEntry base; /* +0x00..+0x13 (vtable@+0x10 = 0x105b6d0c) */
    void **sub_ifds;   /* +0x14 (heap array of count sub-IFD pointers) */
} ExifSubIfdTagEntry;

_Static_assert(sizeof(ExifSubIfdTagEntry) == 0x18, "ExifSubIfdTagEntry size");
_Static_assert(offsetof(ExifSubIfdTagEntry, base.vtable) == 0x10, "ExifSubIfdTagEntry.vtable");
_Static_assert(offsetof(ExifSubIfdTagEntry, sub_ifds) == 0x14, "ExifSubIfdTagEntry.sub_ifds");

ExifSubIfdTagEntry *exif_subifd_tag_entry_new(ExifSubIfdTagEntry *self, uint32_t param_2, uint32_t param_3, int param_4, uint32_t param_5);
void exif_subifd_tag_entry_delete(ExifSubIfdTagEntry *self, uint param_2);
uint32_t exif_subifd_tag_entry_read(ExifSubIfdTagEntry *self, int *param_2, int param_3);
void exif_subifd_tag_entry_set_subifd(ExifSubIfdTagEntry *self, void *param_2, uint32_t param_3, int param_4);
uint32_t exif_subifd_tag_entry_get_subifd(ExifSubIfdTagEntry *self, uint param_2);
uint32_t exif_subifd_tag_entry_get_offset(ExifSubIfdTagEntry *self, uint param_2);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
int construct_cls_105b6d0c(int param_1,uint32_t param_2,uint32_t param_3,int param_4,uint32_t param_5);
void destructor_cls_105b6d0c(void *param_1,uint param_2);
uint32_t alloc_and_zero_array_field(int param_1,int *param_2,int param_3);
void store_pointer_in_array_and_notify(void *param_1,void *param_2,uint32_t param_3,int param_4);
uint32_t read_array_element_by_index(int param_1,uint param_2);
uint32_t get_element_if_index_valid(void *param_1,uint param_2);

#endif /* K10D_EXIF_SUBIFD_TAG_ENTRY_H */
