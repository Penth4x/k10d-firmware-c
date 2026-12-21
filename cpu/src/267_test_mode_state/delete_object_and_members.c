/* @k10d delete_object_and_members @ 0x1050664c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 267_test_mode_state (unit names are model-proposed)
 * purpose:
 *   Destroys a C++ object by freeing a heap member and calling member destructors, then
 *   freeing the object itself if requested.
 * summary:
 *   Takes a pointer to an object and a flag. If the pointer is non-null, it frees the heap
 *   block at offset 0x134, then calls a series of member destructors (cls_*_delete) at
 *   various offsets within the object. Finally, if the low bit of param_2 is set, it frees
 *   the object's own memory via heap_free. This is a standard C++ destructor or delete
 *   helper for a large composite object.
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

/* WARNING: Instruction at (ram,0x1050665e) overlaps instruction at (ram,0x1050665c)
    */

void delete_object_and_members(uint32_t *param_1,uint param_2)

{
  if (param_1 != (uint32_t *)0x0) {
    heap_free((void *)param_1[0x134]);
    cpucom_sr_status_delete((CpucomSrStatus *)(uintptr_t)((cls_105a70a4 *)(param_1 + 0x12f)), 2);
    cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)((cls_105a5d5c *)(param_1 + 300)),2);
    calendar_date_delete(param_1 + 0x12a,2);
    cpucom_ram_dump_pkt_delete((CpucomRamDumpPkt *)((cls_105a6c6c *)(param_1 + 0x50)),2);
    cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)((cls_105a6c24 *)(param_1 + 0x47)),2);
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)((cls_105a6eac *)(param_1 + 0x45)), 2);
    cpucom_release_count_delete((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)(param_1 + 0x43)), 2);
    cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)((cls_105a705c *)(param_1 + 0x3f)), 2);
    cpucom_af_info_delete((CpucomAfInfo *)((cls_105a6b04 *)(param_1 + 0x3b)),2);
    cpucom_strobe_pre_bch_delete((CpucomStrobePreBch *)(uintptr_t)((cls_105a6e1c *)(param_1 + 0x36)), 2);
    cpucom_strobe_pre_ach_delete((CpucomStrobePreAch *)(uintptr_t)((cls_105a6dd4 *)(param_1 + 0x31)), 2);
    cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)((cls_105a6d44 *)(param_1 + 0x2c)), 2);
    cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)((cls_105a6f84 *)(param_1 + 0x29)), 2);
    cpucom_temp_pkt_delete((CpucomTempPkt *)(uintptr_t)((cls_105a6f3c *)(param_1 + 0x27)), 2);
    cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)((cls_105a6ef4 *)(param_1 + 0x1f)), 2);
    cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)((cls_105a6cfc *)(param_1 + 0xc)), 2);
    cpucom_ae_info_delete((CpucomAeInfo *)((cls_105a6abc *)(param_1 + 7)),2);
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)((cls_105a6d8c *)param_1), 2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
