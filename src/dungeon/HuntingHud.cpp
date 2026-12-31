#include "game/addr.h"
#include "game/hunting_hud.h"
#include "game/actor_funcs.h"
#include "game/event_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/game_flags.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/hunting_hud_funcs.h"
#include "game/hunting_hud_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/save.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/var_funcs.h"

struct C : Task {
    int f48;
};

void HuntingHud_Close(void)
{
    if (g_HuntingHud) {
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
    g_HuntingHud->flags = (g_HuntingHud->flags | HUNTING_HUD_SHOWN);
}

void HuntingHud_Hide(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags & ~HUNTING_HUD_SHOWN);
}

void HuntingHud_ClearHidden(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags & ~HUNTING_HUD_SUSPENDED);
}

void HuntingHud_SetHidden(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags | HUNTING_HUD_SUSPENDED);
}

HuntingHud *HuntingHud_Ctor(HuntingHud *huntingHud)
{
    Task_Ctor((Task *)huntingHud, 0);
    huntingHud->vtable = HuntingHud_vtable;
    huntingHud->flags = 0;
    return huntingHud;
}

void HuntingHud_Dtor(HuntingHud *huntingHud, int flags)
{
    if (huntingHud) {
        huntingHud->vtable = HuntingHud_vtable;
        Task_Dtor((Task *)huntingHud, 0);
        if (flags & 1)
            Mem_Free(huntingHud);
    }
}

void HuntingHud_Start(HuntingHud *hud)
{
    Task_AddChild(g_RootTask, (Task *)hud);
    Task_SetPriority((Task *)hud, 7);
}

void HuntingHud_UpdateStub(void)
{
}

void HuntingHud_Draw(Addr hud, int x, int y, int alpha)
{
    HuntingHud_DrawCounts((HuntingHud *)hud, x, y, alpha);
}

#define SP(c, u, v, id, l, p, x, y, sx, sy, r) x, y, sx, sy, r, c, u, v, id, l, p
#define PT(c, u, v, id, l, p, x, y, sx, sy, r) x, y, sx, sy, r, c, u, v, id, l, p

static inline int HuntingKind()
{
    for (unsigned int i = 0; i < 1; i++)
        if (g_HuntingAreas[i] != -1 && g_HuntingAreas[i] == g_GameState.area)
            return 1;
    for (unsigned int k = 0; k < 1; k++)
        if (g_HuntingAreas2[k] != -1 && g_HuntingAreas2[k] == g_GameState.area)
            return 2;
    return 0;
}

static inline int TreasureCountOf(int kind)
{
    Actor *actor = Actor_FindByKind(kind);
    int hp = 0;
    if (actor)
        hp = actor->treasureCount;
    return hp;
}

static inline void Digits(TexRef *texRef, char *buf, int x, int y, int color, int n)
{
    sprintf(buf, "%02d", n);
    GfxCmd_PushSprite(PT(color, 0, 0, 0x1000002 + (buf[0] - '0'), 0, 0, texRef->halfWidth + x, texRef->halfHeight + y,
        1.0f, 1.0f, 0.0f));
    GfxCmd_PushSprite(PT(color, 0, 0, 0x1000002 + (buf[1] - '0'), 0, 0, texRef->halfWidth + (x + 10),
        texRef->halfHeight + y, 1.0f, 1.0f, 0.0f));
}

static inline int RemainingCount()
{
    if (HuntingKind() == 2)
        return ActorMgr_CountByName("hunt_e");
    return FieldObj_CountByFlags(FIELD_OBJ_TREASURE, 0x1010020);
}

static inline int PlayerCount()
{
    if (HuntingKind() == 2)
        return 0;
    return TreasureCountOf(0);
}

static inline int RivalCount()
{
    if (HuntingKind() == 2)
        return Var_Get(0x31);
    return TreasureCountOf(2);
}

void HuntingHud_DrawCounts(HuntingHud *huntingHud, int unused, int unused2, int unused3)
{
    if (!(huntingHud->flags & HUNTING_HUD_SHOWN))
        return;
    if (huntingHud->flags & HUNTING_HUD_SUSPENDED)
        return;
    if (Event_IsActive())
        return;
    if (!(((int)g_GameState.flags) & GAME_FIELD_ACTIVE))
        return;
    TexRef *im = TexBank_GetImage(0x1000000);
    if (im)
        Gfx_DrawSprite(
            SP(0xC8FFFFFF, 0, 0, 0x1000000, 0, 0, im->halfWidth + 183, im->halfHeight + 5, 1.0f, 1.0f, 0.0f));
    im = TexBank_GetImage(0x1000001);
    if (im)
        Gfx_DrawSprite(
            SP(0xC8FFFFFF, 0, 0, 0x1000001, 0, 0, im->halfWidth + 213, im->halfHeight + 8, 1.0f, 1.0f, 0.0f));
    im = TexBank_GetImage(0x1000002);
    if (im) {
        char buf[4];
        Digits(im, buf, 248, 8, -1, RemainingCount());
        Digits(im, buf, 214, 21, 0xFFE2AA6B, PlayerCount());
        Digits(im, buf, 248, 21, 0xFF8585EC, RivalCount());
    }
}
