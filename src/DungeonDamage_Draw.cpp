#include "game/dungeon_damage.h"
#include "game/mob.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern const char D_089BBC84[1];
int abs(int);
int sprintf(char *, const char *, ...);

void DungeonDamage_Draw(DungeonDamage *dungeonDamage)
{
    int t0[10] = {0x0109000C, 0x0109000D, 0x0109000E, 0x0109000F, 0x01090010, 0x01090011, 0x01090012, 0x01090013,
        0x01090014, 0x01090015};
    int t1[10] = {0x01090016, 0x01090017, 0x01090018, 0x01090019, 0x0109001A, 0x0109001B, 0x0109001C, 0x0109001D,
        0x0109001E, 0x0109001F};
    int t2[10] = {0x01090002, 0x01090003, 0x01090004, 0x01090005, 0x01090006, 0x01090007, 0x01090008, 0x01090009,
        0x0109000A, 0x0109000B};
    char buf[0x20];
    int i;
    for (i = 0; i < 5; i++) {
        int len, idx, j;
        int *tbl;
        if ((dungeonDamage->slots[i].flags & 3) != 3)
            continue;
        len = sprintf(buf, D_089BBC84, abs(dungeonDamage->slots[i].amount));
        if (dungeonDamage->slots[i].amount < 0) {
            tbl = t2;
        } else if (dungeonDamage->slots[i].flags & 4) {
            tbl = t1;
        } else {
            tbl = t0;
        }
        if (len > 4)
            len = 4;
        j = 0;
        for (idx = 4 - len; idx < 4; idx++) {
            MobPart *s = &((MobPart *)((MobLayout *)dungeonDamage->slots[i].mob->layout)->parts)[idx];
            float x = dungeonDamage->slots[i].x + s->mtx[12] + 16.0f;
            float y = dungeonDamage->slots[i].y + s->mtx[13] + 16.0f - 32.0f;
            unsigned int col = (s->color.rgba[3] << 24) | (((dungeonDamage->slots[i].color >> 16) & 0xFF) << 16) |
                               (((dungeonDamage->slots[i].color >> 8) & 0xFF) << 8) | (dungeonDamage->slots[i].color & 0xFF);
            Gfx_DrawSprite(col, 0, 0, tbl[buf[j] - '0'], 0, s->priority, x, y, 1.0f, 1.0f, 0.0f);
            j++;
        }
    }
}
}
