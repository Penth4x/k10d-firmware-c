/* @k10d construct_large_camera_object @ 0x10506452
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 267_test_mode_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_strobe_info.h"
#include "cpucom_sr_status.h"
#include "cpucom_pkt_n.h"
#include "cpucom_button_status.h"
#include "cpucom_strobe_pre_bch.h"
#include "cpucom_strobe_pre_ach.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_release_count.h"
#include "cpucom_lens_info.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_ram_dump_pkt.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_af_info.h"
#include "cpucom_ae_info.h"
#include "cpucom_batt_info.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_105a6d8c * construct_large_camera_object(cls_105a6d8c *cam_obj)

{
  int stride;
  int iter;
  void *lens_buf;
  uint8_t *sp_scratch;
  uint8_t *sp_flags;
  uint8_t sp_flags_arr[16];

  sp_scratch = sp_flags_arr;
  sp_flags = sp_flags_arr;
  if ((cam_obj != (cls_105a6d8c *)0x0) ||
     (cam_obj = (cls_105a6d8c *)heap_alloc((void *)0x530), sp_flags = sp_scratch,
      cam_obj != (cls_105a6d8c *)0x0))
  {
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(cam_obj));
    cpucom_ae_info_new((CpucomAeInfo *)((cls_105a6abc *)(cam_obj + 7)));
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)((cls_105a6cfc *)(cam_obj + 0xc)));
    cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)((cls_105a6ef4 *)(cam_obj + 0x1f)));
    cpucom_temp_pkt_new((CpucomTempPkt *)(uintptr_t)((cls_105a6f3c *)(cam_obj + 0x27)));
    cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)((cls_105a6f84 *)(cam_obj + 0x29)));
    cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)((cls_105a6d44 *)(cam_obj + 0x2c)));
    cpucom_strobe_pre_ach_new((CpucomStrobePreAch *)(uintptr_t)((cls_105a6dd4 *)(cam_obj + 0x31)));
    cpucom_strobe_pre_bch_new((CpucomStrobePreBch *)(uintptr_t)((cls_105a6e1c *)(cam_obj + 0x36)));
    cpucom_af_info_new((CpucomAfInfo *)((cls_105a6b04 *)(cam_obj + 0x3b)));
    cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)((cls_105a705c *)(cam_obj + 0x3f)));
    cpucom_release_count_new((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)(cam_obj + 0x43)));
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)(cam_obj + 0x45)));
    cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)((cls_105a6c24 *)(cam_obj + 0x47)));
    cpucom_ram_dump_pkt_new((CpucomRamDumpPkt *)((cls_105a6c6c *)(cam_obj + 0x50)));
    initialize_lens_update_object(cam_obj + 0x59, 0x344);

    sp_flags[3] = 0;
    sp_flags[7] = 0;
    sp_flags[0xb] = 0;
    sp_flags[0xf] = 0;

    calendar_date_new((uint16_t *)(cam_obj + 0x12a),
                                         (uint)_DAT_105a5c18/*ROM*/, 1, 1,
                                         sp_flags[3], sp_flags[7],
                                         sp_flags[0xb], sp_flags[0xf]);

    cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)((cls_105a5d5c *)(cam_obj + 300)));
    cpucom_sr_status_new((CpucomSrStatus *)(uintptr_t)((cls_105a70a4 *)(cam_obj + 0x12f)));

    cam_obj[0x131].field_0x0 = 0;
    cam_obj[0x132].field_0x0 = 0;
    cam_obj[0x133].field_0x0 = 0;
    cam_obj[0x134].field_0x0 = 0;
    cam_obj[0x135].field_0x0 = 0;
    *(uint16_t *)&cam_obj[0x136].field_0x0 = 0;
    *(uint16_t *)((int)&cam_obj[0x136].field_0x0 + 2) = 0;
    *(uint16_t *)&cam_obj[0x137].field_0x0 = 0;
    *(uint16_t *)((int)&cam_obj[0x137].field_0x0 + 2) = 0;
    *(uint16_t *)&cam_obj[0x138].field_0x0 = 0;
    *(uint16_t *)((int)&cam_obj[0x138].field_0x0 + 2) = 0;
    *(uint16_t *)&cam_obj[0x139].field_0x0 = 0x1800;
    *(uint8_t *)((int)&cam_obj[0x139].field_0x0 + 2) = 0;
    cam_obj[0x13a].field_0x0 = 0;
    cam_obj[0x13b].field_0x0 = 0;
    cam_obj[0x13c].field_0x0 = 0;
    cam_obj[0x13d].field_0x0 = 0;
    cam_obj[0x13e].field_0x0 = 0;
    cam_obj[0x13f].field_0x0 = 0;
    cam_obj[0x140].field_0x0 = 0;
    cam_obj[0x141].field_0x0 = 0;
    cam_obj[0x142].field_0x0 = 0;
    *(uint8_t *)&cam_obj[0x143].field_0x0 = 0;

    lens_buf = (void *)heap_alloc((void *)0x40);
    if (lens_buf == (void *)0x0) {
      lens_buf = (void *)0x0;
    }
    else {
      initialize_lens_update_object(lens_buf, 0x40);
    }
    cam_obj[0x134].field_0x0 = (uintptr_t)lens_buf;

    iter = 1;
    stride = 0;
    do {
      *(uint32_t *)((int)&cam_obj[0x144].field_0x0 + stride) = 0;
      *(uint32_t *)((int)&cam_obj[0x145].field_0x0 + stride) = 0;
      *(uint32_t *)((int)&cam_obj[0x146].field_0x0 + stride) = 0;
      *(uint32_t *)((int)&cam_obj[0x147].field_0x0 + stride) = 0;
      iter = iter + -1;
      stride = stride + 0x10;
    } while (-1 < iter);
  }
  return cam_obj;
}
