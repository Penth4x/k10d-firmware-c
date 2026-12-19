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

void svc_menu_display_dispatch(int param_1,int param_2,uint32_t param_3,uint32_t r7_in)

{
  if (param_2 == 0) {
    build_and_send_two_byte_payload_10470c54(param_1,param_3);
  }
  else if (param_2 == 1) {
    issue_sr_dma_command(param_1,param_3);
  }
  else if (param_2 == 2) {
    build_and_send_two_byte_payload_10470c54(param_1,param_3);
    issue_sr_dma_command(param_1,param_3);
  }
  else if (param_2 == 3) {
    /* r7_in passthrough — critical for FRV calling convention */
    build_and_send_two_byte_payload_10470d38((int)(param_1),(uint32_t)(3),(uint32_t)(param_3),(void *)(r7_in));
  }
}
