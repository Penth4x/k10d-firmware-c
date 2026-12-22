#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "capture_state_mgr_276.h"
#include "settings_mgr_275.h"
#include "mode_state_ctrl_107.h"
#include "rtos_heap_pool.h"
#include "rtos_event_flag.h"
#include "img_proc_subsys_mgr.h"
#include "rtos_msg_task.h"
#include "usb_buf_util.h"
#include "usb_desc_util.h"
#include "exif_tag_filler_base.h"
#include "camera_model_info.h"
#include "rom_product_info.h"
#include "runtime_lib_ops.h"

/* @k10d compute_and_dispatch_pixel_offset @ 0x1051ba92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a linear memory offset from struct fields and dispatches to a helper or a no-
 *   op based on a bit test.
 * summary:
 *   The function checks if two fields at offsets 4 and 6 are zero. If so, it calls a series
 *   of helpers (compute_lens_fw_crc32, abs_uint32, multiply_two_floats,
 *   add_two_64_bit_integers, normalize_fixed_point_value_105448ac) to compute a value,
 *   otherwise it reads a value from offset 8. It then tests bit 5 of the field at offset
 *   0x13. If the bit is set, it calls allocate_and_process_buffer; otherwise, it calculates
 *   a complex offset using fields at offsets 0, 1, 2, and 10, and calls
 *   clear_zero_high_nibble_bytes with this offset and a second computed value. The
 *   calculations resemble address arithmetic for a 2D buffer or pixel data.
 * @end */

void compute_and_dispatch_pixel_offset(cls_105d6afc *param_1, uint32_t param_2, uint32_t param_3)
{
  int iVar1;
  uint64_t uVar2, d1, d2, d3;
  
  if ((param_1->field_0x8 == 0) && (param_1->field_0xc == 0)) {
    d1 = compute_lens_fw_crc32(param_1->field_0x4);
    uVar2 = rt_itod((uint)param_1->field_0x14 * (uint)param_1->field_0x16);
    d2 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,0x3ff80000,0);
    d3 = add_two_64_bit_integers((uint)(d2 >> 32),(uint)d2,(uint)(d1 >> 32),(uint)d1);
    iVar1 = normalize_fixed_point_value_105448ac((uint)(d3 >> 32),(uint)d3);
  }
  else {
    iVar1 = param_1->field_0x10;
  }
  if ((uint)param_1->field_0x26 == ((int)(uint)param_1->field_0x26 >> 5) * 0x20) {
    allocate_and_process_buffer((int)param_1,
                 (int)((uint)param_1->field_0x2 * (uint)param_1->field_0x14 + param_1->field_0x4 +
                       (uint)param_1->field_0x0),
                 (int)((uint)param_1->field_0x2 * ((int)(uint)param_1->field_0x14 >> 1) + iVar1 +
                       ((int)(uint)param_1->field_0x0 >> 1)));
  }
  else {
    clear_zero_high_nibble_bytes(param_1,(uint)param_1->field_0x2 * (uint)param_1->field_0x14 + param_1->field_0x4 +
                         (uint)param_1->field_0x0,
                 (uint)param_1->field_0x2 * ((int)(uint)param_1->field_0x14 >> 1) + iVar1 +
                 ((int)(uint)param_1->field_0x0 >> 1));
  }
  return;
}

