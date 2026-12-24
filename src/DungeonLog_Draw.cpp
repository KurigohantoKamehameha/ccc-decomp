#include "game/save.h"
#include "game/mob_layout.h"
#include "game/dungeon_hud.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { int flags; int frame; int blend; int flip; int priority; char pad14[0x84]; float baseScaleX; char pad9C[0x18]; float baseScaleY; char padB8[0xCC]; int color; char pad188[0x48]; float x; float y; char pad1D8[8]; } Part;

void Text_Draw(float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

extern GameState g_GameState;
typedef struct Mob { int flags; MobLayout *res; } Mob;

void Mob_Draw(MobLayout *, float, float, int);
void DungeonLog_Draw(DungeonHud *o) {
    if ((((int)g_GameState.flags) & 0x10) && o->lineVisible) {
        int i, n;
        Part *p;
        Mob_Draw(((Mob *)o->logMob)->res, 0.0f, 0.0f, 0);
        p = ((Part *)((Mob *)o->logMob)->res->parts);
        p[3].frame = -1;
        p += 3;
        n = o->lineSpeaker != -1 ? 1 : 2;
        for (i = 0; i < n; i++) {
            int j = i;
            if (o->lineCount == 3) j = (o->lineIndex - i) & 1;
            if (o->lines[j][0]) {
                Text_Draw(p->x, p->y + (float)(i * 17) + 8.0f, p->baseScaleX, p->baseScaleY, 0xF, 0x16, (const char *)o->lines[j], 0, p->color, p->blend, 0x200000, ((Mob *)o->logMob)->res->layer, p->priority, 0, 0);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
