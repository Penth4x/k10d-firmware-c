/* ---------------------------------------------------------------------------
 * raw_tiff_reader.h — RawTiffReader (vtable 0x105b5694 @+0x10, 0x58 bytes: derives ExifImageReaderBase; reads PEF/DNG TIFF & 4 sub-images), 17 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#ifndef RAW_TIFF_READER_H
#define RAW_TIFF_READER_H

#include "frv_intrinsics.h"
#include "structs.h"

cls_105b5694 * raw_tiff_reader_new(cls_105b5694 *param_1);
void raw_tiff_reader_delete(cls_105b5694 *param_1,uint param_2);
uint32_t raw_tiff_reader_reset_state(int param_1);
uint32_t raw_tiff_reader_stub_true(void);
uint32_t raw_tiff_reader_stub_noop(uint32_t param_1);
uint raw_tiff_reader_read_image(cls_105b5694 *param_1,int param_2);
int raw_tiff_reader_parse_header(cls_105b5694 *param_1,uint32_t param_2);
void raw_tiff_reader_read_stream(cls_105b5694 *param_1,int param_2);
uint32_t raw_tiff_reader_validate_subimages(int param_1);
uint8_t raw_tiff_reader_check_subimage0(int param_1);
uint8_t raw_tiff_reader_check_subimage1(int param_1);
uint8_t raw_tiff_reader_check_subimage2(int param_1);
uint8_t raw_tiff_reader_check_subimage3(int param_1);
uint32_t raw_tiff_reader_parse_tiff(int param_1,int param_2);
int raw_tiff_reader_walk_ifds(int param_1,int param_2);
uint32_t raw_tiff_reader_parse_makernote(int param_1,int param_2,uint32_t param_3);
uint32_t raw_tiff_reader_parse_tiff_header(int param_1);

#endif /* RAW_TIFF_READER_H */
