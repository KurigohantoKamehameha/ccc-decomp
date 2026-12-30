#include "game/vfpu_funcs.h"
#include "game/layout_funcs.h"
#include "game/mob.h"
#include "game/status_menu.h"
#include "game/number_funcs.h"
#include "game/panel_surface.h"
#include "game/layout.h"
#include "game/item_param.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/equip_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/flag_funcs.h"
#include "game/surface_funcs.h"
#include "game/skill_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/selection_parts.h"
#include "game/text_funcs.h"
#include "game/equip_globals.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/status_menu_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"
#include "game/story_flags.h"
extern "C" {
union TintColor {
    int word;
    unsigned char rgba[4];
};

struct Name {
    char a[0xC], b[0xC], c[0xC];
};

struct Para {
    char p[8];
    short paramPoints;
    char q[8];
    short masterMaxMp, masterMp;
    int totalExp, nextExp;
};

extern int g_StatusProfileLineHeightReady, D_08A2E268;
extern float D_08A2E264;
extern Pos2W D_08A2E270;
extern int g_StatusProfileDigitImages[1], g_StatusProfileDigitImages2[1];
extern const char *g_StatusMenuProfileStBg01Part, *g_StatusMenuProfileShar32x3200Part, *g_StatusMenuFont00Part,
    *g_StatusMenuFont04Part, *g_StatusMenuIcon00Part, *g_StatusMenuFont01Part, *g_StatusMenuIcon01Part,
    *g_StatusMenuFont02Part, *D_08A291A8, *g_StatusMenuSharNo0101Part, *g_StatusMenuSharNo0102Part,
    *g_StatusMenuSharNo0005Part, *g_StatusMenuProfileSharNo0004Part, *g_StatusMenuProfileStBg01Part2;
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = Add(a, b);
    return a;
}

inline int Shade(LayoutColor &c)
{
    return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000);
}

inline int Alpha(int k)
{
    return (k >> 24) & 0xFF;
}

inline void SetFade(Surface &s, int k)
{
    int a = Alpha(k);
    s.color = a << 24 | ((s.color >> 16) & 0xFF) << 16 | ((s.color >> 8) & 0xFF) << 8 | (s.color & 0xFF);
}

