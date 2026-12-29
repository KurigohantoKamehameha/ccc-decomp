#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/cha_data_funcs.h"
#include "game/surface_funcs.h"
#include "game/skill_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/text_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/layout_globals.h"
#include "game/status_menu_globals.h"
#include "game/surface_globals.h"

extern "C" {
struct Surf {
    Pos2W pos;
    char p[0x10];
    int color;
    char q[0x10];
    int flags;
    char r[0xC];
    virtual void f8();
    virtual void Draw();
};

struct Ind {
    char p[0x24];
    int count;
};

struct StatusMenu {
    char p[0x50];
    char lay[0xAC0];
    Surf surf[10];
    Surf icon;
    char q[0xA0];
    Ind ind;
    char q2[0x68];
    int column, row;
};

extern const char *g_StatusMenuExtraProfileShar32x3200Part, *g_StatusMenuExtraProfileShar32x3202Part;
}

inline void Tint2(StatusMenu *statusMenu, LayoutColor c)
{
    for (int i = 0; i < statusMenu->ind.count; i++)
        Layout_SetPartAlpha((Layout *)&statusMenu->ind, i, c);
}

inline void Show(Surf *surf)
{
    surf->flags &= ~g_SurfaceHidden;
}

inline void Place(Surf *surf, Pos2W *position)
{
    surf->flags |= g_SurfaceHidden;
    surf->pos = *position;
    position->y += 21.0f;
}

void StatusMenu_DrawExtraProfile(StatusMenu *statusMenu)
{
    Pos2W p(0.0f, 0.0f);
    Layout *layout = (Layout *)statusMenu->lay;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuExtraProfileShar32x3200Part), (Vec2 *)&p);
    LayoutColor c = Layout_GetPartColorNamed(layout, g_StatusMenuExtraProfileShar32x3200Part);
    LayoutColor white;
    white.word = -1;
    white.rgba[3] = c.rgba[3];
    LayoutColor sel;
    sel.rgba[0] = 13;
    sel.rgba[1] = 48;
    sel.rgba[2] = 72;
    sel.rgba[3] = c.rgba[3];
    Pos2W a(p.x + 37.0f, p.y + 2.0f);
    Pos2W t1(p.x + 56.0f, p.y + 4.0f + g_LayoutTextOffsetY);
    Pos2W b(p.x + 254.0f, p.y + 2.0f);
    Pos2W t2(p.x + 274.0f, p.y + 3.0f + g_LayoutTextOffsetY);
    for (int i = 0; i < 10; i++) {
        if ((i & 1) == 0)
            Place(&statusMenu->surf[i], &a);
        else
            Place(&statusMenu->surf[i], &b);
    }
    unsigned int cur = statusMenu->column + statusMenu->row * 2;
    int skill = -1;
    int row = 0;
    int count = ServantSkill_Count(0, 1);
    for (int i = 0; i < count; i++) {
        int id = ServantSkill_GetNth(i, 0);
        const char *name = ChaData_Text0(id);
        if (name) {
            if (SkillData_Get04(id) == 3) {
                skill = id;
            } else {
                Surface_SetResource((Surface *)&statusMenu->surf[i], Skill_GetIcon(id));
                int k = white.word;
                if (i == cur)
                    k = sel.word;
                Show(&statusMenu->surf[i]);
                statusMenu->surf[i].Draw();
                if ((row & 1) == 0) {
                    Layout_DrawText(layout, (const Vec2 *)&t1, (const Vec2 *)&g_LayoutTextScale, name, k, 16, 3);
                    t1.y += 21.0f;
                } else {
                    Layout_DrawText(layout, (const Vec2 *)&t2, (const Vec2 *)&g_LayoutTextScale, name, k, 16, 3);
                    t2.y += 21.0f;
                }
                row++;
            }
        }
    }
    if (skill >= 0) {
        Pos2W q(0.0f, 0.0f);
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuExtraProfileShar32x3202Part), (Vec2 *)&q);
        Pos2W t(q.x + 46.0f, q.y + 15.0f);
        Pos2W u(q.x + 25.0f, q.y + 7.0f);
        const char *text = ChaData_Text1(skill);
        if (Text_HasRuby((char *)text) == 1)
            t.y += 4.0f;
        int on = statusMenu->row == 5;
        int k = white.word;
        if (on)
            k = sel.word;
        Layout_DrawFormattedText(layout, (const Vec2 *)&t, (const Vec2 *)&g_LayoutTextScale, text, 0x50, k, 16, 3);
        int res = Skill_GetIcon(skill);
        Surface_SetResource((Surface *)&statusMenu->icon, res);
        statusMenu->icon.flags &= ~g_SurfaceHidden;
        statusMenu->icon.pos = u;
    }
    LayoutColor g = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesSharCsr00Part);
    Tint2(statusMenu, g);
    MenuIndicator_Draw((Layout *)&statusMenu->ind);
}
