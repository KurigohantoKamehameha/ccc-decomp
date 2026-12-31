#include "game/addr.h"
#include "game/by_language.h"
#include "game/tex_ref.h"
#include "game/tex_bank_funcs.h"
#include "game/bpt.h"
#include "game/actor_funcs.h"
#include "game/bpt_funcs.h"
#include "game/bpt_globals.h"
#include "game/event_funcs.h"
#include "game/game_flags.h"
#include "game/mem_funcs.h"
#include "game/save.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/text_funcs.h"
#include "game/gfx_funcs.h"

struct T;

void Bpt_Create(void)
{
    if (!g_Bpt) {
        T *bpt = 0;
        T *created = (T *)Mem_New(0x60);
        if (created) {
            Bpt_Ctor((Bpt *)created);
            bpt = created;
        }
        g_Bpt = (Bpt *)bpt;
        Bpt_Init((Bpt *)bpt);
    }
}

void Bpt_Delete(void)
{
    if (g_Bpt) {
        g_Bpt->done = 1;
        g_Bpt = 0;
    }
}

void Bpt_Open(int text, int icon)
{
    if (g_Bpt == 0) {
        return;
    }
    Bpt_Start(g_Bpt, text, icon, icon);
}

void Bpt_Close(void)
{
    if (g_Bpt)
        Bpt_StartClose(g_Bpt);
}

void Bpt_Disable(void)
{
    if (g_Bpt)
        Bpt_Reset(g_Bpt);
}

extern "C" unsigned char Bpt_IsShown(void)
{
    if (g_Bpt == 0 || g_Bpt->state == 2)
        return 0;
    return Task_IsEnabled((Task *)g_Bpt);
}

void *Bpt_Ctor(Bpt *bpt)
{
    Task_Ctor((Task *)bpt, 0);
    bpt->vtable = &Bpt_vtable;
    return bpt;
}

void Bpt_Dtor(Bpt *bpt, int flags)
{
    if (bpt) {
        bpt->vtable = Bpt_vtable;
        Task_Dtor((Task *)bpt, 0);
        if (flags & 1)
            Mem_Free(bpt);
    }
}

void Bpt_Init(Bpt *bpt)
{
    bpt->state = 0;
    bpt->text = 0;
    bpt->icon = 2;
    Task_AddChild((Task *)g_RootTask, (Task *)bpt);
    Task_SetPriority((Task *)bpt, 7);
    Task_SetEnabled((Task *)bpt, 0);
}

void Bpt_Start(Bpt *bpt, UAddr text, unsigned int icon, int unused)
{
    unsigned int tiles;

    bpt->text = (void *)text;
    bpt->state = 0;
    bpt->alpha = 0;
    bpt->fadeFrame = 0;
    bpt->icon = icon;
    tiles = Text_Parse((char *)text, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0, 0, 0, 0, 0, 10);
    bpt->tileCount = tiles;
    Task_SetEnabled((Task *)bpt, 1);
}

void Bpt_StartClose(Bpt *bpt)
{
    bpt->state = 2;
}

void Bpt_Reset(Bpt *bpt)
{
    bpt->text = 0;
    Task_SetEnabled((Task *)bpt, 0);
}

void Bpt_Update(Bpt *bpt)
{
    switch (bpt->state) {
    case 0: {
        int frame = ++bpt->fadeFrame;
        int alpha = frame * 255 / 6;
        bpt->alpha = alpha;
        if (frame >= 6) {
            bpt->state = 1;
        }
        break;
    }
    case 1:
        break;
    case 2: {
        int frame = --bpt->fadeFrame;
        int alpha = frame * 255 / 6;
        bpt->alpha = alpha;
        if (frame <= 0) {
            Task_SetEnabled((Task *)bpt, 0);
        }
        break;
    }
    }
}

struct Image {
    int flags, width, height, halfWidth, halfHeight;
};

extern "C" {
}

inline void Draw(Bpt *s, int tex, float x, float y)
{
    Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, (s->alpha << 24) | 0xFFFFFF, 0, 0, tex, 0, 0);
}

void Bpt_Draw(Bpt *bpt)
{
    int icon = -1;
    Image *middle = 0;
    if (!(bpt->text) || Event_IsActive())
        return;
    if (!((g_GameState.flags) & GAME_FIELD_ACTIVE) || g_GameState.pauseMode != 0)
        return;
    Actor *actor = Actor_FindById(g_Save.playerId);
    if (actor && actor->action == 24)
        return;

    int halfWidth = TexBank_GetImage(0x1210000)->width - 5;
    halfWidth += BY_LANGUAGE(TexBank_GetImage(0x1210001)->width, ENGLISH_LETTER) * bpt->tileCount;
    Image *center = (Image *)TexBank_GetImage(0x1210002);
    halfWidth += center->width;
    halfWidth -= 5;
    halfWidth /= 2;
    float x = (float)(center->halfWidth - halfWidth + 240);
    float y = (float)(center->halfHeight + 192);
    Image *left = (Image *)TexBank_GetImage(0x1210000);
    Draw(bpt, 0x1210000, x, y);
    int offset = (int)((float)left->width * 0.75f - 2.0f);
    middle = (Image *)TexBank_GetImage(0x1210001);
    for (int i = 0; i < bpt->tileCount; i++) {
        Draw(bpt, 0x1210001, x + (float)offset, y);
        offset += BY_LANGUAGE(middle->width, ENGLISH_LETTER);
    }
    Image *right = (Image *)TexBank_GetImage(0x1210002);
    Draw(bpt, 0x1210002, (float)(offset - halfWidth + right->halfWidth + 240), (float)(right->halfHeight + 192));
    Text_Draw(x + 20.0f, y + 5.0f, 1.0f, 1.0f, -1, -1, ((const char *)bpt->text), 0, (bpt->alpha << 24) | 0xD9FDFF, 0,
        0x200000, 0, 0, 0, 0);
    switch (bpt->icon) {
    case 0:
        icon = 0x1210003;
        break;
    case 1:
        icon = 0x1210004;
        break;
    case 2:
        icon = 0x1210005;
        break;
    }
    if (TexBank_GetImage(icon))
        Draw(bpt, icon, x + 42.0f, y - 8.0f);
}
