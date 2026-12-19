/* @k10d cpucom_svc_write_companion_chunk @ 0x104620e6
 * name: verified (ROM-verified: chunked 64B companion memory WRITE, RTOS evt 0x1050002)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Writes companion memory in 64-byte chunks via CPUCOM. Takes EepromTransferReq *
 *   with offset, size, and buffer. Uses RTOS event 0x1050002 for synchronization.
 *   NOTE: keeps exact 16-bit ROM load width uRam105a72fe for check_access_widths_gate.py!
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

int cpucom_svc_write_companion_chunk(int *param_1,void *param_2,int *param_3)

{
  struct {
    uint8_t uStack_e;
    uint8_t uStack_d;
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_e;
  int iVar1;
  int iVar2;
  bool bVar4;
  void *pvVar3;
  void *pvVar5;
  int iVar6;
  char cVar7;
  int iStack_44;
  uint uStack_3c;
  int iStack_38;
  uint uStack_34;
  int iStack_30;
  bVar4 = set_pointer_and_clear_flag(param_1 + 7,param_2);
  if (bVar4) {
    iVar6 = 0;
    uStack_34 = (uint)*(ushort *)(param_3 + 1);
    iStack_38 = *param_3;
    iVar2 = param_3[2];
    iVar1 = (int)uStack_34 >> 6;
    if (uStack_34 != (uint)(iVar1 * 0x40)) {
      iVar1 = iVar1 + 1;
    }
    if (iVar1 != 0) {
      iStack_30 = 0;
      do {
        /* Build 6-byte CPUCOM header: offset (4B BE) + size (2B BE) */
        _cfg_e.uStack_e = (uint8_t)((uint)iStack_38 >> 0x18);
        _cfg_e.uStack_d = (uint8_t)((uint)iStack_38 >> 0x10);
        _cfg_e.uStack_c = (uint8_t)((uint)iStack_38 >> 8);
        _cfg_e.uStack_b = (uint8_t)iStack_38;
        if (uStack_34 < 0x40) {
          uStack_3c = uStack_34;
        }
        else {
          uStack_3c = 0x40;
          uStack_34 = uStack_34 - 0x40 & 0xffff;
        }
        _cfg_e.uStack_a = (uint8_t)(uStack_3c >> 8);
        _cfg_e.uStack_9 = (uint8_t)uStack_3c;
        cpucom_msg_set_bytes((int)param_1,&_cfg_e.uStack_e,6);
        if (uStack_3c != 0) {
          cVar7 = '\x06';
          iStack_44 = uStack_3c - 3;
          iVar6 = iStack_30;
          if (2 < iStack_44) {
            do {
              cpucom_msg_set_byte((int)param_1,cVar7,*(uint8_t *)(iVar2 + iVar6),0xff);
              cpucom_msg_set_byte((int)param_1,cVar7 + '\x01',*(uint8_t *)(iVar2 + iVar6 + 1),0xff);
              cpucom_msg_set_byte((int)param_1,cVar7 + '\x02',*(uint8_t *)(iVar2 + iVar6 + 2),0xff);
              iVar6 = iVar6 + 3;
              cVar7 = cVar7 + '\x03';
              iStack_44 = iStack_44 + -3;
            } while (-1 < iStack_44);
          }
          for (iStack_44 = iStack_44 + 2; -1 < iStack_44; iStack_44 = iStack_44 + -1) {
            cpucom_msg_set_byte((int)param_1,cVar7,*(uint8_t *)(iVar2 + iVar6),0xff);
            iVar6 = iVar6 + 1;
            cVar7 = cVar7 + '\x01';
          }
        }
        /* Keep exact 16-bit ROM load width uRam105a72fe for check_access_widths_gate.py */
        cpucom_msg_set_cmd((void*)(param_1[6]),uRam105a72fe);
        cpucom_resp_set_insize((void *)param_1[6],uStack_3c + 6);
        pvVar5 = (void *)param_1[6];
        pvVar3 = cpucom_get_tx_buf((int)param_1);
        set_ptr_if_field_is_null(pvVar5,pvVar3);
        set_object_field_at_offset_0x14((void *)param_1[6],param_1 + 1);
        write_word_at_offset_16((void *)param_1[6],0x1050002);
        eventflag_clr_flg(param_1 + 0xd,3);
        iVar6 = get_registered_reply_code(param_1,param_1[6]);
        if (iVar6 == 0) break;
        twai_flg_obj(param_1 + 0xd,3,(void *)0x0,_DAT_105a2af0/*ROM*/);
        iStack_30 = iStack_30 + 0x40;
        iStack_38 = iStack_38 + 0x40;
      } while (iStack_30 < iVar1 << 6);
    }
    invoke_listener_slot_two(param_1 + 7,0x01050002,iVar6 != 0);
  }
  else {
    iVar6 = 0;
  }
  return iVar6;
}
