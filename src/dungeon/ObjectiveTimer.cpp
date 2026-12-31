#ifdef CCC_PORT
#include "gamepad_light.h"
#include "subtitles.h"
#endif
#include "game/addr.h"
#include "game/unsized.h"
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
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern const char s_next_03[UNSIZED], s_font_01[UNSIZED];
}

inline Pos2W Scaled(const Pos2W &pos, float factor)
{
    return Vfpu_Vec2Scale(&pos, factor);
}

void NextObjective_Draw(char *objective)
{
#ifdef CCC_PORT
    Subtitles_Draw();
    GamepadLight_Update();
#endif
    Layout *layout = (Layout *)(objective + 0x50);
#ifdef CCC_PORT
    WidePlace edges(LABEL_EDGE);
#endif
    if (!Layout_HasFlags(layout, g_LayoutHidden)) {
        int id = g_Save.objective;
        char *text = (char *)Chunk_Find(objective + 0xB8, id);
        if (text) {
            void *field = (void *)BgField_Get();
            if (field) {
                bool inDungeon = true;
                if (!BgField_IsDungeon((BgField *)field))
                    inDungeon = false;
                const char *part = s_next_03;
                Layout_SetPartNamed(layout, part, -1);
                Layout_ShowPartNamed(layout, part, 0);
                if (inDungeon && !Flag_Get(FLAG_DUNGEON_MENU_LOCKED)) {
                    Layout_SetPartNamed(layout, part, 0x1900AC);
                    Layout_ShowPartNamed(layout, part, 1);
                }
            }
            Layout_Draw(layout);
            const char *fontPart = s_font_01;
            Pos2W pos = Scaled(*(((Pos2W *)&g_LayoutTextScale)), 0.5f);
#ifdef CCC_PORT
            WidePlace left(LABEL_BOTTOM_LEFT);
#endif
            Layout_DrawTextNamed(
                layout, fontPart, (const Vec2 *)((Pos2W *)&g_LayoutTextScale), text, (const Vec2 *)&pos, 0, 3, -1, 0);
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
            Addr next = DungeonNext_Get();
            if (next) {
                DungeonNext_Hide((DungeonNext *)next);
            }
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0;
            g_ObjectiveTimerState = 1;
        }
        break;
    }
}
