/*
 * #215 SensorPipeCmdOps (38 AE/sensor pipeline command helpers from 230_/231_): clean Phase-A consolidation
 * Consolidated from 230_menu_init_signal, 231_menu_state_manager (38 functions).
 * VA range: 0x104c2bda..0x104c406c.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_cmd_ops.h"
#include "rtos_event_flag.h"
#include "gui_size.h"
#include "mode_state_ctrl_107.h"
#include "rtos_msg_task.h"
#include "object_base.h"
#include "img_proc_subsys_mgr.h"
#include "playback_viewport.h"
#include "sensor_config_mgr.h"
#include "aligned_pool_buf.h"
#include "rtos_task.h"
#include "playback_image_catalog.h"
#include "async_listener_slot.h"

/* @k10d compute_byte_mask_from_bit_count @ 0x104c2bda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit mask with the lowest N bytes set to 0x80 based on an input count.
 * summary:
 *   The function takes a single integer parameter and returns a specific 32-bit constant
 *   based on its value. It acts as a lookup table for masks where the most significant bit
 *   of the lowest N bytes is set (e.g., 0x80808080 for 4 bytes, 0x80008000 for 2 bytes). It
 *   returns 0xffffffff for 0, 0xaaaaaaaa for 1, 0x88888888 for 2, 0x80808080 for 3,
 *   0x80008000 for 4, and 0x80000000 for values >= 5. No memory writes or external calls
 *   are made.
 * @end */

__attribute__((noinline, noipa)) uint32_t compute_byte_mask_from_bit_count(uint param_1)

{
  uint32_t uVar1;
  
  if (param_1 < 0x11) {
    if (param_1 < 9) {
      if (param_1 < 5) {
        if (param_1 < 3) {
          if (param_1 < 2) {
            uVar1 = 0xffffffff;
          }
          else {
            uVar1 = 0xaaaaaaaa;
          }
        }
        else {
          uVar1 = 0x88888888/*SDRAM*/;
        }
      }
      else {
        uVar1 = 0x80808080/*SDRAM*/;
      }
    }
    else {
      uVar1 = 0x80008000/*SDRAM*/;
    }
  }
  else {
    uVar1 = 0x80000000/*SDRAM*/;
  }
  return uVar1;
}

/* @k10d get_or_init_singleton_object_104c2c1e @ 0x104c2c1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_or_init_singleton_object_104c2c1e(void)

{
  if (iRam80059c88 == 0) {
    iRam80059c88 = 1;
    cls_105b9410_new((void *)0x80059be8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800107b4/*SDRAM*/);
  }
  return 0x80059be8/*SDRAM*/;
}

/* @k10d validate_id_and_set_flag_104c2c56 @ 0x104c2c56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * @end */

uint32_t validate_id_and_set_flag_104c2c56(int param_1,int param_2)

{
  /* B-15 merged-case fix (d328): the decompiler folded all twelve event codes into one
   * set_flg_obj(...,0x8000). Each raises a DIFFERENT bit of the flag word at param_1+0x78;
   * recovered per-code from the original disasm (0x104c2c56, each leaf's ldi #k,r5 verified). */
  uint32_t pat;
  if      (param_2 == 0x900001)  pat = 0x4;
  else if (param_2 == 0xa00001)  pat = 0x10;
  else if (param_2 == 0xa00002)  pat = 0x20;
  else if (param_2 == 0xa00004)  pat = 0x800;
  else if (param_2 == 0xa00006)  pat = 0x400;
  else if (param_2 == 0xa00007)  pat = 0x4000;
  else if (param_2 == 0xb00001)  pat = 0x8;
  else if (param_2 == 0xc00001)  pat = 0x1;
  else if (param_2 == 0xc00002)  pat = 0x2;
  else if (param_2 == 0xc00006)  pat = 0x1000;
  else if (param_2 == 0x1100001) pat = 0x2000;
  else if (param_2 == 0x1130001) pat = 0x8000;
  else return 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x78)), pat);
  return 0;
}

/* @k10d build_and_send_event_packet_104c2d7c @ 0x104c2d7c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructs a 32-byte event structure from parameters and two helper calls, then passes
 *   it to a dispatch function.
 * summary:
 *   The function initializes a local stack buffer with zeros and specific constants (1, 2).
 *   It calls return_first_word_1045c514 and read_struct_field_at_offset_4 with param_5,
 *   storing the lower 16 bits of their return values into the structure. It copies params
 *   2-4, 6-10 into the structure and finally calls initialize_event_queue_entry_104c35c4
 *   with param_1 and the structure pointer. It writes the last 4 bytes of the structure to
 *   param_11 and returns 1.
 * @end */

uint32_t
build_and_send_event_packet_104c2d7c(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
            uint32_t *param_5,uint32_t param_6,uint32_t param_7,uint16_t param_8,
            uint32_t param_9,uint32_t param_10,uint32_t *param_11)

{
  struct {
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint32_t uStack_20;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint16_t uStack_1a;
    uint8_t uStack_18;
    uint8_t uStack_17;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_38;
  uint32_t uVar1;
  _cfg_38.uStack_28 = 0;
  _cfg_38.uStack_26 = 0;
  _cfg_38.uStack_24 = 0;
  _cfg_38.uStack_2c = 0;
  _cfg_38.uStack_20 = 0;
  _cfg_38.uStack_1c = 0;
  _cfg_38.uStack_1b = 0;
  _cfg_38.uStack_18 = 0;
  _cfg_38.uStack_17 = 0;
  _cfg_38.uStack_1a = 1;
  _cfg_38.uStack_14 = 2;
  _cfg_38.uStack_10 = 0;
  _cfg_38.uStack_c = 0;
  _cfg_38.uStack_38 = param_2;
  _cfg_38.uStack_34 = param_3;
  _cfg_38.uStack_30 = param_4;
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_5);
  _cfg_38.uStack_28 = (short)uVar1;
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)param_5);
  _cfg_38.uStack_14 = param_6;
  _cfg_38.uStack_2c = param_7;
  _cfg_38.uStack_24 = param_8;
  _cfg_38.uStack_10 = param_9;
  _cfg_38.uStack_20 = param_10;
  _cfg_38.uStack_26 = (short)uVar1;
  initialize_event_queue_entry_104c35c4(param_1,&_cfg_38.uStack_38,1);
  *param_11 = _cfg_38.uStack_c;
  return 1;
}

/* @k10d build_and_send_command_packet_104c2df6 @ 0x104c2df6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * @end */

bool build_and_send_command_packet_104c2df6(int param_1,uint32_t param_2,uint32_t param_3,uint32_t *param_4,
                 uint32_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,
                 uint32_t param_9)

{
  struct {
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint32_t uStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_2c;
  uint32_t uVar1;
  _cfg_2c.uStack_28 = 0;
  _cfg_2c.uStack_24 = 0;
  _cfg_2c.uStack_20 = 0;
  _cfg_2c.uStack_18 = 0;
  _cfg_2c.uStack_16 = 0;
  _cfg_2c.uStack_14 = 1;
  _cfg_2c.iStack_10 = 0;
  _cfg_2c.uStack_c = 1;
  _cfg_2c.uStack_2c = param_2;
  _cfg_2c.uStack_1c = param_3;
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_4);
  _cfg_2c.uStack_18 = (short)uVar1;
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)param_4);
  _cfg_2c.uStack_28 = param_5;
  _cfg_2c.uStack_24 = param_6;
  _cfg_2c.uStack_20 = param_7;
  _cfg_2c.uStack_c = param_8;
  _cfg_2c.uStack_14 = param_9;
  _cfg_2c.uStack_16 = (short)uVar1;
  send_two_word_message(param_1,&_cfg_2c.uStack_2c,1);
  return _cfg_2c.iStack_10 == 0;
}

