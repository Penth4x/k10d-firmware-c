/* body_eeprom_editor.h — URA3 Body EEPROM READ/WRITE Hex Editor (Units 185+186, cls_105b3998) */
#ifndef BODY_EEPROM_EDITOR_H
#define BODY_EEPROM_EDITOR_H

#include "lens_rom_ui.h"

/* ROM table: cursor_row (0..3) -> action code {2=ADDR, 4=DATA, 6=READ, 7=WRITE} */
#define BODY_EEPROM_ROW_TABLE 0x105b3988u

typedef struct BodyEepromEditor {
  ServiceCtrl *svc_ctx;          /* +0x00 */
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
  uint32_t     addr_nibbles[4];  /* +0x64..+0x73: [0]=LSB..[3]=MSB */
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

/* Methods */
int body_eeprom_editor_new(BodyEepromEditor *self);
void body_eeprom_editor_delete(BodyEepromEditor *self, uint flags);
uint32_t body_eeprom_editor_get_instance(void);
int body_eeprom_editor_handle_input(BodyEepromEditor *self, int event_type, int *input_evt);
int body_eeprom_editor_on_enter(BodyEepromEditor *self);
void body_eeprom_editor_on_exit(BodyEepromEditor *self);
BodyEepromEditor * body_eeprom_editor_render_and_exec(BodyEepromEditor *self);
void body_eeprom_editor_set_exec_armed(BodyEepromEditor *self);
uint8_t body_eeprom_editor_is_exec_armed(BodyEepromEditor *self);
void body_eeprom_editor_clear_exec_armed(BodyEepromEditor *self);

#endif /* BODY_EEPROM_EDITOR_H */
