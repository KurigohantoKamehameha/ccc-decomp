#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/enemy_id_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/number_funcs.h"
#include "game/surface_funcs.h"
#include "game/selection_parts.h"
#include "game/chunk_funcs.h"
#include "game/layout_globals.h"
#include "game/status_menu_globals.h"
#include "game/chara_ids.h"

extern "C" {
struct Surf {
    Pos2W pos;
    char p[0x10];
    int color;
    char q[0x10];
    int flags;
    char r[0x18];
};

struct Para {
    char p[0x48];
    int maxHp, maxMp, hp, mp, strength, endurance, agility, magic;
    short luck;
};

struct S {
    char p[0x50];
    char lay[0x630];
    Surf s680[5];
    char q[0x190];
    Surf s9A0, s9F0, sA40;
    char gA90[0x40], gAD0[0x4B0];
    char text[0x28];
    int shownPage;
};

extern int D_08A2E280;
extern Pos2W D_08A2E290;
extern int g_RankImages[9], g_ServantClassImages[1];
extern const char *g_StatusMenuStHpGage00Part, *g_StatusMenuSharNo0001Part, *g_StatusMenuSharNo0010Part,
    *g_StatusMenuSharNo0000Part, *g_StatusMenuStMpGage00Part, *g_StatusMenuSharNo0011Part, *g_StatusMenuSharNo0003Part,
    *g_StatusMenuSharNo0002Part, *g_StatusMenuStNo00Part, *g_StatusMenuIcon03Part, *g_StatusMenuFont03Part;
void Layout_GetPartPos(void *, int, Pos2W *);
LayoutColor Layout_GetPartColorNamed(void *, const char *);
void Gauge_SetPos(void *, Pos2W *);
void Gauge_SetColor(void *, LayoutColor);
void Gauge_SetRate(void *, float);
void Layout_DrawText(void *, Pos2W *, Pos2W *, const char *, int, int, int);
}

inline int Shade(LayoutColor &c)
{
    return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000);
}

inline unsigned int Clamp(int v, unsigned int lo, unsigned int hi)
{
    bool b = v < (int)lo;
    unsigned int r;
    if (b)
        r = lo;
    else {
        r = hi;
        r = r < (unsigned int)v ? r : v;
    }
    return r;
}

inline unsigned int Rank(int n)
{
    return Clamp(EnemyId_GetBand(n), 0, 8);
}

inline void SetA(Surf *s, int c)
{
    int k = s->color;
    s->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_DrawServantProfile(void *menu)
{
    S *o = (S *)menu;
    Save *g = &g_Save;
    StatusMenu_GetServantTextId((S *)menu, g->servantId, g->servantCostume);
    Para *t = &(*(Para *)&g->servantParam);
    if (!D_08A2E280) {
        D_08A2E280 = 1;
        D_08A2E290.x = 12.0f;
        D_08A2E290.y = 12.0f;
    }
    {
        int now = t->hp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuSharNo0001Part), &p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuSharNo0001Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, now, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuSharNo0010Part), &p);
            LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuSharNo0010Part);
            o->s9A0.pos = p;
            o->s9A0.color = c.word;
        }
        int max = t->maxHp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuSharNo0000Part), &p);
            p.x -= D_08A2E290.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuSharNo0000Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, max, 3, 1, c.word, 1, 15, 1, Shade(c));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuStHpGage00Part), &p);
        LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuStHpGage00Part);
        Gauge_SetPos(o->gA90, &p);
        Gauge_SetColor(o->gA90, c);
        float r;
        if (max <= 0)
            r = 0.0f;
        else
            r = (float)now / max;
        Gauge_SetRate(o->gA90, r);
    }
    {
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuSharNo0011Part), &p);
            o->s9F0.pos = p;
            LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuSharNo0011Part);
            o->s9F0.color = c.word;
        }
        int now = t->mp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuSharNo0003Part), &p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuSharNo0003Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, now, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        int max = t->maxMp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuSharNo0002Part), &p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuSharNo0002Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, max, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuStMpGage00Part), &p);
        LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuStMpGage00Part);
        Gauge_SetPos(o->gAD0, &p);
        Gauge_SetColor(o->gAD0, c);
        float r;
        if (max <= 0)
            r = 0.0f;
        else
            r = (float)now / max;
        Gauge_SetRate(o->gAD0, r);
    }
    {
        unsigned int k = Rank(t->strength);
        Surface_SetResource((Surface *)&o->s680[0], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(t->endurance);
        Surface_SetResource((Surface *)&o->s680[1], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(t->agility);
        Surface_SetResource((Surface *)&o->s680[2], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(t->magic);
        Surface_SetResource((Surface *)&o->s680[3], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(t->luck);
        Surface_SetResource((Surface *)&o->s680[4], g_RankImages[k]);
    }
    {
        Pos2W u;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuStNo00Part), &p);
        p.y += 2.0f;
        LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuStNo00Part);
        LayoutColor d = c;
        if (d.rgba[3] > 0x96)
            d.rgba[3] = 0x96;
        Pos2W z(12.0f, 12.0f);
        p.x -= z.x * 1.5f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, t->strength, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, t->endurance, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, t->agility, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, t->magic, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, t->luck, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuIcon03Part), &p);
        LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuIcon03Part);
        o->sA40.pos = p;
        SetA(&o->sA40, c.word);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, (int)g_StatusMenuFont03Part), &p);
        LayoutColor c = Layout_GetPartColorNamed(o->lay, g_StatusMenuFont03Part);
        c.rgba[0] = 0xF0;
        c.rgba[1] = 0xF0;
        c.rgba[2] = 0xF0;
        int id = -1;
        if (o->shownPage == 0) {
            switch (g->playerId) {
            case 0:
                id = g->playerOutfit + 0x64;
                break;
            case 1:
                id = g->playerOutfit + 0x68;
                break;
            }
        } else if (o->shownPage == 1) {
            switch (g->servantId) {
            case CHARA_SABER:
                id = g->servantCostume;
                break;
            case CHARA_ARCHER:
                id = g->servantCostume + 5;
                break;
            case CHARA_CASTER:
                id = g->servantCostume + 10;
                break;
            case CHARA_GILGAMESH:
                id = g->servantCostume + 15;
                break;
            case CHARA_ELIZABETH_PARTNER:
                id = 20;
                break;
            }
        }
        const char *text = (const char *)Chunk_Find(o->text, id);
        if (text)
            Layout_DrawText(o->lay, &p, (Pos2W *)&g_LayoutTextScale, text, c.word, 16, 3);
    }
}
