#include "game/save.h"
#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_task_funcs.h"
extern "C" char D_08A20338[];
struct T;

struct T {
    char pad[0x140];

    T(int a, int b, int c) { ScriptTask_Ctor((ScriptTask *)this, a, b, c); }

    static void *operator new(unsigned int n) { return Mem_New(n); }
};

void FieldScene_Open(FieldScene *fieldScene)
{
    g_GameState.startArea = g_GameState.nextArea != -1 ? g_GameState.nextArea : 0x47;
    T *t = new T(0x20, 1, 1);
    fieldScene->screenTask = t;
    if (t)
        ScriptTask_LoadFile((ScriptTask *)t, D_08A20338);
}