/* @k10d register_two_pointers_with_flags @ 0x104c2e66
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Builds a small stack struct with two pointers and two 0x80 flags, then passes it to a
 *   helper.
 * summary:
 *   The function initializes a local structure on the stack: two zero words, two 0x80
 *   words, and copies param_2 and param_3 into the structure. It then calls
 *   initialize_event_queue_entry_104c36c4 with param_1, a pointer to this stack structure,
 *   and the constant 1. Finally, it returns 1. The role of
 *   initialize_event_queue_entry_104c36c4 is unknown, so the higher-level purpose is not
 *   determinable.
 * @end */

uint32_t register_two_pointers_with_flags(int param_1,void *param_2,void *param_3)

{
  struct {
    void * pvStack_18;
    void * pvStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_18;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0x80;
  _cfg_18.uStack_c = 0x80;
  _cfg_18.pvStack_18 = param_2;
  _cfg_18.pvStack_14 = param_3;
  initialize_event_queue_entry_104c36c4(param_1,&_cfg_18.pvStack_18,1);
  return 1;
}

/* @k10d set_mode_flag_and_notify @ 0x104c2e90
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Normalizes a mode parameter to 0, 1, or 2 and passes it to a callee with a count of 1.
 * summary:
 *   The function takes four parameters, normalizes param_4 into a local variable _cfg_14.uStack_14
 *   (mapping 0->0, 1->1, 2->2, and any other value to 1), and stores param_2 and param_3 on
 *   the stack. It then calls initialize_event_queue_entry_104c3744 with param_1, a pointer
 *   to the normalized value, and the integer 1. The function always returns 1. The specific
 *   role of initialize_event_queue_entry_104c3744 is unknown, so the broader subsystem
 *   context is not determinable.
 * @end */

uint32_t set_mode_flag_and_notify(int param_1,void *param_2,void *param_3,int param_4)

{
  struct {
    uint32_t uStack_14;
    void * pvStack_10;
    void * pvStack_c;
  } _cfg_14;
  if (param_4 == 0) {
    _cfg_14.uStack_14 = 0;
  }
  else if (param_4 == 2) {
    _cfg_14.uStack_14 = 2;
  }
  else {
    _cfg_14.uStack_14 = 1;
  }
  _cfg_14.pvStack_10 = param_2;
  _cfg_14.pvStack_c = param_3;
  initialize_event_queue_entry_104c3744(param_1,&_cfg_14.uStack_14,1);
  return 1;
}

/* @k10d forward_event_with_payload @ 0x104c2ed2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Forwards a 4-byte payload to a handler via initialize_object_subsystem_104c37c4 and
 *   returns 1.
 * summary:
 *   The function packs param_2 through param_5 into a local stack array and passes a
 *   pointer to it as the second argument to initialize_object_subsystem_104c37c4, along
 *   with param_1 and a constant 1. It unconditionally returns 1. The specific role of
 *   initialize_object_subsystem_104c37c4 is unknown, so the broader subsystem context
 *   cannot be determined.
 * @end */

uint32_t
forward_event_with_payload(int param_1,void *param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5)

{
  struct {
    void * pvStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_14;
  _cfg_14.uStack_c = param_5;
  _cfg_14.pvStack_14 = param_2;
  _cfg_14.uStack_10 = param_3;
  _cfg_14.uStack_e = param_4;
  initialize_object_subsystem_104c37c4(param_1,&_cfg_14.pvStack_14,1);
  return 1;
}

/* @k10d init_struct_and_call_two_helpers @ 0x104c2efe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes a local struct with default values, passes it to a helper, and calls a
 *   second helper with a pointer.
 * summary:
 *   The function sets up a local structure on the stack, initializing several fields to
 *   zero and others to one. It stores param_2 and param_3 into the struct, then calls
 *   initialize_object_with_size_0x1000 with param_1 and the struct. It writes the value 1
 *   to *param_5 and calls write_two_words_to_memory with param_4 and two zero values. It
 *   returns true if a local variable _cfg_2c.iStack_10 is zero.
 * @end */

bool init_struct_and_call_two_helpers(int param_1,uint32_t param_2,uint32_t param_3,void *param_4,
                 uint32_t *param_5)

{
  struct {
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint32_t uStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_2c;
  _cfg_2c.uStack_28 = 0;
  _cfg_2c.uStack_24 = 0;
  _cfg_2c.uStack_20 = 0;
  _cfg_2c.uStack_18 = 0;
  _cfg_2c.uStack_16 = 0;
  _cfg_2c.uStack_14 = 1;
  _cfg_2c.iStack_10 = 0;
  _cfg_2c.uStack_c = 1;
  _cfg_2c.uStack_2c = param_2;
  _cfg_2c.uStack_1c = param_3;
  initialize_object_with_size_0x1000(param_1,&_cfg_2c.uStack_2c,1);
  *param_5 = _cfg_2c.uStack_14;
  gui_size_set((GuiSize *)(void *)param_4, _cfg_2c.uStack_18, _cfg_2c.uStack_16);
  return _cfg_2c.iStack_10 == 0;
}

/* @k10d encode_mode_parameter_and_send @ 0x104c2f58
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Encodes a mode selector and value into a 2-byte structure and passes it to a lower-
 *   level send function.
 * summary:
 *   The function takes a mode selector (param_3) and a value (param_4), mapping the
 *   selector to a specific code (0, 1, 2, 4, or 3) and potentially transforming the value
 *   (e.g., param_4 * 3 + param_5 for mode 2). It constructs a local structure containing
 *   this encoded data and calls configure_buffer_and_dispatch_event with the original first
 *   argument, a pointer to the structure, and a length of 1. The specific camera subsystem
 *   is not identifiable from the pseudocode alone.
 * @end */

uint32_t encode_mode_parameter_and_send(int param_1,void *param_2,int param_3,int param_4,int param_5)

{
  struct {
    uint32_t uStack_14;
    int iStack_10;
    void * pvStack_c;
  } _cfg_14;
  _cfg_14.uStack_14 = 0;
  if (param_3 == 0) {
    _cfg_14.uStack_14 = 0;
  }
  else if (param_3 == 1) {
    _cfg_14.uStack_14 = 1;
  }
  else if (param_3 == 2) {
    param_4 = param_4 * 3 + param_5;
    _cfg_14.uStack_14 = 2;
  }
  else if (param_3 == 3) {
    _cfg_14.uStack_14 = 4;
  }
  else if (param_3 == 4) {
    _cfg_14.uStack_14 = 3;
  }
  _cfg_14.iStack_10 = param_4;
  _cfg_14.pvStack_c = param_2;
  configure_buffer_and_dispatch_event(param_1,&_cfg_14.uStack_14,1);
  return 1;
}

/* @k10d send_three_config_words @ 0x104c2fb8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Builds a local parameter block and sends three 32-bit configuration words to a device
 *   via a helper.
 * summary:
 *   The function initializes a stack-allocated structure with fields derived from param_6
 *   and param_7, then calls dispatch_event_via_virtual_slot_104c39dc three times. Each call
 *   passes the same structure pointer and a count of 1, but updates the field at offset
 *   0x18 (_cfg_3c.uStack_18) to 0x90000000, 0x48000000, and 0x24000000 respectively, while also
 *   updating the field at offset 0x34 (_cfg_3c.uStack_34) with param_4 and param_5. The function
 *   always returns 1. The specific role of the configuration words and the target device is
 *   not determinable from the provided pseudocode and callees.
 * @end */

uint32_t
send_three_config_words(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,short param_6,uint16_t param_7)

{
  struct {
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    short sStack_30;
    uint16_t uStack_2e;
    short sStack_2c;
    short sStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_3c;
  _cfg_3c.uStack_10 = 0;
  _cfg_3c.uStack_3c = 1;
  _cfg_3c.sStack_2c = param_6 * 3;
  _cfg_3c.uStack_14 = 0xffffffff;
  _cfg_3c.uStack_28 = 0;
  _cfg_3c.uStack_26 = 0;
  _cfg_3c.uStack_24 = 0;
  _cfg_3c.uStack_22 = 0;
  _cfg_3c.uStack_20 = 0;
  _cfg_3c.uStack_c = 0;
  _cfg_3c.uStack_1c = 0x20;
  _cfg_3c.sStack_30 = param_6;
  _cfg_3c.uStack_2e = param_7;
  _cfg_3c.sStack_2a = param_6;
  _cfg_3c.uStack_1e = 6;
  _cfg_3c.uStack_18 = 0x90000000;
  _cfg_3c.uStack_38 = param_2;
  _cfg_3c.uStack_34 = param_3;
  dispatch_event_via_virtual_slot_104c39dc(param_1,&_cfg_3c.uStack_3c,1);
  _cfg_3c.uStack_18 = 0x48000000;
  _cfg_3c.uStack_34 = param_4;
  dispatch_event_via_virtual_slot_104c39dc(param_1,&_cfg_3c.uStack_3c,1);
  _cfg_3c.uStack_18 = 0x24000000;
  _cfg_3c.uStack_34 = param_5;
  dispatch_event_via_virtual_slot_104c39dc(param_1,&_cfg_3c.uStack_3c,1);
  return 1;
}

/* @k10d build_and_send_config_packet @ 0x104c3060
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructs a 0x50-byte configuration structure on the stack and passes it to a
 *   transmission routine.
 * summary:
 *   The function initializes a large stack buffer with specific constants (0x4d, 0x96,
 *   0x1d, 0xffd5, etc.) and copies several input parameters (param_2 through param_12) into
 *   designated fields. It then calls initialize_event_queue_entry_104c3956 with the first
 *   argument (likely a device handle or context) and a pointer to the constructed buffer.
 *   The function always returns 1, indicating success or a fixed status code. The specific
 *   meaning of the constants and the target of the transmission is not determinable from
 *   the provided context.
 * @end */

uint32_t
build_and_send_config_packet(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9,int param_10,
            int param_11,int param_12)

{
  struct {
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    ushort uStack_4c;
    ushort uStack_4a;
    ushort uStack_48;
    uint16_t uStack_46;
    ushort uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t * puStack_28;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint8_t uStack_22;
    uint8_t uStack_21;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    int iStack_18;
    int iStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_70;
  uint16_t auStack_88[12];
  _cfg_70.uStack_50 = 0;
  _cfg_70.uStack_1a = 0;
  _cfg_70.uStack_21 = 0;
  _cfg_70.uStack_c = 0;
  _cfg_70.uStack_70 = 6;
  _cfg_70.uStack_60 = 0;
  _cfg_70.uStack_5c = param_5;
  _cfg_70.uStack_58 = param_6;
  _cfg_70.uStack_54 = param_7;
  _cfg_70.uStack_4c = param_8;
  _cfg_70.uStack_40 = 0;
  _cfg_70.uStack_3e = 0;
  _cfg_70.uStack_3c = 0;
  _cfg_70.uStack_46 = (uint16_t)((int)(uint)param_8 >> 1);
  _cfg_70.uStack_3a = 0;
  _cfg_70.uStack_4a = param_8;
  _cfg_70.uStack_48 = param_8;
  _cfg_70.uStack_44 = param_8;
  _cfg_70.uStack_30 = 0;
  _cfg_70.uStack_2e = 0;
  _cfg_70.uStack_2c = 0;
  _cfg_70.uStack_42 = param_9;
  _cfg_70.uStack_24 = param_10 != 0;
  _cfg_70.uStack_2a = 0;
  _cfg_70.uStack_23 = param_11 != 0;
  _cfg_70.uStack_22 = param_12 != 0;
  _cfg_70.uStack_1c = 2;
  _cfg_70.uStack_1e = 1;
  _cfg_70.uStack_20 = 0;
  _cfg_70.iStack_18 = param_10;
  _cfg_70.iStack_14 = param_11;
  _cfg_70.iStack_10 = param_12;
  auStack_88[0] = 0x4d;
  auStack_88[1] = 0x96;
  auStack_88[2] = 0x1d;
  auStack_88[3] = 0;
  auStack_88[4] = 0xffd5;
  auStack_88[5] = 0xffab;
  auStack_88[6] = 0x80;
  auStack_88[7] = 0x100;
  auStack_88[8] = 0x80;
  auStack_88[9] = 0xff95;
  auStack_88[10] = 0xffeb;
  auStack_88[11] = 0x100;
  _cfg_70.puStack_28 = &auStack_88[0];
  _cfg_70.uStack_38 = 0;
  _cfg_70.uStack_36 = 0;
  _cfg_70.uStack_34 = 0;
  _cfg_70.uStack_32 = 0;
  _cfg_70.uStack_6c = param_2;
  _cfg_70.uStack_68 = param_3;
  _cfg_70.uStack_64 = param_4;
  initialize_event_queue_entry_104c3956(param_1,&_cfg_70.uStack_70,1);
  return 1;
}

/* @k10d build_and_send_two_param_blocks_104c319c @ 0x104c319c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructs two parameter blocks from two input structs and sends them to a callee.
 * summary:
 *   The function reads fields from param_2 and param_3, zero-initializes a local buffer,
 *   and populates it with values derived from the inputs (including right-shifted 16-bit
 *   fields and pointer values). It calls initialize_event_queue_entry_104c3a5c once with
 *   the first block, then reuses the buffer to call
 *   dispatch_event_via_virtual_slot_104c39dc twice with updated pointer fields from the
 *   inputs. Returns 1 unconditionally.
 * @end */

uint32_t build_and_send_two_param_blocks_104c319c(int param_1,void *param_2,void *param_3)

{
  struct {
    uint32_t uStack_54;
    uint32_t uStack_50;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_54;
  _cfg_54.uStack_44 = 0;
  _cfg_54.uStack_42 = 0;
  _cfg_54.uStack_40 = 0;
  _cfg_54.uStack_3e = 0;
  _cfg_54.uStack_54 = *(uint32_t *)((int)param_2 + 4);
  _cfg_54.uStack_50 = *(uint32_t *)((int)param_3 + 4);
  _cfg_54.uStack_4c = *(uint16_t *)((int)param_3 + 0x10);
  _cfg_54.uStack_4a = *(uint16_t *)((int)param_3 + 0x12);
  _cfg_54.uStack_48 = *(uint16_t *)((int)param_2 + 0x14);
  _cfg_54.uStack_46 = *(uint16_t *)((int)param_3 + 0x14);
  initialize_event_queue_entry_104c3a5c(param_1,&_cfg_54.uStack_54,1);
  _cfg_54.uStack_28 = 0;
  _cfg_54.uStack_26 = 0;
  _cfg_54.uStack_24 = 0;
  _cfg_54.uStack_22 = 0;
  _cfg_54.uStack_20 = 0;
  _cfg_54.uStack_10 = 0;
  _cfg_54.uStack_c = 0;
  _cfg_54.uStack_3c = 1;
  _cfg_54.uStack_30 = (uint16_t)((int)(uint)*(ushort *)((int)param_3 + 0x10) >> 1);
  _cfg_54.uStack_2e = (uint16_t)((int)(uint)*(ushort *)((int)param_3 + 0x12) >> 1);
  _cfg_54.uStack_2c = (uint16_t)((int)(uint)*(ushort *)((int)param_2 + 0x14) >> 1);
  _cfg_54.uStack_2a = (uint16_t)((int)(uint)*(ushort *)((int)param_3 + 0x14) >> 1);
  _cfg_54.uStack_18 = 0xffffffff;
  _cfg_54.uStack_1e = 0x20;
  _cfg_54.uStack_1c = 0x20;
  _cfg_54.uStack_14 = 0xaaaaaaaa;
  _cfg_54.uStack_38 = *(uint32_t *)((int)param_2 + 8);
  _cfg_54.uStack_34 = *(uint32_t *)((int)param_3 + 8);
  dispatch_event_via_virtual_slot_104c39dc(param_1,&_cfg_54.uStack_3c,1);
  _cfg_54.uStack_38 = *(uint32_t *)((int)param_2 + 0xc);
  _cfg_54.uStack_34 = *(uint32_t *)((int)param_3 + 0xc);
  dispatch_event_via_virtual_slot_104c39dc(param_1,&_cfg_54.uStack_3c,1);
  return 1;
}

/* @k10d build_exposure_param_block @ 0x104c3296
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructs a 32-byte parameter structure from values in param_3 and passes it to a
 *   handler.
 * summary:
 *   The function reads multiple values from param_3 using return_first_word_1045c514 and
 *   read_struct_field_at_offset_4. It initializes a local stack structure with fixed values
 *   (0x20, 0xffffffff) and computed values derived from dividing the read values by 4000
 *   via compute_byte_mask_from_bit_count. It then calls initialize_event_queue with param_1
 *   and the address of this structure, and writes a zero value to param_5.
 * @end */

uint32_t
build_exposure_param_block(int param_1,uint32_t param_2,uint32_t *param_3,void *param_4,uint16_t *param_5)

{
  struct {
    uint32_t uStack_28;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    void * pvStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_28;
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)param_3);
  _cfg_28.pvStack_1c = (void *)0x0;
  _cfg_28.uStack_24 = 0;
  _cfg_28.uStack_22 = 0;
  _cfg_28.uStack_20 = 0;
  _cfg_28.uStack_18 = 0;
  _cfg_28.uStack_16 = 0x20;
  _cfg_28.uStack_14 = 0x20;
  _cfg_28.uStack_10 = 0xffffffff;
  _cfg_28.uStack_c = 0xffffffff;
  _cfg_28.uStack_28 = param_2;
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  _cfg_28.uStack_24 = (short)uVar3;
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  _cfg_28.uStack_22 = (short)uVar3;
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)param_3);
  _cfg_28.uStack_16 = 0x20;
  _cfg_28.uStack_14 = 0x20;
  _cfg_28.uStack_20 = (short)uVar3;
  _cfg_28.pvStack_1c = param_4;
  _cfg_28.uStack_10 = compute_byte_mask_from_bit_count(uVar1 / 4000);
  _cfg_28.uStack_c = compute_byte_mask_from_bit_count(uVar2 / 4000);
  initialize_event_queue(param_1,&_cfg_28.uStack_28,1);
  *param_5 = _cfg_28.uStack_18;
  return 1;
}

/* @k10d build_and_send_command_packet_104c33c2 @ 0x104c33c2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructs a 128-byte command structure on the stack and passes it to a transmission
 *   routine.
 * summary:
 *   The function initializes a large local buffer with specific constants (0x100, 0x167,
 *   0xfe99, etc.) and copies several input parameters into designated fields. It sets a
 *   pointer to the buffer and calls initialize_event_queue_entry_104c3956 with the first
 *   argument, the buffer address, and a length/flag of 1. The specific meaning of the
 *   constants and the target of the transmission are not clear from the pseudocode alone.
 * @end */

uint32_t
build_and_send_command_packet_104c33c2(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9,int param_10,
            int param_11,int param_12)

{
  struct {
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    ushort uStack_4c;
    uint16_t uStack_4a;
    ushort uStack_48;
    ushort uStack_46;
    ushort uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t * puStack_28;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint8_t uStack_22;
    uint8_t uStack_21;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    int iStack_18;
    int iStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_70;
  uint16_t auStack_88[12];
  _cfg_70.uStack_50 = 0;
  _cfg_70.uStack_1a = 0;
  _cfg_70.uStack_21 = 0;
  _cfg_70.uStack_c = 0;
  _cfg_70.uStack_70 = 1;
  _cfg_70.uStack_60 = 0;
  _cfg_70.uStack_5c = param_5;
  _cfg_70.uStack_58 = param_6;
  _cfg_70.uStack_54 = param_7;
  _cfg_70.uStack_4c = param_8;
  _cfg_70.uStack_40 = 0;
  _cfg_70.uStack_3e = 0;
  _cfg_70.uStack_3c = 0;
  _cfg_70.uStack_4a = (uint16_t)((int)(uint)param_8 >> 1);
  _cfg_70.uStack_3a = 0;
  _cfg_70.uStack_48 = param_8;
  _cfg_70.uStack_46 = param_8;
  _cfg_70.uStack_44 = param_8;
  _cfg_70.uStack_30 = 0;
  _cfg_70.uStack_2e = 0;
  _cfg_70.uStack_2c = 0;
  _cfg_70.uStack_42 = param_9;
  _cfg_70.uStack_24 = param_10 != 0;
  _cfg_70.uStack_2a = 0;
  _cfg_70.uStack_23 = param_11 != 0;
  _cfg_70.uStack_22 = param_12 != 0;
  _cfg_70.uStack_1e = 1;
  _cfg_70.uStack_1c = 2;
  _cfg_70.uStack_20 = 0;
  _cfg_70.iStack_18 = param_10;
  _cfg_70.iStack_14 = param_11;
  _cfg_70.iStack_10 = param_12;
  auStack_88[0] = 0x100;
  auStack_88[1] = 0;
  auStack_88[2] = 0x167;
  auStack_88[3] = 0xfe99;
  auStack_88[4] = 0x100;
  auStack_88[5] = 0xffa8;
  auStack_88[6] = 0xff49;
  auStack_88[7] = 0x10f;
  auStack_88[8] = 0x100;
  auStack_88[9] = 0x1c6;
  auStack_88[10] = 0;
  auStack_88[11] = 0xfe3a;
  _cfg_70.puStack_28 = &auStack_88[0];
  _cfg_70.uStack_38 = 0;
  _cfg_70.uStack_36 = 0;
  _cfg_70.uStack_34 = 0;
  _cfg_70.uStack_32 = 0;
  _cfg_70.uStack_6c = param_2;
  _cfg_70.uStack_68 = param_3;
  _cfg_70.uStack_64 = param_4;
  initialize_event_queue_entry_104c3956(param_1,&_cfg_70.uStack_70,1);
  return 1;
}

/* @k10d compute_six_fixed_point_values @ 0x104c3502
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * @end */

uint32_t
compute_six_fixed_point_values(int param_1,void *param_2,void *param_3,uint16_t param_4,uint16_t param_5,
            int *param_6,int *param_7,int *param_8,int *param_9,int *param_10,int *param_11,
            uint16_t param_12,uint16_t param_13,uint16_t param_14)

{
  struct {
    void * pvStack_3c;
    void * pvStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint8_t uStack_2c;
    uint8_t uStack_2b;
    int iStack_28;
    int iStack_24;
    int iStack_20;
    int iStack_1c;
    int iStack_18;
    int iStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_3c;
  _cfg_3c.uStack_2c = 1;
  _cfg_3c.uStack_2b = 0;
  _cfg_3c.iStack_28 = 0;
  _cfg_3c.iStack_24 = 0;
  _cfg_3c.iStack_20 = 0;
  _cfg_3c.iStack_1c = 0;
  _cfg_3c.iStack_18 = 0;
  _cfg_3c.iStack_14 = 0;
  _cfg_3c.uStack_32 = param_5;
  _cfg_3c.uStack_30 = (uint16_t)*param_6;
  _cfg_3c.uStack_2e = (uint16_t)*param_7;
  _cfg_3c.uStack_10 = param_12;
  _cfg_3c.uStack_e = param_13;
  _cfg_3c.uStack_c = param_14;
  _cfg_3c.pvStack_3c = param_2;
  _cfg_3c.pvStack_38 = param_3;
  _cfg_3c.uStack_34 = param_4;
  init_object_with_two_ids_104c3b62(param_1,&_cfg_3c.pvStack_3c,1);
  *param_6 = (int)(((uint)(_cfg_3c.iStack_28 >> 7) >> 0x18) + _cfg_3c.iStack_28) >> 8;
  *param_7 = (int)(((uint)(_cfg_3c.iStack_24 >> 7) >> 0x18) + _cfg_3c.iStack_24) >> 8;
  *param_8 = (int)(((uint)(_cfg_3c.iStack_20 >> 7) >> 0x18) + _cfg_3c.iStack_20) >> 8;
  *param_9 = (int)(((uint)(_cfg_3c.iStack_1c >> 7) >> 0x18) + _cfg_3c.iStack_1c) >> 8;
  *param_10 = (int)(((uint)(_cfg_3c.iStack_18 >> 7) >> 0x18) + _cfg_3c.iStack_18) >> 8;
  *param_11 = (int)(((uint)(_cfg_3c.iStack_14 >> 7) >> 0x18) + _cfg_3c.iStack_14) >> 8;
  return 1;
}

/* @k10d initialize_event_queue_entry_104c35c4 @ 0x104c35c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes an event queue entry structure and dispatches it via a virtual method.
 * summary:
 *   The function sets up a local structure on the stack containing the input parameters and
 *   a constant value 0xc00001. It calls several initialization routines (eventflag_clr_flg,
 *   rtos_msg_task_send, eventflag_wai_flg) on fields of the object pointed to by param_1.
 *   Finally, it invokes virtual method slot 1 of the class associated with DAT_1059e4d0,
 *   passing the initialized structure, likely to enqueue or process the event.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_event_queue_entry_104c35c4(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xc00001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 4) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d send_two_word_message @ 0x104c3644
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Builds a 2-word message on the stack and dispatches it via a virtual method.
 * summary:
 *   The function constructs a small message structure on the stack containing the arguments
 *   and a constant 0xc00002. It calls several helper functions (eventflag_clr_flg,
 *   rtos_msg_task_send, eventflag_wai_flg) which likely perform synchronization or state
 *   updates on the object at param_1. Finally, it invokes virtual method slot 1 of the
 *   class at 0x1059e4d0 (virtual_destructor_free_10428222) with the stack-allocated
 *   message, suggesting an inter-task or inter-module communication pattern typical of
 *   ÂµITRON/REALOS message passing.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t send_two_word_message(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xc00002;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 2);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 4) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 2, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 2);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_event_queue_entry_104c36c4 @ 0x104c36c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes a queue entry structure at offset 0x78 and dispatches a virtual method with
 *   a constructed parameter block.
 * summary:
 *   The function sets up a local parameter block containing the object pointer, a second
 *   pointer, a third value, and the constant 0x900001. It calls eventflag_clr_flg and
 *   eventflag_wai_flg on the sub-structure at param_1 + 0x78, likely initializing or
 *   resetting a queue or buffer state. Finally, it invokes virtual method slot 1 of the
 *   class defined at 0x1059e4d0 via virtual_destructor_free_10428222, passing the
 *   constructed parameter block. The specific camera subsystem role is not determinable
 *   from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_event_queue_entry_104c36c4(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0x900001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 4);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 8) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 4, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 4);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_event_queue_entry_104c3744 @ 0x104c3744
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes a queue entry structure at offset 0x78 and dispatches a virtual method with
 *   a constructed parameter block.
 * summary:
 *   The function sets up a local parameter block on the stack containing the object
 *   pointer, a second pointer, a third value, and a constant 0xb00001. It calls
 *   eventflag_clr_flg and eventflag_wai_flg on the sub-structure at offset 0x78, likely
 *   initializing or resetting its state. Finally, it invokes virtual method slot 1
 *   (virtual_destructor_free_10428222) of the class defined at 0x1059e4d0, passing the
 *   stack-constructed block as an argument. The specific camera subsystem role is not
 *   determinable from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_event_queue_entry_104c3744(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xb00001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 8, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_object_subsystem_104c37c4 @ 0x104c37c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes an object at param_1 by setting up a sub-structure at offset 0x78 and
 *   invoking a virtual method.
 * summary:
 *   The function prepares a stack structure with param_1, param_2, and param_3, then calls
 *   eventflag_clr_flg and eventflag_wai_flg on the pointer at param_1 + 0x78 with size
 *   0x800. It also calls rtos_msg_task_send on a value derived from param_1 + 0x10.
 *   Finally, it invokes virtual method slot 1 of the class at DAT_1059e4d0 via
 *   virtual_destructor_free_10428222. The specific subsystem (e.g., AE, AF) is not
 *   determinable from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_object_subsystem_104c37c4(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xa00004;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x800);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x10) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x800, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x800);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_object_with_size_0x1000 @ 0x104c384a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes an object at param_1+0x78 with size 0x1000 and invokes a virtual method.
 * summary:
 *   The function sets up a stack structure containing param_1, param_2, param_3, and a
 *   constant 0xc00004. It calls eventflag_clr_flg twice with the pointer param_1+0x78 and
 *   size 0x1000, and eventflag_wai_flg once with similar parameters. It also calls
 *   rtos_msg_task_send with a value derived from param_1+4. Finally, it invokes virtual
 *   method slot 1 of the class at DAT_1059e4d0 via virtual_destructor_free_10428222. The
 *   specific subsystem (e.g., image pipeline, memory management) is not determinable from
 *   the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_object_with_size_0x1000(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xc00004;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x1000);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 4) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x1000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x1000);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d configure_buffer_and_dispatch_event @ 0x104c38d0
 * name: model (proposed by the local model from the decompile, confidence 0.50)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Configures a buffer at offset 0x78 of a state object and dispatches a virtual event
 *   with a stack-constructed payload.
 * summary:
 *   The function accesses param_1 + 0x78 and calls eventflag_clr_flg twice with size
 *   0x2000, likely initializing or locking a buffer. It calls eventflag_wai_flg with a null
 *   pointer and a data pointer, and rtos_msg_task_send with a value derived from param_1 +
 *   0x14. Finally, it constructs a stack structure containing the parameters and the
 *   constant 0x1100001, and invokes virtual method slot 1 of cls_1059e4d0
 *   (virtual_destructor_free_10428222) with this structure. The specific subsystem
 *   (display, sensor, etc.) is not determinable from the pseudocode or verified callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t configure_buffer_and_dispatch_event(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0x1100001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x2000);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x14) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x2000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x2000);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_event_queue_entry_104c3956 @ 0x104c3956
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes a queue entry structure at offset 0x78 of param_1 and dispatches a virtual
 *   method.
 * summary:
 *   The function sets up a local structure with a tag 0xa00006 and pointers to the
 *   arguments. It calls eventflag_clr_flg and eventflag_wai_flg on the sub-structure at
 *   param_1+0x78 with a size of 0x400, likely initializing a buffer or queue. It then
 *   invokes virtual method slot 1 of the class at DAT_1059e4d0 via
 *   virtual_destructor_free_10428222, passing the local structure and a count of 2. The
 *   specific camera subsystem is not identifiable from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_event_queue_entry_104c3956(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xa00006;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x400);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x10) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x400, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x400);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d dispatch_event_via_virtual_slot_104c39dc @ 0x104c39dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Builds a 3-field event descriptor on the stack and invokes virtual slot 1 of a handler
 *   object.
 * summary:
 *   The function constructs a small stack-allocated structure containing param_1, param_2,
 *   and param_3, along with a constant 0xa00002. It performs several operations on a sub-
 *   object at offset 0x78 of param_1 (likely locking or state management via
 *   eventflag_clr_flg and eventflag_wai_flg) and calls rtos_msg_task_send on a field at
 *   offset 0x10. Finally, it calls virtual_destructor_free_10428222, which is verified to
 *   be virtual method slot 1 of class cls_1059e4d0, passing the stack structure and the
 *   value 2. The function returns 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t dispatch_event_via_virtual_slot_104c39dc(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xa00002;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x10) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x20, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_event_queue_entry_104c3a5c @ 0x104c3a5c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes a queue entry structure at offset 0x78 and dispatches a virtual method with
 *   a stack-allocated descriptor.
 * summary:
 *   The function sets up a local descriptor on the stack containing the object pointer, a
 *   second pointer, and a third parameter. It calls eventflag_clr_flg and eventflag_wai_flg
 *   on the sub-structure at param_1 + 0x78, likely initializing or locking a queue element.
 *   Finally, it invokes virtual method slot 1 of class cls_1059e4d0
 *   (virtual_destructor_free_10428222) with the descriptor, suggesting an event or message
 *   enqueue operation. The specific camera subsystem (e.g., AF, AE) is not identifiable
 *   from the generic queue operations.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_event_queue_entry_104c3a5c(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xa00001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x10);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x10) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x10, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x10);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d initialize_event_queue @ 0x104c3adc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes a queue structure at offset 0x78 of the object and dispatches a virtual
 *   event.
 * summary:
 *   The function sets up a local structure with a type ID (0xa00007) and pointers to the
 *   input parameters. It calls eventflag_clr_flg and eventflag_wai_flg on the sub-object at
 *   offset 0x78 with a size of 0x4000, likely initializing a buffer or queue. Finally, it
 *   invokes virtual method slot 1 of the class via virtual_destructor_free_10428222 to
 *   signal the initialization or send a message.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t initialize_event_queue(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0xa00007;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x4000);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x10) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x4000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x4000);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d init_object_with_two_ids_104c3b62 @ 0x104c3b62
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Initializes an object at param_1 by calling helper functions on its sub-structures and
 *   dispatching a virtual method.
 * summary:
 *   The function sets up a local stack structure containing param_1, param_2, param_3, and
 *   a constant 0x1130001. It calls eventflag_clr_flg and eventflag_wai_flg on the pointer
 *   at param_1 + 0x78 with size 0x8000, and calls rtos_msg_task_send on a value derived
 *   from param_1 + 0x18. Finally, it invokes virtual method slot 1 of the class at
 *   0x1059e4d0 via virtual_destructor_free_10428222 using the stack structure as the
 *   argument. Returns 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t init_object_with_two_ids_104c3b62(int param_1,void *param_2,uint32_t param_3)

{
  struct {
    int iStack_1c;
    void * pvStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    void * puStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.puStack_c = &DAT_1059e4d0/*ROM*/;
  puVar1 = (uint32_t *)(param_1 + 0x78);
  _cfg_1c.uStack_14 = 0x1130001;
  _cfg_1c.iStack_1c = param_1;
  _cfg_1c.pvStack_18 = param_2;
  _cfg_1c.uStack_10 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x8000);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x18) + 8), &_cfg_1c.iStack_1c, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x8000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x8000);
  virtual_destructor_free_10428222(&_cfg_1c.iStack_1c,2);
  return 1;
}

