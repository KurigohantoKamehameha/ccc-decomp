#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/bg_field_funcs.h"
#include "game/chunk_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"
#include "game/flag_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/next_objective_funcs.h"
#include "game/objective_timer_funcs.h"
#include "game/objective_timer_globals.h"
#include "game/save.h"
#include "game/story_flags.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern const char s_next_03[1], s_font_01[1];
}

inline Pos2W Mul2(const Pos2W &a, float k)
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
            void *field = (void *)BgField_Get();
            if (field) {
                bool on = true;
                if (!BgField_IsDungeon((BgField *)field))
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
            Pos2W at = Mul2(*(((Pos2W *)&g_LayoutTextScale)), 0.5f);
            Layout_DrawTextNamed(
                lay, nm, (const Vec2 *)((Pos2W *)&g_LayoutTextScale), text, (const Vec2 *)&at, 0, 3, -1, 0);
        }
    }
}

unsigned int ObjectiveTimer_IsPlayerMoving(void)
{
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player == 0 || g_GameState.pauseMode != 0 || (player->action != 1 && player->action != 2))
        return 0;
    return 1;
}

void ObjectiveTimer_Update(void)
{
    switch (g_ObjectiveTimerState) {
    case 0:
        g_ObjectiveTimerState = 1;
        break;
    case 1:
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0x3C;
        g_ObjectiveTimerState = 2;
        break;
    case 2:
        if (ObjectiveTimer_IsPlayerMoving()) {
            g_ObjectiveTimerState = 1;
            break;
        }
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        Field_ShowObjective();
        break;
    case 3:
        if (ObjectiveTimer_IsPlayerMoving()) {
            DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0x1E;
            g_ObjectiveTimerState = 4;
        }
        break;
    case 4:
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 5;
        break;
    case 5:
        g_ObjectiveTimerState = 1;
        break;
    case 6:
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0x5A;
        g_ObjectiveTimerState = 7;
        break;
    case 7:
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        {
            int x = DungeonNext_Get();
            if (x) {
                DungeonNext_Hide((DungeonNext *)x);
            }
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0;
            g_ObjectiveTimerState = 1;
        }
        break;
    }
}
