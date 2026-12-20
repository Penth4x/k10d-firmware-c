/* ---------------------------------------------------------------------------
 * tiff_ifd_tag_parser.h — TiffIfdTagParser (vtable 0x105b5668 @+0x04, 0x1c bytes: TIFF/RAW IFD0/IFD1/SubIFD/ExifIFD tag parser), 10 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef TIFF_IFD_TAG_PARSER_H
#define TIFF_IFD_TAG_PARSER_H

#include "frv_intrinsics.h"
#include "structs.h"

int tiff_ifd_tag_parser_new(cls_105b5668 *param_1);
void tiff_ifd_tag_parser_delete(cls_105b5668 *param_1,uint param_2);
bool tiff_ifd_tag_parser_bind_record(cls_105b5668 *param_1);
uint32_t tiff_ifd_tag_parser_on_tag(cls_105b5668 *param_1,ushort *param_2,int param_3,int param_4);
bool tiff_ifd_tag_parser_is_sub_ifd_tag(uint32_t param_1,int param_2);
uint32_t tiff_ifd_tag_parser_on_main_ifd_tag(uint32_t param_1,void *param_2,int param_3);
uint32_t tiff_ifd_tag_parser_on_ifd0_tag(int param_1,ushort *param_2);
uint32_t tiff_ifd_tag_parser_on_ifd1_tag(int param_1,short *param_2);
uint32_t tiff_ifd_tag_parser_on_ifd2_tag(int param_1,short *param_2);
uint32_t tiff_ifd_tag_parser_on_exif_ifd_tag(int param_1,ushort *param_2,int param_3);

#endif /* TIFF_IFD_TAG_PARSER_H */
