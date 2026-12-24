#include "game/funcs.h"
#include "game/save.h"
#include "game/field_scene.h"
extern "C" char D_08A20338[];
struct T;
extern "C" void ScriptTask_Ctor(T *, int, int, int);
extern "C" void ScriptTask_LoadFile(T *, char *);

struct T {
    char pad[0x140];

    T(int a, int b, int c) { ScriptTask_Ctor(this, a, b, c); }

    static void *operator new(unsigned int n) { return Mem_New(n); }
};

extern "C" void FieldScene_Open(FieldScene *fieldScene)
{
    g_GameState.startArea = g_GameState.nextArea != -1 ? g_GameState.nextArea : 0x47;
    T *t = new T(0x20, 1, 1);
    fieldScene->screenTask = t;
    if (t)
        ScriptTask_LoadFile(t, D_08A20338);
}
