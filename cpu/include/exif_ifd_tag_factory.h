#ifndef K10D_EXIF_IFD_TAG_FACTORY_H
#define K10D_EXIF_IFD_TAG_FACTORY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t exif_ifd_tag_factory_get_instance(void);
uint32_t exif_ifd_tag_factory_is_ready(void);
void exif_ifd_tag_factory_create_tag_raw(cls_105b69b0 *param_1,uint32_t param_2,uint32_t param_3,int param_4, uint32_t param_5);
uint32_t exif_ifd_tag_factory_create_tag(cls_105b69b0 *param_1,int param_2);
bool exif_ifd_tag_factory_is_subifd_tag(uint32_t param_1,int param_2);
bool exif_ifd_tag_factory_is_makernote_tag(uint32_t param_1,int param_2);
uint32_t exif_ifd_tag_factory_get_subifd_id(uint32_t param_1,int param_2);
bool exif_ifd_tag_factory_set_subifd_factory(cls_105b69b0 *param_1,int param_2,void *param_3);
uint32_t exif_ifd_tag_factory_get_subifd_factory(int param_1,int param_2);
uint exif_ifd_tag_factory_create_interop_tag(uint32_t param_1,int param_2);
uint exif_ifd_tag_factory_create_tag_8xxx(uint32_t param_1,int param_2);
uint exif_ifd_tag_factory_create_tag_9xxx(uint32_t param_1,int param_2);
uint exif_ifd_tag_factory_create_tag_axxx(uint32_t param_1,int param_2);
cls_105b6a50 * exif_ifd_tag_factory_new(cls_105b69b0 *param_1);
void exif_ifd_tag_factory_delete(cls_105b69b0 *param_1,uint param_2);

#endif /* K10D_EXIF_IFD_TAG_FACTORY_H */
