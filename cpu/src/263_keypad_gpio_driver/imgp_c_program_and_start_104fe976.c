/* @k10d imgp_c_program_and_start_104fe976 @ 0x104fe976
 * name: verified (structural evidence: d313: decompile (enables 0x80000002 bit 8, then imgp_c_start))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Program engine C from a request block, enable completion bit 0x08 and start it.
 * summary:
 *   VERIFIED: d313: decompile (enables 0x80000002 bit 8, then imgp_c_start)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_imgp_c_driver.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"

void imgp_c_program_and_start_104fe976(int param_1,void *param_2,int *param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  void *pvVar5;
  uint uVar6;
  uint32_t uVar7;
  uint16_t *puVar8_h;
  uint32_t auStack_14[1];
  
  
  puVar8_h = (uint16_t *)auStack_14;
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x4c),param_2);
  pvVar5 = (void *)get_or_init_singleton_object_1051d40e();
  uVar6 = read_bounded_array_element_1051d696(pvVar5,7);
  update_camera_state_flags(pvVar5,7,uVar6 | 4);
  switch(*param_3) {
  case 0:
    uVar7 = 0;
    break;
  case 1:
    uVar7 = 1;
    break;
  case 2:
    uVar7 = 0x81;
    break;
  case 3:
    uVar7 = 2;
    break;
  case 4:
    uVar7 = 3;
    break;
  case 5:
    uVar7 = 0x83;
    break;
  case 6:
    uVar7 = 4;
    break;
  case 7:
    uVar7 = 0x84;
    break;
  case 8:
    uVar7 = 5;
    break;
  case 9:
    uVar7 = 6;
    break;
  default:
    goto switchD_104fe9c2_default;
  }
  prime_imgp_c_driver_set_mode_bits((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), uVar7);
switchD_104fe9c2_default:
  prime_imgp_c_driver_set_reg_c2((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 1));
  prime_imgp_c_driver_set_reg_c4((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 6));
  prime_imgp_c_driver_set_reg_c6((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 2));
  prime_imgp_c_driver_set_reg_c8((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 10));
  prime_imgp_c_driver_set_reg_ca((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 3));
  prime_imgp_c_driver_set_addr_cc((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[4]);
  prime_imgp_c_driver_set_addr_d0((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[5]);
  prime_imgp_c_driver_set_addr_d4((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[6]);
  prime_imgp_c_driver_set_mode_d8((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[7]);
  iVar4 = *param_3;
  if ((iVar4 == 0) || (iVar4 == 1)) {
    uVar7 = *(uint32_t *)(param_1 + 0x14);
    uVar1 = *(ushort *)(param_3 + 9);
    uVar2 = *(ushort *)((int)param_3 + 0x26);
    uVar3 = *(ushort *)(param_3 + 10);
    puVar8_h[1] = *(uint16_t *)((int)param_3 + 0x2a);
    prime_imgp_c_driver_set_quad_da((PrimeImgpCDriver *)(uintptr_t)uVar7, uVar1, uVar2, uVar3, puVar8_h[1]);
    uVar7 = *(uint32_t *)(param_1 + 0x14);
    uVar1 = *(ushort *)(param_3 + 0xb);
    uVar2 = *(ushort *)((int)param_3 + 0x2e);
    uVar3 = *(ushort *)(param_3 + 0xc);
    puVar8_h[1] = *(uint16_t *)((int)param_3 + 0x32);
    prime_imgp_c_driver_set_quad_e2((PrimeImgpCDriver *)(uintptr_t)uVar7, uVar1, uVar2, uVar3, puVar8_h[1]);
  }
  else if (iVar4 == 2) {
    prime_imgp_c_driver_set_reg_da((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 8));
    prime_imgp_c_driver_set_reg_e2((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 0x22));
  }
  prime_imgp_c_driver_set_reg_ea((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 0xd));
  prime_imgp_c_driver_set_reg_ec((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 0x36));
  prime_imgp_c_driver_set_flag_f0((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint8_t *)(param_3 + 0xe));
  prime_imgp_c_driver_set_flag_f2((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint8_t *)((int)param_3 + 0x39));
  prime_imgp_c_driver_set_coeffs_f8((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (const uint16_t *)(param_3[0xf]));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffffe,8);
  prime_imgp_c_driver_set_run((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), 1);
  return;
}
