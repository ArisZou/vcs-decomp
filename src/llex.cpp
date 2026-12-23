#include "lua_core.h"

#define MAXSRC     80
#define MAX_INT    (0x7FFFFFFF - 2)
#define UCHAR_MAX  255
#define EXTRABUFF  32
#define MAXNOCHECK 5

#define next(LS) ((LS)->current = zgetc((LS)->z))

#define checkbuffer(LS, len) \
    if (((len) + MAXNOCHECK) * sizeof(char) > luaZ_sizebuffer((LS)->buff)) \
        FUN_00387430((LS)->L, (LS)->buff, (len) + EXTRABUFF)

#define save(LS, c, l) \
    (luaZ_buffer((LS)->buff)[l++] = (char)(c))
#define save_and_next(LS, l) (save(LS, (LS)->current, l), next(LS))

#define my_isalpha(c) (D_004CB271[c] & 0x03)
#define my_isdigit(c) (D_004CB271[c] & 0x04)
#define my_isalnum(c) (D_004CB271[c] & 0x07)
#define my_isspace(c) (D_004CB271[c] & 0x08)
#define my_iscntrl(c) (D_004CB271[c] & 0x20)

extern "C" {
    extern u8 D_004CB271[];
    extern const char* const D_004B4AF0[];

    extern const char D_004B48B8[]; // "too many %s (limit=%d)"
    extern const char D_004B48D0[]; // "%s:%d: %s near `%s'"
    extern const char D_004B48E8[]; // "%c"
    extern const char D_004B48F0[]; // "lines in a chunk"
    extern const char D_004B4908[]; // "ambiguous syntax (decimal point x string concatenation)"
    extern const char D_004B4940[]; // "malformed number"
    extern const char D_004B4958[]; // "unfinished long string"
    extern const char D_004B4970[]; // "unfinished long comment"
    extern const char D_004B4988[]; // "unfinished string"
    extern const char D_004B49A0[]; // "escape sequence too large"
    extern const char D_004B49C0[]; // "invalid control char"
    extern const char D_004B49D8[]; // "char(%d)"

    const char* luaO_pushfstring(lua_State* L, const char* fmt, ...) __asm__("FUN_001a9ef0");
    void FUN_001a9f38(char* out, const char* source, u32 bufflen);
    s32 FUN_001a9ba8(const char* s, lua_Number* result);
    TString* luaS_newlstr(lua_State* L, const char* str, u32 l) __asm__("FUN_002bf408");
    void FUN_003341c0(lua_State* L, s32 errcode);
    s32 FUN_00387278(ZIO* z);
    char* FUN_00387430(lua_State* L, Mbuffer* buff, u32 size);

    void FUN_002f1ee8(LexState* ls, const char* s, const char* token, s32 line);
    void FUN_002f1f70(LexState* ls, const char* s, const char* token);
    void FUN_002f1f90(LexState* ls, const char* msg);
    const char* FUN_002f2020(LexState* ls, s32 token);

    void FUN_002f1e98(LexState* ls, s32 val, s32 limit, const char* msg) {
        if (val > limit) {
            msg = luaO_pushfstring(ls->L, D_004B48B8, msg, limit);
            FUN_002f1f90(ls, msg);
        }
    }

    void FUN_002f1ee8(LexState* ls, const char* s, const char* token, s32 line) {
        lua_State* L = ls->L;
        char buff[MAXSRC];
        FUN_001a9f38(buff, getstr(ls->source), MAXSRC);
        luaO_pushfstring(L, D_004B48D0, buff, line, s, token);
        FUN_003341c0(L, LUA_ERRSYNTAX);
    }

    void FUN_002f1f70(LexState* ls, const char* s, const char* token) {
        FUN_002f1ee8(ls, s, token, ls->linenumber);
    }

    void FUN_002f1f90(LexState* ls, const char* msg) {
        const char* lasttoken;
        switch (ls->t.token) {
            case TK_NAME:
                lasttoken = getstr(ls->t.seminfo.ts);
                break;
            case TK_STRING:
            case TK_NUMBER:
                lasttoken = luaZ_buffer(ls->buff);
                break;
            default:
                lasttoken = FUN_002f2020(ls, ls->t.token);
                break;
        }
        FUN_002f1f70(ls, msg, lasttoken);
    }

    const char* FUN_002f2020(LexState* ls, s32 token) {
        if (token < FIRST_RESERVED) {
            return luaO_pushfstring(ls->L, D_004B48E8, token);
        } else {
            return D_004B4AF0[token - FIRST_RESERVED];
        }
    }

    void FUN_002f2070(LexState* ls, const char* s, s32 token) {
        if (token == TK_EOS)
            FUN_002f1f70(ls, s, FUN_002f2020(ls, token));
        else
            FUN_002f1f70(ls, s, luaZ_buffer(ls->buff));
    }

    void FUN_002f20d8(LexState* LS) {
        next(LS);
        ++LS->linenumber;
        FUN_002f1e98(LS, LS->linenumber, MAX_INT, D_004B48F0);
    }

    void FUN_002f2160(lua_State* L, LexState* LS, ZIO* z, TString* source) {
        LS->L = L;
        LS->lookahead.token = TK_EOS;
        LS->z = z;
        LS->fs = NULL;
        LS->linenumber = 1;
        LS->lastline = 1;
        LS->source = source;
        next(LS);
        if (LS->current == '#') {
            do {
                next(LS);
            } while (LS->current != '\n' && LS->current != EOZ);
        }
    }

    u32 FUN_002f2250(LexState* LS) {
        u32 l = 0;
        checkbuffer(LS, l);
        do {
            checkbuffer(LS, l);
            save_and_next(LS, l);
        } while (my_isalnum(LS->current) || LS->current == '_');
        save(LS, '\0', l);
        return l - 1;
    }

    void FUN_002f2368(LexState* LS, s32 comma, SemInfo* seminfo) {
        u32 l = 0;
        checkbuffer(LS, l);
        if (comma) save(LS, '.', l);
        while (my_isdigit(LS->current)) {
            checkbuffer(LS, l);
            save_and_next(LS, l);
        }
        if (LS->current == '.') {
            save_and_next(LS, l);
            if (LS->current == '.') {
                save_and_next(LS, l);
                save(LS, '\0', l);
                FUN_002f2070(LS, D_004B4908, TK_NUMBER);
            }
        }
        while (my_isdigit(LS->current)) {
            checkbuffer(LS, l);
            save_and_next(LS, l);
        }
        if (LS->current == 'e' || LS->current == 'E') {
            save_and_next(LS, l);
            if (LS->current == '+' || LS->current == '-')
                save_and_next(LS, l);
            while (my_isdigit(LS->current)) {
                checkbuffer(LS, l);
                save_and_next(LS, l);
            }
        }
        save(LS, '\0', l);
        if (!FUN_001a9ba8(luaZ_buffer(LS->buff), &seminfo->r))
            FUN_002f2070(LS, D_004B4940, TK_NUMBER);
    }

    void FUN_002f2808(LexState* LS, SemInfo* seminfo) {
        s32 cont = 0;
        u32 l = 0;
        checkbuffer(LS, l);
        save(LS, '[', l);
        save_and_next(LS, l);
        if (LS->current == '\n')
            FUN_002f20d8(LS);
        for (;;) {
            checkbuffer(LS, l);
            switch (LS->current) {
                case EOZ:
                    save(LS, '\0', l);
                    FUN_002f2070(LS, (seminfo) ? D_004B4958 : D_004B4970, TK_EOS);
                    break;
                case '[':
                    save_and_next(LS, l);
                    if (LS->current == '[') {
                        cont++;
                        save_and_next(LS, l);
                    }
                    continue;
                case ']':
                    save_and_next(LS, l);
                    if (LS->current == ']') {
                        if (cont == 0) goto endloop;
                        cont--;
                        save_and_next(LS, l);
                    }
                    continue;
                case '\n':
                    save(LS, '\n', l);
                    FUN_002f20d8(LS);
                    if (!seminfo) l = 0;
                    continue;
                default:
                    save_and_next(LS, l);
            }
        } endloop:
        save_and_next(LS, l);
        save(LS, '\0', l);
        if (seminfo)
            seminfo->ts = luaS_newlstr(LS->L, luaZ_buffer(LS->buff) + 2, l - 5);
    }

    void FUN_002f2b98(LexState* LS, s32 del, SemInfo* seminfo);
#ifdef NON_MATCHING
    void FUN_002f2b98(LexState* LS, s32 del, SemInfo* seminfo) {
        u32 l = 0;
        checkbuffer(LS, l);
        save_and_next(LS, l);
        while (LS->current != del) {
            checkbuffer(LS, l);
            switch (LS->current) {
                case EOZ:
                    save(LS, '\0', l);
                    FUN_002f2070(LS, D_004B4988, TK_EOS);
                    break;
                case '\n':
                    save(LS, '\0', l);
                    FUN_002f2070(LS, D_004B4988, TK_STRING);
                    break;
                case '\\':
                    next(LS);
                    switch (LS->current) {
                        case 'a': save(LS, '\a', l); next(LS); break;
                        case 'b': save(LS, '\b', l); next(LS); break;
                        case 'f': save(LS, '\f', l); next(LS); break;
                        case 'n': save(LS, '\n', l); next(LS); break;
                        case 'r': save(LS, '\r', l); next(LS); break;
                        case 't': save(LS, '\t', l); next(LS); break;
                        case 'v': save(LS, '\v', l); next(LS); break;
                        case '\n': save(LS, '\n', l); FUN_002f20d8(LS); break;
                        case EOZ: break;
                        default: {
                            if (!my_isdigit(LS->current))
                                save_and_next(LS, l);
                            else {
                                s32 c = 0;
                                s32 i = 0;
                                do {
                                    c = 10 * c + (LS->current - '0');
                                    next(LS);
                                } while (++i < 3 && my_isdigit(LS->current));
                                if (c > UCHAR_MAX) {
                                    save(LS, '\0', l);
                                    FUN_002f2070(LS, D_004B49A0, TK_STRING);
                                }
                                save(LS, c, l);
                            }
                        }
                    }
                    break;
                default:
                    save_and_next(LS, l);
            }
        }
        save_and_next(LS, l);
        save(LS, '\0', l);
        seminfo->ts = luaS_newlstr(LS->L, luaZ_buffer(LS->buff) + 1, l - 3);
    }
#else
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/llex", FUN_002f2b98);
#endif

    s32 FUN_002f3058(LexState* LS, SemInfo* seminfo) {
        for (;;) {
            switch (LS->current) {
                case '\n': {
                    FUN_002f20d8(LS);
                    continue;
                }
                case '-': {
                    next(LS);
                    if (LS->current != '-') return '-';
                    next(LS);
                    if (LS->current == '[' && (next(LS), LS->current == '['))
                        FUN_002f2808(LS, NULL);
                    else
                        while (LS->current != '\n' && LS->current != EOZ)
                            next(LS);
                    continue;
                }
                case '[': {
                    next(LS);
                    if (LS->current != '[') return '[';
                    else {
                        FUN_002f2808(LS, seminfo);
                        return TK_STRING;
                    }
                }
                case '=': {
                    next(LS);
                    if (LS->current != '=') return '=';
                    else { next(LS); return TK_EQ; }
                }
                case '<': {
                    next(LS);
                    if (LS->current != '=') return '<';
                    else { next(LS); return TK_LE; }
                }
                case '>': {
                    next(LS);
                    if (LS->current != '=') return '>';
                    else { next(LS); return TK_GE; }
                }
                case '!':
                case '~': {
                    next(LS);
                    if (LS->current != '=') return '~';
                    else { next(LS); return TK_NE; }
                }
                case '"':
                case '\'': {
                    FUN_002f2b98(LS, LS->current, seminfo);
                    return TK_STRING;
                }
                case '.': {
                    next(LS);
                    if (LS->current == '.') {
                        next(LS);
                        if (LS->current == '.') {
                            next(LS);
                            return TK_DOTS;
                        }
                        else return TK_CONCAT;
                    }
                    else if (!my_isdigit(LS->current)) return '.';
                    else {
                        FUN_002f2368(LS, 1, seminfo);
                        return TK_NUMBER;
                    }
                }
                case EOZ: {
                    return TK_EOS;
                }
                default: {
                    if (my_isspace(LS->current)) {
                        next(LS);
                        continue;
                    }
                    else if (my_isdigit(LS->current)) {
                        FUN_002f2368(LS, 0, seminfo);
                        return TK_NUMBER;
                    }
                    else if (my_isalpha(LS->current) || LS->current == '_') {
                        u32 l = FUN_002f2250(LS);
                        TString* ts = luaS_newlstr(LS->L, luaZ_buffer(LS->buff), l);
                        if (ts->reserved > 0)
                            return ts->reserved - 1 + FIRST_RESERVED;
                        seminfo->ts = ts;
                        return TK_NAME;
                    }
                    else {
                        s32 c = LS->current;
                        if (my_iscntrl(c))
                            FUN_002f1f70(LS, D_004B49C0, luaO_pushfstring(LS->L, D_004B49D8, c));
                        next(LS);
                        return c;
                    }
                }
            }
        }
    }
}
