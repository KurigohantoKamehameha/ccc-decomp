#include "game/vec.h"
#include "game/layout.h"

struct Color { unsigned char r, g, b, a; Color() {} Color(int x) { *(int *)this = x; } int V() const { return *(const int *)this; } bool Gray() const { return r == 0x96 && g == 0x96 && b == 0x96; } };
struct S { char p[0x50]; Layout lay; Layout ind; char f110[0x30]; char f140[0x20]; int f160; char q[0xC]; char f170[0x130]; int f2A0; };
extern "C" {
extern const char *const g_SaveMenuSelectedParts[5], *const g_SaveMenuParts[5];
extern const char s_stm_cgr_00_00[1], s_font_00_6[1];
extern void *g_SystemDialog;
extern float g_LayoutTextOffsetY;
extern Vec2A g_LayoutTextScale;
void FadeRect_Draw(void *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Layout_SetPartColorNamed(Layout *, const char *, int);
void Layout_Draw(Layout *);
void PopupDialog_Draw(void *);
void Layout_SetPriority(Layout *, int);
int Layout_GetLayer(Layout *);
void Layout_SetLayer(Layout *, int);
void MenuIndicator_Draw(void *);
int SystemDialog_IsBusy(void);
int Layout_FindPart(Layout *, const char *);
Color Layout_GetPartRgbOverride(Layout *, int);
int SaveMenu_HasTwoEntries(S *);
const char *Chunk_Find(void *, int);
void Layout_DrawTextNamed(Layout *, const char *, const Vec2A *, const char *, const Vec2A *, int, unsigned int, unsigned int, unsigned char);
void SaveMenu_Draw(S *s)
{
    if (s->f2A0 == 4)
        FadeRect_Draw(s->f110);
    int *sel = &s->f160;
    unsigned int i = 0;
    while (i <= 4) {
        if (i == *sel) {
            const char *name = g_SaveMenuSelectedParts[i];
            Color c = Layout_GetPartColorNamed(&s->lay, name);
            if (!(c.r == 0x96 && c.g == 0x96 && c.b == 0x96)) {
                c.r = 0xD;
                c.g = 0x30;
                c.b = 0x48;
                Layout_SetPartColorNamed(&s->lay, name, c.V());
            }
            break;
        }
        ++i;
    }
    for (unsigned int i = 0; i <= 4; ++i) {
        if (i == *sel) {
            const char *name = g_SaveMenuParts[i];
            Color c = Layout_GetPartColorNamed(&s->lay, name);
            if (!(c.r == 0x96 && c.g == 0x96 && c.b == 0x96)) {
                c.r = 0xD;
                c.g = 0x30;
                c.b = 0x48;
                Layout_SetPartColorNamed(&s->lay, name, c.V());
            }
            break;
        }
    }
    Layout_Draw(&s->lay);
    PopupDialog_Draw(s->f170);
    Layout_SetPriority(&s->ind, 0xE);
    Layout_SetLayer(&s->ind, Layout_GetLayer(&s->lay));
    MenuIndicator_Draw(&s->ind);
    if (g_SystemDialog && !SystemDialog_IsBusy()) {
        int k = *sel;
        Vec2A p;
        Color c = Layout_GetPartRgbOverride(&s->lay, Layout_FindPart(&s->lay, s_stm_cgr_00_00));
        if (c.r == 0x96 && c.g == 0x96 && c.b == 0x96 && k == 0)
            k = 5;
        if (SaveMenu_HasTwoEntries(s) && k == 1)
            k = 2;
        const char *text = Chunk_Find(s->f140, k);
        p.y = 0;
        p.x = -g_LayoutTextOffsetY;
        Vec2A *pPtr = &p;
        Layout_DrawTextNamed(&s->lay, s_font_00_6, &g_LayoutTextScale, text, pPtr, 0, 3, -1, 0);
    }
}
}
