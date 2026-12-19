/* URA4 Service Menu Page 4 + LENS ROM READ/WRITE Hex Editor — named constants and typed helpers */
#ifndef LENS_ROM_UI_H
#define LENS_ROM_UI_H

#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

/* URA4 menu row indices (ROM table 0x105d6ea4) */
#define URA4_ROW_LENS_LOAD   2  /* LENS ROM LOAD from FILE (C:\BACKUP.LNS -> C:\LENSEEP.LNS) */
#define URA4_ROW_LENS_SAVE   3  /* LENS ROM SAVE to FILE */
#define URA4_ROW_LENS_RW     4  /* LENS ROM READ/WRITE (Hex Editor) */
#define URA4_ROW_BOARD_VER   5  /* BOARD VER */
#define URA4_ROW_DUST_TEST   6  /* DUST REDUCTION TEST */
#define URA4_ROW_DSP_VER     7  /* DSP CHIP VER */

/* Key/dial input event codes (vtable[4] keys, vtable[7] dial) */
#define KEY_OK       0x15
#define KEY_MENU     0x17
#define DIAL_MAIN    0x29

/* ROM table: cursor_row (0..3) -> action code {2=ADDR, 4=DATA, 6=READ, 7=WRITE} */
#define LENS_ROM_ROW_TABLE  0x105d6f90  /* ROM: uint32_t[4] = {2, 4, 6, 7} */

/* Typed input-event vtable helpers (vtable[4] = key pressed, vtable[7] = dial delta) */
static inline int input_evt_key_pressed(int *evt, int key) {
  const vtbl_entry *vt = *(const vtbl_entry *const *)evt;
  return vt[4].fn((uint8_t *)evt + vt[4].adj, key);
}

static inline int input_evt_dial_delta(int *evt, int dial) {
  const vtbl_entry *vt = *(const vtbl_entry *const *)evt;
  return vt[7].fn((uint8_t *)evt + vt[7].adj, dial);
}

/* Typed inline helpers for cls_105d6fa0 (LENS ROM READ/WRITE Hex Editor) */
static inline uint32_t * lens_rom_editor_addr_nibbles(cls_105d6fa0 *self) {
  return (uint32_t *)&self->field_0x64;  /* addr_nibbles[4] at +0x64..+0x73 */
}

static inline uint32_t * lens_rom_editor_data_nibbles(cls_105d6fa0 *self) {
  return (uint32_t *)&self->field_0x74;  /* data_nibbles[2] at +0x74..+0x7b */
}

static inline uint8_t lens_rom_editor_read_exec_flag(cls_105d6fa0 *self) {
  return self->field_0x58;  /* exec_armed flag at +0x58 */
}

static inline void lens_rom_editor_write_exec_flag(cls_105d6fa0 *self, uint8_t armed) {
  self->field_0x58 = armed;
}

/* Typed inline helpers for URA4 menu (cls_105d6e14 or similar) */
static inline uint8_t ura4_menu_read_exec_flag(void *obj) {
  return *(uint8_t *)((int)obj + 0x50);  /* exec_armed flag at +0x50 */
}

static inline void ura4_menu_write_exec_flag(void *obj, uint8_t armed) {
  *(uint8_t *)((int)obj + 0x50) = armed;
}

/* Typed inline helpers for URA3 Body EEPROM Hex Editor (cls_105b39c0 or similar) */
static inline uint8_t body_eeprom_editor_read_exec_flag(void *obj) {
  return *(uint8_t *)((int)obj + 0x58);  /* exec_armed flag at +0x58 */
}

static inline void body_eeprom_editor_write_exec_flag(void *obj, uint8_t armed) {
  *(uint8_t *)((int)obj + 0x58) = armed;
}

/* Typed nibble accessors for cls_105b3998 (URA3 Body EEPROM Hex Editor controller) */
static inline uint32_t * body_eeprom_editor_addr_nibbles(cls_105b3998 *self) {
  return (uint32_t *)&self->field_0x64;  /* addr_nibbles[4] at +0x64..+0x73 */
}

static inline uint32_t * body_eeprom_editor_data_nibbles(cls_105b3998 *self) {
  return (uint32_t *)&self->field_0x74;  /* data_nibbles[2] at +0x74..+0x7b */
}

/* Typed inline helpers for cls_105b3a84 (SI_ALL_ON Superimpose Screen) */
static inline volatile uint8_t * si_all_on_screen_get_exit_flag(void *obj) {
  return (volatile uint8_t *)((int)obj + 0x31);  /* volatile exit_flag at +0x31 */
}

static inline uint32_t * si_all_on_screen_get_wake_flg(void *obj) {
  return (uint32_t *)((int)obj + 0x60);  /* wake_flg at +0x60 */
}

static inline uint8_t * si_all_on_screen_get_done_flag(void *obj) {
  return (uint8_t *)((int)obj + 0x68);  /* done_flag at +0x68 */
}

/* --- fw_ver_screen (cls_105b2f20) helpers --- */

static inline int * fw_ver_screen_get_timer_obj(void *obj) {
  return (int *)((int)obj + 0x4c);  /* timer_obj at +0x4c (returns address, NOT deref!) */
}

static inline uint32_t * fw_ver_screen_get_konami_seq_ptr(void *obj) {
  return (uint32_t *)((int)obj + 0x54);  /* konami_seq_ptr at +0x54 */
}

static inline uint8_t * fw_ver_screen_get_timeout_flag(void *obj) {
  return (uint8_t *)((int)obj + 0x58);  /* timeout_flag at +0x58 */
}

/* Konami-code recognizer vtable[2] handle_event helper (exact 2-arg arity matching stock!) */
static inline int * fw_ver_screen_konami_seq_handle_event(uint32_t konami_obj, uint32_t evt1, uint32_t evt2) {
  const vtbl_entry *vt = *(const vtbl_entry *const *)(uintptr_t)konami_obj;
  return (int *)vt[2].fn((int)konami_obj + (int)vt[2].adj, evt1, evt2);
}

/* --- lens_com_check_screen (cls_105b2f68) helpers --- */
/* Reuse si_all_on_screen helpers for +0x31/+0x60/+0x68 */

#endif /* LENS_ROM_UI_H */
