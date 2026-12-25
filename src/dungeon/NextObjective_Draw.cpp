#include "game/save.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/chunk_funcs.h"
#include "game/flag_funcs.h"
#include "game/next_objective_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/story_flags.h"

extern "C" {
extern const char s_next_03[1], s_font_01[1];
void *BgField_Get(void);
int BgField_IsDungeon(void *);
Vec2WA Vfpu_Vec2Scale(const Vec2WA *, float);
void Layout_DrawTextNamed(Layout *, const char *, const Vec2WA *, const char *, const Vec2WA *, int, unsigned int,
    unsigned int, unsigned char);
}

inline Vec2WA Mul2(const Vec2WA &a, float k)
{
    return Vfpu_Vec2Scale(&a, k);
}

void NextObjective_Draw(char *s)
{
    Layout *lay = (Layout *)(s + 0x50);
    if (!Layout_HasFlags(lay, (*(int *)&g_LayoutHidden))) {
        int id = g_Save.objective;
        char *text = (char *)Chunk_Find(s + 0xB8, id);
        if (text) {
            void *field = BgField_Get();
            if (field) {
                bool on = true;
                if (!BgField_IsDungeon(field))
                    on = false;
                const char *part = s_next_03;
                Layout_SetPartNamed(lay, part, -1);
                Layout_ShowPartNamed(lay, part, 0);
                if (on && !Flag_Get(FLAG_DUNGEON_MENU_LOCKED)) {
                    Layout_SetPartNamed(lay, part, 0x1900AC);
                    Layout_ShowPartNamed(lay, part, 1);
                }
            }
            Layout_Draw(lay);
            const char *nm = s_font_01;
            Vec2WA at = Mul2(*(((Vec2WA *)&g_LayoutTextScale)), 0.5f);
            Layout_DrawTextNamed(lay, nm, ((Vec2WA *)&g_LayoutTextScale), text, &at, 0, 3, -1, 0);
        }
    }
}
