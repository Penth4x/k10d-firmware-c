/* @k10d compute_and_send_exposure_offsets @ 0x1041dce4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calculates two exposure adjustment values from parameters and sends them to a display
 *   or control object.
 * summary:
 *   The function processes two input parameters (param_2, param_3) by calling helper
 *   functions (compute_lens_fw_crc32, multiply_two_floats) to derive two integer values
 *   (iVar2, iVar3). It applies a correction based on a short value at offset 0xb4 in the
 *   object pointed to by param_1. If a flag at offset 0x40 of the object at param_1+0xf4 is
 *   set, it sends these values via copy_stream_bytes_into_struct. Finally, it invokes a
 *   virtual method (slot at offset 0x84) on the object at param_1+0x2c, passing the
 *   computed values. The caller execute_capture_sequence suggests this is part of the
 *   exposure or metering setup during capture.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void compute_and_send_exposure_offsets(void *param_1,uint param_2,uint param_3)

{
  /* Softune runtime (lib911) soft-float routines, run from the stock image: fcc has no 64-bit
   * integer type (unsigned long long compiles as 32 bits), so the doubles must stay doubles */
  double (*const u2d)(uint) = (double (*)(uint))0x10544b8c/*ROM*/;
  double (*const dmul)(double, double) = (double (*)(double, double))0x105449cc/*ROM*/;
  double (*const f_10544eca)(double) = (double (*)(double))0x10544eca/*ROM*/;
  int (*const d2i)(double) = (int (*)(double))0x105448ac/*ROM*/;
  double d2;
  double d3;
  int iVar2;
  int iVar3;
  int iVar6;
  
  d2 = 0.0;
  if (param_2 >= 0x2000) {
    d2 = dmul(f_10544eca(dmul(u2d(param_2), 1.0 / 8192.0)), 20.0);
  }
  d3 = 0.0;
  if (param_3 >= 0x2000) {
    d3 = dmul(f_10544eca(dmul(u2d(param_3), 1.0 / 8192.0)), 20.0);
  }
  iVar2 = d2i(dmul(d2, 10000.0));
  iVar3 = d2i(dmul(d3, 10000.0));
  if (*(short *)((int)param_1 + 0xb4) != 0) {
    iVar2 = iVar2 + (uint)*(ushort *)((int)param_1 + 0xb4) * -0xeb2e;
    iVar3 = iVar3 + (uint)*(ushort *)((int)param_1 + 0xb4) * -0xeb2e;
  }
  if (*(char *)(*(int *)((int)param_1 + 0xf4) + 0x40) != '\0') {
    append_bytes_to_ring_buffer(*(int *)((int)param_1 + 0xf4),0x1059d404/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(*(uint32_t *)((int)param_1 + 0xf4)),(void *)(iVar2),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)((int)param_1 + 0xf4)),(void *)(iVar3),(int)(1),(void *)(0));
    append_newline_to_buffer(*(int *)((int)param_1 + 0xf4),0);
    append_bytes_to_ring_buffer(*(int *)((int)param_1 + 0xf4),0x1059d414/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(*(uint32_t *)((int)param_1 + 0xf4)),(char *)(*(uint16_t *)((int)param_1 + 0xb4)),(int)(1),(void *)(0));
    append_newline_to_buffer(*(int *)((int)param_1 + 0xf4),0);
  }
  iVar6 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  (((vtbl_entry*)(iVar6))[16].fn)
            (*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar6))[16].adj,iVar2,iVar3);
  return;
}
