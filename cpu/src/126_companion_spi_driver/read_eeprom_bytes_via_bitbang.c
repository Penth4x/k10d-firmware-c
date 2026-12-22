/* @k10d read_eeprom_bytes_via_bitbang @ 0x10444d1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads 16 bytes from an EEPROM-like device using bit-banged SPI-like transactions and
 *   stores them in param_2.
 * summary:
 *   The function initializes a device handle (param_1 + 0x10) with a series of setup calls,
 *   then enters a loop to read 16 bytes (0x10) into the buffer pointed to by param_2. It
 *   uses helper functions (serdev_clear_ready, dev2_ready, dev2_recv) to perform the bit-
 *   banged read operations, checking for data readiness and handling potential retries. The
 *   final two bytes of the buffer are copied to offsets 0x34 and 0x35 of the object. The
 *   return value indicates success (0) or failure (1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "serial_dev2_driver.h"

/* WARNING: Instruction at (ram,0x10444da2) overlaps instruction at (ram,0x10444da0)
    */

uint32_t read_eeprom_bytes_via_bitbang(int param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  volatile int iStack_c;
  
  uVar4 = 0;
  call_two_helpers_on_field_10444b5e(param_1,0x1b);
  serial_dev2_clear_ctrl_bit7((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_set_ctrl_bit3((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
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
        serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0x65);
        serial_dev2_set_ctrl_bit5((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        while (iVar1 == 0) {
          iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        }
        serial_dev2_set_ctrl_bit3((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        iVar1 = serdev_status_err(param_1);
        if (iVar1 == 0) {
          iVar1 = 0;
          uVar4 = 1;
          do {
            serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            while (iVar2 == 0) {
              iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            }
            iVar2 = serial_dev2_is_ctrl_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            if (iVar2 != 0) goto code_r0x10444ec6;
            uVar3 = dev2_recv(*(uint32_t *)(param_1 + 0x10));
            param_2[iVar1] = uVar3;
            if (iVar1 == 0xe) {
              serial_dev2_clear_ctrl_bit3((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < 0x10);
        }
        else {
code_r0x10444ec6:
          uVar4 = 0;
        }
      }
    }
    serial_dev2_clear_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    while (iVar1 != 0) {
      iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    }
  }
  serial_dev2_disable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  call_helper_on_field_0x10_10444b86(param_1);
  *(uint8_t *)(param_1 + 0x34) = *param_2;
  *(uint8_t *)(param_1 + 0x35) = param_2[1];
  return uVar4;
}