/* @k10d allocate_and_process_buffer @ 0x1051bb3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

void allocate_and_process_buffer(int param_1,int param_2,int param_3)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)get_system_heap();
  pvVar1 = (void *)mempool_get_block(pvVar1,(char *)((uint)*(ushort *)(param_1 + 0x26) *
                                                    (uint)*(ushort *)(param_1 + 0x28)),1);
  copy_buffer_and_dispatch_event_1051bb8e(param_1,param_2,(int)pvVar1);
  copy_and_swap_image_buffers(param_1,param_3,(int)pvVar1);
  pvVar2 = (void *)get_system_heap();
  mempool_release_block(pvVar2,pvVar1);
  return;
}

/* @k10d copy_buffer_and_dispatch_event_1051bb8e @ 0x1051bb8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_buffer_and_dispatch_event_1051bb8e(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  /* stock frame offsets 0x5e..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    uint16_t auStack_5e[9];
    uint32_t auStack_4c[2];
    uint16_t uStack_44;
    uint8_t pad_1_[2];
    int iStack_40;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint8_t pad_2_[2];
    uint16_t* puStack_2c;
    uint16_t uStack_28;
    uint8_t uStack_26;
    uint8_t pad_3_[1];
    uint32_t uStack_24;
    uint8_t pad_4_[20];
    uint32_t uStack_c;
  } frame_;
  struct {   /* stock frame layout: SP-0x20 .. SP-0xc (0x14 bytes) */
    int iStack_20;  /* +0x00 */
    uint32_t *puStack_1c;  /* +0x04 */
    uint32_t uStack_18;  /* +0x08 */
    uint32_t *puStack_14;  /* +0x0c */
    void *puStack_10;  /* +0x10 */
  
  uint8_t tail_[4];
} _cfg_20;
  iVar3 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  iVar7 = *(int *)(iVar3 + 100);
  iVar3 = 0;
  if (*(short *)(param_1 + 0x28) != 0) {
    uVar2 = (uint)*(ushort *)(param_1 + 0x26);
    do {
      uVar1 = *(ushort *)(param_1 + 0x14);
      iVar4 = 0;
      iVar5 = iVar3 * uVar2;
      if ((int)uVar2 >> 2 != 0) {
        iVar6 = 0;
        do {
          *(uint32_t *)(iVar6 + iVar5 + param_3) =
               *(uint32_t *)(iVar6 + iVar3 * (uint)uVar1 + param_2);
          uVar2 = (uint)*(ushort *)(param_1 + 0x26);
          iVar4 = iVar4 + 1;
          iVar6 = iVar6 + 4;
        } while (iVar4 < (int)uVar2 >> 2);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)(uint)*(ushort *)(param_1 + 0x28));
  }
  frame_.uStack_36 = 0;
  frame_.uStack_34 = 0;
  frame_.uStack_32 = 0;
  frame_.uStack_30 = 0;
  frame_.uStack_28 = 0;
  frame_.auStack_4c[0] = 0;
  frame_.uStack_44 = *(uint16_t *)(param_1 + 0x26);
  _cfg_20.puStack_1c = &frame_.auStack_4c[0];
  frame_.uStack_3c = *(uint16_t *)(param_1 + 0x26);
  frame_.uStack_3a = *(uint16_t *)(param_1 + 0x26);
  frame_.uStack_38 = *(uint16_t *)(param_1 + 0x28);
  frame_.auStack_5e[0] = 0;
  frame_.auStack_5e[1] = 0;
  frame_.auStack_5e[2] = 0;
  frame_.auStack_5e[3] = 0;
  frame_.auStack_5e[4] = 0x100;
  frame_.auStack_5e[5] = 0;
  frame_.auStack_5e[6] = 0;
  frame_.auStack_5e[7] = 0;
  frame_.auStack_5e[8] = 0;
  frame_.puStack_2c = &frame_.auStack_5e[0];
  frame_.uStack_24 = 0x105d68fc/*ROM*/;
  _cfg_20.puStack_10 = &DAT_1059e4d0/*ROM*/;
  frame_.uStack_26 = 1;
  _cfg_20.uStack_18 = 0x10f0001;
  _cfg_20.iStack_20 = param_1 + 0x2c;
  frame_.uStack_c = 0;
  (*(int *)&frame_.auStack_4c[1]) = param_3;
  frame_.iStack_40 = param_3;
  _cfg_20.puStack_14 = _cfg_20.puStack_1c;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x8005a15c/*SDRAM*/)), (uint)(1));
  rtos_msg_task_send((RtosMsgTask *)(iVar7 + 8), &_cfg_20.iStack_20, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x8005a15c/*SDRAM*/), 1, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x8005a15c/*SDRAM*/)), (uint)(1));
  iVar3 = 0;
  if (*(short *)(param_1 + 0x28) != 0) {
    uVar2 = (uint)*(ushort *)(param_1 + 0x26);
    do {
      iVar7 = iVar3 * uVar2;
      uVar1 = *(ushort *)(param_1 + 0x14);
      iVar5 = 0;
      if ((int)uVar2 >> 2 != 0) {
        iVar4 = 0;
        do {
          *(uint32_t *)(iVar4 + iVar3 * (uint)uVar1 + param_2) =
               *(uint32_t *)(iVar4 + iVar7 + param_3);
          uVar2 = (uint)*(ushort *)(param_1 + 0x26);
          iVar5 = iVar5 + 1;
          iVar4 = iVar4 + 4;
        } while (iVar5 < (int)uVar2 >> 2);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < (int)(uint)*(ushort *)(param_1 + 0x28));
  }
  virtual_destructor_free_10428222(&_cfg_20.iStack_20,2);
  return;
}

