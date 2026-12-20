/* ---------------------------------------------------------------------------
 * exif_tag_parser.h — ExifTagParser (vtable 0x105b55fc @+0x04, 0x18 bytes: EXIF IFD0/IFD1/ExifIFD/InteropIFD tag parser), 11 functions (Unit 202)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_TAG_PARSER_H
#define EXIF_TAG_PARSER_H

#include "frv_intrinsics.h"
#include "structs.h"

int exif_tag_parser_new(cls_105b55fc *param_1);
void exif_tag_parser_delete(cls_105b55fc *param_1,uint param_2);
bool exif_tag_parser_bind_record(cls_105b55fc *param_1);
uint32_t exif_tag_parser_on_tag(cls_105b55fc *param_1,uint32_t param_2,int param_3,uint32_t param_4);
uint32_t exif_tag_parser_is_sub_ifd_tag(uint32_t param_1,int param_2);
uint32_t exif_tag_parser_on_ifd0_ifd1_tag(uint32_t param_1,uint32_t param_2,int param_3);
uint32_t exif_tag_parser_on_ifd0_tag(int param_1,short *param_2);
uint32_t exif_tag_parser_on_ifd1_tag(int param_1,short *param_2);
uint32_t exif_tag_parser_on_exif_ifd_tag(int param_1,ushort *param_2,int param_3);
uint32_t exif_tag_parser_on_interop_tag(uint32_t param_1,short *param_2,int param_3);
void exif_tag_parser_parse_interop_index(int param_1,uint32_t param_2);

#endif /* EXIF_TAG_PARSER_H */
