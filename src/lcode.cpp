#include "lua_core.h"

#define hasjumps(e) ((e)->t != (e)->f)

extern "C" {
    extern const lu_byte D_004B04C8[];
    extern const char D_004BC5A0[];
    extern const char D_004BC5C0[];
    extern const char D_004BC5E8[];
    extern const OpCode D_004BC680[];
    extern const char D_004BC698[];

    void luaX_syntaxerror(LexState* ls, const char* msg) __asm__("FUN_002f1f90");
    void* FUN_003905f0(lua_State* L, void* block, s32* size, s32 size_elems, s32 limit, const char* errormsg);
    const TObject* FUN_002431c0(Table* t, const TObject* key);
    TObject* luaH_set(lua_State* L, Table* t, const TObject* key) __asm__("FUN_00243240");

    void luaK_nil(FuncState* fs, s32 from, s32 n) __asm__("FUN_003b2938");
    s32 luaK_jump(FuncState* fs) __asm__("FUN_003b2a20");
    s32 FUN_003b2a80(FuncState* fs, OpCode op, s32 A, s32 B, s32 C);
    void FUN_003b2ab0(FuncState* fs, s32 pc, s32 dest);
    s32 luaK_getlabel(FuncState* fs) __asm__("FUN_003b2b50");
    s32 FUN_003b2b60(FuncState* fs, s32 pc);
    Instruction* FUN_003b2bb8(FuncState* fs, s32 pc);
    s32 FUN_003b2c08(FuncState* fs, s32 list, s32 cond);
    void FUN_003b2cc0(Instruction* i, s32 reg);
    void FUN_003b2d18(FuncState* fs, s32 list, s32 ttarget, s32 treg, s32 ftarget, s32 freg, s32 dtarget);
    void FUN_003b2e48(FuncState* fs);
    void luaK_patchlist(FuncState* fs, s32 list, s32 target) __asm__("FUN_003b2e90");
    void luaK_patchtohere(FuncState* fs, s32 list) __asm__("FUN_003b2ed0");
    void luaK_concat(FuncState* fs, s32* l1, s32 l2) __asm__("FUN_003b2f10");
    void luaK_checkstack(FuncState* fs, s32 n) __asm__("FUN_003b2fa0");
    void luaK_reserveregs(FuncState* fs, s32 n) __asm__("FUN_003b3008");
    void FUN_003b3048(FuncState* fs, s32 reg);
    void FUN_003b3078(FuncState* fs, expdesc* e);
    s32 FUN_003b30a8(FuncState* fs, TObject* k, TObject* v);
    s32 FUN_003b31b0(FuncState* fs, TString* s);
    s32 luaK_numberK(FuncState* fs, lua_Number r) __asm__("FUN_003b31e0");
    s32 FUN_003b3210(FuncState* fs);
    void luaK_setcallreturns(FuncState* fs, expdesc* e, s32 nresults) __asm__("FUN_003b3248");
    void luaK_dischargevars(FuncState* fs, expdesc* e) __asm__("FUN_003b32d0");
    s32 FUN_003b33c0(FuncState* fs, s32 A, s32 b, s32 jump);
    void FUN_003b3420(FuncState* fs, expdesc* e, s32 reg);
    void FUN_003b3558(FuncState* fs, expdesc* e);
    void FUN_003b35b0(FuncState* fs, expdesc* e, s32 reg);
    void luaK_exp2nextreg(FuncState* fs, expdesc* e) __asm__("FUN_003b3728");
    s32 luaK_exp2anyreg(FuncState* fs, expdesc* e) __asm__("FUN_003b3788");
    void luaK_exp2val(FuncState* fs, expdesc* e) __asm__("FUN_003b3808");
    s32 luaK_exp2RK(FuncState* fs, expdesc* e) __asm__("FUN_003b3848");
    void luaK_storevar(FuncState* fs, expdesc* var, expdesc* ex) __asm__("FUN_003b38f0");
    void luaK_self(FuncState* fs, expdesc* e, expdesc* key) __asm__("FUN_003b3a10");
    void FUN_003b3ab0(FuncState* fs, expdesc* e);
    s32 FUN_003b3b00(FuncState* fs, expdesc* e, s32 cond);
    void luaK_goiftrue(FuncState* fs, expdesc* e) __asm__("FUN_003b3bc8");
    void luaK_goiffalse(FuncState* fs, expdesc* e) __asm__("FUN_003b3c80");
    void FUN_003b3d30(FuncState* fs, expdesc* e);
    void luaK_indexed(FuncState* fs, expdesc* t, expdesc* k) __asm__("FUN_003b3e08");
    void luaK_prefix(FuncState* fs, UnOpr op, expdesc* e) __asm__("FUN_003b3e40");
    void luaK_infix(FuncState* fs, BinOpr op, expdesc* v) __asm__("FUN_003b3f08");
    void FUN_003b3fc8(FuncState* fs, expdesc* res, BinOpr op, s32 o1, s32 o2);
    void luaK_posfix(FuncState* fs, BinOpr op, expdesc* e1, expdesc* e2) __asm__("FUN_003b4058");
    void luaK_fixline(FuncState* fs, s32 line) __asm__("FUN_003b4298");
    s32 luaK_code(FuncState* fs, Instruction i, s32 line) __asm__("FUN_003b42b8");
    s32 luaK_codeABC(FuncState* fs, OpCode o, s32 a, s32 b, s32 c) __asm__("FUN_003b43b0");
    s32 luaK_codeABx(FuncState* fs, OpCode o, s32 a, u32 bc) __asm__("FUN_003b43f0");

    void FUN_003b2938(FuncState* fs, s32 from, s32 n) {
        if (fs->pc > fs->lasttarget) {
            Instruction* previous = &fs->f->code[fs->pc - 1];
            if (GET_OPCODE(*previous) == OP_LOADNIL) {
                s32 pfrom = GETARG_A(*previous);
                s32 pto = GETARG_B(*previous);
                if (pfrom <= from && from <= pto + 1) {
                    if (from + n - 1 > pto) {
                        SETARG_B(*previous, from + n - 1);
                    }
                    return;
                }
            }
        }
        luaK_codeABC(fs, OP_LOADNIL, from, from + n - 1, 0);
    }

    s32 FUN_003b2a20(FuncState* fs) {
        s32 jpc = fs->jpc;
        s32 j;
        fs->jpc = NO_JUMP;
        j = luaK_codeABx(fs, OP_JMP, 0, (u32)NO_JUMP + MAXARG_sBx);
        luaK_concat(fs, &j, jpc);
        return j;
    }

    s32 FUN_003b2a80(FuncState* fs, OpCode op, s32 A, s32 B, s32 C) {
        luaK_codeABC(fs, op, A, B, C);
        return luaK_jump(fs);
    }

    void FUN_003b2ab0(FuncState* fs, s32 pc, s32 dest) {
        Instruction* jmp = &fs->f->code[pc];
        s32 offset = dest - (pc + 1);
        s32 absoffset = (offset < 0) ? -offset : offset;
        if (absoffset > MAXARG_sBx) {
            luaX_syntaxerror(fs->ls, D_004BC5A0);
        }
        SETARG_sBx(*jmp, offset);
    }

    s32 FUN_003b2b50(FuncState* fs) {
        fs->lasttarget = fs->pc;
        return fs->pc;
    }

    s32 FUN_003b2b60(FuncState* fs, s32 pc) {
        s32 offset = GETARG_sBx(fs->f->code[pc]);
        if (offset == NO_JUMP) {
            return NO_JUMP;
        }
        return (pc + 1) + offset;
    }

    Instruction* FUN_003b2bb8(FuncState* fs, s32 pc) {
        Instruction* pi = &fs->f->code[pc];
        if (pc >= 1 && (D_004B04C8[GET_OPCODE(*(pi - 1))] & 0x80)) {
            return pi - 1;
        }
        return pi;
    }

    s32 FUN_003b2c08(FuncState* fs, s32 list, s32 cond) {
        for (; list != NO_JUMP; list = FUN_003b2b60(fs, list)) {
            Instruction i = *FUN_003b2bb8(fs, list);
            if (GET_OPCODE(i) != OP_TEST || GETARG_C(i) != cond) {
                return 1;
            }
        }
        return 0;
    }

    void FUN_003b2cc0(Instruction* i, s32 reg) {
        if (reg == NO_REG) {
            reg = GETARG_B(*i);
        }
        SETARG_A(*i, reg);
    }

    void FUN_003b2d18(FuncState* fs, s32 list, s32 ttarget, s32 treg, s32 ftarget, s32 freg, s32 dtarget) {
        while (list != NO_JUMP) {
            s32 next = FUN_003b2b60(fs, list);
            Instruction* i = FUN_003b2bb8(fs, list);
            if (GET_OPCODE(*i) != OP_TEST) {
                FUN_003b2ab0(fs, list, dtarget);
            } else if (GETARG_C(*i)) {
                FUN_003b2cc0(i, treg);
                FUN_003b2ab0(fs, list, ttarget);
            } else {
                FUN_003b2cc0(i, freg);
                FUN_003b2ab0(fs, list, ftarget);
            }
            list = next;
        }
    }

    void FUN_003b2e48(FuncState* fs) {
        s32 pc = fs->pc;
        FUN_003b2d18(fs, fs->jpc, pc, NO_REG, pc, NO_REG, pc);
        fs->jpc = NO_JUMP;
    }

    void FUN_003b2e90(FuncState* fs, s32 list, s32 target) {
        if (target == fs->pc) {
            luaK_patchtohere(fs, list);
        } else {
            FUN_003b2d18(fs, list, target, NO_REG, target, NO_REG, target);
        }
    }

    void FUN_003b2ed0(FuncState* fs, s32 list) {
        luaK_getlabel(fs);
        luaK_concat(fs, &fs->jpc, list);
    }

    void FUN_003b2f10(FuncState* fs, s32* l1, s32 l2) {
        if (l2 == NO_JUMP) {
            return;
        } else if (*l1 == NO_JUMP) {
            *l1 = l2;
        } else {
            s32 list = *l1;
            s32 next;
            while ((next = FUN_003b2b60(fs, list)) != NO_JUMP) {
                list = next;
            }
            FUN_003b2ab0(fs, list, l2);
        }
    }

    void FUN_003b2fa0(FuncState* fs, s32 n) {
        s32 newstack = fs->freereg + n;
        if (newstack > fs->f->maxstacksize) {
            if (newstack >= MAXSTACK) {
                luaX_syntaxerror(fs->ls, D_004BC5C0);
            }
            fs->f->maxstacksize = (lu_byte)newstack;
        }
    }

    void FUN_003b3008(FuncState* fs, s32 n) {
        luaK_checkstack(fs, n);
        fs->freereg += n;
    }

    void FUN_003b3048(FuncState* fs, s32 reg) {
        if (reg >= fs->nactvar && reg < MAXSTACK) {
            fs->freereg--;
        }
    }

    void FUN_003b3078(FuncState* fs, expdesc* e) {
        if (e->k == VNONRELOC) {
            FUN_003b3048(fs, e->info);
        }
    }

    s32 FUN_003b30a8(FuncState* fs, TObject* k, TObject* v) {
        const TObject* idx = FUN_002431c0(fs->h, k);
        if (ttisnumber(idx)) {
            return (s32)nvalue(idx);
        } else {
            Proto* f = fs->f;
            luaM_growvector(fs->L, f->k, fs->nk, f->sizek, TObject, MAXARG_Bx, D_004BC5E8);
            setobj(&f->k[fs->nk], v);
            setnvalue(luaH_set(fs->L, fs->h, k), (lua_Number)fs->nk);
            return fs->nk++;
        }
    }

    s32 FUN_003b31b0(FuncState* fs, TString* s) {
        TObject o;
        setsvalue(&o, s);
        return FUN_003b30a8(fs, &o, &o);
    }

    s32 FUN_003b31e0(FuncState* fs, lua_Number r) {
        TObject o;
        setnvalue(&o, r);
        return FUN_003b30a8(fs, &o, &o);
    }

    s32 FUN_003b3210(FuncState* fs) {
        TObject k, v;
        sethvalue(&k, fs->h);
        setnilvalue(&v);
        return FUN_003b30a8(fs, &k, &v);
    }

    void FUN_003b3248(FuncState* fs, expdesc* e, s32 nresults) {
        if (e->k == VCALL) {
            SETARG_C(fs->f->code[e->info], nresults + 1);
            if (nresults == 1) {
                e->k = VNONRELOC;
                e->info = GETARG_A(fs->f->code[e->info]);
            }
        }
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (.rodata jump table in rodata.rodata.s)
    void FUN_003b32d0(FuncState* fs, expdesc* e) {
        switch (e->k) {
            case VLOCAL:
                e->k = VNONRELOC;
                break;
            case VUPVAL:
                e->info = luaK_codeABC(fs, OP_GETUPVAL, 0, e->info, 0);
                e->k = VRELOCABLE;
                break;
            case VGLOBAL:
                e->info = luaK_codeABx(fs, OP_GETGLOBAL, 0, e->info);
                e->k = VRELOCABLE;
                break;
            case VINDEXED:
                FUN_003b3048(fs, e->aux);
                FUN_003b3048(fs, e->info);
                e->info = luaK_codeABC(fs, OP_GETTABLE, 0, e->info, e->aux);
                e->k = VRELOCABLE;
                break;
            case VCALL:
                luaK_setcallreturns(fs, e, 1);
                break;
            default:
                break;
        }
    }
#else
    INCLUDE_ASM("asm/nonmatchings/lcode", FUN_003b32d0);
#endif

    s32 FUN_003b33c0(FuncState* fs, s32 A, s32 b, s32 jump) {
        luaK_getlabel(fs);
        return luaK_codeABC(fs, OP_LOADBOOL, A, b, jump);
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (.rodata jump table in rodata.rodata.s)
    void FUN_003b3420(FuncState* fs, expdesc* e, s32 reg) {
        luaK_dischargevars(fs, e);
        switch (e->k) {
            case VNIL:
                luaK_nil(fs, reg, 1);
                break;
            case VFALSE:
            case VTRUE:
                luaK_codeABC(fs, OP_LOADBOOL, reg, e->k == VTRUE, 0);
                break;
            case VK:
                luaK_codeABx(fs, OP_LOADK, reg, e->info);
                break;
            case VRELOCABLE: {
                Instruction* pc = &fs->f->code[e->info];
                SETARG_A(*pc, reg);
                break;
            }
            case VNONRELOC:
                if (reg != e->info) {
                    luaK_codeABC(fs, OP_MOVE, reg, e->info, 0);
                }
                break;
            default:
                return;
        }
        e->info = reg;
        e->k = VNONRELOC;
    }
#else
    INCLUDE_ASM("asm/nonmatchings/lcode", FUN_003b3420);
#endif

    void FUN_003b3558(FuncState* fs, expdesc* e) {
        if (e->k != VNONRELOC) {
            luaK_reserveregs(fs, 1);
            FUN_003b3420(fs, e, fs->freereg - 1);
        }
    }

    void FUN_003b35b0(FuncState* fs, expdesc* e, s32 reg) {
        FUN_003b3420(fs, e, reg);
        if (e->k == VJMP) {
            luaK_concat(fs, &e->t, e->info);
        }
        if (hasjumps(e)) {
            s32 final;
            s32 p_f = NO_JUMP;
            s32 p_t = NO_JUMP;
            if (FUN_003b2c08(fs, e->t, 1) || FUN_003b2c08(fs, e->f, 0)) {
                s32 fj = NO_JUMP;
                if (e->k != VJMP) {
                    fj = luaK_jump(fs);
                }
                p_f = FUN_003b33c0(fs, reg, 0, 1);
                p_t = FUN_003b33c0(fs, reg, 1, 0);
                luaK_patchtohere(fs, fj);
            }
            final = luaK_getlabel(fs);
            FUN_003b2d18(fs, e->f, p_f, NO_REG, final, reg, p_f);
            FUN_003b2d18(fs, e->t, final, reg, p_t, NO_REG, p_t);
        }
        e->f = e->t = NO_JUMP;
        e->info = reg;
        e->k = VNONRELOC;
    }

    void FUN_003b3728(FuncState* fs, expdesc* e) {
        luaK_dischargevars(fs, e);
        FUN_003b3078(fs, e);
        luaK_reserveregs(fs, 1);
        FUN_003b35b0(fs, e, fs->freereg - 1);
    }

    s32 FUN_003b3788(FuncState* fs, expdesc* e) {
        luaK_dischargevars(fs, e);
        if (e->k == VNONRELOC) {
            if (!hasjumps(e)) {
                return e->info;
            }
            if (e->info >= fs->nactvar) {
                FUN_003b35b0(fs, e, e->info);
                return e->info;
            }
        }
        luaK_exp2nextreg(fs, e);
        return e->info;
    }

    void FUN_003b3808(FuncState* fs, expdesc* e) {
        if (hasjumps(e)) {
            luaK_exp2anyreg(fs, e);
        } else {
            luaK_dischargevars(fs, e);
        }
    }

    s32 FUN_003b3848(FuncState* fs, expdesc* e) {
        luaK_exp2val(fs, e);
        switch (e->k) {
            case VNIL:
                if (fs->nk + MAXSTACK <= MAXARG_C) {
                    e->info = FUN_003b3210(fs);
                    e->k = VK;
                    return e->info + MAXSTACK;
                }
                break;
            case VK:
                if (e->info + MAXSTACK <= MAXARG_C) {
                    return e->info + MAXSTACK;
                }
                break;
            default:
                break;
        }
        return luaK_exp2anyreg(fs, e);
    }

    void FUN_003b38f0(FuncState* fs, expdesc* var, expdesc* ex) {
        switch (var->k) {
            case VLOCAL:
                FUN_003b3078(fs, ex);
                FUN_003b35b0(fs, ex, var->info);
                return;
            case VUPVAL: {
                s32 e = luaK_exp2anyreg(fs, ex);
                luaK_codeABC(fs, OP_SETUPVAL, e, var->info, 0);
                break;
            }
            case VGLOBAL: {
                s32 e = luaK_exp2anyreg(fs, ex);
                luaK_codeABx(fs, OP_SETGLOBAL, e, var->info);
                break;
            }
            case VINDEXED: {
                s32 e = luaK_exp2RK(fs, ex);
                luaK_codeABC(fs, OP_SETTABLE, var->info, var->aux, e);
                break;
            }
            default:
                break;
        }
        FUN_003b3078(fs, ex);
    }

    void FUN_003b3a10(FuncState* fs, expdesc* e, expdesc* key) {
        s32 func;
        luaK_exp2anyreg(fs, e);
        FUN_003b3078(fs, e);
        func = fs->freereg;
        luaK_reserveregs(fs, 2);
        luaK_codeABC(fs, OP_SELF, func, e->info, luaK_exp2RK(fs, key));
        FUN_003b3078(fs, key);
        e->info = func;
        e->k = VNONRELOC;
    }

    void FUN_003b3ab0(FuncState* fs, expdesc* e) {
        Instruction* pc = FUN_003b2bb8(fs, e->info);
        SETARG_A(*pc, !(GETARG_A(*pc)));
    }

    s32 FUN_003b3b00(FuncState* fs, expdesc* e, s32 cond) {
        if (e->k == VRELOCABLE) {
            Instruction ie = fs->f->code[e->info];
            if (GET_OPCODE(ie) == OP_NOT) {
                fs->pc--;
                return FUN_003b2a80(fs, OP_TEST, NO_REG, GETARG_B(ie), !cond);
            }
        }
        FUN_003b3558(fs, e);
        FUN_003b3078(fs, e);
        return FUN_003b2a80(fs, OP_TEST, NO_REG, e->info, cond);
    }

    void FUN_003b3bc8(FuncState* fs, expdesc* e) {
        s32 pc;
        luaK_dischargevars(fs, e);
        switch (e->k) {
            case VK:
            case VTRUE:
                pc = NO_JUMP;
                break;
            case VFALSE:
                pc = luaK_jump(fs);
                break;
            case VJMP:
                FUN_003b3ab0(fs, e);
                pc = e->info;
                break;
            default:
                pc = FUN_003b3b00(fs, e, 0);
                break;
        }
        luaK_concat(fs, &e->f, pc);
    }

    void FUN_003b3c80(FuncState* fs, expdesc* e) {
        s32 pc;
        luaK_dischargevars(fs, e);
        switch (e->k) {
            case VNIL:
            case VFALSE:
                pc = NO_JUMP;
                break;
            case VTRUE:
                pc = luaK_jump(fs);
                break;
            case VJMP:
                pc = e->info;
                break;
            default:
                pc = FUN_003b3b00(fs, e, 1);
                break;
        }
        luaK_concat(fs, &e->t, pc);
    }

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (.rodata jump table in rodata.rodata.s)
    void FUN_003b3d30(FuncState* fs, expdesc* e) {
        luaK_dischargevars(fs, e);
        switch (e->k) {
            case VNIL:
            case VFALSE:
                e->k = VTRUE;
                break;
            case VK:
            case VTRUE:
                e->k = VFALSE;
                break;
            case VJMP:
                FUN_003b3ab0(fs, e);
                break;
            case VRELOCABLE:
            case VNONRELOC:
                FUN_003b3558(fs, e);
                FUN_003b3078(fs, e);
                e->info = luaK_codeABC(fs, OP_NOT, 0, e->info, 0);
                e->k = VRELOCABLE;
                break;
            default:
                break;
        }
        {
            s32 temp = e->f;
            e->f = e->t;
            e->t = temp;
        }
    }
#else
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lcode", FUN_003b3d30);
#endif

    void FUN_003b3e08(FuncState* fs, expdesc* t, expdesc* k) {
        t->aux = luaK_exp2RK(fs, k);
        t->k = VINDEXED;
    }

    void FUN_003b3e40(FuncState* fs, UnOpr op, expdesc* e) {
        if (op == OPR_MINUS) {
            luaK_exp2val(fs, e);
            if (e->k == VK && ttisnumber(&fs->f->k[e->info])) {
                e->info = luaK_numberK(fs, -nvalue(&fs->f->k[e->info]));
            } else {
                luaK_exp2anyreg(fs, e);
                FUN_003b3078(fs, e);
                e->info = luaK_codeABC(fs, OP_UNM, 0, e->info, 0);
                e->k = VRELOCABLE;
            }
        } else {
            FUN_003b3d30(fs, e);
        }
    }

    void FUN_003b3f08(FuncState* fs, BinOpr op, expdesc* v) {
        switch (op) {
            case OPR_AND:
                luaK_goiftrue(fs, v);
                luaK_patchtohere(fs, v->t);
                v->t = NO_JUMP;
                break;
            case OPR_OR:
                luaK_goiffalse(fs, v);
                luaK_patchtohere(fs, v->f);
                v->f = NO_JUMP;
                break;
            case OPR_CONCAT:
                luaK_exp2nextreg(fs, v);
                break;
            default:
                luaK_exp2RK(fs, v);
                break;
        }
    }

    void FUN_003b3fc8(FuncState* fs, expdesc* res, BinOpr op, s32 o1, s32 o2) {
        if (op <= OPR_POW) {
            res->info = luaK_codeABC(fs, (OpCode)(op + OP_ADD), 0, o1, o2);
            res->k = VRELOCABLE;
        } else {
            s32 cond = 1;
            if (op >= OPR_GT) {
                s32 temp = o1;
                o1 = o2;
                o2 = temp;
            } else if (op == OPR_NE) {
                cond = 0;
            }
            res->info = FUN_003b2a80(fs, D_004BC680[op - OPR_NE], cond, o1, o2);
            res->k = VJMP;
        }
    }

    void FUN_003b4058(FuncState* fs, BinOpr op, expdesc* e1, expdesc* e2) {
        switch (op) {
            case OPR_AND:
                luaK_dischargevars(fs, e2);
                luaK_concat(fs, &e1->f, e2->f);
                e1->k = e2->k;
                e1->info = e2->info;
                e1->aux = e2->aux;
                e1->t = e2->t;
                break;
            case OPR_OR:
                luaK_dischargevars(fs, e2);
                luaK_concat(fs, &e1->t, e2->t);
                e1->k = e2->k;
                e1->info = e2->info;
                e1->aux = e2->aux;
                e1->f = e2->f;
                break;
            case OPR_CONCAT:
                luaK_exp2val(fs, e2);
                if (e2->k == VRELOCABLE && GET_OPCODE(fs->f->code[e2->info]) == OP_CONCAT) {
                    FUN_003b3078(fs, e1);
                    SETARG_B(fs->f->code[e2->info], e1->info);
                    e1->k = e2->k;
                    e1->info = e2->info;
                } else {
                    luaK_exp2nextreg(fs, e2);
                    FUN_003b3078(fs, e2);
                    FUN_003b3078(fs, e1);
                    e1->info = luaK_codeABC(fs, OP_CONCAT, 0, e1->info, e2->info);
                    e1->k = VRELOCABLE;
                }
                break;
            default: {
                s32 o1 = luaK_exp2RK(fs, e1);
                s32 o2 = luaK_exp2RK(fs, e2);
                FUN_003b3078(fs, e2);
                FUN_003b3078(fs, e1);
                FUN_003b3fc8(fs, e1, op, o1, o2);
                break;
            }
        }
    }

    void FUN_003b4298(FuncState* fs, s32 line) {
        fs->f->lineinfo[fs->pc - 1] = line;
    }

    s32 FUN_003b42b8(FuncState* fs, Instruction i, s32 line) {
        Proto* f = fs->f;
        FUN_003b2e48(fs);
        luaM_growvector(fs->L, f->code, fs->pc, f->sizecode, Instruction, MAX_INT, D_004BC698);
        f->code[fs->pc] = i;
        luaM_growvector(fs->L, f->lineinfo, fs->pc, f->sizelineinfo, s32, MAX_INT, D_004BC698);
        f->lineinfo[fs->pc] = line;
        return fs->pc++;
    }

    s32 FUN_003b43b0(FuncState* fs, OpCode o, s32 a, s32 b, s32 c) {
        return luaK_code(fs, CREATE_ABC(o, a, b, c), fs->ls->lastline);
    }

    s32 FUN_003b43f0(FuncState* fs, OpCode o, s32 a, u32 bc) {
        return luaK_code(fs, CREATE_ABx(o, a, bc), fs->ls->lastline);
    }
}
