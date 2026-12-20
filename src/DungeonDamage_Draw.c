struct Entry88 {
    char pad0[0x10];
    int f10;
    char pad14[0x173];
    unsigned char f187;
    char pad188[0x48];
    float f1D0;
    float f1D4;
    char pad1D8[8];
};
struct Sub04 {
    char pad0[0x88];
    struct Entry88 *f88;
};
struct Sub50 {
    int f00;
    struct Sub04 *f04;
};
struct Slot {
    struct Sub50 *f50;
    int f54;
    int f58;
    int f5C;
    char pad60[0x10];
    float f70;
    float f74;
    char pad78[8];
};
struct Obj8C0 {
    char pad0[0x50];
    struct Slot slots[5];
};
extern const char D_089BBC84[1];
int abs(int);
int sprintf(char *, const char *, ...);
void Gfx_DrawSprite(unsigned int, int, int, int, int, int, float, float, float, float, float);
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
        if ((a0->slots[i].f54 & 3) != 3) continue;
        len = sprintf(buf, D_089BBC84, abs(a0->slots[i].f58));
        if (a0->slots[i].f58 < 0) {
            tbl = t2;
        } else if (a0->slots[i].f54 & 4) {
            tbl = t1;
        } else {
            tbl = t0;
        }
        if (len > 4) len = 4;
        j = 0;
        for (idx = 4 - len; idx < 4; idx++) {
            struct Entry88 *s = &a0->slots[i].f50->f04->f88[idx];
            float x = a0->slots[i].f70 + s->f1D0 + 16.0f; float y = a0->slots[i].f74 + s->f1D4 + 16.0f - 32.0f; unsigned int col = (s->f187 << 24) | (((a0->slots[i].f5C >> 16) & 0xFF) << 16) | (((a0->slots[i].f5C >> 8) & 0xFF) << 8) | (a0->slots[i].f5C & 0xFF); Gfx_DrawSprite(col, 0, 0, tbl[buf[j] - '0'], 0, s->f10, x, y, 1.0f, 1.0f, 0.0f);
            j++;
        }
    }
}