/* @k10d cls_105b9410_new @ 0x104c3be8
 * name: verified (structural evidence: heap_alloc(0xa0) when NULL; stores vtable 0x105b9410; returns param_1)
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9410 (vtable 0x105b9410, 0xa0 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xa0) when NULL; stores vtable 0x105b9410; returns param_1
 * @end */

__attribute__((noinline, noipa)) uint32_t * cls_105b9410_new(uint32_t *param_1)

{
  int iVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xa0), param_1 != (uint32_t *)0x0)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105b9410/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    playback_viewport_new((PlaybackViewport *)(uintptr_t)(param_1 + 7));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x1e)));
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    gui_size_new((GuiSize *)(void *)(uintptr_t)(param_1 + 0x22), 0, 0);
    gui_size_new((GuiSize *)(void *)(uintptr_t)(param_1 + 0x24), 0, 0);
    param_1[0x26] = 0;
    param_1[0x27] = 0;
    iVar1 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
    param_1[4] = *(uint32_t *)(iVar1 + 0x18);
    param_1[1] = *(uint32_t *)(iVar1 + 0x20);
    param_1[3] = *(uint32_t *)(iVar1 + 0x44);
    param_1[2] = *(uint32_t *)(iVar1 + 0x50);
    param_1[5] = *(uint32_t *)(iVar1 + 0x68);
    param_1[6] = *(uint32_t *)(iVar1 + 0x54);
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(param_1 + 0x1e), 0);
  }
  return param_1;
}

