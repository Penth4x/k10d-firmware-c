#ifndef FRV_INTRINSICS_H
#define FRV_INTRINSICS_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define __halt() do { for(;;); } while(0)
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
/* Ghidra's non-stdint aliases */
typedef unsigned char      uchar;
typedef unsigned short     ushort;
typedef unsigned int       uint;
typedef unsigned long      ulong;
typedef unsigned long long ulonglong;
typedef signed char        sbyte;
typedef short              sword;
typedef int                sdword;
typedef long long          sqword;
typedef unsigned char      byte;
typedef unsigned short     word;
typedef unsigned int       dword;
typedef unsigned long long qword;
/* Ghidra's "undefined" placeholders that occasionally survive cleanup */
typedef uint8_t  undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t  undefined;   /* Ghidra: 1-byte unknown */
typedef long long  longlong;
typedef uint32_t   undefined3;
typedef uint64_t   undefined5;
typedef uint64_t   undefined6;
typedef uint64_t   undefined7;
typedef long double float10;
typedef int32_t  int3;
typedef uint32_t uint3;
typedef int64_t  int5, int6, int7;
typedef uint64_t uint5, uint6, uint7;
/* Ghidra's `code` is a function type. Params are unspecified because the
 * decompiler doesn't know indirect-call targets' prototypes. */
typedef uint32_t code();
/* Generic 1-arg element constructor callback for C++ __vec_new (GCC -Wcast-function-type blessed generic fnptr). */
typedef void (*vec_ctor_fn)(void);
/* Typed vtable slot +0xf4 (dispatch_three_virtual_calls_10494a7a): args 5 & 6 are uint16_t stack params (stock lduh). */
typedef void (*vfn_menu_rect_t)(int, uint32_t, uint32_t, uint32_t, uint16_t, uint16_t);
/* A call site that passes fewer arguments than the callee reads: the callee sees
 * whatever the caller left in that argument register (r4..r7). Explicit in the source,
 * not a literal 0: every placeholder marks a value still to be recovered from stock.
 * It is a macro (value 0, as the old stub returned) so it adds no call: a stub call
 * shifted the traced call sequence and clobbered r4..r7 (t1 #22187, t42 #82). */
