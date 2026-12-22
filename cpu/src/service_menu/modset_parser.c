/* ---------------------------------------------------------------------------
 * modset_parser.c — ModsetParser class (vtable 0x105b2fd8, 0x88 bytes, 10 methods)
 *
 * Methods (in ROM address order, consolidated from Units 182 + 183):
 *   modset_parser_new        @ 0x10487128
 *   modset_parser_delete     @ 0x10487222
 *   modset_parser_singleton  @ 0x10487298
 *   modset_parser_on_event   @ 0x104872ca
 *   modset_parse_and_post    @ 0x104872ea
 *   modset_parser_on_exit    @ 0x10487330
 *   modset_file_exists_check @ 0x1048734e
 *   modset_parser_stub_false @ 0x104873c2
 *   modset_task_body         @ 0x104873c6
 *   modset_tokenise          @ 0x10487418
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_dispatch_139.h"
#include "camera_model_info.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "key_check_screen.h"
#include "svc_screen_base.h"
#include "service_ctrl.h"
#include "sdfs.h"
#include "release_aging_screen.h"
#include "af_pint_disp_screen.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_channel_mgr.h"
#include "si_all_on_screen.h"
#include "lens_com_check_screen.h"
#include "ura1_menu_screen.h"
#include "modset_parser.h"

/* @k10d modset_parser_new @ 0x10487128
 * name: verified (ROM-verified: MODSET.TXT Parser constructor, vtable 0x105b2fd8, 0x88 bytes)
 * unit: 182_settings_context
 * purpose:
 *   Constructor of ModsetParser (vtable 0x105b2fd8, 0x88 bytes).
 * @end */
ModsetParser *modset_parser_new(ModsetParser *self)
{
  int i;

  if (self != NULL || (self = (ModsetParser *)heap_alloc((void *)sizeof(ModsetParser)), self != NULL)) {
    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)(void *)self));
    rtos_task_new((RtosTask *)self->task_base);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)&self->iface_base));

    self->vtable = MODSET_PARSER_VTABLE;
    self->task_vtable = MODSET_PARSER_TASK_VTABLE;
    *(uint32_t *)&self->iface_base = MODSET_PARSER_IFACE_VTABLE;

    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg));

    for (i = 0; i < MODSET_TOKEN_COUNT; i++) {
      self->token_flags[i] = 0;
    }

    self->done_flag = 0;
    self->next_screen = 0;

    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(self->wake_flg), 0);
    rtos_task_alloc_and_create((RtosTask *)self->task_base, 0x10, 0x1000, 4);
  }
  return self;
}

/* @k10d modset_parser_delete @ 0x10487222
 * name: verified (ROM-verified: MODSET.TXT Parser destructor, vtable 0x105b2fd8)
 * unit: 182_settings_context
 * purpose:
 *   Deleting destructor of ModsetParser (vtable 0x105b2fd8).
 * @end */
void modset_parser_delete(ModsetParser *self, uint flags)
{
  if (self != NULL) {
    self->vtable = MODSET_PARSER_VTABLE;
    self->task_vtable = MODSET_PARSER_TASK_VTABLE;
    *(uint32_t *)&self->iface_base = MODSET_PARSER_IFACE_VTABLE;

    rtos_event_flag_delete((RtosEventFlag *)(void *)((void *)self->wake_flg), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&self->iface_base), 0);
    rtos_task_delete((RtosTask *)(self->task_base), 0);
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((uintptr_t)self), 0);

    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d modset_parser_singleton @ 0x10487298
 * name: verified (ROM-verified: MODSET.TXT Parser singleton getter)
 * unit: 182_settings_context
 * purpose:
 *   Lazily initializes the singleton ModsetParser object at MODSET_SINGLETON_ADDR.
 * @end */
ModsetParser *modset_parser_singleton(void)
{
  if (_DAT_80048b10/*SDRAM*/ == 0) {
    _DAT_80048b10/*SDRAM*/ = 1;
    modset_parser_new((ModsetParser *)MODSET_SINGLETON_ADDR);
    prepend_to_singly_linked_list((uint32_t *)MODSET_ATEXIT_NODE_ADDR);
  }
  return (ModsetParser *)MODSET_SINGLETON_ADDR;
}

/* @k10d modset_parser_on_event @ 0x104872ca
 * name: verified (ROM-verified: MODSET.TXT Parser vtable slot 2 — event handler)
 * unit: 182_settings_context
 * purpose:
 *   event_code==2 checks done_flag -> returns next_screen; event_code==1 sets exit_flag=1.
 * @end */
