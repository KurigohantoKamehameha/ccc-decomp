#include "game/save.h"
#include "game/mob_layout.h"
#include "game/dungeon_hud.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { int f00; int f04; int f08; int f0C; int f10; char pad14[0x84]; float f98; char pad9C[0x18]; float fB4; char padB8[0xCC]; int f184; char pad188[0x48]; float f1D0; float f1D4; char pad1D8[8]; } Part;

void Text_Draw(float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

extern GameState g_GameState;
typedef struct Mob { int f0; MobLayout *res; } Mob;

void Mob_Draw(MobLayout *, float, float, int);
void DungeonLog_Draw(DungeonHud *o) {
    if ((((int)g_GameState.flags) & 0x10) && o->lineVisible) {
        int i, n;
        Part *p;
        Mob_Draw(((Mob *)o->mob)->res, 0.0f, 0.0f, 0);
        p = ((Part *)((Mob *)o->mob)->res->parts);
        p[3].f04 = -1;
        p += 3;
        n = o->lineSpeaker != -1 ? 1 : 2;
        for (i = 0; i < n; i++) {
            int j = i;
            if (o->lineCount == 3) j = (o->lineIndex - i) & 1;
            if (o->lines[j][0]) {
                Text_Draw(p->f1D0, p->f1D4 + (float)(i * 17) + 8.0f, p->f98, p->fB4, 0xF, 0x16, (const char *)o->lines[j], 0, p->f184, p->f08, 0x200000, ((Mob *)o->mob)->res->layer, p->f10, 0, 0);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
