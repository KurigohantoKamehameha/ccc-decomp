#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; int color; char q[0x10]; int flags; char r[0x18]; };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char name[0x30]; unsigned char a, b, c, d, e; };
struct S { char p[0x2A0]; char lay[0x880]; Surf aB20[2], aBC0[2]; char q[0x50]; char seq[0x14]; Req req; char r[0xA8]; int helpTab; };
extern const char Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1]; extern const char *g_ShopItemIcon04Part, *g_ShopEqpColonPart, *g_ShopFont08Part, *g_ShopFont09Part; extern V g_LayoutTextScale;
bool Shop_IsState(void *, const char *); char *Shop_GetItemAt(S *, int); char *Shop_GetEquipAt(S *, int); int Item_GetOwned(int, char **, int *); int Equip_GetOwned(int, char **, int *); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, V *); Color Layout_GetPartColorNamed(Layout *, const char *); void Surface_SetResource(Surf *, int); void Layout_DrawTextNamed(Layout *, const char *, V *, const char *, V *, int, int, int, unsigned char); char *Equip_GetSlot0(void); char *Equip_GetSlot1(void); void Equip_GetEffectIcons(char *, int, int *, int *); void Equip_GetSkillIcons(char *, int, int *, int *); const char *Command_FormatBoostMp(char *); void Equip_FormatEffectText(char *, const char **, const char **, const char **); void Equip_GetSkillTexts(char *, const char **, const char **, const char **); const char *Equip_GetSkillName(char *);
}
inline int NoAlpha(int c) { return ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF); }
inline int Fade(int c, int k) { return ((k >> 24) & 0xFF) << 24 | ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF); }
extern "C" void Shop_DrawDetail(S *shop)
{
    for (int i = 0; i < 2; i++) {
        Surf *u = &shop->aB20[i];
        Surf *v = &shop->aBC0[i];
        u->color = NoAlpha(u->color);
        v->color = NoAlpha(v->color);
    }
    if (!Shop_IsState(shop->seq, Shop_UpdateItemList_method) && !Shop_IsState(shop->seq, Shop_UpdateEquipList_method))
        return;
    Req *r = &shop->req;
    int idx = r->v5 + r->v4;
    V o(-8.0f, 0.0f);
    if (r->v1 == 0) {
        char *e = 0;
        int n;
        if (r->v0 == 0) {
            e = Shop_GetItemAt(shop, idx);
        } else if (r->v0 == 1) {
            n = 0;
            Item_GetOwned(r->v4 + r->v5, &e, &n);
        }
        if (!e)
            return;
        V p(0.0f, 0.0f);
        Layout *l = (Layout *)shop->lay;
        Layout_GetPartPos(l, Layout_FindPart(l, g_ShopItemIcon04Part), &p);
        Color c = Layout_GetPartColorNamed(l, g_ShopItemIcon04Part);
        for (int i = 0; i < 1; i++) {
            int id = -1;
            if (shop->helpTab == 0)
                id = 0x1340011;
            else if (shop->helpTab == 1)
                id = 0x1340012;
            Surf *v = &shop->aB20[i];
            Surface_SetResource(v, id);
            v->color = Fade(v->color, c.word);
            v->pos = p;
            p.y += 19.0f;
        }
        if (shop->helpTab == 0) {
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, e + 0x64, &o, 16, 3, -1, 0);
        } else if (shop->helpTab == 1) {
            const char *a = e + 0x94;
            const char *b = e + 0xC4;
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, a, &o, 16, 3, -1, 0);
            o.y += 20.0f;
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, b, &o, 16, 3, -1, 0);
        }
    } else if (r->v1 == 1) {
        char *e = 0;
        int n;
        if (r->c) {
            if (r->v3 == 0)
                e = Equip_GetSlot0();
            else if (r->v3 == 1)
                e = Equip_GetSlot1();
        } else if (r->v0 == 0) {
            e = Shop_GetEquipAt(shop, idx);
        } else if (r->v0 == 1) {
            n = 0;
            Equip_GetOwned(r->v4 + r->v5, &e, &n);
        }
        if (!e)
            return;
        int a = -1;
        int b = -1;
        Equip_GetEffectIcons(e, shop->helpTab, &a, &b);
        if (shop->helpTab == 1) {
            Surface_SetResource(&shop->aB20[0], a);
            Surface_SetResource(&shop->aB20[1], b);
        } else {
            Surface_SetResource(&shop->aB20[0], b);
            Surface_SetResource(&shop->aB20[1], a);
        }
        int c = -1;
        int d = -1;
        Equip_GetSkillIcons(e, shop->helpTab, &c, &d);
        Surface_SetResource(&shop->aBC0[0], c);
        Surface_SetResource(&shop->aBC0[1], d);
        if (shop->helpTab == 0) {
            const char *t = Command_FormatBoostMp(e);
            const char *x = 0;
            const char *y = 0;
            const char *z = 0;
            Equip_FormatEffectText(e, &x, &y, &z);
            Layout *l = (Layout *)shop->lay;
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, t, &o, 16, 3, -1, 0);
            Layout_DrawTextNamed(l, g_ShopFont09Part, &g_LayoutTextScale, x, &o, 16, 3, -1, 0);
            o.y = 20.0f;
            t = Equip_GetSkillName(e);
            Equip_GetSkillTexts(e, &x, &y, &z);
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, t, &o, 16, 3, -1, 0);
            Layout_DrawTextNamed(l, g_ShopFont09Part, &g_LayoutTextScale, x, &o, 16, 3, -1, 0);
            V p(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, g_ShopItemIcon04Part), &p);
            Color c1 = Layout_GetPartColorNamed(l, g_ShopItemIcon04Part);
            V q(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, g_ShopEqpColonPart), &q);
            Color c2 = Layout_GetPartColorNamed(l, g_ShopEqpColonPart);
            for (int i = 0; i < 2; i++) {
                Surf *u = &shop->aBC0[i];
                u->color = Fade(u->color, c2.word);
                u->pos = q;
                q.y += 20.0f;
                Surf *v = &shop->aB20[i];
                v->color = Fade(v->color, c1.word);
                v->pos = p;
                p.y += 20.0f;
            }
        } else if (shop->helpTab == 1) {
            const char *a = e + 0x58;
            const char *b = e + 0x88;
            Layout *l = (Layout *)shop->lay;
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, a, &o, 16, 3, -1, 0);
            o.y += 20.0f;
            Layout_DrawTextNamed(l, g_ShopFont08Part, &g_LayoutTextScale, b, &o, 16, 3, -1, 0);
            V p(0.0f, 0.0f);
            Layout_GetPartPos(l, Layout_FindPart(l, g_ShopItemIcon04Part), &p);
            Color c1 = Layout_GetPartColorNamed(l, g_ShopItemIcon04Part);
            for (int i = 0; i < 1; i++) {
                Surf *v = &shop->aB20[i];
                v->color = Fade(v->color, c1.word);
                v->pos = p;
                p.y += 19.0f;
            }
        }
    }
}
