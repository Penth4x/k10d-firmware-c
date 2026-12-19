/* @k10d svc_af_pint_offset_monitor @ 0x1046fe32
 * Service diagnostics: AF PINT OFFSET live monitor — shows ICCD/OBJ2M/SHIFT values.
 * ROM strings: "AF PINT OFFSET" (0x105a9614), "ICCD PINT: %4d[UM]" (0x105a9624),
 *              "OBJ 2M : %4d[MM]" (0x105a9638), "PINT SHIFT:%5d[UM]" (0x105a964c)
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_af_pint_offset_monitor(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  void *val;
  uint8_t *osd_buf;
  uint16_t *cfg_h;
  /* stock frame offsets 0xa0..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_a0[2];
    uint8_t pad_0_[48];
    uint8_t auStack_68[80];
  } frame_;
  struct {   /* stock frame layout: SP-0x18 .. SP-0x8 (0x10 bytes) */
    cls_105a6cb4 cStack_18;  /* +0x00 */
    cls_105a6b4c cStack_10;  /* +0x08 */
    uint8_t tail_[4];
  } _cfg_18;

  cfg_h = (uint16_t *)frame_.auStack_a0;
  self->af_pint_cancel = 0;
  svc_display_mgr_post_event(raw_self, 1);
  cls_105a6cb4_new(&_cfg_18.cStack_18);
  cls_105a6b4c_new(&_cfg_18.cStack_10);
  check_kernel_call_success_10459fea(0x100);
  /* Show "AF PINT OFFSET" header */
  osd_buf = &DAT_105a9614/*ROM*/;
  cfg_h[1] = 3;
  cfg_h[3] = 0xff;
  sr_dma_command(raw_self, 2, 6, &DAT_105a9614/*ROM*/, cfg_h[1], cfg_h[3]);

  /* Live monitor loop: poll volatile +0x12 cancel flag */
  if (self->af_pint_cancel == 0) {
    do {
      copy_four_bytes_from_offset((int)self->eeprom_cfg, &_cfg_18.cStack_18);
      copy_three_bytes_from_offset((int)self->eeprom_cfg, &_cfg_18.cStack_10);

      /* ICCD PINT: %4d[UM] */
      val = (void *)read_pair_from_object(&_cfg_18.cStack_18, 0);
      format_string_to_buffer_10545140(frame_.auStack_68, &DAT_105a9624/*ROM*/, val, osd_buf);
      cfg_h[1] = 7;
      cfg_h[3] = 0xff;
      osd_buf = frame_.auStack_68;
      sr_dma_command(raw_self, 4, 2, frame_.auStack_68, cfg_h[1], cfg_h[3]);

      /* OBJ 2M : %4d[MM] */
      val = (void *)read_pair_from_object(&_cfg_18.cStack_18, 1);
      format_string_to_buffer_10545140(frame_.auStack_68, &DAT_105a9638/*ROM*/, val, osd_buf);
      cfg_h[1] = 7;
      cfg_h[3] = 0xff;
      osd_buf = frame_.auStack_68;
      sr_dma_command(raw_self, 5, 2, frame_.auStack_68, cfg_h[1], cfg_h[3]);

      /* PINT SHIFT:%5d[UM] */
      val = (void *)read_two_byte_field(&_cfg_18.cStack_10);
      format_string_to_buffer_10545140(frame_.auStack_68, &DAT_105a964c/*ROM*/, val, osd_buf);
      cfg_h[1] = 7;
      cfg_h[3] = 0xff;
      osd_buf = frame_.auStack_68;
      sr_dma_command(raw_self, 7, 2, frame_.auStack_68, cfg_h[1], cfg_h[3]);

      check_kernel_call_success_10459fea(0x80);
    } while (self->af_pint_cancel == 0);
  }

  /* Teardown */
  self->af_pint_cancel = 0;
  svc_display_mgr_post_event(raw_self, 0);
  cls_105a6b4c_delete(&_cfg_18.cStack_10, 2);
  cls_105a6cb4_delete(&_cfg_18.cStack_18, 2);
}
