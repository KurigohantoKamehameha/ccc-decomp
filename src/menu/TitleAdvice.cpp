#include "game/ref.h"
#include "game/addr.h"
#include "game/mob.h"
#include "game/title_advice.h"
#include "game/advice_funcs.h"
#include "game/layout_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/pad.h"
#include "game/pak_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/title_advice_funcs.h"
#include "game/title_advice_globals.h"

void TitleAdvice_Open(void)
{
    if (g_TitleAdvice != 0) {
        return;
    }
    Addr result = (Addr)Mem_New(0x58);
    if (result == 0) {
        return;
    }
    TitleAdvice_Ctor((TitleAdvice *)result);
}

int TitleAdvice_IsOpen(void)
{
    return g_TitleAdvice != 0;
}

void *TitleAdvice_Ctor(TitleAdvice *advice)
{
    Task_Ctor((Task *)advice, 0);
    advice->vtable = &TitleAdvice_vtable;
    advice->mob = 0;
    advice->stepFrames = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)advice);
    TitleAdvice_Start(advice);
    g_TitleAdvice = advice;
    return advice;
}

void TitleAdvice_Dtor(TitleAdvice *advice, int flags)
{
    if (advice) {
        advice->vtable = TitleAdvice_vtable;
        Advice_Unload((Advice *)advice);
        g_TitleAdvice = 0;
        Task_Dtor((Task *)advice, 0);
        if (flags & 1)
            Mem_Free(advice);
    }
}

void TitleAdvice_Start(TitleAdvice *advice)
{
    advice->state = 0;
    advice->step = 0xA;
    LoadScreen_SetMode(1);
}

struct B {
    int x;
    REF(void) p;
};

void TitleAdvice_Draw(TitleAdvice *advice)
{
    if (advice->state == 10)
        Mob_Draw((Script *)(((struct B *)AS_POINTER(advice->mob))->p), 0.0f, 0.0f, 0);
}

struct Animation {
    unsigned int flags;
    REF(void) layout;
};

static inline bool IsCirclePressed()
{
    return g_Pad.btn[PAD_CIRCLE].pressed == PAD_PRESSED;
}

void TitleAdvice_Update(TitleAdvice *advice)
{
    switch (advice->state) {
    case 0:
        if (Pak_PendingCount())
            break;
        Advice_LoadAssets((Advice *)advice);
        advice->state = 10;
    case 10:
        switch (advice->step) {
        case 10:
            Mob_Play((Mob *)((Animation *)AS_POINTER(advice->mob)), -1, 0, 0);
            advice->step = 11;
            break;
        case 11:
            if (((Animation *)AS_POINTER(advice->mob))->flags & MOB_ENDED)
                advice->step = 12;
            break;
        case 12:
            ++advice->stepFrames;
            if (IsCirclePressed() || advice->stepFrames == 90) {
                Mob_Play((Mob *)((Animation *)AS_POINTER(advice->mob)), -1, 1, 0);
                advice->step = 13;
            }
            break;
        case 13:
            if (((Animation *)AS_POINTER(advice->mob))->flags & MOB_ENDED) {
                Mob_Play((Mob *)((Animation *)AS_POINTER(advice->mob)), -1, 2, 0);
                advice->step = 14;
            }
            break;
        case 14:
            if (((Animation *)AS_POINTER(advice->mob))->flags & MOB_ENDED) {
                advice->step = 15;
                advice->stepFrames = 0;
            }
            break;
        case 15:
            ++advice->stepFrames;
            if (IsCirclePressed() || advice->stepFrames == 90) {
                Mob_Play((Mob *)((Animation *)AS_POINTER(advice->mob)), -1, 3, 0);
                advice->step = 16;
            }
            break;
        case 16:
            if (((Animation *)AS_POINTER(advice->mob))->flags & MOB_ENDED) {
                advice->done = 1;
                advice->state = 20;
                return;
            }
            break;
        }
        Mob_Update((Mob *)((Animation *)AS_POINTER(advice->mob)));
        Mob_UpdateParts((MobLayout *)(((Animation *)AS_POINTER(advice->mob))->layout), 0, 0, 0);
        break;
    }
}
