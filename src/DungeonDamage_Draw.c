#include "game/funcs.h"
#include "game/protos.h"
struct Entry88 {
    char pad0[0x10];
    int priority;
    char pad14[0x173];
    unsigned char alpha;
    char pad188[0x48];
    float x;
    float y;
    char pad1D8[8];
};
struct Sub04 {
    char pad0[0x88];
    struct Entry88 *parts;
};
struct Sub50 {
    int flags;
    struct Sub04 *layout;
};
struct Slot {
    struct Sub50 *mob;
    int flags;
    int amount;
    int color;
    char pad60[0x10];
    float x;
    float y;
    char pad78[8];
};
struct Obj8C0 {
    char pad0[0x50];
    struct Slot slots[5];
};
extern const char D_089BBC84[1];
int abs(int);
int sprintf(char *, const char *, ...);
void DungeonDamage_Draw(struct Obj8C0 *a0) {
    int t0[10] = {
        0x0109000C, 0x0109000D, 0x0109000E, 0x0109000F, 0x01090010,
        0x01090011, 0x01090012, 0x01090013, 0x01090014, 0x01090015
    };
    int t1[10] = {
        0x01090016, 0x01090017, 0x01090018, 0x01090019, 0x0109001A,
        0x0109001B, 0x0109001C, 0x0109001D, 0x0109001E, 0x0109001F
    };
    int t2[10] = {
        0x01090002, 0x01090003, 0x01090004, 0x01090005, 0x01090006,
        0x01090007, 0x01090008, 0x01090009, 0x0109000A, 0x0109000B
    };
    char buf[0x20];
    int i;
    for (i = 0; i < 5; i++) {
        int len, idx, j;
        int *tbl;
        if ((a0->slots[i].flags & 3) != 3) continue;
        len = sprintf(buf, D_089BBC84, abs(a0->slots[i].amount));
        if (a0->slots[i].amount < 0) {
            tbl = t2;
        } else if (a0->slots[i].flags & 4) {
            tbl = t1;
        } else {
            tbl = t0;
        }
        if (len > 4) len = 4;
        j = 0;
        for (idx = 4 - len; idx < 4; idx++) {
            struct Entry88 *s = &a0->slots[i].mob->layout->parts[idx];
            float x = a0->slots[i].x + s->x + 16.0f; float y = a0->slots[i].y + s->y + 16.0f - 32.0f; unsigned int col = (s->alpha << 24) | (((a0->slots[i].color >> 16) & 0xFF) << 16) | (((a0->slots[i].color >> 8) & 0xFF) << 8) | (a0->slots[i].color & 0xFF); Gfx_DrawSprite(col, 0, 0, tbl[buf[j] - '0'], 0, s->priority, x, y, 1.0f, 1.0f, 0.0f);
            j++;
        }
    }
}
