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
        T *r = 0;
        T *p = (T *)Mem_New(0x60);
        if (p) {
            Bpt_Ctor((Bpt *)p);
            r = p;
        }
        g_Bpt = (Bpt *)r;
        Bpt_Init((Bpt *)r);
    }
}

void Bpt_Delete(void)
{
    if (g_Bpt) {
        g_Bpt->done = 1;
        g_Bpt = 0;
    }
}

void Bpt_Open(int p0, int p1)
{
    if (g_Bpt == 0) {
        return;
    }
    Bpt_Start((Bpt *)g_Bpt, p0, p1, p1);
}

void Bpt_IsDone(void)
{
    if (g_Bpt)
        Bpt_StartClose((Bpt *)g_Bpt);
}

void Bpt_Disable(void)
{
    if (g_Bpt)
        Bpt_Reset((Bpt *)g_Bpt);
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

void Bpt_Dtor(Bpt *bpt, int f)
{
    if (bpt) {
        bpt->vtable = Bpt_vtable;
        Task_Dtor((Task *)bpt, 0);
        if (f & 1)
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

void Bpt_Start(Bpt *bpt, unsigned int src, unsigned int param_3, int arg3)
{
    unsigned int uVar1;

    bpt->text = (void *)src;
    bpt->state = 0;
    bpt->alpha = 0;
    bpt->fadeFrame = 0;
    bpt->icon = param_3;
    uVar1 = Text_Parse((char *)src, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0, 0, 0, 0, 0, 10);
    bpt->tileCount = uVar1;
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

void Bpt_Update(Bpt *fade)
{
    switch (fade->state) {
    case 0: {
        int frame = ++fade->fadeFrame;
        int opacity = frame * 255 / 6;
        fade->alpha = opacity;
        if (frame >= 6) {
            fade->state = 1;
        }
        break;
    }
    case 1:
        break;
    case 2: {
        int frame = --fade->fadeFrame;
        int opacity = frame * 255 / 6;
        fade->alpha = opacity;
        if (frame <= 0) {
            Task_SetEnabled((Task *)fade, 0);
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
    int tex = -1;
    Image *im = 0;
    if (!((const char *)bpt->text) || Event_IsActive())
        return;
    if (!((*(int *)&g_GameState.flags) & GAME_FIELD_ACTIVE) || g_GameState.pauseMode != 0)
        return;
    Actor *actor = Actor_FindById(g_Save.playerId);
    if (actor && actor->action == 24)
        return;

    int w = TexBank_GetImage(0x1210000)->width - 5;
    w += TexBank_GetImage(0x1210001)->width * bpt->tileCount;
    Image *center = (Image *)TexBank_GetImage(0x1210002);
    w += center->width;
    w -= 5;
    w /= 2;
    float x = (float)(center->halfWidth - w + 240);
    float y = (float)(center->halfHeight + 192);
    Image *image = (Image *)TexBank_GetImage(0x1210000);
    Draw(bpt, 0x1210000, x, y);
    int off = (int)((float)image->width * 0.75f - 2.0f);
    im = (Image *)TexBank_GetImage(0x1210001);
    for (int i = 0; i < bpt->tileCount; i++) {
        Draw(bpt, 0x1210001, x + (float)off, y);
        off += im->width;
    }
    Image *right = (Image *)TexBank_GetImage(0x1210002);
    Draw(bpt, 0x1210002, (float)(off - w + right->halfWidth + 240), (float)(right->halfHeight + 192));
    Text_Draw(x + 20.0f, y + 5.0f, 1.0f, 1.0f, -1, -1, ((const char *)bpt->text), 0, (bpt->alpha << 24) | 0xD9FDFF, 0,
        0x200000, 0, 0, 0, 0);
    switch (bpt->icon) {
    case 0:
        tex = 0x1210003;
        break;
    case 1:
        tex = 0x1210004;
        break;
    case 2:
        tex = 0x1210005;
        break;
    }
    if (TexBank_GetImage(tex))
        Draw(bpt, tex, x + 42.0f, y - 8.0f);
}
