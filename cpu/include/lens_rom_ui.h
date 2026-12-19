/* URA4 Service Menu Page 4 + LENS ROM READ/WRITE Hex Editor — named constants and typed helpers */
#ifndef LENS_ROM_UI_H
#define LENS_ROM_UI_H

#include <stdint.h>
#include <stddef.h>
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
#define LENS_ROM_ROW_TABLE  0x105d6f90u  /* ROM: uint32_t[4] = {2, 4, 6, 7} */
#define BODY_EEPROM_ROW_TABLE 0x105b3988u  /* ROM: uint32_t[4] = {2, 4, 6, 7} */

/* --- Real named C structs (gold standard: _Static_assert for every field + sizeof) --- */

/* 1. FwVerScreen (cls_105b2f20) */
typedef struct FwVerScreen {
  uint32_t     svc_ctx;           /* +0x00 */
  uint8_t      _pad_04[0x40];    /* +0x04..+0x43 */
  uint32_t     menu_cursor;      /* +0x44 */
  uint32_t     vtable;           /* +0x48: &DAT_105b2f20 */
  uint32_t     timer_obj[2];     /* +0x4c..+0x53: [0]=timer base, [1]=timer_vtable (&DAT_105b2f50) */
  uint32_t     konami_seq;       /* +0x54 */
  uint8_t      timeout_flag;     /* +0x58 */
  uint8_t      _pad_59[0x17];    /* +0x59..+0x6f */
} FwVerScreen;

_Static_assert(offsetof(FwVerScreen, svc_ctx) == 0x00, "FwVerScreen.svc_ctx offset");
_Static_assert(offsetof(FwVerScreen, menu_cursor) == 0x44, "FwVerScreen.menu_cursor offset");
_Static_assert(offsetof(FwVerScreen, vtable) == 0x48, "FwVerScreen.vtable offset");
_Static_assert(offsetof(FwVerScreen, timer_obj) == 0x4c, "FwVerScreen.timer_obj offset");
_Static_assert(offsetof(FwVerScreen, konami_seq) == 0x54, "FwVerScreen.konami_seq offset");
_Static_assert(offsetof(FwVerScreen, timeout_flag) == 0x58, "FwVerScreen.timeout_flag offset");

/* 2. SvcTaskScreen (shared exact 0x6c layout for cls_105b2f68 LensComCheckScreen, cls_105b3a84 SiAllOnScreen, ReleaseAgingScreen) */
typedef struct SvcTaskScreen {
  uint32_t         svc_ctx;      /* +0x00 */
  uint8_t          _pad_04[0x2d];/* +0x04..+0x30 */
  volatile uint8_t exit_flag;    /* +0x31 */
  uint8_t          _pad_32[0x16];/* +0x32..+0x47 */
  uint32_t         vtable;       /* +0x48 */
  uint8_t          task_base[0x10]; /* +0x4c..+0x5b */
  uint32_t         task_vtable;  /* +0x5c */
  uint32_t         wake_flg[2];  /* +0x60..+0x67 */
  uint8_t          done_flag;    /* +0x68 */
  uint8_t          _pad_69[3];   /* +0x69..+0x6b */
} SvcTaskScreen;

_Static_assert(offsetof(SvcTaskScreen, svc_ctx) == 0x00, "SvcTaskScreen.svc_ctx offset");
_Static_assert(offsetof(SvcTaskScreen, exit_flag) == 0x31, "SvcTaskScreen.exit_flag offset");
_Static_assert(offsetof(SvcTaskScreen, vtable) == 0x48, "SvcTaskScreen.vtable offset");
_Static_assert(offsetof(SvcTaskScreen, task_base) == 0x4c, "SvcTaskScreen.task_base offset");
_Static_assert(offsetof(SvcTaskScreen, task_vtable) == 0x5c, "SvcTaskScreen.task_vtable offset");
_Static_assert(offsetof(SvcTaskScreen, wake_flg) == 0x60, "SvcTaskScreen.wake_flg offset");
_Static_assert(offsetof(SvcTaskScreen, done_flag) == 0x68, "SvcTaskScreen.done_flag offset");
_Static_assert(sizeof(SvcTaskScreen) == 0x6c, "SvcTaskScreen sizeof");

/* 2b. ReleaseAgingScreen (cls_105b3928, extends SvcTaskScreen with fast_mode at +0x6c) */
typedef struct ReleaseAgingScreen {
  SvcTaskScreen base;             /* +0x00..+0x6b */
  uint32_t      fast_mode;        /* +0x6c */
} ReleaseAgingScreen;

_Static_assert(offsetof(ReleaseAgingScreen, fast_mode) == 0x6c, "ReleaseAgingScreen.fast_mode offset");