/* @k10d cls_105b9410_delete @ 0x104c3cc4
 * name: verified (structural evidence: stores vtable 0x105b9410 to *this; heap_free(this) under (param_2 & 1))
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9410 (vtable 0x105b9410): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9410 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9410_delete(cls_105b9410 *param_1, uint param_2)

{
  if (param_1 != (cls_105b9410 *)0x0) {
    param_1->field_0x0 = 0x105b9410/*ROM*/;
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(((char *)param_1 + 0x90)), 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(((char *)param_1 + 0x88)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x78)), 2);
    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(((char *)param_1 + 0x1c)),2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9458_new @ 0x104c3d32
 * name: verified (structural evidence: heap_alloc(0x214) when NULL; stores vtable 0x105b9458; returns param_1)
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9458 (vtable 0x105b9458, 0x214 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x214) when NULL; stores vtable 0x105b9458; returns param_1
 * @end */

cls_105b9458 * cls_105b9458_new(cls_105b9458 *self)

{
  if ((self != (cls_105b9458 *)0x0) ||
     (self = (cls_105b9458 *)heap_alloc((void *)0x214), self != (cls_105b9458 *)0x0)) {
    aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)self));
    self->field_0x14 = (uint32_t)&DAT_105b9458/*ROM*/;
    self->field_0x18 = 0;
    self->field_0x1c = 2;
    self->field_0x20 = 0;
    self->field_0x24 = 0;
    self->field_0x28 = 0;
    gui_size_new((GuiSize *)(void *)&self->field_0x2c, 0, 0);
    cls_105b9400_new((cls_105b9400 *)&self->field_0x34);
    self->field_0x210 = 0;
  }
  return self;
}