int modset_parser_on_event(ModsetParser *self, int event_code)
{
  int ret = (int)(uintptr_t)self;

  if (event_code == 2) {
    if (self->done_flag != '\0') {
      ret = (int)self->next_screen;
    }
  }
  else if (event_code == 1) {
    self->exit_flag = 1;
  }
  return ret;
}

/* @k10d modset_parse_and_post @ 0x104872ea
 * name: verified (ROM-verified: MODSET.TXT Parser vtable slot 3 — on_enter)
 * unit: 183_settings_registry
 * purpose:
 *   Reads and tokenises C:\MODSET.TXT into token_flags, then posts wake_flg bit 0.
 * @end */
ModsetParser *modset_parse_and_post(ModsetParser *self)
{
  uint32_t tokenise_result;

  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)((uint32_t *)(void *)self));
  self->next_screen = 0;
  tokenise_result = modset_tokenise(self, self->token_flags);
  if (tokenise_result == 0) {
    return NULL;
  }
  self->done_flag = 0;
  self->exit_flag = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->wake_flg), 0x1);
  return self;
}

/* @k10d modset_parser_on_exit @ 0x10487330
 * name: verified (ROM-verified: MODSET.TXT Parser vtable slot 4 — on-exit handler)
 * unit: 183_settings_registry
 * @end */
void modset_parser_on_exit(ModsetParser *self)
{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)(uintptr_t)self));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)(uintptr_t)self));
}

/* @k10d modset_file_exists_check @ 0x1048734e
 * name: verified (ROM-verified: checks if C:\MODSET.TXT exists on SD card)
 * unit: 183_settings_registry
 * @end */
uint32_t modset_file_exists_check(ModsetParser *self)
{
  void *filename_buf;
  void *sd_fs;
  cls_105ab468 lock_obj;
  uint32_t exists_result;

  filename_buf = (void *)heap_alloc_2(MODSET_FILENAME_LEN);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(uintptr_t)self), (int)MODSET_FILENAME_XOR_ROM,
               (int)(uintptr_t)filename_buf, (int)MODSET_FILENAME_LEN);
  sd_fs = sdfs_from_camera();
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&lock_obj));
  exists_result = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(sd_fs), filename_buf, &lock_obj);
  heap_free_2(filename_buf);
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&lock_obj), 2);
  return exists_result;
}

/* @k10d modset_parser_stub_false @ 0x104873c2
 * name: verified (ROM-verified: ModsetParser return-0 vtable stub)
 * unit: 183_settings_registry
 * @end */
uint32_t modset_parser_stub_false(void)
{
  return 0;
}

/* @k10d modset_task_body @ 0x104873c6
 * name: verified (ROM-verified: MODSET.TXT Parser task body)
 * unit: 183_settings_registry
 * purpose:
 *   Waits on wake_flg bit 0, dispatches parsed token_flags via service_op_dispatch,
 *   stores next_screen and sets done_flag = 1.
 * @end */
void modset_task_body(ModsetParser *self, uint32_t task_id,
                      uint32_t event_type, uint32_t event_data)
{
  int dispatch_result;
  uint wake_mask = 0;

  (void)task_id;
  do {
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->wake_flg), 1, (uint32_t *)(void *)(&wake_mask), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(self->wake_flg), wake_mask);
    } while ((wake_mask & 1) == 0);

    dispatch_result = service_op_dispatch(self, (char *)self->token_flags,
                                          (void *)event_type, (void *)event_data);
    self->next_screen = (uint32_t)dispatch_result;
    self->done_flag = 1;
  } while (true);
}

/* @k10d modset_tokenise @ 0x10487418
 * name: verified (ROM-verified: MODSET.TXT Parser — tokenises [TOKEN] lines)
 * unit: 183_settings_registry
 * purpose:
 *   Opens C:\MODSET.TXT (name XOR-0x29 at MODSET_FILENAME_XOR_ROM), reads [TOKEN]
 *   bracketed lines (stops at '!' or ';'), dispatching each token to match_service_token.
 * @end */
