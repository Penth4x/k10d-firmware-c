/* @k10d read_lens_firmware_and_show_info @ 0x10536956
 * name: model (proposed by the local model from the decompile, confidence 0.50)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Reads lens firmware data via a virtual interface, parses product/serial/version fields,
 *   and builds an OSD info screen.
 * summary:
 *   Part of the lens_firmware_update module. It displays a 'NOW LOADING' string, then calls
 *   a virtual method on an object obtained from media_root_mgr_get_instance to read lens
 *   data into a 0x10-byte buffer. If a size check (0x1c40) passes, it allocates a buffer
 *   and reads the full firmware image via virtual slots. It then parses the data to extract
 *   product number, serial number, and firmware version bytes into the object's fields.
 *   Finally, it formats and displays 'CURRENT INFO' and 'UPDATE INFO' screens with product,
 *   number, and version, and waits for a Cancel input.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "media_root_mgr.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "svc_screen_base.h"
#include "cpucom_pkt_z.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"
#include "service_ctrl.h"

/* WARNING: Instruction at (ram,0x10536d64) overlaps instruction at (ram,0x10536d62)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint read_lens_firmware_and_show_info(uint32_t *param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  void *pvVar5;
  uint32_t uVar6;
  int iVar7;
  uint32_t uVar8;
  char *pcVar9;
  uint8_t *puVar10;
  int *piVar11;
  int iVar12;
  uint16_t *puVar13;
  uint *puVar14;
  uint32_t auStackY_138[3];   /* grown: written through an alias up to +12 */
  /* stock frame offsets 0x11c..0x8c: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint uStack_11c;
    uint8_t pad_0_[44];
    uint8_t auStack_ec[80];
    uint8_t auStack_9c[16];
  } frame_;
  struct {   /* stock frame layout: SP-0x8c .. SP-0x8 (0x84 bytes) */
    cls_105ab468 cStack_8c;  /* +0x00 */
    cls_105a6eac cStack_6c;  /* +0x20 */
    cls_105a6cfc acStack_64[19];  /* +0x28 */
    cls_105a70ec cStack_18;  /* +0x74 */
    uint32_t uStack_c;  /* +0x80 */
  } _cfg_8c;
  
  puVar14 = (uint *)auStackY_138;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,7,s_Si6NOW_LOADING_10621d65 + 3,7,0xff,'\0');
  iVar4 = media_root_mgr_get_instance();
  piVar11 = *(int **)(iVar4 + 0xc);
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_8c.cStack_8c));
  frame_.auStack_9c[0] = 0x6a;
  frame_.auStack_9c[1] = 0x13;
  frame_.auStack_9c[2] = 0x75;
  frame_.auStack_9c[3] = 0x75;
  frame_.auStack_9c[4] = 0x65;
  frame_.auStack_9c[5] = 0x6c;
  frame_.auStack_9c[6] = 0x67;
  frame_.auStack_9c[7] = 0x7a;
  frame_.auStack_9c[8] = 0x6a;
  frame_.auStack_9c[9] = 0x79;
  frame_.auStack_9c[10] = 0x7c;
  frame_.auStack_9c[11] = 7;
  frame_.auStack_9c[12] = 0x4b;
  frame_.auStack_9c[13] = 0x40;
  frame_.auStack_9c[14] = 0x47;
  frame_.auStack_9c[15] = 0x29;
  pvVar5 = (void *)heap_alloc_2(0x10);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(param_1)), (int)(&frame_.auStack_9c[0]), (int)(pvVar5), (int)(0x10));
  frame_.uStack_11c = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(piVar11), pvVar5, &_cfg_8c.cStack_8c);
  *(uint16_t *)((int)puVar14 + 2) = 7;
  *(uint16_t *)((int)puVar14 + 6) = 0xff;
  *(uint8_t *)((int)puVar14 + 0xb) = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,0x12,(byte *)0x10621d84,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
  if ((frame_.uStack_11c != 0) &&
     (frame_.uStack_11c = (uint)(_cfg_8c.cStack_8c.field_0x10 == 0x1c40), _cfg_8c.cStack_8c.field_0x10 == 0x1c40)) {
    _cfg_8c.uStack_c = 0;
    frame_.uStack_11c = (((vtbl_entry*)(*piVar11))[5].fn)
                           ((int)((vtbl_entry*)(*piVar11))[5].adj + (int)piVar11,pvVar5,1,&_cfg_8c.uStack_c);
    if (frame_.uStack_11c != 0) {
      uVar6 = heap_alloc_2(0x1c40);
      param_1[0x15] = uVar6;
      frame_.uStack_11c = (((vtbl_entry*)(*piVar11))[7].fn)
                             ((int)((vtbl_entry*)(*piVar11))[7].adj + (int)piVar11,_cfg_8c.uStack_c,uVar6,0x1c40)
      ;
      (((vtbl_entry*)(*piVar11))[6].fn)((int)((vtbl_entry*)(*piVar11))[6].adj + (int)piVar11,_cfg_8c.uStack_c);
    }
  }
  heap_free_2((void *)pvVar5);
  *(uint16_t *)((int)puVar14 + 2) = 7;
  *(uint16_t *)((int)puVar14 + 6) = 0xff;
  *(uint8_t *)((int)puVar14 + 0xb) = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,0x13,(byte *)0x10621d88,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
  if (frame_.uStack_11c == 0) {
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,0x14,(byte *)0x10621d90,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
  }
  else {
    frame_.uStack_11c = 0;
    svc_display_mgr_post_event((ServiceCtrl *)(uintptr_t)(*param_1),1);
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,0x14,(byte *)0x10621d8c,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    iVar4 = cpucom_channel_mgr_get_instance();
    iVar12 = *(int *)(iVar4 + 0x1c);
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&_cfg_8c.cStack_6c));
    iVar4 = 0;
    do {
      cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(iVar12),&_cfg_8c.cStack_6c);
      iVar7 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&_cfg_8c.cStack_6c), 4);
      if (iVar7 != 0) {
        frame_.uStack_11c = 1;
        break;
      }
      check_kernel_call_success_10459fea(0x10);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0x20);
    if (frame_.uStack_11c != 0) {
      frame_.uStack_11c = 0;
      cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(_cfg_8c.acStack_64));
      cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(iVar12),_cfg_8c.acStack_64);
      iVar4 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(_cfg_8c.acStack_64), 1);
      if (iVar4 == 8) {
        rtos_event_flag_clear((RtosEventFlag *)(void *)(param_1 + 0x1c), 1);
        iVar4 = cpucom_status_request_pkt((CpucomStatusChannel *)(uintptr_t)(iVar12),param_1 + 0x13,0x18);
        if (iVar4 != 0) {
          rtos_event_flag_wait_and((RtosEventFlag *)(void *)(param_1 + 0x1c), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
          cpucom_pkt_z_new((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18));
          cpucom_status_get_pkt_z((CpucomStatusChannel *)(uintptr_t)(iVar12),&_cfg_8c.cStack_18);
          *(uint16_t *)((int)param_1 + 0x5a) = 0;
          uVar6 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18), 3);
          *(short *)(param_1 + 0x17) = (short)uVar6;
          uVar6 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18), 0);
          *(char *)((int)param_1 + 0x5e) = (char)((uint)uVar6 >> 8);
          uVar6 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18), 0);
          *(char *)((int)param_1 + 0x5f) = (char)uVar6;
          uVar6 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18), 1);
          *(char *)(param_1 + 0x18) = (char)((uint)uVar6 >> 8);
          uVar6 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18), 1);
          *(char *)((int)param_1 + 0x61) = (char)uVar6;
          puVar13 = (uint16_t *)param_1[0x15];
          *(uint16_t *)(param_1 + 0x19) = *puVar13;
          *(uint16_t *)((int)param_1 + 0x66) = puVar13[1];
          *(uint8_t *)(param_1 + 0x1a) = *(uint8_t *)(puVar13 + 8);
          *(uint8_t *)((int)param_1 + 0x69) = *(uint8_t *)((int)puVar13 + 0x11);
          *(uint8_t *)((int)param_1 + 0x6a) = *(uint8_t *)(puVar13 + 9);
          *(uint8_t *)((int)param_1 + 0x6b) = *(uint8_t *)((int)puVar13 + 0x13);
          frame_.uStack_11c = 1;
          cpucom_pkt_z_delete((CpucomPktZ *)(uintptr_t)(&_cfg_8c.cStack_18), 2);
        }
      }
      cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(_cfg_8c.acStack_64), 2);
    }
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&_cfg_8c.cStack_6c), 2);
  }
  *(uint16_t *)((int)puVar14 + 2) = 7;
  *(uint16_t *)((int)puVar14 + 6) = 0xff;
  *(uint8_t *)((int)puVar14 + 0xb) = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,0x15,(byte *)0x10621d94,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
  if (frame_.uStack_11c == 0) {
    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
    pcVar9 = s_ERROR_10621e4c;
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    uVar6 = 4;
    uVar8 = 10;
  }
  else {
    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
    *(uint16_t *)((int)puVar14 + 2) = 6;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),1,0,s____LENS_CPU_F_W_UPDATE____10621d98,
                 *(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),
                 *(char *)((int)puVar14 + 0xb));
    *(uint16_t *)((int)puVar14 + 2) = 5;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    pcVar9 = s____CURRENT_INFO____10621db4;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),2,4,s____CURRENT_INFO____10621db4,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    format_string_to_buffer_10545140(frame_.auStack_ec,s_NUMBER__04X_10621dc8,(char *)(uint)*(ushort *)(param_1 + 0x17),pcVar9)
    ;
    *(uint16_t *)((int)puVar14 + 2) = 2;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),3,6,frame_.auStack_ec,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    bVar1 = *(byte *)((int)param_1 + 0x5e);
    bVar2 = *(byte *)((int)param_1 + 0x5f);
    bVar3 = *(byte *)((int)param_1 + 0x61);
    *puVar14 = (uint)*(byte *)(param_1 + 0x18);
    puVar14[1] = (uint)bVar3;
    format_string_to_buffer_10545140(frame_.auStack_ec,s_VER__01d__02d__02d__02d_10621dd4,(void *)(uint)bVar1,
                 (void *)(uint)bVar2,*puVar14,puVar14[1]);
    *(uint16_t *)((int)puVar14 + 2) = 2;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,6,frame_.auStack_ec,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    *(uint16_t *)((int)puVar14 + 2) = 5;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    pcVar9 = s____UPDATE_INFO____10621dec;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),5,4,s____UPDATE_INFO____10621dec,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    format_string_to_buffer_10545140(frame_.auStack_ec,s_PRODUCT__d_10621e00,(char *)(uint)*(ushort *)(param_1 + 0x19),pcVar9);
    *(uint16_t *)((int)puVar14 + 2) = 2;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    puVar10 = frame_.auStack_ec;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),6,6,frame_.auStack_ec,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    format_string_to_buffer_10545140(frame_.auStack_ec,s_NUMBER__04X_10621e0c,(char *)(uint)*(ushort *)((int)param_1 + 0x66),
                 puVar10);
    *(uint16_t *)((int)puVar14 + 2) = 2;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),7,6,frame_.auStack_ec,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    bVar1 = *(byte *)(param_1 + 0x1a);
    bVar2 = *(byte *)((int)param_1 + 0x69);
    bVar3 = *(byte *)((int)param_1 + 0x6b);
    *puVar14 = (uint)*(byte *)((int)param_1 + 0x6a);
    puVar14[1] = (uint)bVar3;
    format_string_to_buffer_10545140(frame_.auStack_ec,s_VER__01d__02d__02d__02d_10621e18,(void *)(uint)bVar1,
                 (void *)(uint)bVar2,*puVar14,puVar14[1]);
    *(uint16_t *)((int)puVar14 + 2) = 2;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),8,6,frame_.auStack_ec,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 1;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),9,2,(byte *)0x10621e30,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),9,8,s_Cancel_10621e38,*(uint16_t *)((int)puVar14 + 2),
                 *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 1;
    *(uint8_t *)((int)puVar14 + 0xb) = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),9,0x12,(byte *)0x10621e40,*(uint16_t *)((int)puVar14 + 2),*(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
    pcVar9 = (char *)0x10621e48;
    *(uint16_t *)((int)puVar14 + 2) = 7;
    *(uint16_t *)((int)puVar14 + 6) = 0xff;
    uVar6 = 9;
    uVar8 = 0x16;
  }
  *(uint8_t *)((int)puVar14 + 0xb) = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),uVar6,uVar8,pcVar9,*(uint16_t *)((int)puVar14 + 2),
               *(uint16_t *)((int)puVar14 + 6),*(char *)((int)puVar14 + 0xb));
  clear_lens_update_flag(param_1);
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_8c.cStack_8c), 2);
  return frame_.uStack_11c;
}
