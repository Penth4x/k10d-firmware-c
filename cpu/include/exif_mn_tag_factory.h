#ifndef K10D_EXIF_MN_TAG_FACTORY_H
#define K10D_EXIF_MN_TAG_FACTORY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_tag_factory_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifMakerNoteTagFactory {
    ExifTagFactoryBase base; /* +0x00 (vtable = 0x105b6ac8) */
    uint32_t tag_404_size;   /* +0x04 (SensorInfo 0x404 payload length) */
    uint32_t tag_405_size;   /* +0x08 (DebugInfo 0x405 payload length) */
} ExifMakerNoteTagFactory;

_Static_assert(sizeof(ExifMakerNoteTagFactory) == 0x0c, "ExifMakerNoteTagFactory size");
_Static_assert(offsetof(ExifMakerNoteTagFactory, tag_404_size) == 0x04, "ExifMakerNoteTagFactory.tag_404_size");
_Static_assert(offsetof(ExifMakerNoteTagFactory, tag_405_size) == 0x08, "ExifMakerNoteTagFactory.tag_405_size");

ExifMakerNoteTagFactory *exif_mn_tag_factory_get_instance(void);
uint32_t exif_mn_tag_factory_init(ExifMakerNoteTagFactory *self);
uint32_t exif_mn_tag_factory_create_tag(ExifMakerNoteTagFactory *self, int param_2);
uint32_t exif_mn_tag_factory_create_tag_raw(ExifMakerNoteTagFactory *self, uint16_t param_2, uint16_t param_3, uint32_t param_4, uint32_t param_5);
uint32_t exif_mn_tag_factory_is_subifd_tag(void);
uint32_t exif_mn_tag_factory_is_makernote_tag(void);
uint32_t exif_mn_tag_factory_get_subifd_id(void);
uint32_t exif_mn_tag_factory_get_subifd_factory(void);
uint32_t exif_mn_tag_factory_set_subifd_factory(void);
uint exif_mn_tag_factory_create_tag_000x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_001x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_002x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_003x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_004x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_005x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_006x(ExifMakerNoteTagFactory *self, int param_2);
uint exif_mn_tag_factory_create_tag_020x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint exif_mn_tag_factory_create_tag_021x(ExifMakerNoteTagFactory *self, uint32_t param_2);
uint32_t exif_mn_tag_factory_create_tag_022x(ExifMakerNoteTagFactory *self, int param_2);
uint exif_mn_tag_factory_create_tag_03ff(ExifMakerNoteTagFactory *self, int param_2);
uint exif_mn_tag_factory_create_tag_040x(ExifMakerNoteTagFactory *self, int param_2);
ExifMakerNoteTagFactory *exif_mn_tag_factory_new(ExifMakerNoteTagFactory *self);
void exif_mn_tag_factory_delete(ExifMakerNoteTagFactory *self, uint param_2);


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_or_create_singleton_object_104a93d0(void);
uint32_t store_two_values_into_object(cls_105b6ac8 *param_1);
uint32_t dispatch_by_range_id(cls_105b6ac8 *param_1,int param_2);
uint32_t virtual_slot3_forward_to_base(uint32_t param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4,
            uint32_t param_5);
uint dispatch_class_constructor_by_index(uint32_t param_1,uint32_t param_2);
uint dispatch_class_constructor_by_id_104a95be(uint32_t param_1,uint32_t param_2);
uint dispatch_class_constructor_by_id_104a9644(uint32_t param_1,uint32_t param_2);
uint dispatch_keycode_to_class_ctor(uint32_t param_1,uint32_t param_2);
uint dispatch_class_constructor(uint32_t param_1,uint32_t param_2);
uint dispatch_key_code_to_class(uint32_t param_1,uint32_t param_2);
uint query_class_105b6a30_state(uint32_t param_1,int param_2);
uint dispatch_event_to_class_constructor_104a9860(uint32_t param_1,uint32_t param_2);
uint dispatch_event_to_class_constructor_104a992e(uint32_t param_1,uint32_t param_2);
uint32_t dispatch_class_constructor_by_id_104a9a14(uint32_t param_1,int param_2);
uint query_class_105b6a30_status(uint32_t param_1,int param_2);
uint dispatch_class_105b6a30_ctor(int param_1,int param_2);
cls_105b6a50 * cls_105b6ac8_new(cls_105b6ac8 *param_1);
void cls_105b6ac8_delete(cls_105b6ac8 *param_1,uint param_2);

#endif /* K10D_EXIF_MN_TAG_FACTORY_H */