/* @k10d copy_and_swap_image_buffers @ 0x1051bd56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_and_swap_image_buffers(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  /* stock frame offsets 0x5e..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    uint16_t auStack_5e[9];
    uint32_t auStack_4c[2];
    uint16_t uStack_44;
    uint8_t pad_1_[2];
    int iStack_40;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint8_t pad_2_[2];
    uint16_t* puStack_2c;
    uint16_t uStack_28;
    uint8_t uStack_26;
    uint8_t pad_3_[1];
    uint32_t uStack_24;
    uint8_t pad_4_[20];
    uint32_t uStack_c;
  } frame_;
  struct {   /* stock frame layout: SP-0x20 .. SP-0xc (0x14 bytes) */
    int iStack_20;  /* +0x00 */
    uint32_t *puStack_1c;  /* +0x04 */
    uint32_t uStack_18;  /* +0x08 */
    uint32_t *puStack_14;  /* +0x0c */
    void *puStack_10;  /* +0x10 */
  
  uint8_t tail_[4];
} _cfg_20;
  iVar4 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  iVar7 = *(int *)(iVar4 + 100);
  iVar4 = 0;
  if (*(short *)(param_1 + 0x28) != 0) {
    uVar3 = (uint)*(ushort *)(param_1 + 0x26);
    do {
      uVar1 = *(ushort *)(param_1 + 0x14);
      iVar2 = (int)uVar3 >> 1;
      iVar6 = 0;
      if ((int)uVar3 >> 3 != 0) {
        iVar5 = 0;
        do {
          *(uint32_t *)(iVar5 + iVar4 * iVar2 + param_3) =
               *(uint32_t *)(iVar5 + iVar4 * ((int)(uint)uVar1 >> 1) + param_2);
          uVar3 = (uint)*(ushort *)(param_1 + 0x26);
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + 4;
        } while (iVar6 < (int)uVar3 >> 3);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(ushort *)(param_1 + 0x28));
  }
  frame_.uStack_36 = 0;
  frame_.uStack_34 = 0;
  frame_.uStack_32 = 0;
  frame_.uStack_30 = 0;
  frame_.uStack_28 = 0;
  frame_.auStack_4c[0] = 0;
  _cfg_20.puStack_1c = &frame_.auStack_4c[0];
  frame_.uStack_44 = (uint16_t)((int)(uint)*(ushort *)(param_1 + 0x26) >> 1);
  frame_.uStack_3c = (uint16_t)((int)(uint)*(ushort *)(param_1 + 0x26) >> 1);
  frame_.uStack_3a = (uint16_t)((int)(uint)*(ushort *)(param_1 + 0x26) >> 1);
  frame_.uStack_38 = *(uint16_t *)(param_1 + 0x28);
  frame_.auStack_5e[0] = 0;
  frame_.auStack_5e[1] = 0;
  frame_.auStack_5e[2] = 0;
  frame_.auStack_5e[3] = 0;
  frame_.auStack_5e[4] = 0x100;
  frame_.auStack_5e[5] = 0;
  frame_.auStack_5e[6] = 0;
  frame_.auStack_5e[7] = 0;
  frame_.auStack_5e[8] = 0;
  frame_.puStack_2c = &frame_.auStack_5e[0];
  frame_.uStack_24 = 0x105d69fc/*ROM*/;
  _cfg_20.puStack_10 = &DAT_1059e4d0/*ROM*/;
  frame_.uStack_26 = 1;
  _cfg_20.uStack_18 = 0x10f0001;
  _cfg_20.iStack_20 = param_1 + 0x2c;
  frame_.uStack_c = 0;
  (*(int *)&frame_.auStack_4c[1]) = param_3;
  frame_.iStack_40 = param_3;
  _cfg_20.puStack_14 = _cfg_20.puStack_1c;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x8005a15c/*SDRAM*/)), (uint)(1));
  rtos_msg_task_send((RtosMsgTask *)(iVar7 + 8), &_cfg_20.iStack_20, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x8005a15c/*SDRAM*/), 1, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x8005a15c/*SDRAM*/)), (uint)(1));
  iVar4 = 0;
  if (*(short *)(param_1 + 0x28) != 0) {
    uVar3 = (uint)*(ushort *)(param_1 + 0x26);
    do {
      iVar7 = (int)uVar3 >> 1;
      uVar1 = *(ushort *)(param_1 + 0x14);
      iVar2 = 0;
      if ((int)uVar3 >> 3 != 0) {
        iVar6 = 0;
        do {
          *(uint32_t *)(iVar6 + iVar4 * ((int)(uint)uVar1 >> 1) + param_2) =
               *(uint32_t *)(iVar6 + iVar4 * iVar7 + param_3);
          uVar3 = (uint)*(ushort *)(param_1 + 0x26);
          iVar2 = iVar2 + 1;
          iVar6 = iVar6 + 4;
        } while (iVar2 < (int)uVar3 >> 3);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(ushort *)(param_1 + 0x28));
  }
  virtual_destructor_free_10428222(&_cfg_20.iStack_20,2);
  return;
}

