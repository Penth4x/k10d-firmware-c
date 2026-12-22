#ifndef K10D_EXIF_MAKERNOTE_WRAPPER_H
#define K10D_EXIF_MAKERNOTE_WRAPPER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_ifd_table.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifMakerNoteWrapper {
    uint32_t vtable;         /* +0x00 (0x105b6aa0, derives cls_105fa798) */
    ExifIfdTable *ifd_table; /* +0x04 */
    uint32_t base_offset;    /* +0x08 */
    uint8_t is_relative;     /* +0x0c */
    uint8_t pad_0d[3];       /* +0x0d..+0x0f */
} ExifMakerNoteWrapper;

_Static_assert(sizeof(ExifMakerNoteWrapper) == 0x10, "ExifMakerNoteWrapper size");
_Static_assert(offsetof(ExifMakerNoteWrapper, ifd_table) == 0x04, "ExifMakerNoteWrapper.ifd_table");
_Static_assert(offsetof(ExifMakerNoteWrapper, base_offset) == 0x08, "ExifMakerNoteWrapper.base_offset");
_Static_assert(offsetof(ExifMakerNoteWrapper, is_relative) == 0x0c, "ExifMakerNoteWrapper.is_relative");

ExifMakerNoteWrapper *exif_makernote_wrapper_new(ExifMakerNoteWrapper *self, uint8_t param_2);
void exif_makernote_wrapper_delete(ExifMakerNoteWrapper *self, uint param_2);
uint exif_makernote_wrapper_write(ExifMakerNoteWrapper *self, int *param_2, void *param_3);
void exif_makernote_wrapper_set_offset(ExifMakerNoteWrapper *self, int param_2);
int exif_makernote_wrapper_get_total_size(ExifMakerNoteWrapper *self);
bool exif_makernote_wrapper_write_header(ExifMakerNoteWrapper *self, int *param_2);
bool exif_makernote_wrapper_write_ifd(ExifMakerNoteWrapper *self, int *param_2, void *param_3);
uint16_t exif_makernote_wrapper_get_header_size(ExifMakerNoteWrapper *self);
void exif_makernote_wrapper_init_statics(void);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
bool query_and_log_object_state(int param_1,int *param_2);
bool virtual_call_with_offset_adjust(void *param_1,int *param_2,void *param_3);
uint16_t read_two_bytes_from_heap_offset(int param_1);
void store_result_in_global_104a93ba(void);

#endif /* K10D_EXIF_MAKERNOTE_WRAPPER_H */
