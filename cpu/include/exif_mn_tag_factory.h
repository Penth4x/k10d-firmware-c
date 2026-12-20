#ifndef K10D_EXIF_MN_TAG_FACTORY_H
#define K10D_EXIF_MN_TAG_FACTORY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t exif_mn_tag_factory_get_instance(void);
uint32_t exif_mn_tag_factory_init(cls_105b6ac8 *param_1);
uint32_t exif_mn_tag_factory_create_tag(cls_105b6ac8 *param_1,int param_2);
uint32_t exif_mn_tag_factory_create_tag_raw(uint32_t param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4, uint32_t param_5);
uint32_t exif_mn_tag_factory_is_subifd_tag(void);
uint32_t exif_mn_tag_factory_is_makernote_tag(void);
uint32_t exif_mn_tag_factory_get_subifd_id(void);
uint32_t exif_mn_tag_factory_get_subifd_factory(void);
uint32_t exif_mn_tag_factory_set_subifd_factory(void);
uint exif_mn_tag_factory_create_tag_000x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_001x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_002x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_003x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_004x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_005x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_006x(uint32_t param_1,int param_2);
uint exif_mn_tag_factory_create_tag_020x(uint32_t param_1,uint32_t param_2);
uint exif_mn_tag_factory_create_tag_021x(uint32_t param_1,uint32_t param_2);
uint32_t exif_mn_tag_factory_create_tag_022x(uint32_t param_1,int param_2);
uint exif_mn_tag_factory_create_tag_03ff(uint32_t param_1,int param_2);
uint exif_mn_tag_factory_create_tag_040x(int param_1,int param_2);
cls_105b6a50 * exif_mn_tag_factory_new(cls_105b6ac8 *param_1);
void exif_mn_tag_factory_delete(cls_105b6ac8 *param_1,uint param_2);

#endif /* K10D_EXIF_MN_TAG_FACTORY_H */
