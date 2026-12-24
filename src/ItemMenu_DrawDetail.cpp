#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"

extern "C" {
extern unsigned int g_SurfaceHidden;
void Surface_SetResource(void *, int);
}

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

struct Surface {
    char p[0x20];
    Color col;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void SetRes(int r) { Surface_SetResource(this, r); }

    void Show() { flags &= ~g_SurfaceHidden; }

    void Hide() { flags |= g_SurfaceHidden; }
};

struct Pair {
    Surface frame, icon;
};

struct Eq {
    char p[0x64];
    char a[0x30], b[0x30], c[0x30];
};

struct It {
    char p[0x58];
    char a[0x30], b[0x30];
};

struct Data {
    int a, b, c, d, e, f;
    bool g;
};

struct S {
    char p[0x50];
    char l50[0x7E0];
    Pair pr[2];
    char x[0x130];
    Data d;
    int tab, helpTab;
};

extern "C" {
void Surface_SetResource(void *, int);
char *ItemMenu_GetEquipAt(S *, int, int *);
char *ItemMenu_GetItemAt(S *, int, int *);
void Equip_GetSkillIcons(char *, int, int *, int *);
void Equip_GetEffectIcons(char *, int, int *, int *);
extern const char *g_ItemMenuFont01Part, *g_ItemMenuFont02Part, *g_ItemMenuMpNoPart, *g_ItemMenuItemHelp00Part;
extern const Vec2 g_LayoutTextScale;
void Layout_DrawTextNamed(
    void *, const char *, const Vec2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned int);
const char *Command_FormatBoostMp(char *);
void Equip_FormatEffectText(char *, const char **, int *, int *);
void Equip_GetSkillTexts(char *, const char **, int *, int *);
const char *Equip_GetSkillName(char *);
int Equip_GetSkillData08(char *);
int ItemMenu_CountEquips(S *);
int ItemMenu_CountItems(S *);
extern unsigned int g_SurfaceHidden;
void Layout_ShowPart(void *, int, bool);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2 *);
Color Layout_GetPartColorNamed(void *, const char *);
extern char g_ItemDetailMpText[0x40];
extern const char s_fmt_02d_2[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void Layout_DrawText(void *, const Pos2 *, const Vec2 *, const char *, int, int, int);
void Layout_SetPartNamed(void *, const char *, int);
}

inline int Res(int m)
{
    int r = -1;
    if (m == 0)
        r = 0x1340011;
    else if (m == 1)
        r = 0x1340012;
    return r;
}

extern "C" void ItemMenu_DrawDetail(S *s)
{
    Data *d = &s->d;
    Pos2 pos;
    Pos2 *pp = &pos;
    int x, y;
    x = s->tab == 0 ? d->a : d->c;
    y = s->tab == 0 ? d->b : d->d;
    int idx = x + y;
    if (s->tab == 0) {
        for (int i = 0; i < 2; i++)
            Surface_SetResource(&s->pr[i].icon, -1);
    } else {
        int e = 0;
        char *h = ItemMenu_GetEquipAt(s, idx, &e);
        int a = -1, b = -1;
        Equip_GetSkillIcons(h, s->helpTab, &a, &b);
        Surface_SetResource(&s->pr[0].icon, a);
        Surface_SetResource(&s->pr[1].icon, b);
    }
    int mp = 0;
    pos.x = -8.0f;
    pos.y = 0.0f;
    if (s->tab == 0) {
        int e = 0;
        char *h = ItemMenu_GetItemAt(s, idx, &e);
        if (h) {
            if (s->helpTab == 0)
                Layout_DrawTextNamed(
                    s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, ((Eq *)h)->a, &pos, 16, 3, -1, 0);
            else {
                const char *t1 = h + 0x94;
                h += 0xC4;
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t1, &pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, h, &pos, 16, 3, -1, 0);
            }
        }
        mp = -1;
    } else {
        int e = 0;
        char *h = ItemMenu_GetEquipAt(s, idx, &e);
        if (h) {
            if (s->helpTab == 0) {
                const char *t = Command_FormatBoostMp(h);
                const char *u = 0;
                int v = 0, w = 0;
                Equip_FormatEffectText(h, &u, &v, &w);
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t, &pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont02Part, &g_LayoutTextScale, u, &pos, 16, 3, -1, 0);
                pos.y = 21.0f;
                t = Equip_GetSkillName(h);
                Equip_GetSkillTexts(h, &u, &v, &w);
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t, &pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont02Part, &g_LayoutTextScale, u, &pos, 16, 3, -1, 0);
            } else {
                const char *t2 = h + 0x58, *t3 = h + 0x88;
                Layout_DrawTextNamed(
                    s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, ((It *)h)->a, &pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(s->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t3, &pos, 16, 3, -1, 0);
            }
            if (s->helpTab == 0)
                mp = Equip_GetSkillData08(h);
        }
        if (ItemMenu_CountEquips(s) <= 0)
            mp = -1;
    }
    if (mp < 0) {
        Layout_ShowPart(s->l50, 0x1B, false);
        for (int i = 0; i < 2; i++)
            s->pr[i].frame.Hide();
        if (s->tab == 0 && ItemMenu_CountItems(s) > 0) {
            s->pr[0].frame.SetRes(Res(s->helpTab));
            s->pr[0].frame.flags &= ~g_SurfaceHidden;
        }
    } else {
        for (int i = 0; i < 2; i++) {
            s->pr[i].frame.Show();
            if (s->tab == 0)
                s->pr[i].frame.SetRes(Res(s->helpTab));
        }
        if (s->tab == 1) {
            int j = d->c + d->d;
            int e = 0;
            char *h = ItemMenu_GetEquipAt(s, j, &e);
            int a = -1, b = -1;
            Equip_GetEffectIcons(h, s->helpTab, &a, &b);
            if (s->helpTab == 1) {
                Surface_SetResource(&s->pr[0].frame, a);
                Surface_SetResource(&s->pr[1].frame, b);
            } else {
                Surface_SetResource(&s->pr[0].frame, b);
                Surface_SetResource(&s->pr[1].frame, a);
            }
        }
        if (s->helpTab == 0 && s->pr[1].icon.image >= 0) {
            Layout_ShowPart(s->l50, 0x1B, true);
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(s->l50, Layout_FindPart(s->l50, g_ItemMenuMpNoPart), &p);
            p.x -= g_LayoutTextScale.x * 0.5f;
            p.y += g_LayoutTextScale.y * 0.75f;
            Color c = Layout_GetPartColorNamed(s->l50, g_ItemMenuMpNoPart);
            memset(g_ItemDetailMpText, 0, 0x40);
            sprintf(g_ItemDetailMpText, s_fmt_02d_2, mp);
            Layout_DrawText(s->l50, &p, &g_LayoutTextScale, g_ItemDetailMpText, c.v, 16, 3);
        } else
            Layout_ShowPart(s->l50, 0x1B, false);
    }
    if (s->helpTab == 0)
        Layout_SetPartNamed(s->l50, g_ItemMenuItemHelp00Part, 0x1350005);
    else if (s->helpTab == 1)
        Layout_SetPartNamed(s->l50, g_ItemMenuItemHelp00Part, 0x1350006);
}
