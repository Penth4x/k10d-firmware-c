/* @k10d svc_sdram_dma_verify_test @ 0x1047038c
 * ServiceCtrl: 1 MiB ramp DMA verify test (ROM strings %08X != Dst:%08X / Error / Time:%dmS).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int svc_sdram_dma_verify_test(int raw_self)

{
  uint32_t dma_cfg;
  int ramp_val;
  int loop_count;
  void *src_buf;
  uint32_t src_size;
  void *dst_buf;
  void *result_ptr;
  uint8_t *msg_buf;
  uint8_t *err_buf;
  void *elapsed_ptr;
  int compare_ok;
  uint16_t *osd_cfg_h;
  uint32_t auStack_90[2];
  uint8_t auStack_60 [80];
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;

  osd_cfg_h = (uint16_t *)auStack_90;
  dma_cfg = read_table_entry_field((void *)get_or_init_sram_buffer_104277bc(), 0x9c);
  src_buf = (void *)mempool_get_block((void *)get_system_heap(), (void *)0x100000, 0);
  dst_buf = (void *)mempool_get_block((void *)get_system_heap(), (void *)0x100000, 0);

  /* Fill 1 MiB ramp: src[i] = i/4, dst[i] = 0 */
  ramp_val = 0;
  loop_count = 0xffff;
  int offset = 0;
  do {
    *(int *)(offset + (int)src_buf) = ramp_val;
    *(uint32_t *)(offset + (int)dst_buf) = 0;
    *(int *)(offset + 4 + (int)src_buf) = ramp_val + 1;
    *(uint32_t *)(offset + 4 + (int)dst_buf) = 0;
    *(int *)(offset + 8 + (int)src_buf) = ramp_val + 2;
    *(uint32_t *)(offset + 8 + (int)dst_buf) = 0;
    *(int *)(offset + 0xc + (int)src_buf) = ramp_val + 3;
    *(uint32_t *)(offset + 0xc + (int)dst_buf) = 0;
    ramp_val = ramp_val + 4;
    loop_count = loop_count - 1;
    offset = offset + 0x10;
  } while (-1 < loop_count);

  int singleton = get_or_create_singleton_object_1046d20c();
  uint32_t handler = *(uint32_t *)(singleton + 4);
  _cfg_10.auStack_10[0] = 0;
  _cfg_10.uStack_c = 0;
  call_single_helper_1046cadc((uint32_t)(handler), (uint32_t)(_cfg_10.auStack_10));

  src_size = 0x100000;
  result_ptr = dst_buf;
  compare_ok = split_copy_by_alignment(dma_cfg, (uint)src_buf, (uint)dst_buf, 0x100000);
  elapsed_ptr = (void *)init_and_process_param_pair(handler, _cfg_10.auStack_10);

  if (compare_ok == 0) {
    msg_buf = auStack_60;
    format_string_to_buffer_10545140(msg_buf, (char *)0x105a96b4/*ROM*/, result_ptr, (void *)src_size);
    osd_cfg_h[1] = 7;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 4, 1, msg_buf, osd_cfg_h[1], osd_cfg_h[3]);
  }
  else {
    err_buf = auStack_60;
    format_string_to_buffer_10545140(err_buf, (char *)0x105a9678/*ROM*/, result_ptr, (void *)src_size);
    osd_cfg_h[1] = 7;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 3, 1, err_buf, osd_cfg_h[1], osd_cfg_h[3]);

    void *mismatch_ptr = (void *)0x0;
    int mismatch_offset = 0;
    do {
      if (*(int *)(mismatch_offset + (int)src_buf) != *(int *)(mismatch_offset + (int)dst_buf)) {
        msg_buf = auStack_60;
        format_string_to_buffer_10545140(msg_buf, (char *)0x105a9688/*ROM*/, mismatch_ptr, err_buf);
        osd_cfg_h[1] = 7;
        osd_cfg_h[3] = 0xff;
        sr_dma_command(raw_self, 4, 1, msg_buf, osd_cfg_h[1], osd_cfg_h[3]);
        format_string_to_buffer_10545140(msg_buf, (char *)0x105a969c/*ROM*/,
          *(void **)((int)mismatch_ptr * 4 + (int)src_buf),
          *(void **)((int)mismatch_ptr * 4 + (int)dst_buf));
        osd_cfg_h[1] = 7;
        osd_cfg_h[3] = 0xff;
        sr_dma_command(raw_self, 5, 1, msg_buf, osd_cfg_h[1], osd_cfg_h[3]);
        compare_ok = 0;
        break;
      }
      mismatch_offset = mismatch_offset + 4;
      mismatch_ptr = (void *)((int)mismatch_ptr + 1);
      msg_buf = err_buf;
    } while (mismatch_offset < 0x100000);
  }

  if (compare_ok != 0) {
    format_string_to_buffer_10545140(auStack_60, (char *)0x105a96bc/*ROM*/, elapsed_ptr, msg_buf);
    osd_cfg_h[1] = 7;
    osd_cfg_h[3] = 0xff;
    sr_dma_command(raw_self, 4, 3, auStack_60, osd_cfg_h[1], osd_cfg_h[3]);
  }

  mempool_release_block((void *)get_system_heap(), src_buf);
  mempool_release_block((void *)get_system_heap(), dst_buf);
  return compare_ok;
}