#define __frv_reg_unset(reg) ((uint32_t)0)
/* Ghidra intrinsics for undecodable / unmodeled instructions */
#define halt_baddata() __halt()
#define halt_unimplemented() __halt()
/* Ghidra p-code pseudo-ops (generated) */
#define CONCAT11(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define CONCAT12(a,b) (((uint64_t)(a) << 16) | ((uint64_t)(b) & 0xffffu))
#define CONCAT13(a,b) (((uint64_t)(a) << 24) | ((uint64_t)(b) & 0xffffffu))
#define CONCAT14(a,b) (((uint64_t)(a) << 32) | ((uint64_t)(b) & 0xffffffffu))
#define CONCAT15(a,b) (((uint64_t)(a) << 40) | ((uint64_t)(b) & 0xffffffffffu))
#define CONCAT16(a,b) (((uint64_t)(a) << 48) | ((uint64_t)(b) & 0xffffffffffffu))
#define CONCAT17(a,b) (((uint64_t)(a) << 56) | ((uint64_t)(b) & 0xffffffffffffffu))
#define CONCAT21(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define CONCAT22(a,b) (((uint64_t)(a) << 16) | ((uint64_t)(b) & 0xffffu))
#define CONCAT23(a,b) (((uint64_t)(a) << 24) | ((uint64_t)(b) & 0xffffffu))
#define CONCAT24(a,b) (((uint64_t)(a) << 32) | ((uint64_t)(b) & 0xffffffffu))
#define CONCAT25(a,b) (((uint64_t)(a) << 40) | ((uint64_t)(b) & 0xffffffffffu))
#define CONCAT26(a,b) (((uint64_t)(a) << 48) | ((uint64_t)(b) & 0xffffffffffffu))
#define CONCAT31(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define CONCAT32(a,b) (((uint64_t)(a) << 16) | ((uint64_t)(b) & 0xffffu))
#define CONCAT33(a,b) (((uint64_t)(a) << 24) | ((uint64_t)(b) & 0xffffffu))
#define CONCAT34(a,b) (((uint64_t)(a) << 32) | ((uint64_t)(b) & 0xffffffffu))
#define CONCAT35(a,b) (((uint64_t)(a) << 40) | ((uint64_t)(b) & 0xffffffffffu))
#define CONCAT41(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define CONCAT42(a,b) (((uint64_t)(a) << 16) | ((uint64_t)(b) & 0xffffu))
#define CONCAT43(a,b) (((uint64_t)(a) << 24) | ((uint64_t)(b) & 0xffffffu))
#define CONCAT44(a,b) (((uint64_t)(a) << 32) | ((uint64_t)(b) & 0xffffffffu))
#define CONCAT51(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define CONCAT52(a,b) (((uint64_t)(a) << 16) | ((uint64_t)(b) & 0xffffu))
#define CONCAT53(a,b) (((uint64_t)(a) << 24) | ((uint64_t)(b) & 0xffffffu))
#define CONCAT61(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define CONCAT62(a,b) (((uint64_t)(a) << 16) | ((uint64_t)(b) & 0xffffu))
#define CONCAT71(a,b) (((uint64_t)(a) << 8) | ((uint64_t)(b) & 0xffu))
#define SUB11(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB21(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB22(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB31(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB32(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB33(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffu)
#define SUB41(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB42(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB43(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffu)
#define SUB44(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffu)
#define SUB51(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB52(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB53(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffu)
#define SUB54(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffu)
#define SUB55(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffu)
#define SUB61(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB62(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB63(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffu)
#define SUB64(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffu)
#define SUB65(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffu)
#define SUB66(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffffu)
#define SUB71(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB72(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB73(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffu)
#define SUB74(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffu)
#define SUB75(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffu)
#define SUB76(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffffu)
#define SUB77(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffffffu)
#define SUB81(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffu)
#define SUB82(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffu)
#define SUB83(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffu)
#define SUB84(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffu)
#define SUB85(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffu)
#define SUB86(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffffu)
#define SUB87(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffffffu)
#define SUB88(a,off) (((uint64_t)(a) >> (8*(off))) & 0xffffffffffffffffu)
#define ZEXT11(a) ((uint64_t)(a))
#define SEXT11(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT12(a) ((uint64_t)(a))
#define SEXT12(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT13(a) ((uint64_t)(a))
#define SEXT13(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT14(a) ((uint64_t)(a))
#define SEXT14(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT15(a) ((uint64_t)(a))
#define SEXT15(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT16(a) ((uint64_t)(a))
#define SEXT16(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT17(a) ((uint64_t)(a))
#define SEXT17(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT18(a) ((uint64_t)(a))
#define SEXT18(a) ((int64_t)((uint64_t)(a) << 56) >> 56)
#define ZEXT22(a) ((uint64_t)(a))
#define SEXT22(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT23(a) ((uint64_t)(a))
#define SEXT23(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT24(a) ((uint64_t)(a))
#define SEXT24(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT25(a) ((uint64_t)(a))
#define SEXT25(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT26(a) ((uint64_t)(a))
#define SEXT26(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT27(a) ((uint64_t)(a))
#define SEXT27(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT28(a) ((uint64_t)(a))
#define SEXT28(a) ((int64_t)((uint64_t)(a) << 48) >> 48)
#define ZEXT33(a) ((uint64_t)(a))
#define SEXT33(a) ((int64_t)((uint64_t)(a) << 40) >> 40)
#define ZEXT34(a) ((uint64_t)(a))
#define SEXT34(a) ((int64_t)((uint64_t)(a) << 40) >> 40)
#define ZEXT35(a) ((uint64_t)(a))
#define SEXT35(a) ((int64_t)((uint64_t)(a) << 40) >> 40)
#define ZEXT36(a) ((uint64_t)(a))
#define SEXT36(a) ((int64_t)((uint64_t)(a) << 40) >> 40)
#define ZEXT37(a) ((uint64_t)(a))
#define SEXT37(a) ((int64_t)((uint64_t)(a) << 40) >> 40)
#define ZEXT38(a) ((uint64_t)(a))
#define SEXT38(a) ((int64_t)((uint64_t)(a) << 40) >> 40)
#define ZEXT44(a) ((uint64_t)(a))
#define SEXT44(a) ((int64_t)((uint64_t)(a) << 32) >> 32)
#define ZEXT45(a) ((uint64_t)(a))
#define SEXT45(a) ((int64_t)((uint64_t)(a) << 32) >> 32)
#define ZEXT46(a) ((uint64_t)(a))
#define SEXT46(a) ((int64_t)((uint64_t)(a) << 32) >> 32)
#define ZEXT47(a) ((uint64_t)(a))
#define SEXT47(a) ((int64_t)((uint64_t)(a) << 32) >> 32)
#define ZEXT48(a) ((uint64_t)(a))
#define SEXT48(a) ((int64_t)((uint64_t)(a) << 32) >> 32)
#define ZEXT55(a) ((uint64_t)(a))
#define SEXT55(a) ((int64_t)((uint64_t)(a) << 24) >> 24)
#define ZEXT56(a) ((uint64_t)(a))
#define SEXT56(a) ((int64_t)((uint64_t)(a) << 24) >> 24)
#define ZEXT57(a) ((uint64_t)(a))
#define SEXT57(a) ((int64_t)((uint64_t)(a) << 24) >> 24)
#define ZEXT58(a) ((uint64_t)(a))
#define SEXT58(a) ((int64_t)((uint64_t)(a) << 24) >> 24)
#define ZEXT66(a) ((uint64_t)(a))
#define SEXT66(a) ((int64_t)((uint64_t)(a) << 16) >> 16)
#define ZEXT67(a) ((uint64_t)(a))
#define SEXT67(a) ((int64_t)((uint64_t)(a) << 16) >> 16)
#define ZEXT68(a) ((uint64_t)(a))
#define SEXT68(a) ((int64_t)((uint64_t)(a) << 16) >> 16)
#define ZEXT77(a) ((uint64_t)(a))
#define SEXT77(a) ((int64_t)((uint64_t)(a) << 8) >> 8)
#define ZEXT78(a) ((uint64_t)(a))
#define SEXT78(a) ((int64_t)((uint64_t)(a) << 8) >> 8)
#define ZEXT88(a) ((uint64_t)(a))
#define SEXT88(a) ((int64_t)((uint64_t)(a) << 0) >> 0)
#define CARRY1(a,b) ((((uint64_t)(a)&0xffu)+((uint64_t)(b)&0xffu)) >> 8 & 1)
#define SCARRY1(a,b) (((((int64_t)(a)+(int64_t)(b)) >> 7) ^ ((int64_t)(a) >> 7)) & ~(((int64_t)(a) ^ (int64_t)(b)) >> 7) & 1)
#define SBORROW1(a,b) (((((int64_t)(a)-(int64_t)(b)) >> 7) ^ ((int64_t)(a) >> 7)) & (((int64_t)(a) ^ (int64_t)(b)) >> 7) & 1)
#define CARRY2(a,b) ((((uint64_t)(a)&0xffffu)+((uint64_t)(b)&0xffffu)) >> 16 & 1)
#define SCARRY2(a,b) (((((int64_t)(a)+(int64_t)(b)) >> 15) ^ ((int64_t)(a) >> 15)) & ~(((int64_t)(a) ^ (int64_t)(b)) >> 15) & 1)
#define SBORROW2(a,b) (((((int64_t)(a)-(int64_t)(b)) >> 15) ^ ((int64_t)(a) >> 15)) & (((int64_t)(a) ^ (int64_t)(b)) >> 15) & 1)
#define CARRY4(a,b) ((((uint64_t)(a)&0xffffffffu)+((uint64_t)(b)&0xffffffffu)) >> 32 & 1)
#define SCARRY4(a,b) (((((int64_t)(a)+(int64_t)(b)) >> 31) ^ ((int64_t)(a) >> 31)) & ~(((int64_t)(a) ^ (int64_t)(b)) >> 31) & 1)
#define SBORROW4(a,b) (((((int64_t)(a)-(int64_t)(b)) >> 31) ^ ((int64_t)(a) >> 31)) & (((int64_t)(a) ^ (int64_t)(b)) >> 31) & 1)
#define CARRY8(a,b) ((((uint64_t)(a)&0xffffffffffffffffu)+((uint64_t)(b)&0xffffffffffffffffu)) >> 64 & 1)
#define SCARRY8(a,b) (((((int64_t)(a)+(int64_t)(b)) >> 63) ^ ((int64_t)(a) >> 63)) & ~(((int64_t)(a) ^ (int64_t)(b)) >> 63) & 1)
#define SBORROW8(a,b) (((((int64_t)(a)-(int64_t)(b)) >> 63) ^ ((int64_t)(a) >> 63)) & (((int64_t)(a) ^ (int64_t)(b)) >> 63) & 1)
/* B-12: the vtable this-adjustment is a 16-bit halfword (stock reads it `lduh; extsh` = (short)),
 * NOT a 32-bit word. As int32_t, a real adjustment like 0xfff40000 reads as -0xC0000 instead of the
 * intended (short)0xfff4 = -0xC, so multiple-inheritance dispatches move `this` ~786KB off the object
 * (ui_task_body_common -> ui_task5_body landed on unconstructed memory -> null-vtable crash). adj=0
 * (the common case) is unaffected; fn stays at offset 4 (2-byte adj + 2-byte pad). */
typedef struct { int16_t adj; int (*fn)(); } vtbl_entry;
#define POPCOUNT(a) __builtin_popcountll((uint64_t)(a))
#define LZCOUNT(a) ((a) ? __builtin_clzll((uint64_t)(a)) : 64)
#define builtin_strncpy __builtin_strncpy
#define builtin_strcpy __builtin_strcpy
#define builtin_strcat __builtin_strcat
#define builtin_strncat __builtin_strncat
#define builtin_memcpy __builtin_memcpy
#define builtin_memset __builtin_memset
#define builtin_memmove __builtin_memmove
#define builtin_strlen __builtin_strlen
#endif
