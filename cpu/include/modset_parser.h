/* @k10d modset_parser.h — MODSET.TXT Parser (cls_105b2fd8) typed struct + constants */
#ifndef MODSET_PARSER_H
#define MODSET_PARSER_H

#include <stdint.h>
#include <stddef.h>
#include "structs.h"

/* --- Named constants --- */
#define MODSET_FILENAME_XOR_ROM   0x105b2fc8u
#define MODSET_SINGLETON_ADDR     0x80048a88u
#define MODSET_ATEXIT_NODE_ADDR   0x80010338u
#define MODSET_TOKEN_COUNT        23
#define MODSET_FILENAME_LEN       0x0f
#define MODSET_LINE_BUF_SIZE      0x400
#define MODSET_TOK_BUF_SIZE       0x80

#define MODSET_PARSER_VTABLE      ((uintptr_t)&DAT_105b2fd8)
#define MODSET_PARSER_TASK_VTABLE ((uintptr_t)&DAT_105b3010)
#define MODSET_PARSER_IFACE_VTABLE ((uintptr_t)&DAT_105b3028)

/* --- Real named C struct (sizeof == 0x88, zero pointer math) --- */
typedef struct ModsetParser {
  uint32_t     svc_ctx;           /* +0x00 */
  uint8_t      _pad_0x04[0x2d];   /* +0x04..+0x30 */
  uint8_t      exit_flag;         /* +0x31 */
  uint8_t      _pad_0x32[0x16];   /* +0x32..+0x47 */
  uint32_t     vtable;            /* +0x48: MODSET_PARSER_VTABLE */
  uint8_t      task_base[0x10];   /* +0x4c..+0x5f: cls_105a2c1c embedded base */
  uint32_t     task_vtable;       /* +0x5c: MODSET_PARSER_TASK_VTABLE */
  cls_1059e478 iface_base;        /* +0x60: vtable MODSET_PARSER_IFACE_VTABLE */
  uint32_t     wake_flg[2];       /* +0x64..+0x6b: cls_105a2af8 eventflag */
  uint8_t      done_flag;         /* +0x6c */
  uint8_t      token_flags[MODSET_TOKEN_COUNT]; /* +0x6d..+0x83: 23 MODSET token slots */
  uint32_t     next_screen;       /* +0x84 */
} ModsetParser;

/* --- _Static_assert for EVERY named field --- */
_Static_assert(offsetof(ModsetParser, svc_ctx) == 0x00, "ModsetParser.svc_ctx offset");
_Static_assert(offsetof(ModsetParser, exit_flag) == 0x31, "ModsetParser.exit_flag offset");
_Static_assert(offsetof(ModsetParser, vtable) == 0x48, "ModsetParser.vtable offset");
_Static_assert(offsetof(ModsetParser, task_base) == 0x4c, "ModsetParser.task_base offset");
_Static_assert(offsetof(ModsetParser, task_vtable) == 0x5c, "ModsetParser.task_vtable offset");
_Static_assert(offsetof(ModsetParser, iface_base) == 0x60, "ModsetParser.iface_base offset");
_Static_assert(offsetof(ModsetParser, wake_flg) == 0x64, "ModsetParser.wake_flg offset");
_Static_assert(offsetof(ModsetParser, done_flag) == 0x6c, "ModsetParser.done_flag offset");
_Static_assert(offsetof(ModsetParser, token_flags) == 0x6d, "ModsetParser.token_flags offset");
_Static_assert(offsetof(ModsetParser, next_screen) == 0x84, "ModsetParser.next_screen offset");
_Static_assert(sizeof(ModsetParser) == 0x88, "ModsetParser sizeof");

#endif /* MODSET_PARSER_H */
