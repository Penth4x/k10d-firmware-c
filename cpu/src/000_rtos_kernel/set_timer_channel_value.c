/* @k10d set_timer_channel_value @ 0x1000dfc8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates and updates the value of a timer channel, handling priority conflicts and
 *   triggering associated callbacks.
 * summary:
 *   The function takes a channel index (param_1) and a new value (param_2). It validates
 *   the index against a limit (DAT_10011d4a) and checks the channel's state (byte at offset
 *   0x1c06). If the channel is active and the new value conflicts with a higher-priority
 *   timer (checked via a linked list at offset 0x1bf0), it returns an error. Otherwise, it
 *   updates the channel's value fields (offsets 0x1c00, 0x1c04) and calls helper functions
 *   (ready_list_unlink, ready_list_insert, test_task_state_bit) to apply the change or
 *   trigger events. The source module is identified as rtos_kernel, suggesting this is a
 *   kernel-level timer management routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Instruction at (ram,0x1000e104) overlaps instruction at (ram,0x1000e102)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t set_timer_channel_value(int channel_index, int new_value)

{
  byte ch_state;
  bool has_linked_node;
  int node_ptr;
  int ch_off;
  int task_state;
  uint32_t ret_code;
  uint16_t new_value_u16;
  short ch_idx_s16;

  if (channel_index == 0) {
    int kernel_flag = check_kernel_flag_bit5();
    if (kernel_flag != 0) {
      return E_ID;
    }
    channel_index = (int16_t)_DAT_6a003758;
  }
  else if ((channel_index < 0) || (DAT_10011d4a/*ROM*/ < channel_index)) {
    return E_ID;
  }

  ch_idx_s16 = (short)channel_index;
  ch_off = ch_idx_s16 * 0x44;

  if (*(short *)(ch_off + 0x6a001be8) == -2) {
    ret_code = E_NOEXS;
  }
  else {
    if (new_value == 0) {
      new_value = (int)*(short *)(ch_off + 0x6a001c02);
    }
    else if ((new_value < 1) || (DAT_10011d4c/*ROM*/ < new_value)) {
      return E_PAR;
    }

    ch_state = *(byte *)(ch_off + 0x6a001c06);

    if (((((ch_state & 4) == 0) || (*(char *)(ch_off + 0x6a001c07) != '\a')) ||
        (node_ptr = DAT_10011d04/*ROM*/ + *(short *)(ch_off + 0x6a001c08) * 0xe,
         *(short *)(node_ptr + -6) != 3))
       || (*(short *)(node_ptr + -4) <= new_value)) {

      node_ptr = (int)*(short *)(ch_off + 0x6a001bf0);
      has_linked_node = false;
      if (node_ptr != -1) {
        has_linked_node = true;
        do {
          node_ptr = DAT_10011d04/*ROM*/ + node_ptr * 0xe;
          if ((*(short *)(node_ptr + -6) == 3) && (new_value < *(short *)(node_ptr + -4))) {
            return E_ILUSE;
          }
          node_ptr = (int)*(short *)(node_ptr + -10);
        } while (node_ptr != -1);
      }

      if (ch_state == 0x10) {
        ret_code = E_OBJ;
      }
      else {
        new_value_u16 = (uint16_t)new_value;

        if (ch_state == 2) {
          *(uint16_t *)(ch_off + 0x6a001c04) = new_value_u16;
          if ((!has_linked_node) || (new_value < *(short *)(ch_off + 0x6a001c00))) {
            ready_list_unlink(ch_idx_s16);
            *(uint16_t *)(ch_off + 0x6a001c00) = new_value_u16;
            ready_list_insert(ch_idx_s16);
          }
        }
        else if (ch_state == 8) {
          *(uint16_t *)(ch_off + 0x6a001c04) = new_value_u16;
          if (has_linked_node) {
            if (new_value < *(short *)(ch_off + 0x6a001c00)) {
              *(uint16_t *)(ch_off + 0x6a001c00) = new_value_u16;
            }
          }
          else {
            *(uint16_t *)(ch_off + 0x6a001c00) = new_value_u16;
          }
        }
        else if ((ch_state == 4) || (ch_state == 0xc)) {
          *(uint16_t *)(ch_off + 0x6a001c04) = new_value_u16;
          if (has_linked_node) {
            if (new_value < *(short *)(ch_off + 0x6a001c00)) {
              *(uint16_t *)(ch_off + 0x6a001c00) = new_value_u16;
            }
          }
          else {
            *(uint16_t *)(ch_off + 0x6a001c00) = new_value_u16;
          }

          task_state = test_task_state_bit((int)*(short *)(ch_off + 0x6a001c08),
                                           *(uint8_t *)(ch_off + 0x6a001c07));
          if (task_state == 1) {
            remove_node_from_queue((int)*(short *)(ch_off + 0x6a001c08), channel_index, 1);
          }
          if (*(char *)(ch_off + 0x6a001c07) == '\a') {
            (*(code *)PTR_FUN_10011c78)(channel_index, new_value);
          }
        }
        ret_code = 0;
      }
    }
    else {
      ret_code = E_ILUSE;
    }
  }
  return ret_code;
}