/* @k10d clear_zero_high_nibble_bytes @ 0x1051bf34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a 2D array of bytes and sets specific bits while zeroing corresponding
 *   output bytes.
 * summary:
 *   The function reads dimensions from offsets 0x14, 0x26, and 0x28 of the object pointed
 *   to by param_1. It loops through rows and columns, checking the high and low nibbles of
 *   each source byte. If the high nibble is zero, it sets bits 0x60 in the source and
 *   writes 0 to the first byte of the destination pair. If the low nibble is zero, it sets
 *   bit 6 in the source and writes 0 to the second byte of the destination pair. The
 *   destination base address is provided in param_2 and the source base in param_3.
 * @end */

void clear_zero_high_nibble_bytes(void *param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  if (*(short *)((int)param_1 + 0x28) != 0) {
    uVar2 = (uint)*(ushort *)((int)param_1 + 0x26);
    do {
      iVar5 = 0;
      iVar3 = iVar4 * ((int)(uint)*(ushort *)((int)param_1 + 0x14) >> 1) + param_3;
      iVar1 = iVar4 * (uint)*(ushort *)((int)param_1 + 0x14) + param_2;
      if ((int)uVar2 >> 1 != 0) {
        iVar6 = 0;
        do {
          if ((*(byte *)(iVar3 + iVar5) & 0xf0) == 0) {
            *(byte *)(iVar3 + iVar5) = *(byte *)(iVar3 + iVar5) | 0x60;
            *(uint8_t *)(iVar1 + iVar6) = 0;
          }
          if ((*(byte *)(iVar3 + iVar5) & 0xf) == 0) {
            *(byte *)(iVar3 + iVar5) = *(byte *)(iVar3 + iVar5) | 6;
            *(uint8_t *)(iVar1 + iVar6 + 1) = 0;
          }
          uVar2 = (uint)*(ushort *)((int)param_1 + 0x26);
          iVar6 = iVar6 + 2;
          iVar5 = iVar5 + 1;
        } while (iVar5 < (int)uVar2 >> 1);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(ushort *)((int)param_1 + 0x28));
  }
  return;
}

/* @k10d initialize_two_sram_objects @ 0x1051bfb6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs an object at 0x8005a15c and initializes a second structure at 0x800133a8.
 * summary:
 *   Calls cls_105a2af8_new to allocate/initialize an object in SDRAM at 0x8005a15c. Then
 *   calls prepend_to_singly_linked_list to initialize or configure a second data structure
 *   at 0x800133a8. No camera-specific MMIO or subsystem behavior is visible in the
 *   pseudocode.
 * @end */

void initialize_two_sram_objects(void)

{
  rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)0x8005a15c/*SDRAM*/));
  prepend_to_singly_linked_list((void *)0x800133a8/*SDRAM*/);
  return;
}

/* @k10d copy_byte_array_with_optional_transform @ 0x1051bfd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

int copy_byte_array_with_optional_transform(ushort *param_1,byte *param_2,void *param_3,int param_4)

{
  ushort uVar1;
  uint uVar2;
  int iStack_c;
  
  iStack_c = (int)(intptr_t)param_3;
  if (iStack_c == 0) {
    iStack_c = (int)count_string_length(param_2);
  }
  uVar2 = 0;
  if (0 < iStack_c) {
    do {
      uVar1 = (ushort)*param_2;
      if (param_4 == 0) {
        uVar1 = swap_byte_order(uVar1);
      }
      *param_1 = uVar1;
      param_2 = param_2 + 1;
      uVar2 = uVar2 + 1 & 0xff;
      param_1 = param_1 + 1;
    } while ((int)uVar2 < iStack_c);
  }
  return iStack_c;
}

/* @k10d copy_bytes_with_optional_fill @ 0x1051c01c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

int copy_bytes_with_optional_fill(uint8_t *param_1,uint16_t *param_2,int param_3,int param_4)

{
  uint8_t uVar1;
  uint uVar2;
  int iStack_c;
  
  iStack_c = param_3;
  if (param_3 == 0) {
    iStack_c = count_shorts_until_zero(param_2);
  }
  uVar2 = 0;
  if (0 < iStack_c) {
    do {
      uVar1 = (uint8_t)*param_2;
      if (param_4 == 0) {
        uVar1 = swap_byte_order((uint32_t)*param_2);
      }
      *param_1 = uVar1;
      param_2 = param_2 + 1;
      uVar2 = uVar2 + 1 & 0xff;
      param_1 = param_1 + 1;
    } while ((int)uVar2 < iStack_c);
  }
  return iStack_c;
}

/* @k10d count_string_length @ 0x1051c060
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

char count_string_length(char *param_1)

{
  char cVar1;
  char cVar2;
  
  cVar2 = '\0';
  cVar1 = *param_1;
  while (cVar1 != '\0') {
    cVar2 = cVar2 + '\x01';
    param_1 = param_1 + 1;
    cVar1 = *param_1;
  }
  return cVar2;
}

/* @k10d count_shorts_until_zero @ 0x1051c078
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

char count_shorts_until_zero(short *param_1)

{
  short sVar1;
  char cVar2;
  
  cVar2 = '\0';
  sVar1 = *param_1;
  while (sVar1 != 0) {
    cVar2 = cVar2 + '\x01';
    param_1 = param_1 + 1;
    sVar1 = *param_1;
  }
  return cVar2;
}

/* @k10d swap_byte_order @ 0x1051c090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

uint16_t swap_byte_order(uint16_t param_1)

{
  uint16_t uStack_6;
  
  uStack_6 = (uint16_t)((((uint16_t)param_1 & 0xff) << 8) | (((uint16_t)param_1 >> 8) & 0xff));
  return uStack_6;
}

/* @k10d allocate_and_init_buffer_struct_1051c0a8 @ 0x1051c0a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte struct containing two heap buffers and initializes them with source
 *   data.
 * summary:
 *   The function allocates a 12-byte header structure (or uses a provided one) and sets its
 *   first byte to param_3. It then allocates two additional buffers of sizes param_3 and
 *   2*param_3, storing their pointers at offsets 4 and 8. It calls 0x104aca1e and
 *   copy_byte_array_with_optional_transform to initialize the contents of these buffers
 *   using param_2 as a source.
 * @end */

