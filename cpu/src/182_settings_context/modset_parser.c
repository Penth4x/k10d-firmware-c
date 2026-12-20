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
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"
#include "service_ctrl.h"
#include "sdfs.h"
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
    cls_105a2c1c_new((cls_105a2c1c *)self->task_base);
    cls_1059e478_new((uint32_t *)&self->iface_base);

    self->vtable = MODSET_PARSER_VTABLE;
    self->task_vtable = MODSET_PARSER_TASK_VTABLE;
    self->iface_base.field_0x0 = MODSET_PARSER_IFACE_VTABLE;

    cls_105a2af8_new((cls_105a2af8 *)self->wake_flg);

    for (i = 0; i < MODSET_TOKEN_COUNT; i++) {
      self->token_flags[i] = 0;
    }

    self->done_flag = 0;
    self->next_screen = 0;

    wait_flg_obj(self->wake_flg, 0);
    alloc_pool_and_init_task((cls_105a2c1c *)self->task_base, 0x10, 0x1000, 4);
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
    self->iface_base.field_0x0 = MODSET_PARSER_IFACE_VTABLE;

    cls_105a2af8_delete((void *)self->wake_flg, 2);
    reset_vtable_and_free_if_flagged_10428182(&self->iface_base, 0);
    cls_105a2c1c_delete(self->task_base, 0);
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
  set_flg_obj(self->wake_flg, 0x1);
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
  cls_105ab468_new(&lock_obj);
  exists_result = call_with_offset_lock_1048101c(sd_fs, filename_buf, &lock_obj);
  heap_free_2(filename_buf);
  cls_105ab468_delete(&lock_obj, 2);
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
      eventflag_wai_flg(self->wake_flg, 1, &wake_mask, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->wake_flg, wake_mask);
    } while ((wake_mask & 1) == 0);

    dispatch_result = service_op_dispatch((int *)(void *)self, (char *)self->token_flags,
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
    cls_105ab468 lock_obj;      /* +0x00 */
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
  cls_105ab468_new(&_cfg_48.lock_obj);
  fs_result = call_with_offset_lock_1048101c(sd_fs, filename_buf, &_cfg_48.lock_obj);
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
      file_buf = (char *)heap_alloc_2(_cfg_48.lock_obj.field_0x10 + 1);
      read_result = (uint32_t)sdfs_read(sd_fs, _cfg_48.handle_and_len[1], file_buf, _cfg_48.lock_obj.field_0x10);
      sdfs_close(sd_fs, _cfg_48.handle_and_len[1]);
      file_buf[_cfg_48.lock_obj.field_0x10] = '\0';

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
              match_service_token((uint32_t *)(void *)self, (void *)tok_buf, token_flags);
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
  cls_105ab468_delete(&_cfg_48.lock_obj, 2);
  return read_result;
}