uint32_t modset_tokenise(ModsetParser *self, uint8_t *token_flags)
{
  char current_char;
  bool in_bracket = false;
  int bracket_start;
  char *line_buf;
  char *tok_buf;
  void *filename_buf;
  void *sd_fs;
  int fs_result;
  char *file_buf;
  char *cursor;
  int pos;
  int tok_len;
  uint32_t read_result;
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    SdFileInfo file_info;       /* +0x00 */
    uint8_t _pad_20[1];         /* +0x20 */
    uint8_t zero_flags[23];     /* +0x21..+0x37: 23 MODSET token slots */
    uint32_t handle_and_len[2]; /* +0x38: [0]=line_len, [1]=file_handle */
  } _cfg_48;

  (*(int *)&_cfg_48.handle_and_len[0]) = 0;
  line_buf = (char *)heap_alloc_2(MODSET_LINE_BUF_SIZE);
  tok_buf = (char *)heap_alloc_2(MODSET_TOK_BUF_SIZE);
  filename_buf = (void *)heap_alloc_2(MODSET_FILENAME_LEN);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(uintptr_t)self), (int)MODSET_FILENAME_XOR_ROM,
               (int)(uintptr_t)filename_buf, (int)MODSET_FILENAME_LEN);
  sd_fs = sdfs_from_camera();
  sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&_cfg_48.file_info));
  fs_result = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(sd_fs), filename_buf, (cls_105ab468 *)&_cfg_48.file_info);
  if (fs_result == 0) {
    read_result = 0;
  }
  else {
    _cfg_48.handle_and_len[1] = 0;
    fs_result = (int)sdfs_open(sd_fs, filename_buf, 1, &_cfg_48.handle_and_len[1]);
    if (fs_result == 0) {
      read_result = 0;
    }
    else {
      file_buf = (char *)heap_alloc_2(_cfg_48.file_info.file_size + 1);
      read_result = (uint32_t)sdfs_read(sd_fs, _cfg_48.handle_and_len[1], file_buf, _cfg_48.file_info.file_size);
      sdfs_close(sd_fs, _cfg_48.handle_and_len[1]);
      file_buf[_cfg_48.file_info.file_size] = '\0';

      for (pos = 0; pos < MODSET_TOKEN_COUNT; pos++) {
        _cfg_48.zero_flags[pos] = 0;
      }

      cursor = file_buf;
      while (fs_result = eeprom_svc_read_line((ServiceCtrl *)(uintptr_t)(self->svc_ctx), cursor, (int *)&_cfg_48.handle_and_len[0], line_buf), fs_result != 0) {
        pos = 0;
        current_char = *line_buf;
        while (current_char != '\0') {
          current_char = line_buf[pos];
          if (current_char == '[') {
            bracket_start = pos + 1;
            tok_len = 0;
            current_char = line_buf[bracket_start];
            while (current_char != '\0') {
              if (line_buf[bracket_start] == ']') {
                tok_buf[tok_len] = 0;
                in_bracket = true;
                tok_len = tok_len + 1;
                break;
              }
              tok_buf[tok_len] = line_buf[bracket_start];
              bracket_start = bracket_start + 1;
              tok_len = tok_len + 1;
              current_char = line_buf[bracket_start];
            }
            if (in_bracket) {
              match_service_token(self, (void *)tok_buf, token_flags);
              in_bracket = false;
            }
            pos = pos + tok_len;
          }
          else if ((current_char == '!') || (current_char == ';')) break;
          pos = pos + 1;
          current_char = line_buf[pos];
        }
        cursor = cursor + (*(int *)&_cfg_48.handle_and_len[0]);
      }
      heap_free_2((void *)file_buf);
    }
  }
  heap_free_2((void *)line_buf);
  heap_free_2((cls_105c0074 *)tok_buf);
  heap_free_2(filename_buf);
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&_cfg_48.file_info), 2);
  return read_result;
}

/* @k10d match_service_token @ 0x10487614
 * name: verified (structural evidence: decomp: FUN_105452da strcmp ladder)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Matches one MODSET token against the service vocabulary (0x105b3084.. plaintext, plus
 *   SW_DEBUG_MENU EN/DIS XOR-0x29 at 0x105b3050/61) and sets flags[index] (index map: 0
 *   DEBUG_MODE .. 0xb CPU_ROM_STORE, 0xc DSP_ROM_STORE, 0xa EEPROM_STORE, 0x14
 *   SW_DEBUG_MENU).
 * summary:
 *   VERIFIED: decomp: compare_null_terminated_strings strcmp ladder
 * @end */
uint32_t match_service_token(ModsetParser *self, void *tok_buf, uint8_t *token_flags)

