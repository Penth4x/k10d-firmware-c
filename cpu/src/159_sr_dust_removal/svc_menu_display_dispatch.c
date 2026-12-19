/* @k10d svc_menu_display_dispatch @ 0x1046f984
 * name: verified (ROM-verified: service-menu display/mode helper dispatcher)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Dispatches service-menu display operations based on selector value (0-3).
 *   NOTE: preserves r7_in passthrough on case 3!
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_menu_display_dispatch(int raw_self,int arg2,uint32_t arg3,uint32_t r7_in)

{
  if (arg2 == 0) {
    build_and_send_two_byte_payload_10470c54(raw_self,arg3);
  }
  else if (arg2 == 1) {
    issue_sr_dma_command(raw_self,arg3);
  }
  else if (arg2 == 2) {
    build_and_send_two_byte_payload_10470c54(raw_self,arg3);
    issue_sr_dma_command(raw_self,arg3);
  }
  else if (arg2 == 3) {
    /* r7_in passthrough — critical for FRV calling convention */
    build_and_send_two_byte_payload_10470d38((int)(raw_self),(uint32_t)(3),(uint32_t)(arg3),(void *)(r7_in));
  }
}
