/* @k10d transmit_bytes_with_retry @ 0x10444b98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of bytes to a channel object with polling and up to 16 retries per
 *   byte.
 * summary:
 *   The function initializes a channel object (param_1) via several setup calls, then
 *   checks a status flag (check_two_conditions_on_field). If the channel is not ready, it
 *   attempts to transmit bytes from param_2 using a write (dev2_send), trigger
 *   (serdev_clear_ready), and poll (dev2_ready) pattern. It retries each byte up to 16
 *   times (0x10) if the status check (serdev_status_err) fails. On total failure, it
 *   performs cleanup and returns 1; otherwise, it stores the first two bytes of param_2
 *   into the object at offsets 0x34 and 0x35 and returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "serial_dev2_driver.h"

int transmit_bytes_with_retry(int param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  volatile int iStack_c;
  
  iVar3 = 0;
  call_two_helpers_on_field_10444b5e(param_1,0x1b);
  serial_dev2_clear_ctrl_bit7((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_enable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),100);
  serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_set_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  iStack_c = 0;
  do {
    iStack_c = iStack_c + 1;
  } while (iStack_c < 0x14);
  iVar1 = check_two_conditions_on_field(param_1);
  if (iVar1 == 0) {
    iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    while (iVar1 == 0) {
      iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    }
    iVar1 = serdev_status_err(param_1);
    if (iVar1 == 0) {
      serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0xe0);
      serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      while (iVar1 == 0) {
        iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      }
      iVar1 = serdev_status_err(param_1);
      if (iVar1 == 0) {
        iVar1 = 0;
        iVar3 = 1;
        do {
          serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),param_2[iVar1]);
          serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
          iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
          while (iVar2 == 0) {
            iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
          }
          iVar2 = serdev_status_err(param_1);
          if (iVar2 != 0) {
            iVar3 = 0;
            break;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < 0x10);
      }
    }
    if (iVar3 == 1) {
      serial_dev2_clear_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      while (iVar1 != 0) {
        iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      }
    }
  }
  serial_dev2_disable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  call_helper_on_field_0x10_10444b86(param_1);
  *(uint8_t *)(param_1 + 0x34) = *param_2;
  *(uint8_t *)(param_1 + 0x35) = param_2[1];
  return iVar3;
}
