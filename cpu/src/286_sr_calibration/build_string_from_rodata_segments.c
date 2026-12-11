/* @k10d build_string_from_rodata_segments @ 0x1052bbea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Constructs a string buffer by appending multiple rodata segments and a value from an
 *   object member, returning the final length.
 * summary:
 *   Initializes a local buffer and appends several string segments (defined by pointers and
 *   lengths in rodata) using helper functions. It also incorporates a value from the
 *   object's member at offset 0xc via copy_bytes_if_flag_set. The final step calls
 *   call_indirect_and_return_double_plus_one to compute or finalize the string length,
 *   returning that value plus one.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int build_string_from_rodata_segments(int param_1)

{
  int iVar1;
  uint8_t *puVar2;
  uintptr_t sp;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2c[12];
    char acStack_20[23];
    uint8_t uStack_9;
  } frame_;
  frame_.auStack_2c[0] = 0;
  frame_.auStack_2c[1] = 0;
  frame_.auStack_2c[2] = 0;
  frame_.auStack_2c[3] = 0;
  frame_.auStack_2c[4] = 0;
  frame_.auStack_2c[5] = 0;
  frame_.auStack_2c[6] = 0;
  frame_.auStack_2c[7] = 0;
  frame_.auStack_2c[8] = 0;
  frame_.auStack_2c[9] = 0;
  frame_.auStack_2c[10] = 0;
  frame_.auStack_2c[11] = 0;
  fill_byte_array(frame_.acStack_20,0,0x14);
  frame_.uStack_9 = 0x10;
  puVar2 = (uint8_t *)&DAT_0000000c;
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&frame_.uStack_9,1,0xc);
  format_string_to_buffer_10545140(&frame_.auStack_2c[0],(char *)0x105f9eb8/*ROM*/,(void *)0x7d6,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[0]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ec0/*ROM*/,(void *)0x5,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ec8/*ROM*/,(void *)0x1b,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  copy_string_to_buffer(frame_.acStack_20,(void *)0x105f9ed0/*ROM*/);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ed4/*ROM*/,(void *)0x11,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9edc/*ROM*/,(void *)0x19,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ee4/*ROM*/,(void *)&DAT_0000000c,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  iVar1 = call_indirect_and_return_double_plus_one(*(int *)(param_1 + 0xc),frame_.acStack_20,0xd,0xf);
  return iVar1 + 1;
}
