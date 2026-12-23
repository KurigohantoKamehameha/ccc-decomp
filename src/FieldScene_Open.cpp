#include "game/funcs.h"
#include "game/save.h"

extern "C" char D_08A20338[];
struct T;
extern "C" void ScriptTask_Ctor(T *, int, int, int);
extern "C" void ScriptTask_LoadFile(T *, char *);
struct T {
    char pad[0x140];
    T(int a, int b, int c) { ScriptTask_Ctor(this, a, b, c); }
    static void *operator new(unsigned int n) { return Mem_New(n); }
};
struct O { char pad[0x78]; T *f78; };
extern "C" void FieldScene_Open(O *o)
{
    g_GameState.f18 = g_GameState.f8 != -1 ? g_GameState.f8 : 0x47;
    T *t = new T(0x20, 1, 1);
    o->f78 = t;
    if (t) ScriptTask_LoadFile(t, D_08A20338);
}