/* @k10d cls_105b9458_delete @ 0x104c3daa
 * name: verified (structural evidence: stores vtable 0x105b9458 to *this; heap_free(this) under (param_2 & 1))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9458 (vtable 0x105b9458): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9458 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9458_delete(cls_105b9458 *param_1,uint param_2)

{
  if (param_1 != (cls_105b9458 *)0x0) {
    param_1->field_0x14 = (uint)(uint32_t *)&DAT_105b9458/*ROM*/;
    cls_105b9400_delete((cls_105b9400 *)&param_1->field_0x34,2);
    gui_size_delete((GuiSize *)(void *)&param_1->field_0x2c, 2);
    aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d compute_buffer_size_and_init @ 0x104c3e02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * @end */

uint32_t compute_buffer_size_and_init(void *param_1,uint32_t *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  
  if (param_3 == 1) {
    iVar1 = gui_size_get_width((const GuiSize *)(const void *)param_2);
    iVar2 = gui_size_get_height((const GuiSize *)(const void *)param_2);
    uVar4 = iVar1 * iVar2 * 2;
  }
  else {
    iVar1 = gui_size_get_width((const GuiSize *)(const void *)param_2);
    iVar2 = gui_size_get_height((const GuiSize *)(const void *)param_2);
    uVar4 = (uint)(iVar1 * iVar2 * 3) >> 1;
  }
  uVar3 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)(param_1),uVar4);
  compute_and_store_interval_params((int)param_1,param_2,param_3);
  return uVar3;
}

