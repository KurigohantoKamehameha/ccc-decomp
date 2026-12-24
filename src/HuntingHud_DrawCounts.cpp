#include "game/tex_ref.h"
#include "game/save.h"
#include "game/hunting_hud.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/hunting_hud_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern GameState g_GameState;
extern const int D_089BBFF0[1], D_089BBFF4[1];
extern const char D_089BC01C[1], D_089BC024[1];
#define SP(c, u, v, id, l, p, x, y, sx, sy, r) x, y, sx, sy, r, c, u, v, id, l, p
void Gfx_DrawSprite(SP(int, int, int, int, int, int, float, float, float, float, float));
#define PT(c, u, v, id, l, p, x, y, sx, sy, r) x, y, sx, sy, r, c, u, v, id, l, p
int GfxCmd_PushSprite(PT(int, int, int, int, int, int, float, float, float, float, float));
int Var_Get(int);
}

static inline int Kind()
{
    for (unsigned int i = 0; i < 1; i++)
        if (D_089BBFF0[i] != -1 && D_089BBFF0[i] == g_GameState.area)
            return 1;
    for (unsigned int k = 0; k < 1; k++)
        if (D_089BBFF4[k] != -1 && D_089BBFF4[k] == g_GameState.area)
            return 2;
    return 0;
}

static inline int Hp(int kind)
{
    Actor *a = Actor_FindByKind(kind);
    int hp = 0;
    if (a)
        hp = a->treasureCount;
    return hp;
}

static inline void Digits(TexRef *im, char *buf, int x, int y, int color, int n)
{
    sprintf(buf, D_089BC024, n);
    GfxCmd_PushSprite(
        PT(color, 0, 0, 0x1000002 + (buf[0] - '0'), 0, 0, im->halfWidth + x, im->halfHeight + y, 1.0f, 1.0f, 0.0f));
    GfxCmd_PushSprite(PT(
        color, 0, 0, 0x1000002 + (buf[1] - '0'), 0, 0, im->halfWidth + (x + 10), im->halfHeight + y, 1.0f, 1.0f, 0.0f));
}

static inline int Num0()
{
    if (Kind() == 2)
        return ActorMgr_CountByName(D_089BC01C);
    return FieldObj_CountByFlags(0x1000, 0x1010020);
}

static inline int Num1()
{
    if (Kind() == 2)
        return 0;
    return Hp(0);
}

static inline int Num2()
{
    if (Kind() == 2)
        return Var_Get(0x31);
    return Hp(2);
}

void HuntingHud_DrawCounts(HuntingHud *huntingHud, int arg1, int arg2, int arg3)
{
    if (!(huntingHud->flags & 2))
        return;
    if (huntingHud->flags & 4)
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
        Digits(im, buf, 248, 8, -1, Num0());
        Digits(im, buf, 214, 21, 0xFFE2AA6B, Num1());
        Digits(im, buf, 248, 21, 0xFF8585EC, Num2());
    }
}