uint8_t * allocate_and_init_buffer_struct_1051c0a8(uint8_t *param_1,byte *param_2,void *param_3)

{
  uint32_t uVar1;
  
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0xc), param_1 != (uint8_t *)0x0)) {
    *param_1 = (char)(uintptr_t)param_3;
    uVar1 = heap_alloc_2((int)param_3);
    *(uint32_t *)(param_1 + 4) = uVar1;
    uVar1 = heap_alloc_2((int)param_3 << 1);
    *(uint32_t *)(param_1 + 8) = uVar1;
    usb_buf_copy_bytes_raw((uint8_t *)*(uint32_t *)(param_1 + 4),(uint8_t *)param_2,(uint)param_3,0);
    copy_byte_array_with_optional_transform(*(ushort **)(param_1 + 8),param_2,param_3,0);
  }
  return param_1;
}

/* @k10d release_object_and_members @ 0x1051c112
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases two member objects at offsets 4 and 8 of a struct, then frees the struct
 *   itself if the flag bit is set.
 * summary:
 *   Takes a pointer to a struct and a flag word. If the pointer is non-null, it calls
 *   heap_free_2 on the pointers stored at offsets 8 and 4, likely releasing sub-objects. If
 *   bit 0 of param_2 is set, it calls heap_free on the struct pointer. The caller is
 *   destroy_object_and_free_heap_1051c1ba. The specific role of heap_free_2 is unknown, but
 *   the pattern suggests a cleanup/destructor routine for a composite object.
 * @end */

void release_object_and_members(int param_1,uint param_2)

{
  if (param_1 != 0) {
    heap_free_2((cls_105c0074 *)(*(int *)(param_1 + 8)));
    heap_free_2((cls_105c0074 *)(*(int *)(param_1 + 4)));
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d alloc_and_zero_struct_1051c15c @ 0x1051c15c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte struct and a nested 16-byte sub-object, zero-initializing both, or
 *   returns an existing pointer.
 * summary:
 *   If param_1 is non-NULL, it is used directly; otherwise a 16-byte block is obtained from
 *   heap_alloc. The first two words are zeroed, and a second 16-byte block is allocated via
 *   heap_alloc_2 and stored at offset 8. The nested block's first four words are zeroed.
 *   Returns the pointer to the outer structure.
 * @end */

uint16_t * alloc_and_zero_struct_1051c15c(uint16_t *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x10), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    uVar1 = heap_alloc_2(0x10);
    *(uint32_t *)(param_1 + 2) = uVar1;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    **(uint32_t **)(param_1 + 2) = 0;
    *(uint32_t *)(*(int *)(param_1 + 2) + 4) = 0;
    *(uint32_t *)(*(int *)(param_1 + 2) + 8) = 0;
    *(uint32_t *)(*(int *)(param_1 + 2) + 0xc) = 0;
  }
  return param_1;
}

/* @k10d destroy_object_and_free_heap_1051c1ba @ 0x1051c1ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys an object by calling a destructor routine on its members and optionally
 *   freeing its heap block.
 * summary:
 *   The function takes a pointer to an object and a flags word. It calls
 *   release_object_and_members with argument 3 on four pointers stored in the object's
 *   first member (offsets 0, 4, 8, 12), then calls heap_free_2 on that first member. It
 *   zeroes the first two words of the object. If bit 0 of the flags word is set, it calls
 *   heap_free on the object pointer. This pattern is consistent with a C++ destructor or
 *   cleanup routine for a class with four sub-objects or pointers.
 * @end */