extern "C" void StatusMenu_DrawProfile(StatusMenu *statusMenu)
{
    if (!g_StatusProfileLineHeightReady) {
        g_StatusProfileLineHeightReady = 1;
        D_08A2E264 = g_DefaultTextSize - 6.0f;
    }
    Name *nm = (Name *)&g_Save.familyName;
    Para *t = (Para *)&g_Save.masterId;
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont00Part), (Vec2 *)&p);
        p.x -= 8.0f;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont00Part);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale,
            nm->a, c.word, 16, 3);
        p.x += g_DefaultTextSize * (Text_MeasureExpanded((unsigned char *)nm->a, -1) + 1);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale,
            nm->b, c.word, 16, 3);
    }
    {
        const char *q = nm->c;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont04Part), (Vec2 *)&p);
        int n = Text_MeasureExpanded((unsigned char *)q, -1);
        p.x -= n * g_LayoutTextScale.x;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont04Part);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale, q,
            c.word, 16, 3);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon00Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon00Part);
        statusMenu->player.equipIcons[0].pos = p;
        SetFade(statusMenu->player.equipIcons[0], c.word);
        statusMenu->player.equippedMarks[0].pos = p;
        SetFade(statusMenu->player.equippedMarks[0], c.word);
    }
    EquipParam *it = (EquipParam *)Equip_GetSlot0();
    if (it) {
        Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont01Part,
            (const Vec2 *)&g_LayoutTextScale, it->name, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
        statusMenu->player.equippedMarks[0].flags &= ~g_SurfaceHidden;
    } else {
        Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont01Part,
            (const Vec2 *)&g_LayoutTextScale, g_EquipSlotEmptyText, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
        statusMenu->player.equippedMarks[0].flags |= g_SurfaceHidden;
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon01Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon01Part);
        statusMenu->player.equipIcons[1].pos = p;
        SetFade(statusMenu->player.equipIcons[1], c.word);
        statusMenu->player.equippedMarks[1].pos = p;
        SetFade(statusMenu->player.equippedMarks[1], c.word);
    }
    {
        EquipParam *it = (EquipParam *)Equip_GetSlot1();
        if (it) {
            Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont02Part,
                (const Vec2 *)&g_LayoutTextScale, it->name, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
            statusMenu->player.equippedMarks[1].flags &= ~g_SurfaceHidden;
        } else {
            Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont02Part,
                (const Vec2 *)&g_LayoutTextScale, g_EquipSlotEmptyText, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1,
                0);
            statusMenu->player.equippedMarks[1].flags |= g_SurfaceHidden;
        }
    }
    {
        Pos2W z;
        Pos2W p1(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), D_08A291A8), (Vec2 *)&p1);
        LayoutColor c1 = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), D_08A291A8);
        int n1 = t->paramPoints;
        p1.x -= (Number_CountDigits(n1) - 1) * g_SmallDigitWidth;
        p1.x += 8.0f;
        p1.y -= 2.0f;
        Number_Draw(&p1, n1, 2, 0, c1.word, 1, 15);
        Pos2W p2(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0101Part), (Vec2 *)&p2);
        LayoutColor c2 = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0101Part);
        int n2 = t->totalExp;
        p2.x -= (Number_CountDigits(n2) - 1) * g_SmallDigitWidth;
        p2.x += 8.0f;
        p2.y -= 2.0f;
        z = DigitSize();
        Number_DrawEx(g_StatusProfileDigitImages, (Vec2A *)&z, (Vec2A *)&p2, n2, 6, 0, c2.word, 1, 15, 0, 0);
        Pos2W p3(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0102Part), (Vec2 *)&p3);
        LayoutColor c3 = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0102Part);
        int n3 = t->nextExp;
        p3.x -= (Number_CountDigits(n3) - 1) * g_SmallDigitWidth;
        p3.x += 8.0f;
        p3.y -= 2.0f;
        z = DigitSize();
        Number_DrawEx(g_StatusProfileDigitImages, (Vec2A *)&z, (Vec2A *)&p3, n3, 4, 0, c3.word, 1, 15, 0, 0);
    }
    {
        if (!D_08A2E268) {
            D_08A2E268 = 1;
            D_08A2E270.x = 12.0f;
            D_08A2E270.y = 12.0f;
        }
        int m = t->masterMaxMp;
        int n = t->masterMp;
        Pos2W z;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0005Part), (Vec2 *)&p);
        p.x -= D_08A2E270.x * 2.0f;
        p.x -= 4.0f;
        p.y += 2.0f;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0005Part);
        z.x = 12.0f;
        z.y = 12.0f;
        Number_DrawEx(g_StatusDigitImages, (Vec2A *)&z, (Vec2A *)&p, n, 3, 0, c.word, 1, 15, 1, Shade(c));
        {
            Pos2W z;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
                Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileSharNo0004Part),
                (Vec2 *)&p);
            p.x -= D_08A2E270.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileSharNo0004Part);
            z.x = 12.0f;
            z.y = 12.0f;
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&z, (Vec2A *)&p, m, 3, 1, c.word, 1, 15, 1, Shade(c));
        }
    }
    int col;
    int best = -1;
    int cnt = ServantSkill_Count(0, 1);
    for (int i = 0; i < cnt; i++) {
        int id = ServantSkill_GetNth(i, 0);
        if (ChaData_Text0(id) && SkillData_Get04(id) == 3) {
            best = id;
            break;
        }
    }
    Pos2W a(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part), (Vec2 *)&a);
    Pos2W p1(a.x + 17.0f + g_LayoutTextOffsetY - 4.0f, a.y + 3.0f + D_08A2E264 - 8.0f);
    Pos2W p2(a.x + 35.0f + g_LayoutTextOffsetY, a.y + 4.0f + D_08A2E264);
    Pos2W p3(a.x + 35.0f + g_LayoutTextOffsetY, a.y + 24.0f + D_08A2E264);
    int n = statusMenu->column + statusMenu->row * 2;
    if (n >= 10)
        n = 9;
    Pos2W b(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileShar32x3200Part), (Vec2 *)&b);
    LayoutColor c =
        Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileShar32x3200Part);
    TintColor w;
    w.word = -1;
    w.rgba[3] = c.rgba[3];
    int sel = -1;
    bool five = statusMenu->row == 5;
    if (five) {
        const char *t1 = ChaData_Text2(best);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p2, (const Vec2 *)&g_LayoutTextScale,
            t1, w.word, 16, 3);
        const char *t2 = ChaData_Text3(best);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p3, (const Vec2 *)&g_LayoutTextScale,
            t2, w.word, 16, 3);
        if (t1 || t2) {
            int res = Skill_GetIcon(best);
            Surface_SetResource((Surface *)&statusMenu->extra.surface370, res);
            statusMenu->extra.surface370.pos = p1;
            statusMenu->extra.surface370.flags &= ~g_SurfaceHidden;
        }
        sel = best;
    } else {
        int k = ServantSkill_Count(0, 1);
        if (Flag_Get(FLAG_SABER_SKILLS_OPEN) || Flag_Get(FLAG_ARCHER_SKILLS_OPEN) ||
            Flag_Get(FLAG_CASTER_SKILLS_OPEN) || Flag_Get(FLAG_GILGAMESH_SKILLS_OPEN))
            k--;
        if (n < k) {
            int id = ServantSkill_GetNth(n, 0);
            const char *t1 = ChaData_Text2(id);
            Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p2,
                (const Vec2 *)&g_LayoutTextScale, t1, w.word, 16, 3);
            const char *t2 = ChaData_Text3(id);
            Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p3,
                (const Vec2 *)&g_LayoutTextScale, t2, w.word, 16, 3);
            if (t1 || t2) {
                int res = Skill_GetIcon(id);
                Surface_SetResource((Surface *)&statusMenu->extra.surface370, res);
                statusMenu->extra.surface370.pos = p1;
                statusMenu->extra.surface370.flags &= ~g_SurfaceHidden;
            }
            sel = id;
        }
    }
    {
        Pos2W o;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part2), (Vec2 *)&p);
        o.x = 354.0f;
        o.y = 11.0f;
        p += o;
        statusMenu->extra.surface3C0.pos = p;
        statusMenu->extra.surface3C0.color = col = statusMenu->extra.surface370.color;
    }
    if (sel >= 0) {
        statusMenu->extra.surface3C0.flags &= ~g_SurfaceHidden;
        int v = SkillData_Get08(sel);
        Pos2W z;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part2), (Vec2 *)&p);
        z.x = 411.0f;
        z.y = 7.0f;
        p += z;
        p.x += g_SmallDigitWidth;
        p.y -= 2.0f;
        LayoutColor c;
        c.word = col;
        c.rgba[0] = 0xD8;
        c.rgba[1] = 0xF6;
        c.rgba[2] = 0x7E;
        z.x = 13.0f;
        z.y = D_089B85DC;
        int cc = c.word;
        Number_DrawEx(g_StatusProfileDigitImages2, (Vec2A *)&z, (Vec2A *)&p, v, 1, 1, cc, 1, 15, 0, 0);
    } else {
        statusMenu->extra.surface3C0.flags |= g_SurfaceHidden;
    }
}
