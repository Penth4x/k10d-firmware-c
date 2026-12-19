/* @k10d fw_ver_screen_on_event @ 0x10486dea
 * name: verified (ROM-verified: Firmware Version Splash Screen vtable slot 2 — event handler)
 * unit: 181_test_mode_init
 * purpose:
 *   Virtual method (slot 2) for class cls_105b2f20 (Firmware Version Splash Screen).
 *   When param_2 is 2, invokes virtual slot 2 on the Konami-code recognizer sub-object at +0x54.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

cls_105b2f20 * fw_ver_screen_on_event(cls_105b2f20 *param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  int *piVar2;
  cls_105b2f20 *pcVar3;
  int iVar4;
  uint32_t *konami_seq_ptr = fw_ver_screen_get_konami_seq_ptr((void *)param_1);
  uint8_t *timeout_flag = fw_ver_screen_get_timeout_flag((void *)param_1);

  pcVar3 = param_1;
  if (param_2 == 2) {
    iVar4 = *konami_seq_ptr;
    piVar1 = fw_ver_screen_konami_seq_handle_event(iVar4, param_3, param_3);
    *konami_seq_ptr = (uint32_t)(piVar1);
    piVar2 = (int *)get_or_create_singleton_object_10489a38();
    if (piVar1 == piVar2) {
      pcVar3 = (cls_105b2f20 *)get_or_create_singleton_object_104882d0();
      pcVar3->field_0x44 = 2;
    }
    else {
      piVar2 = (void*)*konami_seq_ptr;
      piVar1 = (int *)get_or_create_sram_object_104899a6();
      if (piVar2 == piVar1) {
        pcVar3 = (cls_105b2f20 *)0x0;
      }
    }
  }
  else if (param_2 == 1) {
    pcVar3 = (cls_105b2f20 *)0x0;
  }
  if (*timeout_flag != '\0') {
    pcVar3 = (cls_105b2f20 *)0x0;
  }
  return pcVar3;
}
