#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include "usb_mode_config.h"

/* @k10d alloc_and_init_28_byte_struct @ 0x104b3e94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint8_t *
usb_mode_config_new(uint8_t *param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x1c), param_1 != (uint8_t *)0x0)) {
    *param_1 = param_2;
    param_1[1] = param_3;
    param_1[2] = param_4;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
    *(uint32_t *)(param_1 + 0x10) = 0;
    *(uint32_t *)(param_1 + 0x14) = 0;
    *(uint32_t *)(param_1 + 0x18) = 0;
  }
  return param_1;
}

/* @k10d free_heap_if_flag_set_104b3eda @ 0x104b3eda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_mode_config_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d allocate_struct_buffers @ 0x104b3ef2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint32_t usb_mode_config_alloc(byte *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if (*param_1 == 0) {
LAB_104b3f10:
    if (param_1[1] != 0) {
      iVar1 = heap_alloc_2((uint)param_1[1] << 2);
      *(int *)(param_1 + 0x14) = iVar1;
      if (iVar1 == 0) goto LAB_104b3f44;
    }
    if (param_1[2] != 0) {
      iVar1 = heap_alloc_2((uint)param_1[2] << 2);
      *(int *)(param_1 + 0x18) = iVar1;
      if (iVar1 == 0) goto LAB_104b3f44;
    }
    uVar2 = 1;
  }
  else {
    iVar1 = heap_alloc_2((uint)*param_1 << 2);
    *(int *)(param_1 + 0x10) = iVar1;
    if (iVar1 != 0) goto LAB_104b3f10;
LAB_104b3f44:
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d release_three_pointers @ 0x104b3f50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_mode_config_teardown(int param_1)

{
  if (*(int *)(param_1 + 0x18) != 0) {
    heap_free_2(*(void **)(param_1 + 0x18));
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    heap_free_2(*(void **)(param_1 + 0x14));
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    heap_free_2(*(void **)(param_1 + 0x10));
  }
  return;
}

/* @k10d cond_store_field_0x4_104b3f8c @ 0x104b3f8c
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 4 of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+4); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
uint32_t usb_mode_config_set_ep0_pipe(uint32_t param_1,uint32_t param_2)
{
  if (param_2 != 0) {
    *(uint32_t *)(param_1 + 4) = param_2;
    return 1;
  }
  return 0;
}

/* @k10d cond_store_field_0x8_104b3f9c @ 0x104b3f9c
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 8 of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+8); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
uint32_t usb_mode_config_set_msc_pipe(uint32_t param_1,uint32_t param_2)
{
  if (param_2 != 0) {
    *(uint32_t *)(param_1 + 8) = param_2;
    return 1;
  }
  return 0;
}

/* @k10d cond_store_field_0xc_104b3fac @ 0x104b3fac
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 0xc of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+0xc); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
uint32_t usb_mode_config_set_ptp_pipe(uint32_t param_1,uint32_t param_2)
{
  if (param_2 != 0) {
    *(uint32_t *)(param_1 + 0xc) = param_2;
    return 1;
  }
  return 0;
}

/* @k10d cond_store_indexed_f10_104b3fbc @ 0x104b3fbc
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f10_104b3fbc(); fidelity via asmdiff.
 * @end */
uint32_t usb_mode_config_set_ep0_ep(uint32_t param_1,uint32_t param_2,uint32_t param_3)
{
  if (param_3 == 0) return 0;
  if (param_2 >= *(uint8_t *)param_1) return 0;
  *(uint32_t *)(*(uint32_t *)(param_1 + 0x10) + param_2 * 4) = param_3;
  return 1;
}

/* @k10d cond_store_indexed_f14_104b3fd8 @ 0x104b3fd8
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f14_104b3fd8(); fidelity via asmdiff.
 * @end */
uint32_t usb_mode_config_set_msc_ep(uint32_t param_1,uint32_t param_2,uint32_t param_3)
{
  if (param_3 == 0) return 0;
  if (param_2 >= *(uint8_t *)param_1) return 0;
  *(uint32_t *)(*(uint32_t *)(param_1 + 0x14) + param_2 * 4) = param_3;
  return 1;
}

/* @k10d cond_store_indexed_f18_104b3ff4 @ 0x104b3ff4
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f18_104b3ff4(); fidelity via asmdiff.
 * @end */
