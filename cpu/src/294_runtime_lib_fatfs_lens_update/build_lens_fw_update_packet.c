/* @k10d build_lens_fw_update_packet @ 0x1053a6e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 170 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after compute_byte_checksum 0x1053a6be)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
int build_lens_fw_update_packet(void *param_1,int *param_2,void *param_3)

{
  /* stock frame offsets 0x5c..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[11];
    uint8_t uStack_51;
    uint8_t pad_0_[2];
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint8_t pad_1_[2];
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint8_t pad_2_[6];
    int iStack_3c;
    int iStack_38;
    uint8_t pad_3_[4];
    uint uStack_30;
    int iStack_2c;
    uint8_t tail_[16];
  } frame_;
  fill_byte_array(frame_.auStack_5c,0,0x20);
  memcpy_bytes(frame_.auStack_5c,param_3,0xb);
  frame_.uStack_51 = 8;
  fatfs_get_rtc_timestamp((uint32_t)&frame_.iStack_3c);
  frame_.uStack_4c = (uint16_t)(((frame_.uStack_30 | (frame_.iStack_2c + 1) * 0x20) & 0xff) << 8);
  frame_.uStack_4e = (uint16_t)(((frame_.iStack_3c / 2 | frame_.iStack_38 << 5) & 0xffU) << 8);
  frame_.uStack_4a = frame_.uStack_4c;
  frame_.uStack_46 = frame_.uStack_4e;
  frame_.uStack_44 = frame_.uStack_4c;
  return write_data_block_to_buffer(param_1,param_2,frame_.auStack_5c);
}