/* @k10d reset_object_fields_and_call_base @ 0x104c3e6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * @end */

void reset_object_fields_and_call_base(cls_105b9458 *param_1)

{
  param_1->field_0x38 = 0;
  param_1->field_0x3a = 0;
  param_1->field_0x210 = 0;
  param_1->field_0x20 = 0;
  param_1->field_0x24 = 0;
  param_1->field_0x28 = 0;
  gui_size_set_width((GuiSize *)(void *)&param_1->field_0x2c, 0);
  gui_size_set_height((GuiSize *)(void *)&param_1->field_0x2c, 0);
  aligned_pool_buf_release((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)param_1));
  return;
}

/* @k10d write_two_words_to_struct_104c3ec4 @ 0x104c3ec4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * @end */

void write_two_words_to_struct_104c3ec4(int param_1,uint32_t *param_2)

{
  uint uVar1;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  gui_size_set_width((GuiSize *)(void *)(param_1 + 0x2c), uVar1 & 0xffff);
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  gui_size_set_height((GuiSize *)(void *)(param_1 + 0x2c), uVar1 & 0xffff);
  return;
}

/* @k10d copy_two_words_from_param2 @ 0x104c3f08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * @end */

void copy_two_words_from_param2(int param_1,int param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
  gui_size_new((GuiSize *)(void *)(uintptr_t)(_frm.auStack_18 + 1), uVar1 & 0xffff, uVar2 & 0xffff);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4) = *(uint32_t *)((int)_frm.auStack_18 + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(_frm.auStack_18 + 1), 2);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(iVar3 + param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  return;
}

