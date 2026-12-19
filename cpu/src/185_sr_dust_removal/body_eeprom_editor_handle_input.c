/* @k10d body_eeprom_editor_handle_input @ 0x10489dba
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, handles key/dial input + state transitions)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Handles input for cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Processes key/dial events, updates state counters, renders the screen.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int body_eeprom_editor_handle_input(cls_105b3998 *raw_self, int event_type, int *input_evt)

{
  BodyEepromEditor *self = (BodyEepromEditor *)(void *)raw_self;
  int state_result;
  int row_table_val;
  uint32_t cursor_row;
  uint32_t addr_col;
  uint32_t data_col;

  if (event_type != 2) {
    if (event_type != 1) {
      return (int)raw_self;
    }
    return 0;
  }

  cursor_row = self->cursor_row;
  addr_col = self->addr_col;
  data_col = self->data_col;

  state_result = advance_state_on_virtual_ok((int)raw_self, input_evt);
  if (state_result == 0) {
    state_result = advance_state_on_virtual_event((int)raw_self, input_evt);
    if (state_result == 0) {
      state_result = advance_state_counter_on_event((int)raw_self, input_evt);
      if (state_result == 0) {
        state_result = advance_state_on_virtual_call((int)raw_self, input_evt);
        if (state_result == 0) {
          state_result = input_evt_key_pressed(input_evt, KEY_OK);
          if (state_result == 0) {
            state_result = input_evt_key_pressed(input_evt, KEY_MENU);
            if (state_result != 0) {
              state_result = backup_eep_opener();
              *(uint32_t *)(state_result + 0x44) = 4;
              return state_result;
            }

            int dial_delta = input_evt_dial_delta(input_evt, DIAL_MAIN);
            if (dial_delta < 1) {
              dial_delta = input_evt_dial_delta(input_evt, DIAL_MAIN);
              if (-1 < dial_delta) {
                return (int)raw_self;
              }

              row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
              if (row_table_val == 2) {
                if (addr_col == 2) {
                  if ((int)self->addr_nibbles[2] < 1) {
                    self->addr_nibbles[2] = 3;
                  } else {
                    self->addr_nibbles[2] = self->addr_nibbles[2] + -1;
                  }
                } else if ((int)self->addr_nibbles[addr_col] < 1) {
                  self->addr_nibbles[addr_col] = 0xf;
                } else {
                  self->addr_nibbles[addr_col] = self->addr_nibbles[addr_col] + -1;
                }
              } else {
                if (row_table_val != 4) {
                  return (int)raw_self;
                }
                if ((int)self->data_nibbles[data_col] < 1) {
                  self->data_nibbles[data_col] = 0xf;
                } else {
                  self->data_nibbles[data_col] = self->data_nibbles[data_col] + -1;
                }
              }
            } else {
              row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
              if (row_table_val == 2) {
                if (addr_col == 2) {
                  if ((int)self->addr_nibbles[2] < 3) {
                    self->addr_nibbles[2] = self->addr_nibbles[2] + 1;
                  } else {
                    self->addr_nibbles[2] = 0;
                  }
                } else if ((int)self->addr_nibbles[addr_col] < 0xf) {
                  self->addr_nibbles[addr_col] = self->addr_nibbles[addr_col] + 1;
                } else {
                  self->addr_nibbles[addr_col] = 0;
                }
              } else {
                if (row_table_val != 4) {
                  return (int)raw_self;
                }
                if ((int)self->data_nibbles[data_col] < 0xf) {
                  self->data_nibbles[data_col] = self->data_nibbles[data_col] + 1;
                } else {
                  self->data_nibbles[data_col] = 0;
                }
              }
            }
          } else {
            row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
            if ((row_table_val != 6) && (row_table_val != 7)) {
              return (int)raw_self;
            }
            body_eeprom_editor_set_exec_armed((int)raw_self);
          }
        } else {
          row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
          if (row_table_val == 2) {
            if (addr_col < 1) {
              self->addr_col = 2;
            } else {
              self->addr_col = addr_col + -1;
            }
          } else {
            if (row_table_val != 4) {
              return (int)raw_self;
            }
            if (data_col < 1) {
              self->data_col = 3;
            } else {
              self->data_col = data_col + -1;
            }
          }
        }
      } else {
        row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
        if (row_table_val == 2) {
          if (addr_col < 2) {
            self->addr_col = addr_col + 1;
          } else {
            self->addr_col = 0;
          }
        } else {
          if (row_table_val != 4) {
            return (int)raw_self;
          }
          if (data_col < 3) {
            self->data_col = data_col + 1;
          } else {
            self->data_col = 0;
          }
        }
      }
    }
    else if (cursor_row < 3) {
      self->cursor_row = cursor_row + 1;
    } else {
      self->cursor_row = 0;
    }
  }
  else if (cursor_row < 1) {
    self->cursor_row = 3;
  } else {
    self->cursor_row = cursor_row + -1;
  }

  state_result = (uint32_t)(body_eeprom_editor_render_and_exec((void*)(raw_self)));
  return state_result;
}