{
  struct {
    uint8_t tok_b_18;
    uint8_t tok_b_17;
    uint8_t tok_b_16;
    uint8_t tok_b_15;
    uint8_t tok_b_14;
    uint8_t tok_b_13;
    uint8_t tok_b_12;
    uint8_t tok_b_11;
    uint8_t tok_b_10;
    uint8_t tok_b_f;
    uint8_t tok_b_e;
    uint8_t tok_b_d;
    uint8_t tok_b_c;
    uint8_t tok_b_b;
    uint8_t tok_b_a;
    uint8_t tok_b_9;
  } _cfg_18;
  uint8_t byte_val;
  void *dec_a;
  void *dec_b;
  void *dec_c;
  void *dec_d;
  int rem;
  int idx;
  uint8_t dec_tok_buf [16];
  uint8_t dec_sw_buf [36];
  dec_tok_buf[0] = 0x66;
  dec_tok_buf[1] = 0x79;
  dec_tok_buf[2] = 0x6c;
  dec_tok_buf[3] = 0x67;
  dec_tok_buf[4] = 0x76;
  dec_tok_buf[5] = 0x6d;
  dec_tok_buf[6] = 0x6c;
  dec_tok_buf[7] = 0x6b;
  dec_tok_buf[8] = 0x7c;
  dec_tok_buf[9] = 0x6e;
  dec_tok_buf[10] = 0x76;
  dec_tok_buf[11] = 0x64;
  dec_tok_buf[12] = 0x6c;
  dec_tok_buf[13] = 0x67;
  dec_tok_buf[14] = 0x7c;
  dec_tok_buf[15] = 0x29;
  dec_sw_buf[0] = 0x29;
  rem = 0x11;
  do {
    idx = rem + -1;
    dec_sw_buf[rem] = *(uint8_t *)(rem + 0x105b304f/*ROM*/);
    rem = idx;
  } while (idx != 0);
  rem = 0x12;
  do {
    idx = rem + -1;
    dec_sw_buf[rem + 0x11] = *(uint8_t *)(rem + 0x105b3060/*ROM*/);
    rem = idx;
  } while (idx != 0);
  _cfg_18.tok_b_18 = 0x65;
  _cfg_18.tok_b_15 = 0x7a;
  _cfg_18.tok_b_13 = 0x6a;
  _cfg_18.tok_b_f = 0x6f;
  _cfg_18.tok_b_e = 0x60;
  _cfg_18.tok_b_d = 0x7b;
  _cfg_18.tok_b_11 = 0x7c;
  _cfg_18.tok_b_c = 100;
  _cfg_18.tok_b_b = 0x7c;
  _cfg_18.tok_b_17 = 0x6c;
  _cfg_18.tok_b_16 = 0x67;
  _cfg_18.tok_b_14 = 0x76;
  _cfg_18.tok_b_12 = 0x79;
  _cfg_18.tok_b_10 = 0x76;
  _cfg_18.tok_b_a = 0x79;
  _cfg_18.tok_b_9 = 0x29;
  dec_a = (void *)heap_alloc_2(0x10);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(self)), (int)(dec_tok_buf), (int)(dec_a), (int)(0x10));
  dec_b = (void *)heap_alloc_2(0x11);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(self)), (int)(dec_sw_buf + 1), (int)(dec_b), (int)(0x11));
  dec_c = (void *)heap_alloc_2(0x12);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(self)), (int)(dec_sw_buf + 0x12), (int)(dec_c), (int)(0x12));
  dec_d = (void *)heap_alloc_2(0x10);
  svc_screen_xor_cipher((SvcScreenBase *)(uintptr_t)((uint32_t)(self)), (int)(&_cfg_18.tok_b_18), (int)(dec_d), (int)(0x10));
  rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3084/*ROM*/);
  if (rem == 0) {
    *token_flags = 1;
  }
  else {
    rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3094/*ROM*/);
    if (rem == 0) {
      *token_flags = 2;
    }
    else {
      rem = compare_null_terminated_strings(tok_buf,(void *)0x105b30a4/*ROM*/);
      if (rem == 0) {
        byte_val = 1;
        rem = 1;
      }
      else {
        rem = compare_null_terminated_strings(tok_buf,(void *)0x105b30b4/*ROM*/);
        if (rem == 0) {
          byte_val = 2;
          rem = 1;
        }
        else {
          rem = compare_null_terminated_strings(tok_buf,(void *)0x105b30c4/*ROM*/);
          if (rem == 0) {
            byte_val = 1;
            rem = 2;
          }
          else {
            rem = compare_null_terminated_strings(tok_buf,(void *)0x105b30d8/*ROM*/);
            if (rem == 0) {
              byte_val = 2;
              rem = 2;
            }
            else {
              rem = compare_null_terminated_strings(tok_buf,(void *)0x105b30ec/*ROM*/);
              if (rem == 0) {
                byte_val = 1;
                rem = 3;
              }
              else {
                rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3100/*ROM*/);
                if (rem == 0) {
                  byte_val = 2;
                  rem = 3;
                }
                else {
                  rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3114/*ROM*/);
                  if (rem == 0) {
                    byte_val = 1;
                    rem = 4;
                  }
                  else {
                    rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3124/*ROM*/);
                    if (rem == 0) {
                      byte_val = 1;
                      rem = 5;
                    }
                    else {
                      rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3130/*ROM*/);
                      if (rem == 0) {
                        byte_val = 1;
                        rem = 6;
                      }
                      else {
                        rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3140/*ROM*/);
                        if (rem == 0) {
                          byte_val = 1;
                          rem = 7;
                        }
                        else {
                          rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3158/*ROM*/);
                          if (rem == 0) {
                            byte_val = 1;
                            rem = 8;
                          }
                          else {
                            rem = compare_null_terminated_strings(tok_buf,(void *)0x105b316c/*ROM*/);
                            if (rem == 0) {
                              byte_val = 1;
                              rem = 9;
                            }
                            else {
                              rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3178/*ROM*/);
                              if (rem == 0) {
                                byte_val = 1;
                                rem = 10;
                              }
                              else {
                                rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3188/*ROM*/);
                                if (rem == 0) {
                                  byte_val = 1;
                                  rem = 0xb;
                                }
                                else {
                                  rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3198/*ROM*/);
                                  if (rem == 0) {
                                    byte_val = 1;
                                    rem = 0xc;
                                  }
                                  else {
                                    rem = compare_null_terminated_strings(tok_buf,(void *)0x105b31a8/*ROM*/);
                                    if (rem == 0) {
                                      byte_val = 1;
                                      rem = 0xd;
                                    }
                                    else {
                                      rem = compare_null_terminated_strings(tok_buf,(void *)0x105b31b8/*ROM*/);
                                      if (rem == 0) {
                                        byte_val = 1;
                                        rem = 0xe;
                                      }
                                      else {
                                        rem = compare_null_terminated_strings(tok_buf,(void *)0x105b31cc/*ROM*/);
                                        if (rem == 0) {
                                          byte_val = 1;
                                          rem = 0xf;
                                        }
                                        else {
                                          rem = compare_null_terminated_strings(tok_buf,(void *)0x105b31d8/*ROM*/);
                                          if (rem == 0) {
                                            byte_val = 1;
                                            rem = 0x10;
                                          }
                                          else {
                                            rem = compare_null_terminated_strings(tok_buf,(void *)0x105b31ec/*ROM*/);
                                            if (rem == 0) {
                                              byte_val = 1;
                                              rem = 0x11;
                                            }
                                            else {
                                              rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3200/*ROM*/);
                                              if (rem == 0) {
                                                byte_val = 1;
                                                rem = 0x12;
                                              }
                                              else {
                                                rem = compare_null_terminated_strings(tok_buf,(void *)0x105b3208/*ROM*/);
                                                if (rem == 0) {
                                                  byte_val = 1;
                                                  rem = 0x13;
                                                }
                                                else {
                                                  rem = compare_null_terminated_strings(tok_buf,dec_d);
                                                  if (rem == 0) {
                                                    byte_val = 1;
                                                    rem = 0x14;
                                                  }
                                                  else {
                                                    rem = compare_null_terminated_strings(tok_buf,dec_a);
                                                    if (rem == 0) {
                                                      byte_val = 1;
                                                      rem = 0x15;
                                                    }
                                                    else {
                                                      rem = compare_null_terminated_strings(tok_buf,dec_b);
                                                      if (rem == 0) {
                                                        byte_val = 1;
                                                        rem = 0x16;
                                                      }
                                                      else {
                                                        rem = compare_null_terminated_strings(tok_buf,dec_c);
                                                        if (rem != 0) {
                                                          return 0;
                                                        }
                                                        byte_val = 2;
                                                        rem = 0x16;
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      token_flags[rem] = byte_val;
    }
  }
  return 1;
}

/* @k10d service_op_dispatch @ 0x10487a9c
 * name: verified (structural evidence: decomp + reachability scan; the ROM/EEPROM dumper mechanism)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Card-based service-operation executor driven by the MODSET flag array: per flag, builds
 *   a status label, runs the card read/write worker (read_eeprom_blocks_to_heap/10470158)
 *   and shows WAIT/COMPLETE/ERROR. Handles CPU_ROM_STORE / DSP_ROM_STORE / EEPROM_STORE /
 *   adjust-data dumps to C: files. ZERO callers on 1.31 (reachable only by reviving the
 *   MODSET task).
 * summary:
 *   VERIFIED: decomp + reachability scan; the ROM/EEPROM dumper mechanism
 * @end */
/* WARNING: Instruction at (ram,0x1048803e) overlaps instruction at (ram,0x1048803c)
    */
/* DEAD CODE: zero callers. The else-if family dispatch V2/V3 patched. DO NOT PATCH */

uint32_t service_op_dispatch(ModsetParser *self, char *token_flags, void *arg3, void *arg4)

{
  int *self_words = (int *)self;
  char f_en;
  char f_dis;
  char f_sw1;
  char f_sw2;
  char f_sw3;
  void *drv_str;
  int tmp_ptr;
  bool ok_flag;
  char *str_ptr;
  uint8_t *draw_u32;
  int *chan_ptr;
  uint8_t *draw_hdr;
  uint16_t *puVar12_h;
  /* stock frame offsets 0xf4..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t draw_buf[3];
    uint8_t pad_0_[16];
    uint32_t next_scr;
    uint8_t pad_1_[40];
    uint8_t osd_buf[80];
    uint8_t path_buf[83];
    uint8_t drive_obj;
  } frame_;
  draw_hdr = (uint8_t *)frame_.draw_buf;
  puVar12_h = (uint16_t *)frame_.draw_buf;
  frame_.next_scr = 0;
  camera_model_info_new((int)&frame_.drive_obj);
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
  if (token_flags[4] == '\0') {
    if (token_flags[10] == '\0') {
      if (token_flags[9] == '\0') {
        if (token_flags[0xb] == '\0') {
          if (token_flags[0xc] == '\0') {
            if (token_flags[8] == '\0') {
              if (token_flags[0x10] == '\0') {
                if (token_flags[0x11] == '\0') {
                  if (token_flags[0x14] == '\0') {
                    frame_.next_scr = 0;
                    f_en = *token_flags;
                    if (f_en != '\0') {
                      svc_set_debug_mode_flag((ServiceCtrl *)(uintptr_t)(*self_words),f_en == '\x01');
                    }
                    f_dis = token_flags[1];
                    if (f_dis != '\0') {
                      svc_set_cfdoor_open_flag((ServiceCtrl *)(uintptr_t)(*self_words),f_dis == '\x01');
                    }
                    f_sw1 = token_flags[2];
                    if (f_sw1 != '\0') {
                      svc_set_write_cf_vndr_flag((ServiceCtrl *)(uintptr_t)(*self_words),f_sw1 == '\x01');
                    }
                    f_sw2 = token_flags[3];
                    if (f_sw2 != '\0') {
                      svc_set_script_en_mode_flag((ServiceCtrl *)(uintptr_t)(*self_words),f_sw2 == '\x01');
                    }
                    f_sw3 = token_flags[0x16];
                    if (f_sw3 != '\0') {
                      svc_set_sw_debug_menu_flag((ServiceCtrl *)(uintptr_t)(*self_words),f_sw3 == '\x01');
                    }
                    if (token_flags[0xe] != '\0') {
                      eeprom_svc_clear_iccd_pint((ServiceCtrl *)(uintptr_t)(*self_words));
                    }
                    if (f_sw3 != '\0' ||
                        (f_sw2 != '\0' || (f_sw1 != '\0' || (f_dis != '\0' || f_en != '\0')))) {
                      svc_settings_sync_and_save_all((ServiceCtrl *)(uintptr_t)(*self_words));
                    }
                    if (token_flags[0x15] == '\0') {
                      if (token_flags[5] == '\0') {
                        if (token_flags[6] == '\0') {
                          if (token_flags[7] == '\0') {
                            if (token_flags[0xd] == '\0') {
                              if (token_flags[0xf] == '\0') {
                                if (token_flags[0x12] == '\0') {
                                  if (token_flags[0x13] != '\0') {
                                    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
                                    frame_.next_scr = get_lens_fw_update_singleton();
                                  }
                                }
                                else {
                                  tmp_ptr = cpucom_channel_mgr_get_instance();
                                  chan_ptr = *(int **)(tmp_ptr + 0x14);
                                  write_byte_to_virtual_object(chan_ptr,0xe,1);
                                  cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)(chan_ptr), self_words + 0x18);
                                }
                              }
                              else {
                                svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
                                frame_.next_scr = si_all_on_screen_get_instance();
                              }
                            }
                            else {
                              svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
                              tmp_ptr = (int)(uintptr_t)af_pint_disp_screen_get_instance();
                              *(uint32_t *)(tmp_ptr + 0x6c) = 1;
                              frame_.next_scr = (uint32_t)(uintptr_t)af_pint_disp_screen_get_instance();
                            }
                          }
                          else {
                            svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
                             frame_.next_scr = lens_com_check_screen_get_instance();
                          }
                        }
                        else {
                          svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self_words));
                          frame_.next_scr = (uint32_t)(uintptr_t)release_aging_screen_get_instance();
                        }
                      }
                      else {
                        frame_.next_scr = (uint32_t)(uintptr_t)key_check_screen_get_instance();
                      }
                    }
                    else {
                      frame_.next_scr = (uint32_t)(uintptr_t)ura1_menu_get_instance();
                    }
                  }
                  else {
                    frame_.next_scr = get_lens_fw_update_object();
                  }
                }
                else {
                  drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
                  format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b3330/*ROM*/,drv_str,arg4);
                  ok_flag = svc_dsp_adj_dat_load_from_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
                  if (ok_flag) {
                    str_ptr = &DAT_105b3340/*ROM*/;
                  }
                  else {
                    str_ptr = &DAT_105b334c/*ROM*/;
                  }
                  format_string_to_buffer_10545140(frame_.osd_buf,str_ptr,drv_str,arg4);
                  puVar12_h[1] = 0xb;
                  puVar12_h[3] = 0xff;
                  draw_hdr[0xb] = 0;
                  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                               puVar12_h[3],draw_hdr[0xb]);
                  f_en = *(volatile char *)((int)self_words + 0x31);
                  while (f_en == '\0') {
                    f_en = *(volatile char *)((int)self_words + 0x31);
                  }
                }
              }
              else {
                drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
                format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b3308/*ROM*/,drv_str,arg4);
                tmp_ptr = svc_dsp_adj_dat_save_to_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
                if (tmp_ptr == 0) {
                  str_ptr = &DAT_105b3324/*ROM*/;
                }
                else {
                  str_ptr = &DAT_105b3318/*ROM*/;
                }
                format_string_to_buffer_10545140(frame_.osd_buf,str_ptr,drv_str,arg4);
                puVar12_h[1] = 0xb;
                puVar12_h[3] = 0xff;
                draw_hdr[0xb] = 0;
                svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                             puVar12_h[3],draw_hdr[0xb]);
                f_en = *(volatile char *)((int)self_words + 0x31);
                while (f_en == '\0') {
                  f_en = *(volatile char *)((int)self_words + 0x31);
                }
              }
            }
            else {
              format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b32fc/*ROM*/,arg3,arg4);
              svc_cpu_adj_flg_clear((ServiceCtrl *)(uintptr_t)(*self_words));
              puVar12_h[1] = 0xb;
              puVar12_h[3] = 0xff;
              draw_hdr[0xb] = 0;
              svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                           puVar12_h[3],draw_hdr[0xb]);
              f_en = *(volatile char *)((int)self_words + 0x31);
              while (f_en == '\0') {
                f_en = *(volatile char *)((int)self_words + 0x31);
              }
            }
          }
          else {
            format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b32bc/*ROM*/,arg3,arg4);
            puVar12_h[1] = 0xb;
            puVar12_h[3] = 0xff;
            draw_hdr[0xb] = 0;
            drv_str = (void *)0x8;
            draw_u32 = frame_.osd_buf;
            svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                         puVar12_h[3],draw_hdr[0xb]);
            format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b32c4/*ROM*/,drv_str,draw_u32);
            drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
            format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b32d0/*ROM*/,drv_str,draw_u32);
            tmp_ptr = rom_dump_main_flash_to_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
            if (tmp_ptr == 0) {
              format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b32e4/*ROM*/,drv_str,draw_u32);
            }
            format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b32f0/*ROM*/,drv_str,draw_u32);
            puVar12_h[1] = 0xb;
            puVar12_h[3] = 0xff;
            draw_hdr[0xb] = 0;
            svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                         puVar12_h[3],draw_hdr[0xb]);
            f_en = *(volatile char *)((int)self_words + 0x31);
            while (f_en == '\0') {
              f_en = *(volatile char *)((int)self_words + 0x31);
            }
          }
        }
        else {
          format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b3288/*ROM*/,arg3,arg4);
          puVar12_h[1] = 0xb;
          puVar12_h[3] = 0xff;
          draw_hdr[0xb] = 0;
          drv_str = (void *)0x8;
          draw_u32 = frame_.osd_buf;
          svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                       puVar12_h[3],draw_hdr[0xb]);
          format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b3290/*ROM*/,drv_str,draw_u32);
          drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
          format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b329c/*ROM*/,drv_str,draw_u32);
          tmp_ptr = rom_dump_companion_to_sd((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
          if (tmp_ptr == 0) {
            format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b32b0/*ROM*/,drv_str,draw_u32);
          }
          puVar12_h[1] = 0xb;
          puVar12_h[3] = 0xff;
          draw_hdr[0xb] = 0;
          svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                       puVar12_h[3],draw_hdr[0xb]);
          f_en = *(volatile char *)((int)self_words + 0x31);
          while (f_en == '\0') {
            f_en = *(volatile char *)((int)self_words + 0x31);
          }
        }
      }
      else {
        format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b323c/*ROM*/,arg3,arg4);
        puVar12_h[1] = 0xb;
        puVar12_h[3] = 0xff;
        draw_hdr[0xb] = 0;
        drv_str = (void *)0x8;
        draw_u32 = frame_.osd_buf;
        svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),3,8,frame_.osd_buf,puVar12_h[1],
                     puVar12_h[3],draw_hdr[0xb]);
        format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b3244/*ROM*/,drv_str,draw_u32);
        drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
        format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b3250/*ROM*/,drv_str,draw_u32);
        tmp_ptr = eeprom_svc_save_body_csv((ServiceCtrl *)(uintptr_t)(*self_words),&DAT_105b3260/*ROM*/);
        if (tmp_ptr == 0) {
          format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b327c/*ROM*/,drv_str,draw_u32);
        }
        else {
          drv_str = (void *)0x0;
          tmp_ptr = eeprom_svc_load_verify_body_csv((ServiceCtrl *)(uintptr_t)(*self_words),(int)frame_.path_buf,0);
          if (tmp_ptr == 0) {
            format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b3270/*ROM*/,drv_str,draw_u32);
          }
        }
        puVar12_h[1] = 0xb;
        puVar12_h[3] = 0xff;
        draw_hdr[0xb] = 0;
        svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),3,8,frame_.osd_buf,puVar12_h[1],
                     puVar12_h[3],draw_hdr[0xb]);
        f_en = *(volatile char *)((int)self_words + 0x31);
        while (f_en == '\0') {
          f_en = *(volatile char *)((int)self_words + 0x31);
        }
      }
    }
    else {
      format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b3214/*ROM*/,arg3,arg4);
      drv_str = (void *)camera_model_info_get_model_id((uint32_t)(&frame_.drive_obj));
      format_string_to_buffer_10545140(frame_.path_buf,&DAT_105b3220/*ROM*/,drv_str,arg4);
      tmp_ptr = eeprom_svc_save_body_csv((ServiceCtrl *)(uintptr_t)(*self_words),frame_.path_buf);
      if (tmp_ptr == 0) {
        format_string_to_buffer_10545140(frame_.osd_buf,&DAT_105b3230/*ROM*/,drv_str,arg4);
      }
      puVar12_h[1] = 0xb;
      puVar12_h[3] = 0xff;
      draw_hdr[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self_words),4,8,frame_.osd_buf,puVar12_h[1],
                   puVar12_h[3],draw_hdr[0xb]);
      f_en = *(volatile char *)((int)self_words + 0x31);
      while (f_en == '\0') {
        f_en = *(volatile char *)((int)self_words + 0x31);
      }
    }
  }
  else {
    svc_usr_dat_clear_reset_all((ServiceCtrl *)(uintptr_t)(*self_words));
    svc_menu_display_dispatch((ServiceCtrl *)(uintptr_t)(*self_words),2,1,__frv_reg_unset(7));
    f_en = *(volatile char *)((int)self_words + 0x31);
    while (f_en == '\0') {
      f_en = *(volatile char *)((int)self_words + 0x31);
    }
  }
  camera_model_info_delete(&frame_.drive_obj,2);
  return frame_.next_scr;
}
