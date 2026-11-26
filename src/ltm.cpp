#include "lua_core.h"

extern "C" {
    extern const TObject D_004A7360;
    const TObject* FUN_00243158(Table* t, const TString* key);

    const TObject* FUN_003fa130(Table* events, TMS event, TString* ename) {
        const TObject* tm = FUN_00243158(events, ename);
        if (ttisnil(tm)) {
            events->flags |= (lu_byte)(1u << event);
            return NULL;
        }
        else
            return tm;
    }

    const TObject* FUN_003fa190(lua_State* L, const TObject* o, TMS event) {
        TString* ename = G(L)->tmname[event];
        switch (ttype(o)) {
            case LUA_TTABLE:
                return FUN_00243158(hvalue(o)->metatable, ename);
            case LUA_TUSERDATA:
                return FUN_00243158(uvalue(o)->metatable, ename);
            default:
                return &D_004A7360;
        }
    }
}