/* 3. Ura4MenuScreen (cls_105d6e14, sizeof == 0x54) */
typedef struct Ura4MenuScreen {
  uint32_t     svc_ctx;          /* +0x00 */
  uint8_t      _pad_04[0x40];    /* +0x04..+0x43 */
  uint32_t     cursor_row;       /* +0x44: selected URA4 row (2..7) */
  uint32_t     vtable;           /* +0x48 */
  uint32_t     menu_ctx;         /* +0x4c */
  uint8_t      exec_armed;       /* +0x50 */
  uint8_t      _pad_51[3];       /* +0x51..+0x53 */
} Ura4MenuScreen;

_Static_assert(offsetof(Ura4MenuScreen, svc_ctx) == 0x00, "Ura4MenuScreen.svc_ctx offset");
_Static_assert(offsetof(Ura4MenuScreen, cursor_row) == 0x44, "Ura4MenuScreen.cursor_row offset");
_Static_assert(offsetof(Ura4MenuScreen, vtable) == 0x48, "Ura4MenuScreen.vtable offset");
_Static_assert(offsetof(Ura4MenuScreen, menu_ctx) == 0x4c, "Ura4MenuScreen.menu_ctx offset");
_Static_assert(offsetof(Ura4MenuScreen, exec_armed) == 0x50, "Ura4MenuScreen.exec_armed offset");
_Static_assert(sizeof(Ura4MenuScreen) == 0x54, "Ura4MenuScreen sizeof");

/* 4. BodyEepromEditor (cls_105b3998, sizeof == 0x88) */
typedef struct BodyEepromEditor {
  uint32_t     svc_ctx;          /* +0x00 */
  uint8_t      _pad_04[0x40];    /* +0x04..+0x43 */
  uint32_t     cursor_row;       /* +0x44: 0..3 (ADDR/DATA/READ/WRITE) */
  uint32_t     vtable;           /* +0x48: 0x105b3998 */
  uint32_t     xfer_offset;      /* +0x4c: EepromTransferReq.offset */
  uint16_t     xfer_size;        /* +0x50: EepromTransferReq.size (2 bytes) */
  uint8_t      _pad_52[2];       /* +0x52..+0x53 */
  uint32_t     xfer_buf_ptr;     /* +0x54: EepromTransferReq.buffer */
  uint8_t      exec_armed;       /* +0x58 */
  uint8_t      _pad_59[3];       /* +0x59..+0x5b */
  uint32_t     addr_col;         /* +0x5c: 0..2 */
  uint32_t     data_col;         /* +0x60: 0..3 */
  uint32_t     addr_nibbles[4];  /* +0x64..+0x73: [0]=LSB..[3]=MSB ([2] at +0x6c) */
  uint32_t     data_nibbles[4];  /* +0x74..+0x83: 4 hex nibbles = 2 bytes */
  uint8_t      xfer_buf[2];      /* +0x84..+0x85: 2-byte EEPROM read/write buffer */
  uint8_t      _pad_86[2];       /* +0x86..+0x87 */
} BodyEepromEditor;

_Static_assert(offsetof(BodyEepromEditor, svc_ctx) == 0x00, "BodyEepromEditor.svc_ctx offset");
_Static_assert(offsetof(BodyEepromEditor, cursor_row) == 0x44, "BodyEepromEditor.cursor_row offset");
_Static_assert(offsetof(BodyEepromEditor, vtable) == 0x48, "BodyEepromEditor.vtable offset");
_Static_assert(offsetof(BodyEepromEditor, xfer_offset) == 0x4c, "BodyEepromEditor.xfer_offset offset");
_Static_assert(offsetof(BodyEepromEditor, xfer_size) == 0x50, "BodyEepromEditor.xfer_size offset");
_Static_assert(offsetof(BodyEepromEditor, xfer_buf_ptr) == 0x54, "BodyEepromEditor.xfer_buf_ptr offset");
_Static_assert(offsetof(BodyEepromEditor, exec_armed) == 0x58, "BodyEepromEditor.exec_armed offset");
_Static_assert(offsetof(BodyEepromEditor, addr_col) == 0x5c, "BodyEepromEditor.addr_col offset");
_Static_assert(offsetof(BodyEepromEditor, data_col) == 0x60, "BodyEepromEditor.data_col offset");
_Static_assert(offsetof(BodyEepromEditor, addr_nibbles) == 0x64, "BodyEepromEditor.addr_nibbles offset");
_Static_assert(offsetof(BodyEepromEditor, data_nibbles) == 0x74, "BodyEepromEditor.data_nibbles offset");
_Static_assert(offsetof(BodyEepromEditor, xfer_buf) == 0x84, "BodyEepromEditor.xfer_buf offset");
_Static_assert(sizeof(BodyEepromEditor) == 0x88, "BodyEepromEditor sizeof");

