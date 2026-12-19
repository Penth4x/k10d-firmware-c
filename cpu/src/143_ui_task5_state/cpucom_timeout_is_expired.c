/* @k10d cpucom_timeout_is_expired @ 0x10466fd8
 * CpucomPollTimeout: read expired flag at +0x28.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_timeout_is_expired(uint8_t *reg_base)

{
  /* Zero-extended byte load at reg_base + 0x28 (delay-slot ldub @(r13,r4),r4) */
  return reg_base[0x28];
}