uint32_t usb_mode_config_set_ptp_ep(uint32_t param_1,uint32_t param_2,uint32_t param_3)
{
  if (param_3 == 0) return 0;
  if (param_2 >= *(uint8_t *)param_1) return 0;
  *(uint32_t *)(*(uint32_t *)(param_1 + 0x18) + param_2 * 4) = param_3;
  return 1;
}

/* @k10d process_three_object_lists @ 0x104b4010
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through three separate object lists, invoking virtual methods on each element
 *   and calling a final handler for the last item.
 * summary:
 *   The function takes a structure containing three counts (at offsets 0, 1, 2) and three
 *   pointers to arrays of object pointers (at offsets 0x10, 0x14, 0x18). For each non-empty
 *   list, it iterates through all but the last element, calling a virtual method (slot at
 *   offset 0x2c) on each object. It then calls a specific function pointer (0x104b29ce,
 *   0x104b2b98, or 0x104b2f96) with the list's base pointer (offsets 4, 8, 0xc) and the
 *   last element. Returns 1 if all lists were empty or processed successfully, 0 if a
 *   handler returned non-zero.
 * @end */
uint32_t usb_mode_config_activate(byte *param_1)

{
  int *piVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(int *)(param_1 + 4) == 0) || (*param_1 == 0)) {
LAB_104b4078:
    if ((*(int *)(param_1 + 8) != 0) && (param_1[1] != 0)) {
      uVar3 = 0;
      if (1 < param_1[1]) {
        do {
          piVar1 = *(int **)((uVar3 + 1) * 4 + *(int *)(param_1 + 0x14));
          iVar4 = *piVar1;
          (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)piVar1 + (int)((vtbl_entry*)(iVar4))[5].adj,
                     *(uint32_t *)(uVar3 * 4 + *(int *)(param_1 + 0x14)));
          uVar3 = uVar3 + 1 & 0xff;
        } while ((int)uVar3 < (int)(param_1[1] - 1));
      }
      iVar4 = usb_msc_data_pipe_set_ep
                        ((UsbMscDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 8)),
                         (void *)(uintptr_t)*(uint32_t *)(*(int *)(param_1 + 0x14) + uVar3 * 4));
      if (iVar4 == 0) goto LAB_104b4144;
    }
    if ((*(int *)(param_1 + 0xc) != 0) && (param_1[2] != 0)) {
      uVar3 = 0;
      if (1 < param_1[2]) {
        do {
          piVar1 = *(int **)((uVar3 + 1) * 4 + *(int *)(param_1 + 0x18));
          iVar4 = *piVar1;
          (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)piVar1 + (int)((vtbl_entry*)(iVar4))[5].adj,
                     *(uint32_t *)(uVar3 * 4 + *(int *)(param_1 + 0x18)));
          uVar3 = uVar3 + 1 & 0xff;
        } while ((int)uVar3 < (int)(param_1[2] - 1));
      }
      iVar4 = usb_ptp_data_pipe_set_ep
                        ((UsbPtpDataPipe *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),
                         (void *)(uintptr_t)*(uint32_t *)(*(int *)(param_1 + 0x18) + uVar3 * 4));
      if (iVar4 == 0) goto LAB_104b4144;
    }
    uVar2 = 1;
  }
  else {
    uVar3 = 0;
    if (1 < *param_1) {
      do {
        piVar1 = *(int **)((uVar3 + 1) * 4 + *(int *)(param_1 + 0x10));
        iVar4 = *piVar1;
        (((vtbl_entry*)(iVar4))[5].fn)
                  ((int)piVar1 + (int)((vtbl_entry*)(iVar4))[5].adj,
                   *(uint32_t *)(uVar3 * 4 + *(int *)(param_1 + 0x10)));
        uVar3 = uVar3 + 1 & 0xff;
      } while ((int)uVar3 < (int)(*param_1 - 1));
    }
    iVar4 = usb_ep0_pipe_set_ep
                      ((UsbEp0Pipe *)(uintptr_t)(*(uint32_t *)(param_1 + 4)),
                       (void *)(uintptr_t)*(uint32_t *)(*(int *)(param_1 + 0x10) + uVar3 * 4));
    if (iVar4 != 0) goto LAB_104b4078;
LAB_104b4144:
    uVar2 = 0;
  }
  return uVar2;
}