void destroy_object_and_free_heap_1051c1ba(uint16_t *param_1,uint param_2)

{
  if (param_1 != (uint16_t *)0x0) {
    release_object_and_members(**(uint32_t **)(param_1 + 2),3);
    release_object_and_members(*(uint32_t *)(*(int *)(param_1 + 2) + 4),3);
    release_object_and_members(*(uint32_t *)(*(int *)(param_1 + 2) + 8),3);
    release_object_and_members(*(uint32_t *)(*(int *)(param_1 + 2) + 0xc),3);
    heap_free_2((cls_105c0074 *)*(int *)(param_1 + 2));
    param_1[1] = 0;
    *param_1 = 0;
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d encode_two_byte_value @ 0x1051c21c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 275_settings_manager (unit names are model-proposed)
 * @end */

void encode_two_byte_value(uint16_t *param_1,uint param_2)

{
  short sVar1;
  ushort uVar2;
  
  *param_1 = (short)param_2;
  sVar1 = usb_buf_to_bcd8((int)param_2 >> 8 & 0xff);
  uVar2 = usb_buf_to_bcd8(param_2 & 0xff);
  param_1[1] = sVar1 << 8 | uVar2;
  return;
}

/* @k10d store_computed_value_in_array @ 0x1051c252
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a value from param_3 via two helper calls and stores it in an array at an
 *   offset.
 * summary:
 *   The function calls an unknown function at 0x104ac894 with param_3, then passes the
 *   result along with param_3 to allocate_and_init_buffer_struct_1051c0a8. It retrieves a
 *   base pointer from *(param_1 + 4) and writes the final result to the array element at
 *   index param_2. The specific subsystem is not determinable from the available
 *   information.
 * @end */

void store_computed_value_in_array(int param_1,int param_2,byte *param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = usb_strlen8(param_3);
  iVar2 = *(int *)(param_1 + 4);
  uVar1 = (uint32_t)allocate_and_init_buffer_struct_1051c0a8(0,param_3,(byte *)uVar1);
  *(uint32_t *)(iVar2 + param_2 * 4) = uVar1;
  return;
}

/* @k10d cls_105d6c2c_new @ 0x1051c27e
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105d6c2c; returns param_1)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6c2c (vtable 0x105d6c2c, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105d6c2c; returns param_1
 * @end */

int cls_105d6c2c_new(cls_105d6c2c *param_1)

{
  if ((param_1 != (cls_105d6c2c *)0x0) ||
     (param_1 = (cls_105d6c2c *)heap_alloc((void *)0x58), param_1 != (cls_105d6c2c *)0x0)) {
    exif_tag_filler_base_new((ExifTagFillerBase *)(uintptr_t)((cls_105b6320 *)param_1));
    param_1->field_0x4 = 0x105d6c2c/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x2c = 0;
    param_1->field_0x40 = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105d6c2c_delete @ 0x1051c2da
 * name: verified (structural evidence: stores vtable 0x105d6c2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6c2c (vtable 0x105d6c2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6c2c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6c2c_delete(cls_105d6c2c *param_1,uint param_2)

{
  if (param_1 != (cls_105d6c2c *)0x0) {
    param_1->field_0x4 = 0x105d6c2c/*ROM*/;
    exif_tag_filler_base_delete((ExifTagFillerBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d populate_ui_text_fields @ 0x1051c312
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies three variable-length strings into a UI object and formats a version number into
 *   the third field.
 * summary:
 *   The function initializes a local buffer (heap_alloc_one_byte_1045926e), then copies
 *   three variable-length strings from a source object (via return_pentax_corp_string_ptr,
 *   return_pentax_k10d_string_104592f4, and a virtual call at 0x10459346) into offsets
 *   0x18, 0x2c, and 0x40 of param_1, null-terminating each. It formats a numeric value from
 *   camera_model_info_get_fw_major() into a 'Ver . ' template and appends it to the third
 *   field. Finally, it calls heap_free_if_flagged to finalize the buffer and returns 1. The
 *   caller is a virtual method slot 2 of a UI class, suggesting this populates a status or
 *   info panel.
 * @end */

uint32_t populate_ui_text_fields(cls_105d6ce0 *param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  ushort uVar4;
  uint8_t *puVar5;
  /* stock frame offsets 0x16..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    char acStack_16[13];
    uint8_t uStack_9;
  } frame_;
  camera_model_info_new((int)&frame_.uStack_9);
  fill_byte_array(&param_1->field_0x18,0x20,0x14);
  iVar1 = (uintptr_t)(camera_model_info_get_maker_corp((uint32_t)(&frame_.uStack_9)));
  pcVar2 = (char *)camera_model_info_get_maker_corp((uint32_t)(&frame_.uStack_9));
  iVar3 = count_string_bytes(pcVar2);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    ((uint8_t *)&param_1->field_0x18)[iVar3] = *(uint8_t *)(iVar3 + iVar1);
  }
  param_1->field_0x2b = 0;
  fill_byte_array(&param_1->field_0x2c,0x20,0x14);
  iVar1 = (uintptr_t)(camera_model_info_get_model_name((uint32_t)(&frame_.uStack_9)));
  pcVar2 = (char *)camera_model_info_get_model_name((uint32_t)(&frame_.uStack_9));
  iVar3 = count_string_bytes(pcVar2);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    ((uint8_t *)&param_1->field_0x2c)[iVar3] = *(uint8_t *)(iVar3 + iVar1);
  }
  param_1->field_0x3f = 0;
  builtin_strncpy(frame_.acStack_16 + 1,"Ver  .  ",9);
  uVar4 = camera_model_info_get_fw_major();
  frame_.acStack_16[7] = (char)((uVar4 & 0xff) / 10);
  frame_.acStack_16[5] = (char)(uVar4 >> 8) + '0';
  frame_.acStack_16[8] = (char)uVar4 + frame_.acStack_16[7] * -10 + '0';
  frame_.acStack_16[7] = frame_.acStack_16[7] + '0';
  puVar5 = &param_1->field_0x40;
  fill_byte_array(puVar5,0x20,0x18);
  iVar1 = rom_info_get_model_name(&frame_.uStack_9);
  pcVar2 = (char *)rom_info_get_model_name(&frame_.uStack_9);
  iVar3 = count_string_bytes(pcVar2);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    puVar5[iVar3] = *(uint8_t *)(iVar3 + iVar1);
  }
  pcVar2 = (char *)rom_info_get_model_name(&frame_.uStack_9);
  iVar1 = count_string_bytes(pcVar2);
  iVar3 = count_string_bytes(frame_.acStack_16 + 1);
  while (iVar3 != 0) {
    puVar5[iVar3 + -1 + iVar1 + 1] = frame_.acStack_16[iVar3];
    iVar3 = iVar3 + -1;
  }
  param_1->field_0x57 = 0;
  camera_model_info_delete(&frame_.uStack_9,2);
  return 1;
}

/* @k10d empty_stub_1051c4d2 @ 0x1051c4d2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 275_settings_manager (address-natural: after populate_ui_text_fields 0x1051c312)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051c4d2(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_1051c4d4 @ 0x1051c4d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 275_settings_manager (address-natural: after populate_ui_text_fields 0x1051c312)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051c4d4(void)

{
  return 0;
}

/* @k10d call_helper_and_branch_on_result @ 0x1051c4d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an initialization helper, then invokes a second helper on the same argument only
 *   if a third helper returns non-zero.
 * summary:
 *   The function first calls clear_four_word_fields with no arguments. It then calls the
 *   function pointer at 0x104a29d0 with param_1 and checks the return value. If the result
 *   is zero, it returns zero; otherwise it calls initialize_buffer_offsets with param_1 and
 *   returns that result. The specific roles of the callees are unknown, so the behavior is
 *   described mechanically.
 * @end */

uint32_t call_helper_and_branch_on_result(cls_105d6c2c *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  clear_four_word_fields(param_1);
  iVar1 = exif_tag_filler_base_has_source((ExifTagFillerBase *)(uintptr_t)((int *)(param_1)));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = initialize_buffer_offsets(param_1);
  }
  return uVar2;
}

/* @k10d clear_four_word_fields @ 0x1051c4fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes four consecutive 32-bit fields at offsets 8, 12, 16, and 20 of a structure
 *   passed in param_1.
 * summary:
 *   The function writes zero to four 32-bit offsets (0x8, 0xc, 0x10, 0x14) within the
 *   memory block pointed to by param_1. It has no callees and performs no other operations.
 *   The specific role of the structure is not determinable from the pseudocode alone.
 * @end */

void clear_four_word_fields(cls_105d6c2c *param_1)

{
  param_1->field_0x8 = 0;
  param_1->field_0xc = 0;
  param_1->field_0x10 = 0;
  param_1->field_0x14 = 0;
  return;
}

/* @k10d initialize_buffer_offsets @ 0x1051c512
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets up a series of pointer offsets within a structure based on an initial value.
 * summary:
 *   The function reads an integer from the second field of the structure pointed to by
 *   param_1. It then populates fields 2 through 5 of the structure with this value and
 *   calculated offsets (0x4a8 and 0x164). It returns 1, likely indicating success. No
 *   callees are used.
 * @end */

uint32_t initialize_buffer_offsets(cls_105d6c2c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x0 + 4);
  param_1->field_0x8 = iVar1;
  param_1->field_0xc = iVar1 + 0x4a8;
  param_1->field_0x10 = param_1->field_0x8;
  param_1->field_0x14 = param_1->field_0x8 + 0x164;
  return 1;
}

/* @k10d dispatch_command_by_id_1051c540 @ 0x1051c540
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a command identified by a 16-bit ID in param_2 to one of ~25 handler
 *   functions.
 * summary:
 *   Reads the first ushort of param_2 and uses a nested if/else chain to match it against
 *   specific constant values (e.g., 0x11a, 0x10f, 0x101, 0xfe, 0x202, etc.). For each
 *   match, it calls a corresponding handler function (copy_struct_field_at_offset through
 *   dispatch_by_short_field), passing param_1, param_2, and optionally param_3 or param_4.
 *   Returns 1 if a handler was invoked, 0 otherwise. The callees are all unverified, so the
 *   specific subsystem (e.g., camera control, communication) is not determinable from the
 *   names alone, but the structure is a classic command dispatcher.
 * @end */

/* WARNING: Instruction at (ram,0x1051c55a) overlaps instruction at (ram,0x1051c558)
    */

uint32_t dispatch_command_by_id_1051c540(cls_105d6c2c *param_1,ushort *param_2,uint *param_3,int param_4)

{
  ushort uVar1;
  
  uVar1 = *param_2;
  if (uVar1 == 0x11a) {
    write_two_values_to_param2_1051c818((uint32_t)param_1, (uint32_t)param_2);
    return 1;
  }
  if (uVar1 < 0x11b) {
    if (uVar1 == 0x10f) {
      copy_struct_field_at_offset((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0x110) {
      if (uVar1 == 0x101) {
        dispatch_param_by_type_1051caaa((uint32_t)(param_1),(void *)(param_2),(int)param_3);
        return 1;
      }
      if (uVar1 < 0x102) {
        if (uVar1 == 0xfe) {
          forward_flag_to_helper((uint32_t)(param_1),(void *)(param_2),(int)(param_4));
          return 1;
        }
        if (uVar1 == 0x100) {
          dispatch_by_two_byte_field((uint32_t)(param_1),(void *)(param_2),(uint *)(param_3));
          return 1;
        }
      }
      else {
        if (uVar1 == 0x102) {
          loop_call_helper_with_index((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
        if (uVar1 == 0x106) {
          map_mode_value_to_command((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0x112) {
        query_and_map_state_code((int)param_1,param_2);
        return 1;
      }
      if (uVar1 < 0x113) {
        if (uVar1 == 0x110) {
          copy_struct_field_to_offset((int)param_1,param_2);
          return 1;
        }
        if (uVar1 == 0x111) {
          dispatch_param_by_type_1051cc5c((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x115) {
          map_mode_value_to_state((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
        if (uVar1 == 0x116) {
          dispatch_param_by_type_1051cc98((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
        if (uVar1 == 0x117) {
          dispatch_by_short_field((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
      }
    }
  }
  else {
    if (uVar1 == 0x13e) {
      write_parameter_array_to_device((int)param_1,param_2);
      return 1;
    }
    if (uVar1 < 0x13f) {
      if (uVar1 == 0x128) {
        call_helper_with_zero_and_two_1051c868((uint32_t)(param_1),(void *)(param_2));
        return 1;
      }
      if (uVar1 < 0x129) {
        if (uVar1 == 0x11b) {
          init_two_field_struct((uint32_t)(param_1),(void *)(param_2));
          return 1;
        }
        if (uVar1 == 0x11c) {
          map_state_to_three_way_flag((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x131) {
          copy_block_at_offset_0x40((int)param_1,param_2);
          return 1;
        }
        if (uVar1 == 0x132) {
          format_and_send_message_1051c894((int)param_1,(int)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0x202) {
        forward_param_to_helper_1051cc46((uint32_t)(param_1),(void *)(param_2),(int)param_3);
        return 1;
      }
      if (uVar1 < 0x203) {
        if (uVar1 == 0x13f) {
          write_array_from_table((int)param_1,param_2);
          return 1;
        }
        if (uVar1 == 0x201) {
          forward_param_to_helper_1051cc30((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x211) {
          write_parameter_array_to_object((int)param_1,(int)param_2);
          return 1;
        }
        if (uVar1 == 0x212) {
          set_two_values_from_mode_table((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
        if (uVar1 == 0x213) {
          map_mode_value_to_index((uint32_t)(param_1),(void *)(param_2),(int)param_3);
          return 1;
        }
      }
    }
  }
  return 0;
}
