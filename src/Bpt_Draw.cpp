#include "game/actor_funcs.h"
#include "game/bpt.h"
#include "game/save.h"
#include "game/game_flags.h"

struct Image {
    int flags, width, height, halfWidth, halfHeight;
};

extern "C" {
bool Event_IsActive(void);
Image *TexBank_GetImage(int);
void Gfx_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int);
void Text_Draw(
    float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);
}

inline void Draw(Bpt *s, int tex, float x, float y)
{
    Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, (s->alpha << 24) | 0xFFFFFF, 0, 0, tex, 0, 0);
}

extern "C" void Bpt_Draw(Bpt *bpt)
{
    int tex = -1;
    Image *im = 0;
    if (!((const char *)bpt->text) || Event_IsActive())
        return;
    if (!((*(int *)&g_GameState.flags) & GAME_FIELD_ACTIVE) || g_GameState.pauseMode != 0)
        return;
    Actor *a = Actor_FindById(g_Save.playerId);
    if (a && a->action == 24)
        return;

    int w = TexBank_GetImage(0x1210000)->width - 5;
    w += TexBank_GetImage(0x1210001)->width * bpt->tileCount;
    Image *c = TexBank_GetImage(0x1210002);
    w += c->width;
    w -= 5;
    w /= 2;
    float x = (float)(c->halfWidth - w + 240);
    float y = (float)(c->halfHeight + 192);
    Image *p = TexBank_GetImage(0x1210000);
    Draw(bpt, 0x1210000, x, y);
    int off = (int)((float)p->width * 0.75f - 2.0f);
    im = TexBank_GetImage(0x1210001);
    for (int i = 0; i < bpt->tileCount; i++) {
        Draw(bpt, 0x1210001, x + (float)off, y);
        off += im->width;
    }
    Image *r = TexBank_GetImage(0x1210002);
    Draw(bpt, 0x1210002, (float)(off - w + r->halfWidth + 240), (float)(r->halfHeight + 192));
    Text_Draw(x + 20.0f, y + 5.0f, -1, -1, ((const char *)bpt->text), 0, (bpt->alpha << 24) | 0xD9FDFF, 1.0f, 1.0f, 0,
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
