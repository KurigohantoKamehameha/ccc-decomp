#include "game/hunting_hud.h"
#include "game/hunting_hud_funcs.h"
#include "game/hunting_hud_globals.h"
#include "game/mem_funcs.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

struct C : Task {
    int f48;
};

void HuntingHud_Close(void)
{
    if (((C *)g_HuntingHud)) {
        TexBank_Free(0x100);
        delete ((C *)g_HuntingHud);
        g_HuntingHud = 0;
    }
}

void HuntingHud_Show(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags | 0x2);
}

void HuntingHud_Hide(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags & -3);
}

void HuntingHud_ClearHidden(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags & -5);
}

void HuntingHud_SetHidden(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags | 0x4);
}

HuntingHud *HuntingHud_Ctor(HuntingHud *huntingHud)
{
    Task_Ctor((Task *)huntingHud, 0);
    huntingHud->vtable = HuntingHud_vtable;
    huntingHud->flags = 0;
    return huntingHud;
}

void HuntingHud_Dtor(HuntingHud *huntingHud, int f)
{
    if (huntingHud) {
        huntingHud->vtable = HuntingHud_vtable;
        Task_Dtor((Task *)huntingHud, 0);
        if (f & 1)
            Mem_Free(huntingHud);
    }
}

void HuntingHud_Start(int p0)
{
    Task_AddChild((Task *)g_RootTask, (Task *)p0);
    Task_SetPriority((Task *)p0, 0x7);
}

void HuntingHud_UpdateStub(void)
{
}

void HuntingHud_Draw(int a, int b, int c, int d)
{
    HuntingHud_DrawCounts((HuntingHud *)a, b, c, d);
}
