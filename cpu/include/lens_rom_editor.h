/* lens_rom_editor.h — URA4 LENS ROM READ/WRITE Hex Editor (Unit 278, cls_105d6fa0) */
#ifndef LENS_ROM_EDITOR_H
#define LENS_ROM_EDITOR_H

#include "lens_rom_ui.h"

/* ROM table: cursor_row (0..3) -> action code {2=ADDR, 4=DATA, 6=READ, 7=WRITE} */
#define LENS_ROM_ROW_TABLE  0x105d6f90u

typedef struct LensRomEditor {
  ServiceCtrl *svc_ctx;          /* +0x00 */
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
  uint32_t     addr_nibbles[4];  /* +0x64..+0x73: [0]=LSB..[3]=MSB */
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

/* Methods */
int lens_rom_editor_new(LensRomEditor *self);
void lens_rom_editor_delete(LensRomEditor *self, uint flags);
uint32_t lens_rom_editor_get_instance(void);
int lens_rom_editor_handle_input(LensRomEditor *self, int event_type, int *input_evt);
int lens_rom_editor_on_enter(LensRomEditor *self);
void lens_rom_editor_on_exit(LensRomEditor *self);
LensRomEditor * lens_rom_editor_render_and_exec(LensRomEditor *self);
void lens_rom_editor_set_exec_armed(LensRomEditor *self);
uint8_t lens_rom_editor_is_exec_armed(LensRomEditor *self);
void lens_rom_editor_clear_exec_armed(LensRomEditor *self);

#endif /* LENS_ROM_EDITOR_H */
