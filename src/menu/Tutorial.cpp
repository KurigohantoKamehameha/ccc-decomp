#include "game/tutorial.h"
#include "game/battle_hud_funcs.h"
#include "game/game_state_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/pad.h"
#include "game/pak_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"
#include "game/tutorial_funcs.h"
#include "game/tutorial_globals.h"

extern "C" {
extern char s_pack_tutorial_s[1];
extern const char s_interface_tutorial_tutorial_s_txb[1];
}

int Tutorial_IsOpen(void)
{
    return g_Tutorial != 0;
}

int Tutorial_IsLoaded(void)
{
    if (g_Tutorial != 0) {
        int result = Tutorial_IsReady(g_Tutorial);
        return (result & 0xFF);
    }
    return 1;
}

void Tutorial_Open(int kind)
{
    int tutorial = (int)Mem_New(0x6C);
    if (tutorial == 0) {
        return;
    }
    Tutorial_Ctor((Tutorial *)tutorial, kind);
}

void Tutorial_RequestPack(int i)
{
    char buf[256];
    sprintf(buf, s_pack_tutorial_s, g_TutorialNames[i]);
    Pak_Request(buf, 0x400, -1, 0, 0);
}

void *Tutorial_Ctor(Tutorial *tutorial, int page)
{
    Task_Ctor((Task *)tutorial, 0);
    tutorial->vtable = &Tutorial_vtable;
    tutorial->tutorialId = -1;
    tutorial->page = 0;
    tutorial->pageCount = 0;
    tutorial->fadeMode = 0;
    tutorial->fadeColor = 0;
    g_Tutorial = tutorial;
    Task_AddChild((Task *)g_RootTask, (Task *)tutorial);
    Task_SetPriority((Task *)tutorial, 0);
    Tutorial_SetPage(tutorial, page);
    return tutorial;
}

void Tutorial_Dtor(Tutorial *tutorial, int f)
{
    if (tutorial) {
        tutorial->vtable = Tutorial_vtable;
        Tutorial_Unload(tutorial);
        g_Tutorial = 0;
        Task_Dtor((Task *)tutorial, 0);
        if (f & 1)
            Mem_Free(tutorial);
    }
}

void Tutorial_Draw(Tutorial *state)
{
    int stage = state->state;
    if (stage != 7) {
        int low = stage < 3;
        int mode = state->fadeMode;
        int overlay = 2;

        if (!low && stage < 6) {
            int asset = state->page;
            int drawMode = mode;
            int id = asset | 0x13A0000;
            int color = state->fadeColor;
            unsigned char alpha = color >> 24;
            unsigned int opacity = alpha & 0xFF;
            if (overlay == drawMode) {
                opacity = 255;
            }
            Gfx_DrawSprite(240.0f, 136.0f, 1.0f, 1.0f, 0.0f, (opacity << 24) | 0xFFFFFFu, 0, 0, id, 0, 15);
            mode = state->fadeMode;
        }
        if (mode == overlay) {
            BattleHud_FillRect(state->fadeColor, -1, 0, 15, 0.0f, 0.0f, 480.0f, 272.0f);
        }
    }
}

int Tutorial_IsReady(Tutorial *tutorial)
{
    if (tutorial->state != 4) {
        return 0;
    }
    return 1;
}

void Tutorial_SetPage(Tutorial *tutorial, int page)
{
    int p = page;
    tutorial->tutorialId = page;
    if (page < 0 || (int)p > 72) {
        tutorial->state = 7;
    } else {
        tutorial->state = 0;
        Tutorial_LoadPack(tutorial, p);
    }
}

void Tutorial_Unload(Tutorial *tutorial)
{
    TexBank_Free(0x13A);
    ObjFile_ReleaseByFlags(0x400, 0);
}

void Tutorial_LoadPack(Tutorial *tutorial, int id)
{
    char path[256];
    int one = 1;
    int missing;
    tutorial->state = one;
    sprintf(path, s_pack_tutorial_s, g_TutorialNames[id]);
    missing = -1;
    Pak_Request(path, 0x400, -1, 0, 0);
    tutorial->fadeMode = one;
    tutorial->fadeColor = 0;
    tutorial->fadeTime = 0;
    tutorial->fadeFrom = 0;
    tutorial->fadeTo = missing;
    if (tutorial->tutorialId != 0x1F)
        LoadScreen_SetMode(1);
}

inline bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline int Clamp(const int &value, const int &low, const int &high)
{
    return value < low ? low : high < value ? high : value;
}

inline int LerpColor(const int &from, const int &to, int steps, int step)
{
    unsigned char red = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)steps * step;
    unsigned char green = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)steps * step;
    unsigned char blue = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)steps * step;
    unsigned char alpha = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)steps * step;
    return (alpha << 24 | blue << 16) | (green << 8 | red);
}

void Tutorial_Update(Tutorial *tutorial)
{
    if (tutorial->state == 7) {
        tutorial->done = 1;
        return;
    }
    switch (tutorial->state) {
    case 1:
        if (Tutorial_LoadAssets(tutorial)) {
            tutorial->fadeMode = 1;
            tutorial->fadeColor = 0;
            tutorial->fadeTime = 0;
            tutorial->fadeFrom = 0;
            tutorial->fadeTo = -1;
            tutorial->state = 3;
            if (tutorial->tutorialId != 31)
                GameState_Set(1);
        }
        break;
    case 3:
        if (tutorial->fadeTime >= 10) {
            tutorial->state = 4;
            tutorial->fadeMode = 0;
        }
        break;
    case 4:
        if (IsPressed(9)) {
            if (tutorial->tutorialId != 31)
                Play(3, false);
            if (++tutorial->page >= tutorial->pageCount) {
                tutorial->state = 5;
                tutorial->page = tutorial->pageCount - 1;
                tutorial->fadeMode = 1;
                tutorial->fadeColor = 0;
                tutorial->fadeTime = 0;
                if (tutorial->tutorialId == 31) {
                    tutorial->fadeMode = 2;
                    tutorial->fadeFrom = 0;
                    tutorial->fadeTo = 0xFF000000;
                } else {
                    tutorial->fadeFrom = -1;
                    tutorial->fadeTo = 0xFFFFFF;
                }
            }
        } else if (IsPressed(10) && tutorial->tutorialId != 31) {
            if (tutorial->page > 0) {
                tutorial->page--;
                Play(5, false);
            }
        }
        break;
    case 5:
        if (tutorial->fadeTime >= 10) {
            tutorial->state = 7;
            if (tutorial->tutorialId != 31)
                GameState_Set(0);
            else if (tutorial->tutorialId == 31)
                ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        break;
    }
    if (tutorial->fadeMode) {
        tutorial->fadeTime++;
        tutorial->fadeTime = Clamp(tutorial->fadeTime, 0, 10);
        tutorial->fadeColor = LerpColor(tutorial->fadeFrom, tutorial->fadeTo, 10, tutorial->fadeTime);
    }
}

int Tutorial_LoadAssets(Tutorial *self)
{
    char path[256];
    if (Pak_PendingCount() == 0) {
        sprintf(path, s_interface_tutorial_tutorial_s_txb, g_TutorialNames[self->tutorialId]);
        TexBank_Load(path, 0x13A, 0);
        self->pageCount = (int)PackFile_GetCount((ObjFilePack *)(TexBank_Get(0x13A)->file));
        LoadScreen_SetMode(0);
        return 1;
    }
    return 0;
}
