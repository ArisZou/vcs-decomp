#include "common.h"

struct lua_State;

struct MatchState {
    const char* src_init;
    const char* src_end;
    lua_State* L;
    s32 level;
    struct {
        const char* init;
        long len;
    } capture[32];
};

#define CAP_UNFINISHED (-1)

extern "C" {
    const char* FUN_0019a218(lua_State*, s32, u32*);
    void FUN_00109e80(lua_State*, f32);
    s32 FUN_00199ea8(lua_State*, const char*, ...);

    extern char D_004BBDA8[];
    extern char D_004BBDC0[];

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a6cc8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a6db8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7138);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a71b0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a71f0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7230);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a73f8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a75a8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7628);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7670);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", func_003A79E8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7a28);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7a70);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7aa0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7b78);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7bc0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7c68);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8118);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", func_003A8258);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8270);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8328);

    long FUN_003a8398(long pos, u32 len) {
        return (pos >= 0) ? pos : (long)len + pos + 1;
    }
    __asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a83b8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a84b0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8580);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8650);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a86e0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8788);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8860);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8880);

    s32 FUN_003a88f0(MatchState* ms, s32 l) {
        l -= '1';
        if (l < 0 || l >= ms->level || ms->capture[l].len == CAP_UNFINISHED)
            return FUN_00199ea8(ms->L, D_004BBDA8);
        return l;
    }

    s32 FUN_003a8950(MatchState* ms) {
        s32 level = ms->level;
        for (level--; level >= 0; level--)
            if (ms->capture[level].len == CAP_UNFINISHED) return level;
        return FUN_00199ea8(ms->L, D_004BBDC0);
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a89b0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8aa0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8bd8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8ce0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8d60);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8e20);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8ed8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8f60);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9010);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9098);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9120);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9400);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a94c8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9570);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9610);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9858);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9978);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a99e8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9b88);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9db8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9f70);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa0e0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", func_003AA27C);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa3a8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa3d8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa410);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa438);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa4c8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa598);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa5b8);
}
