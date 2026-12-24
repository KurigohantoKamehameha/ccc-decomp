#include "game/layout.h"
#include "game/item_param.h"
#include "game/panel_surface.h"
#include "game/equip_menu.h"

struct __attribute__((aligned(16))) P2 {
    float x, y;

    void Down(float d) { y -= d; }

    P2() {}

    P2(float a, float b)
    {
        x = a;
        y = b;
    }
};

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

struct Texts {
    const char *a, *b, *c;

    Texts()
    {
        a = 0;
        b = 0;
        c = 0;
    }
};

struct Cur {
    int id;

    int Id() const
    {
        const Cur *t = this;
        return t->id;
    }

    Cur Cp() const { return *this; }
};

extern "C" {
int Equip_ListOwned(EquipEntry *, int, int);
const char *Equip_GetSkillName(EquipParam *);
const char *Command_FormatBoostMp(EquipParam *);
void Equip_GetSkillIcons(EquipParam *, int, int *, int *);
void Equip_GetEffectIcons(EquipParam *, int, int *, int *);
void Surface_SetResource(void *, int);
extern int g_SurfaceHidden;
extern P2 g_LayoutTextScale;
extern const char *g_EquipMenuFont04Part, *g_EquipMenuFont05Part, *g_EquipMenuMpNoPart;
void Equip_FormatEffectText(EquipParam *, const char **, const char **, const char **);
void Equip_GetSkillTexts(EquipParam *, const char **, const char **, const char **);
void Layout_DrawTextNamed(void *, const char *, P2 *, const char *, P2 *, int, int, int, bool);
void Layout_ShowPart(void *, int, bool);
int Equip_GetSkillData08(EquipParam *);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, P2 *);
Color Layout_GetPartColorNamed(void *, const char *);
extern char g_EquipDetailMpText[64];
extern const char s_fmt_02d[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
extern P2 g_EquipDetailTextSize;
void Layout_DrawText(void *, P2 *, P2 *, const char *, int, int, int);
}

extern "C" void EquipMenu_DrawDetail(EquipMenu *equipMenu, EquipParam *equipParam)
{
    int ok = 1;
    if (!equipParam)
        ok = 0;
    EquipEntry slots[5];
    int n = Equip_ListOwned(slots, 5, ((Cur *)&equipMenu->params)[0].Id());
    const char *text = Equip_GetSkillName(equipParam);
    const char *mp = Command_FormatBoostMp(equipParam);
    if (n <= 0 || (!text && !mp && equipMenu->helpTab == 0))
        ok = 0;
    int a = -1, b = -1;
    Equip_GetSkillIcons(equipParam, equipMenu->helpTab, &a, &b);
    Surface_SetResource(&equipMenu->skillIcons[0], a);
    Surface_SetResource(&equipMenu->skillIcons[1], b);
    if (ok) {
        for (int i = 0; i < 2; i++) {
            Surface *p = &equipMenu->effectIcons[i];
            p->flags &= ~g_SurfaceHidden;
        }
        int c = -1, d = -1;
        Equip_GetEffectIcons(equipParam, equipMenu->helpTab, &c, &d);
        Surface_SetResource(&equipMenu->effectIcons[0], c);
        Surface_SetResource(&equipMenu->effectIcons[1], d);
        if (equipMenu->helpTab == 0) {
            int e = -1, f = -1;
            Equip_GetEffectIcons(equipParam, equipMenu->helpTab, &e, &f);
            P2 pos(-8.0f, 0.0f);
            Texts t;
            Equip_FormatEffectText(equipParam, &t.a, &t.b, &t.c);
            Layout_DrawTextNamed(
                ((char *)&equipMenu->layout), g_EquipMenuFont04Part, &g_LayoutTextScale, mp, &pos, 16, 3, -1, false);
            Layout_DrawTextNamed(
                ((char *)&equipMenu->layout), g_EquipMenuFont05Part, &g_LayoutTextScale, t.a, &pos, 16, 3, -1, false);
            Surface_SetResource(&equipMenu->effectIcons[0], f);
            pos.y = 21.0f;
            Equip_GetSkillTexts(equipParam, &t.a, &t.b, &t.c);
            Layout_DrawTextNamed(
                ((char *)&equipMenu->layout), g_EquipMenuFont04Part, &g_LayoutTextScale, text, &pos, 16, 3, -1, false);
            Layout_DrawTextNamed(
                ((char *)&equipMenu->layout), g_EquipMenuFont05Part, &g_LayoutTextScale, t.a, &pos, 16, 3, -1, false);
            Surface_SetResource(&equipMenu->effectIcons[1], e);
        } else {
            P2 pos(-8.0f, 0.0f);
            const char *t1 = equipParam->help, *t2 = equipParam->help2;
            Layout_DrawTextNamed(
                ((char *)&equipMenu->layout), g_EquipMenuFont04Part, &g_LayoutTextScale, t1, &pos, 16, 3, -1, false);
            pos.y += 21.0f;
            Layout_DrawTextNamed(
                ((char *)&equipMenu->layout), g_EquipMenuFont04Part, &g_LayoutTextScale, t2, &pos, 16, 3, -1, false);
        }
        if (equipMenu->helpTab == 0 && text) {
            Layout_ShowPart(((char *)&equipMenu->layout), 0x2A, true);
            int v = Equip_GetSkillData08(equipParam);
            P2 pos(0.0f, 0.0f);
            Layout_GetPartPos(((char *)&equipMenu->layout), Layout_FindPart(((char *)&equipMenu->layout), g_EquipMenuMpNoPart), &pos);
            pos.x -= g_LayoutTextScale.x * 0.5f;
            pos.y += g_LayoutTextScale.y * 0.75f;
            pos.Down(2.0f);
            Color col = Layout_GetPartColorNamed(((char *)&equipMenu->layout), g_EquipMenuMpNoPart);
            memset(g_EquipDetailMpText, 0, 64);
            sprintf(g_EquipDetailMpText, s_fmt_02d, v);
            Layout_DrawText(((char *)&equipMenu->layout), &pos, &g_EquipDetailTextSize, g_EquipDetailMpText, col.v, 16, 3);
        } else
            Layout_ShowPart(((char *)&equipMenu->layout), 0x2A, false);
    } else {
        for (int i = 0; i < 2; i++) {
            Surface *p = &equipMenu->effectIcons[i];
            p->flags |= g_SurfaceHidden;
        }
        Layout_ShowPart(((char *)&equipMenu->layout), 0x2A, false);
    }
}
