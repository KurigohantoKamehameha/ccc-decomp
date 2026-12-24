#include "game/layout.h"
#include "game/vec_copy.h"

extern "C" {
union Color {
    int word;
    unsigned char rgba[4];
};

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

struct S {
    char p[0x50];
    char lay[0xAC0];
    Surf surf[10];
    Surf icon;
    char q[0xA0];
    Ind ind;
    char q2[0x68];
    int column, row;
};

extern const char *g_StatusMenuExtraProfileShar32x3200Part, *g_StatusMenuExtraProfileShar32x3202Part,
    *g_StatusMenuPositionSurfacesSharCsr00Part;
extern float g_LayoutTextOffsetY;
extern int g_SurfaceHidden;
extern Pos2W g_LayoutTextScale;
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2W *);
Color Layout_GetPartColorNamed(void *, const char *);
int ServantSkill_Count(int, unsigned char);
int ServantSkill_GetNth(int, int);
const char *ChaData_Text0(int);
const char *ChaData_Text1(int);
int SkillData_Get04(int);
int Skill_GetIcon(int);
void Surface_SetResource(Surf *, int);
void Layout_DrawText(void *, Pos2W *, Pos2W *, const char *, int, int, int);
int Text_HasRuby(const char *);
void Layout_DrawFormattedText(void *, Pos2W *, Pos2W *, const char *, int, int, int, int);
void Layout_SetPartAlpha(void *, int, Color);
void MenuIndicator_Draw(Ind *);
}

inline void Tint2(S *s, Color c)
{
    for (int i = 0; i < s->ind.count; i++)
        Layout_SetPartAlpha(&s->ind, i, c);
}

inline void Show(Surf *v)
{
    v->flags &= ~g_SurfaceHidden;
}

inline void Place(Surf *v, Pos2W *p)
{
    v->flags |= g_SurfaceHidden;
    v->pos = *p;
    p->y += 21.0f;
}

extern "C" void StatusMenu_DrawExtraProfile(S *s)
{
    Pos2W p(0.0f, 0.0f);
    Layout *l = (Layout *)s->lay;
    Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuExtraProfileShar32x3200Part), &p);
    Color c = Layout_GetPartColorNamed(l, g_StatusMenuExtraProfileShar32x3200Part);
    Color white;
    white.word = -1;
    white.rgba[3] = c.rgba[3];
    Color sel;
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
            Place(&s->surf[i], &a);
        else
            Place(&s->surf[i], &b);
    }
    unsigned int cur = s->column + s->row * 2;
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
                Surface_SetResource(&s->surf[i], Skill_GetIcon(id));
                int k = white.word;
                if (i == cur)
                    k = sel.word;
                Show(&s->surf[i]);
                s->surf[i].Draw();
                if ((row & 1) == 0) {
                    Layout_DrawText(l, &t1, &g_LayoutTextScale, name, k, 16, 3);
                    t1.y += 21.0f;
                } else {
                    Layout_DrawText(l, &t2, &g_LayoutTextScale, name, k, 16, 3);
                    t2.y += 21.0f;
                }
                row++;
            }
        }
    }
    if (skill >= 0) {
        Pos2W q(0.0f, 0.0f);
        Layout_GetPartPos(l, Layout_FindPart(l, g_StatusMenuExtraProfileShar32x3202Part), &q);
        Pos2W t(q.x + 46.0f, q.y + 15.0f);
        Pos2W u(q.x + 25.0f, q.y + 7.0f);
        const char *text = ChaData_Text1(skill);
        if (Text_HasRuby(text) == 1)
            t.y += 4.0f;
        int on = s->row == 5;
        int k = white.word;
        if (on)
            k = sel.word;
        Layout_DrawFormattedText(l, &t, &g_LayoutTextScale, text, 0x50, k, 16, 3);
        int res = Skill_GetIcon(skill);
        Surface_SetResource(&s->icon, res);
        s->icon.flags &= ~g_SurfaceHidden;
        s->icon.pos = u;
    }
    Color g = Layout_GetPartColorNamed(l, g_StatusMenuPositionSurfacesSharCsr00Part);
    Tint2(s, g);
    MenuIndicator_Draw(&s->ind);
}
