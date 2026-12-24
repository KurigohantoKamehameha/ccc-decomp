#include "game/save.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" {
extern int g_LayoutHidden;
extern const char s_next_03[1], s_font_01[1];
extern Vec2WA g_LayoutTextScale;
int Layout_HasFlags(Layout *, int);
char *Chunk_Find(void *, int);
void *BgField_Get(void);
int BgField_IsDungeon(void *);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, int);
int Flag_Get(int);
void Layout_Draw(Layout *);
Vec2WA Vfpu_Vec2Scale(const Vec2WA *, float);
void Layout_DrawTextNamed(Layout *, const char *, const Vec2WA *, const char *, const Vec2WA *, int, unsigned int,
    unsigned int, unsigned char);
}

inline Vec2WA Mul2(const Vec2WA &a, float k)
{
    return Vfpu_Vec2Scale(&a, k);
}

extern "C" void NextObjective_Draw(char *s)
{
    Layout *lay = (Layout *)(s + 0x50);
    if (!Layout_HasFlags(lay, g_LayoutHidden)) {
        int id = g_Save.objective;
        char *text = Chunk_Find(s + 0xB8, id);
        if (text) {
            void *field = BgField_Get();
            if (field) {
                bool on = true;
                if (!BgField_IsDungeon(field))
                    on = false;
                const char *part = s_next_03;
                Layout_SetPartNamed(lay, part, -1);
                Layout_ShowPartNamed(lay, part, 0);
                if (on && !Flag_Get(0x44)) {
                    Layout_SetPartNamed(lay, part, 0x1900AC);
                    Layout_ShowPartNamed(lay, part, 1);
                }
            }
            Layout_Draw(lay);
            const char *nm = s_font_01;
            Vec2WA at = Mul2(*(&g_LayoutTextScale), 0.5f);
            Layout_DrawTextNamed(lay, nm, &g_LayoutTextScale, text, &at, 0, 3, -1, 0);
        }
    }
}