/* @k10d compute_and_store_interval_params @ 0x104c3f7c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Computes a base offset and two derived interval values from param_2, storing them into
 *   a struct at param_1.
 * summary:
 *   Checks if param_1+4 is zero; if so returns 0. Otherwise calls aligned_pool_buf_get_ptr
 *   to get a base value and return_first_word_1045c514/read_struct_field_at_offset_4 to get
 *   multipliers. It calculates a primary offset (mult1 * mult2 + base) and a secondary
 *   offset (mult1 * (mult2/2) + primary), with an optional shift of mult1 by 1 bit if
 *   param_3 is not 1. Stores param_3, base, primary, and secondary offsets at offsets 0x1c,
 *   0x20, 0x24, and 0x28 of param_1. Finally, writes two 16-bit values from param_2 into a
 *   sub-struct at param_1+0x2c using store_value_to_pointer_1045c510 and
 *   write_field_at_offset_four_1045c518.
 * @end */

__attribute__((noinline, noipa)) uint32_t compute_and_store_interval_params(int param_1,uint32_t *param_2,int param_3)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if (*(int *)(param_1 + 4) == 0) {
    uVar1 = 0;
  }
  else {
    if (param_3 == 1) {
      uVar2 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(param_1));
      iVar3 = gui_size_get_width((const GuiSize *)(const void *)param_2);
      iVar4 = gui_size_get_height((const GuiSize *)(const void *)param_2);
      iVar3 = iVar3 * iVar4 + uVar2;
      uVar5 = gui_size_get_width((const GuiSize *)(const void *)param_2);
    }
    else {
      uVar2 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(param_1));
      iVar3 = gui_size_get_width((const GuiSize *)(const void *)param_2);
      iVar4 = gui_size_get_height((const GuiSize *)(const void *)param_2);
      iVar3 = iVar3 * iVar4 + uVar2;
      uVar5 = gui_size_get_width((const GuiSize *)(const void *)param_2);
      uVar5 = uVar5 >> 1;
    }
    uVar6 = gui_size_get_height((const GuiSize *)(const void *)param_2);
    *(int *)(param_1 + 0x1c) = param_3;
    *(uint *)(param_1 + 0x20) = uVar2;
    *(int *)(param_1 + 0x24) = iVar3;
    *(uint *)(param_1 + 0x28) = uVar5 * (uVar6 >> 1) + iVar3;
    uVar2 = gui_size_get_width((const GuiSize *)(const void *)param_2);
    gui_size_set_width((GuiSize *)(void *)(param_1 + 0x2c), uVar2 & 0xffff);
    uVar2 = gui_size_get_height((const GuiSize *)(const void *)param_2);
    gui_size_set_height((GuiSize *)(void *)(param_1 + 0x2c), uVar2 & 0xffff);
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d cls_105b9574_new @ 0x104c406c
 * name: verified (structural evidence: heap_alloc(0x21c) when NULL; stores vtable 0x105b9574; returns param_1)
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9574 (vtable 0x105b9574, 0x21c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x21c) when NULL; stores vtable 0x105b9574; returns param_1
 * @end */

