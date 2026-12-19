/* @k10d svc_lens_cpu_fw_update @ 0x10470808
 * ServiceCtrl: ===LENS CPU F/W UPDATE=== (ROM strings UPDATING/COMPLETE/VERIFY ERROR/ERROR/POWER OFF).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool svc_lens_cpu_fw_update(int raw_self,int arg2,uint arg3)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  int singleton;
  int handler;
  uint16_t *osd_cfg_h;
  bool transfer_ok;
  bool success;
  /* stock frame offsets 0x38..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_38[2];
    uint8_t pad_0_[39];
    char cStack_9;
  } frame_;

  osd_cfg_h = (uint16_t *)frame_.auStack_38;
  success = false;
  frame_.cStack_9 = '\0';
  singleton = get_cls_105a7db4_singleton();
  handler = *(int *)(singleton + 0xc);
  invoke_virtual_slot_on_nested_object_10466170(handler);

  /* ===LENS CPU F/W UPDATE=== */
  osd_cfg_h[1] = 6;
  osd_cfg_h[3] = 0xff;
  sr_dma_command(raw_self, 1, 0, (byte *)(0x105a96c8/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

  /* UPDATING */
  osd_cfg_h[1] = 3;
  osd_cfg_h[3] = 0xff;
  sr_dma_command(raw_self, 4, 8, (byte *)(0x105a96e4/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

  void *release_ctx = self->release_ctx;
  release_struct_fields_10466d06(release_ctx);
  int poll_result = poll_context_flag_until_status_set(release_ctx, 5000);

  if (poll_result == 0) {
    /* progress dots after UPDATING */
    osd_cfg_h[1] = 3;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 4, 0x10, (byte *)(0x105a96f0/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

    int xfer_result = execute_multi_byte_transfer(handler, 0xf1, arg2, arg3);
    transfer_ok = xfer_result == (int)_DAT_105a7ce8/*ROM*/;

    /* progress dots after UPDATING */
    osd_cfg_h[1] = 3;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 4, 0x11, (byte *)(0x105a96f4/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

    success = false;
    if (transfer_ok) {
      int read_result = read_bytes_via_transfer_loop(handler, 0xf1, (int)&frame_.cStack_9, 1);
      transfer_ok = read_result == (int)_DAT_105a7ce8/*ROM*/;

      /* progress dots after UPDATING */
      osd_cfg_h[1] = 3;
      osd_cfg_h[3] = 0xff;
      sr_dma_command(raw_self, 4, 0x12, (byte *)(0x105a96f8/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

      success = false;
      if (transfer_ok) {
        int wait_result = cpucom_wait_line_clear((char *)release_ctx, 5000);
        success = wait_result == 0;

        osd_cfg_h[1] = 3;
        osd_cfg_h[3] = 0xff;
        sr_dma_command(raw_self, 4, 0x13, (byte *)(0x105a96fc/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
      }
    }
  }

  update_field_at_offset_0x20(raw_self);

  if (success == false) {
    /* ERROR */
    osd_cfg_h[1] = 6;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 3, 10, (byte *)(0x105a971c/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
  }
  else {
    if (frame_.cStack_9 == '\x01') {
      /* COMPLETE */
      osd_cfg_h[1] = 1;
      osd_cfg_h[3] = 0xff;
      sr_dma_command(raw_self, 3, 9, (byte *)(0x105a9700/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
      goto LAB_104709a6;
    }
    /* VERIFY ERROR */
    osd_cfg_h[1] = 6;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 3, 7, (byte *)(0x105a970c/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
  }

  success = false;
LAB_104709a6:
  release_struct_fields_10466d06(release_ctx);
  osd_cfg_h[1] = 4;
  osd_cfg_h[3] = 0xff;
  sr_dma_command(raw_self, 7, 10, (byte *)(0x105a9724/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
  invoke_virtual_slot_10_with_one(handler);
  return success;
}
