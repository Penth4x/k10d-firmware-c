/* ---------------------------------------------------------------------------
 * exif_datetime_codec.c — ExifDatetimeCodec (singleton parsing & formatting EXIF "YYYY:MM:DD HH:MM:SS" timestamps), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "calendar_date.h"
#include "exif_datetime_codec.h"

/* @k10d exif_datetime_codec_get_instance @ 0x1049c644
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ExifDatetimeCodec *exif_datetime_codec_get_instance(void)

{
  if (_DAT_80049014/*SDRAM*/ == 0) {
    _DAT_80049014/*SDRAM*/ = 1;
    exif_datetime_codec_new((ExifDatetimeCodec *)0x80049010/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010588/*SDRAM*/);
  }
  return (ExifDatetimeCodec *)0x80049010/*SDRAM*/;
}

/* @k10d exif_datetime_codec_parse @ 0x1049c676
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_datetime_codec_parse(ExifDatetimeCodec *self, byte *param_2, uint16_t *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  
  bVar1 = param_2[5];
  bVar2 = param_2[6];
  bVar3 = param_2[8];
  bVar4 = param_2[9];
  bVar5 = param_2[0xb];
  bVar6 = param_2[0xc];
  bVar7 = param_2[0xe];
  bVar8 = param_2[0xf];
  bVar9 = param_2[0x11];
  bVar10 = param_2[0x12];
  calendar_date_set_year(param_3,(*param_2 - 0x30) * 1000 + (param_2[1] - 0x30) * 100 +
                       (param_2[2] - 0x30) * 10 + (param_2[3] - 0x30));
  calendar_date_set_month(param_3,(bVar1 - 0x30) * 10 + (bVar2 - 0x30) & 0xff);
  calendar_date_set_day(param_3,(bVar3 - 0x30) * '\n' + (bVar4 - 0x30),0);
  calendar_date_set_hour(param_3,(bVar5 - 0x30) * 10 + (bVar6 - 0x30) & 0xff);
  calendar_date_set_minute(param_3,(bVar7 - 0x30) * 10 + (bVar8 - 0x30) & 0xff);
  calendar_date_set_second(param_3,(bVar9 - 0x30) * 10 + (bVar10 - 0x30) & 0xff);
  return;
}

/* @k10d exif_datetime_codec_format @ 0x1049c770
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_datetime_codec_format(ExifDatetimeCodec *self, void *param_2, char *param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  
  iVar2 = read_first_word_1045c66c(param_2);
  uVar3 = iVar2 % 1000 & 0xffff;
  *param_3 = (char)(iVar2 / 1000) + '0';
  uVar4 = uVar3 % 100;
  cVar1 = (char)(uVar4 / 10);
  param_3[1] = (char)(uVar3 / 100) + '0';
  param_3[2] = cVar1 + '0';
  param_3[3] = (char)uVar4 + cVar1 * -10 + '0';
  param_3[4] = ':';
  bVar5 = read_byte_at_offset_two(param_2);
  param_3[5] = bVar5 / 10 + 0x30;
  param_3[6] = bVar5 % 10 + 0x30;
  param_3[7] = ':';
  bVar5 = read_byte_at_offset_three(param_2);
  param_3[8] = bVar5 / 10 + 0x30;
  param_3[9] = bVar5 % 10 + 0x30;
  param_3[10] = ' ';
  bVar5 = read_byte_at_offset_5(param_2);
  param_3[0xb] = bVar5 / 10 + 0x30;
  param_3[0xc] = bVar5 % 10 + 0x30;
  param_3[0xd] = ':';
  bVar5 = read_byte_at_offset_six(param_2);
  param_3[0xe] = bVar5 / 10 + 0x30;
  param_3[0xf] = bVar5 % 10 + 0x30;
  param_3[0x10] = ':';
  bVar5 = read_byte_at_offset_seven(param_2);
  param_3[0x11] = bVar5 / 10 + 0x30;
  param_3[0x12] = bVar5 % 10 + 0x30;
  param_3[0x13] = '\0';
  return;
}

/* @k10d exif_datetime_codec_new @ 0x1049caf0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_datetime_codec_new(ExifDatetimeCodec *self)

{
  if (self == (ExifDatetimeCodec *)0x0) {
    heap_alloc((void *)sizeof(ExifDatetimeCodec));
  }
  return;
}

/* @k10d exif_datetime_codec_delete @ 0x1049cb04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_datetime_codec_delete(ExifDatetimeCodec *self, uint flags)

{
  if ((self != (ExifDatetimeCodec *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
