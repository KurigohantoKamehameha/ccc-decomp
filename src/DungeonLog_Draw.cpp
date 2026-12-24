#include "game/mob.h"
#include "game/save.h"
#include "game/mob_layout.h"
#include "game/dungeon_hud.h"
#include "game/mob_part.h"
#include "game/game_flags.h"
#include "game/dungeon_log_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

extern GameState g_GameState;

void DungeonLog_Draw(DungeonHud *dungeonHud)
{
    if ((((int)g_GameState.flags) & GAME_FIELD_ACTIVE) && dungeonHud->lineVisible) {
        int i, n;
        MobPart *p;
        Mob_Draw((Script *)((MobLayout *)((Mob *)dungeonHud->logMob)->layout), 0.0f, 0.0f, 0);
        p = ((MobPart *)((MobLayout *)((Mob *)dungeonHud->logMob)->layout)->parts);
        p[3].frame = -1;
        p += 3;
        n = dungeonHud->lineSpeaker != -1 ? 1 : 2;
        for (i = 0; i < n; i++) {
            int j = i;
            if (dungeonHud->lineCount == 3)
                j = (dungeonHud->lineIndex - i) & 1;
            if (dungeonHud->lines[j][0]) {
                Text_Draw(p->mtx[12], p->mtx[13] + (float)(i * 17) + 8.0f, p->baseScaleX, p->baseScaleY, 0xF, 0x16,
                    (const char *)dungeonHud->lines[j], 0, p->color.word, p->blend, 0x200000,
                    ((MobLayout *)((Mob *)dungeonHud->logMob)->layout)->layer, p->priority, 0, 0);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