/* 5. LensRomEditor (cls_105d6fa0, sizeof == 0x88) */
typedef struct LensRomEditor {
  uint32_t     svc_ctx;          /* +0x00 */
  uint8_t      _pad_04[0x40];    /* +0x04..+0x43 */
  uint32_t     cursor_row;       /* +0x44: 0..3 (ADDR/DATA/READ/WRITE) */
  uint32_t     vtable;           /* +0x48: 0x105d6fa0 */
  uint32_t     xfer_offset;      /* +0x4c: EepromTransferReq.offset */
  uint16_t     xfer_size;        /* +0x50: EepromTransferReq.size (1 byte) */
  uint8_t      _pad_52[2];       /* +0x52..+0x53 */
  uint32_t     xfer_buf_ptr;     /* +0x54: EepromTransferReq.buffer */
  uint8_t      exec_armed;       /* +0x58 */
  uint8_t      _pad_59[3];       /* +0x59..+0x5b */
  uint32_t     addr_col;         /* +0x5c: 0..2 */
  uint32_t     data_col;         /* +0x60: 0..1 */
  uint32_t     addr_nibbles[4];  /* +0x64..+0x73: [0]=LSB..[3]=MSB ([2] at +0x6c) */
  uint32_t     data_nibbles[2];  /* +0x74..+0x7b: 2 hex nibbles = 1 byte */
  uint8_t      field_7c;         /* +0x7c */
  uint8_t      field_7d;         /* +0x7d */
  uint8_t      field_7e;         /* +0x7e */
  uint8_t      _pad_7f;          /* +0x7f */
  uint32_t     field_80;         /* +0x80 */
  uint8_t      xfer_byte;        /* +0x84: 1-byte Lens ROM read/write buffer */
  uint8_t      _pad_85[3];       /* +0x85..+0x87 */
} LensRomEditor;

_Static_assert(offsetof(LensRomEditor, svc_ctx) == 0x00, "LensRomEditor.svc_ctx offset");
_Static_assert(offsetof(LensRomEditor, cursor_row) == 0x44, "LensRomEditor.cursor_row offset");
_Static_assert(offsetof(LensRomEditor, vtable) == 0x48, "LensRomEditor.vtable offset");
_Static_assert(offsetof(LensRomEditor, xfer_offset) == 0x4c, "LensRomEditor.xfer_offset offset");
_Static_assert(offsetof(LensRomEditor, xfer_size) == 0x50, "LensRomEditor.xfer_size offset");
_Static_assert(offsetof(LensRomEditor, xfer_buf_ptr) == 0x54, "LensRomEditor.xfer_buf_ptr offset");
_Static_assert(offsetof(LensRomEditor, exec_armed) == 0x58, "LensRomEditor.exec_armed offset");
_Static_assert(offsetof(LensRomEditor, addr_col) == 0x5c, "LensRomEditor.addr_col offset");
_Static_assert(offsetof(LensRomEditor, data_col) == 0x60, "LensRomEditor.data_col offset");
_Static_assert(offsetof(LensRomEditor, addr_nibbles) == 0x64, "LensRomEditor.addr_nibbles offset");
_Static_assert(offsetof(LensRomEditor, data_nibbles) == 0x74, "LensRomEditor.data_nibbles offset");
_Static_assert(offsetof(LensRomEditor, field_7c) == 0x7c, "LensRomEditor.field_7c offset");
_Static_assert(offsetof(LensRomEditor, field_7d) == 0x7d, "LensRomEditor.field_7d offset");
_Static_assert(offsetof(LensRomEditor, field_7e) == 0x7e, "LensRomEditor.field_7e offset");
_Static_assert(offsetof(LensRomEditor, field_80) == 0x80, "LensRomEditor.field_80 offset");
_Static_assert(offsetof(LensRomEditor, xfer_byte) == 0x84, "LensRomEditor.xfer_byte offset");
_Static_assert(sizeof(LensRomEditor) == 0x88, "LensRomEditor sizeof");

/* --- Typed input-event vtable helpers (vtable[4] = key pressed, vtable[7] = dial delta) --- */
static inline int input_evt_key_pressed(int *evt, int key) {
  const vtbl_entry *vt = *(const vtbl_entry *const *)evt;
  return vt[4].fn((uint8_t *)evt + vt[4].adj, key);
}

static inline int input_evt_dial_delta(int *evt, int dial) {
  const vtbl_entry *vt = *(const vtbl_entry *const *)evt;
  return vt[7].fn((uint8_t *)evt + vt[7].adj, dial);
}

/* --- Konami-code recognizer vtable[2] handle_event helper (exact 2-arg arity matching stock!) --- */
static inline int * fw_ver_screen_konami_seq_handle_event(uint32_t konami_obj, uint32_t evt1, uint32_t evt2) {
  const vtbl_entry *vt = *(const vtbl_entry *const *)(uintptr_t)konami_obj;
  return (int *)vt[2].fn((int)konami_obj + (int)vt[2].adj, evt1, evt2);
}

#endif /* LENS_ROM_UI_H */