uint32_t * cls_105b9574_new(uint32_t *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x21c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    rtos_task_new((RtosTask *)(param_1 + 1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 6));
    *param_1 = 0x105b9574/*ROM*/;
    param_1[5] = 0x105b95ac/*ROM*/;
    param_1[6] = 0x105b95c4/*ROM*/;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 7));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0xd)));
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    gui_size_new((GuiSize *)(void *)(uintptr_t)(param_1 + 0x15), 0, 0);
    param_1[0x17] = 0;
    param_1[0x18] = 0;
    param_1[0x19] = 0;
    param_1[0x1a] = 0;
    *(uint8_t *)(param_1 + 0x1b) = 1;
    *(uint16_t *)((int)param_1 + 0x6e) = 0;
    *(uint16_t *)(param_1 + 0x1c) = 0;
    param_1[0x1d] = 0xffffffff;
    param_1[0x1e] = 0;
    param_1[0x1f] = 0xffffffff;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 6;
    param_1[0x23] = 0;
    param_1[0x24] = 2;
    param_1[0x25] = 0;
    param_1[0x26] = 0;
    *(uint8_t *)(param_1 + 0x27) = 0;
    *(uint16_t *)((int)param_1 + 0x9e) = 0;
    *(uint8_t *)(param_1 + 0x28) = 0;
    *(uint16_t *)((int)param_1 + 0xa2) = 0;
    *(uint8_t *)(param_1 + 0x29) = 0;
    *(uint8_t *)((int)param_1 + 0xa5) = 0;
    param_1[0x2a] = 0;
    param_1[0x2b] = 0;
    param_1[0x2c] = 0;
    param_1[0x2d] = 0;
    param_1[0x2e] = 0;
    param_1[0x2f] = 0;
    param_1[0x30] = 0;
    gui_size_new((GuiSize *)(void *)(uintptr_t)(param_1 + 0x31), 0, 0);
    param_1[0x33] = 0;
    param_1[0x34] = 0;
    param_1[0x35] = 0;
    param_1[0x36] = 0;
    param_1[0x37] = 0;
    *(uint8_t *)(param_1 + 0x38) = 1;
    param_1[0x39] = 0;
    *(uint16_t *)(param_1 + 0x3a) = 0xa0;
    *(uint16_t *)((int)param_1 + 0xea) = 0x78;
    *(uint16_t *)(param_1 + 0x3b) = 0x280;
    *(uint16_t *)((int)param_1 + 0xee) = 0x1e0;
    *(uint16_t *)(param_1 + 0x3c) = 0;
    *(uint16_t *)((int)param_1 + 0xf2) = 0;
    param_1[0x3d] = 0x2000;
    param_1[0x3e] = 0x4000;
    param_1[0x3f] = 0x8000;
    param_1[0x40] = 0xa000;
    param_1[0x41] = 0;
    param_1[0x42] = 0;
    param_1[0x43] = 0;
    param_1[0x44] = 0;
    param_1[0x45] = 0;
    param_1[0x46] = 0;
    param_1[0x47] = 0;
    param_1[0x48] = 0;
    param_1[0x49] = 0;
    param_1[0x4a] = 0;
    param_1[0x4b] = 0;
    param_1[0x4c] = 0;
    param_1[0x4d] = 0;
    param_1[0x4e] = 0;
    param_1[0x4f] = 0;
    param_1[0x50] = 0;
    param_1[0x51] = 0xffffffff;
    param_1[0x52] = 0xffffffff;
    *(uint16_t *)(param_1 + 0x53) = 0;
    param_1[0x54] = 0xffffffff;
    param_1[0x55] = 0;
    param_1[0x56] = 0;
    *(uint8_t *)(param_1 + 0x57) = 0;
    param_1[0x58] = 0;
    param_1[0x59] = 0;
    param_1[0x5a] = 0;
    param_1[0x5b] = 0;
    param_1[0x5c] = 0;
    param_1[0x5d] = 0;
    param_1[0x5e] = 0;
    param_1[0x5f] = 0xffffffff;
    param_1[0x60] = 0xffffffff;
    *(uint16_t *)(param_1 + 0x61) = 0;
    param_1[0x62] = 0xffffffff;
    param_1[99] = 0;
    param_1[100] = 0;
    *(uint8_t *)(param_1 + 0x65) = 0;
    param_1[0x66] = 0;
    param_1[0x67] = 0;
    param_1[0x68] = 0;
    param_1[0x69] = 0;
    param_1[0x6a] = 0;
    param_1[0x6b] = 0;
    param_1[0x6c] = 0;
    param_1[0x6d] = 0xffffffff;
    param_1[0x6e] = 0xffffffff;
    *(uint16_t *)(param_1 + 0x6f) = 0;
    param_1[0x70] = 0xffffffff;
    param_1[0x71] = 0;
    param_1[0x72] = 0;
    *(uint8_t *)(param_1 + 0x73) = 0;
    *(uint16_t *)(param_1 + 0x74) = 0;
    *(uint16_t *)((int)param_1 + 0x1d2) = 0;
    *(uint16_t *)(param_1 + 0x75) = 0;
    *(uint16_t *)((int)param_1 + 0x1d6) = 0;
    *(uint16_t *)(param_1 + 0x76) = 0;
    *(uint16_t *)((int)param_1 + 0x1da) = 0;
    *(uint16_t *)(param_1 + 0x77) = 0;
    *(uint16_t *)((int)param_1 + 0x1de) = 0;
    param_1[0x78] = 0;
    param_1[0x79] = 0;
    gui_size_new((GuiSize *)(void *)(uintptr_t)(param_1 + 0x7a), 0, 0);
    param_1[0x7c] = 0;
    *(uint8_t *)(param_1 + 0x7d) = 1;
    param_1[0x7e] = 0;
    param_1[0x7f] = 0;
    param_1[0x80] = 0;
    param_1[0x81] = 0;
    param_1[0x82] = 0;
    param_1[0x83] = 0;
    param_1[0x84] = 0;
    param_1[0x85] = 0;
    *(uint8_t *)(param_1 + 0x86) = 0;
    *(uint8_t *)((int)param_1 + 0x219) = 0;
    uVar1 = playback_catalog_instance();
    param_1[0x12] = uVar1;
    uVar1 = get_or_init_singleton_object_104c2c1e();
    param_1[0x13] = uVar1;
  }
  return param_1;
}

