/* @k10d build_and_send_command_packet_104c33c2 @ 0x104c33c2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructs a 128-byte command structure on the stack and passes it to a transmission
 *   routine.
 * summary:
 *   The function initializes a large local buffer with specific constants (0x100, 0x167,
 *   0xfe99, etc.) and copies several input parameters into designated fields. It sets a
 *   pointer to the buffer and calls initialize_event_queue_entry_104c3956 with the first
 *   argument, the buffer address, and a length/flag of 1. The specific meaning of the
 *   constants and the target of the transmission are not clear from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t
build_and_send_command_packet_104c33c2(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9,int param_10,
            int param_11,int param_12)

{
  struct {
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    ushort uStack_4c;
    uint16_t uStack_4a;
    ushort uStack_48;
    ushort uStack_46;
    ushort uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t * puStack_28;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint8_t uStack_22;
    uint8_t uStack_21;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    int iStack_18;
    int iStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_70;
  uintptr_t sp;
  uint16_t auStack_88[12];
  _cfg_70.uStack_50 = 0;
  _cfg_70.uStack_1a = 0;
  _cfg_70.uStack_21 = 0;
  _cfg_70.uStack_c = 0;
  _cfg_70.uStack_70 = 1;
  _cfg_70.uStack_60 = 0;
  _cfg_70.uStack_5c = param_5;
  _cfg_70.uStack_58 = param_6;
  _cfg_70.uStack_54 = param_7;
  _cfg_70.uStack_4c = param_8;
  _cfg_70.uStack_40 = 0;
  _cfg_70.uStack_3e = 0;
  _cfg_70.uStack_3c = 0;
  _cfg_70.uStack_4a = (uint16_t)((int)(uint)param_8 >> 1);
  _cfg_70.uStack_3a = 0;
  _cfg_70.uStack_48 = param_8;
  _cfg_70.uStack_46 = param_8;
  _cfg_70.uStack_44 = param_8;
  _cfg_70.uStack_30 = 0;
  _cfg_70.uStack_2e = 0;
  _cfg_70.uStack_2c = 0;
  _cfg_70.uStack_42 = param_9;
  _cfg_70.uStack_24 = param_10 != 0;
  _cfg_70.uStack_2a = 0;
  _cfg_70.uStack_23 = param_11 != 0;
  _cfg_70.uStack_22 = param_12 != 0;
  _cfg_70.uStack_1e = 1;
  _cfg_70.uStack_1c = 2;
  _cfg_70.uStack_20 = 0;
  _cfg_70.iStack_18 = param_10;
  _cfg_70.iStack_14 = param_11;
  _cfg_70.iStack_10 = param_12;
  auStack_88[0] = 0x100;
  auStack_88[1] = 0;
  auStack_88[2] = 0x167;
  auStack_88[3] = 0xfe99;
  auStack_88[4] = 0x100;
  auStack_88[5] = 0xffa8;
  auStack_88[6] = 0xff49;
  auStack_88[7] = 0x10f;
  auStack_88[8] = 0x100;
  auStack_88[9] = 0x1c6;
  auStack_88[10] = 0;
  auStack_88[11] = 0xfe3a;
  _cfg_70.puStack_28 = &auStack_88[0];
  _cfg_70.uStack_38 = 0;
  _cfg_70.uStack_36 = 0;
  _cfg_70.uStack_34 = 0;
  _cfg_70.uStack_32 = 0;
  _cfg_70.uStack_6c = param_2;
  _cfg_70.uStack_68 = param_3;
  _cfg_70.uStack_64 = param_4;
  initialize_event_queue_entry_104c3956(param_1,&_cfg_70.uStack_70,1);
  return 1;
}
