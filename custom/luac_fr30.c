/*
 * Host build-time cross-compiler emitting stripped 32-bit big-endian Lua 5.4.7
 * bytecode for the Pentax K10D Fujitsu FR60 (MB91683, LUA_32BITS=1, big-endian).
 *
 * Compiled on x86-64 host with -DLUA_32BITS=1 -DK10D_CROSS_DUMP_BE=1 against
 * third_party/lua/{lapi,lcode,lctype,ldebug,ldo,ldump,lfunc,lgc,llex,lmem,
 * lobject,lopcodes,lparser,lstate,lstring,ltable,ltm,lundump,lvm,lzio,lauxlib}.c
 * so opcodes, LUA_32BITS sizes (4B Instruction / 4B int / 4B float), and big-endian
 * wire layout match the target FR30 Lua 5.4.7 VM bit-for-bit.
 *
 * Usage: luac_fr30 <input.lua> <output.luac> [chunkname]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lua.h"
#include "lauxlib.h"

static int file_writer(lua_State *L, const void *p, size_t sz, void *ud) {
    (void)L;
    FILE *f = (FILE *)ud;
    return (fwrite(p, 1, sz, f) == sz) ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input.lua> <output.luac> [chunkname]\n", argv[0]);
        return 2;
    }
    const char *in_path  = argv[1];
    const char *out_path = argv[2];
    const char *chunk_nm = (argc >= 4) ? argv[3] : "=rom_ui";

    FILE *fin = fopen(in_path, "rb");
    if (!fin) {
        perror(in_path);
        return 1;
    }
    fseek(fin, 0, SEEK_END);
    long sz = ftell(fin);
    fseek(fin, 0, SEEK_SET);
    if (sz <= 0) {
        fprintf(stderr, "Empty or unreadable input: %s\n", in_path);
        fclose(fin);
        return 1;
    }
    char *buf = (char *)malloc((size_t)sz);
    if (!buf || fread(buf, 1, (size_t)sz, fin) != (size_t)sz) {
        fprintf(stderr, "Failed reading %s\n", in_path);
        free(buf);
        fclose(fin);
        return 1;
    }
    fclose(fin);

    lua_State *L = luaL_newstate();
    if (!L) {
        fprintf(stderr, "luaL_newstate failed\n");
        free(buf);
        return 1;
    }
    int st = luaL_loadbuffer(L, buf, (size_t)sz, chunk_nm);
    free(buf);
    if (st != LUA_OK) {
        fprintf(stderr, "LUA COMPILE ERROR: %s\n", lua_tostring(L, -1));
        lua_close(L);
        return 1;
    }

    FILE *fout = fopen(out_path, "wb");
    if (!fout) {
        perror(out_path);
        lua_close(L);
        return 1;
    }
    /* strip=1: omits debug line/local tables for smaller NOR footprint & faster load */
    st = lua_dump(L, file_writer, fout, 1);
    fclose(fout);
    lua_close(L);
    if (st != 0) {
        fprintf(stderr, "lua_dump failed (%d)\n", st);
        return 1;
    }
    return 0;
}
