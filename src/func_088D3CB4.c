struct EntryC {
    int f0;
    int f4;
    int f8;
};
struct Item {
    const char *f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    float f18;
    int f1C;
};
struct Obj {
    char pad[0x430];
    struct Item items[6];
    int count;
};
struct Save {
    int f0;
    int f4;
    int f8;
};
extern struct Save g_Save;
extern const char *D_08A295A0[6];
extern struct EntryC D_089BCF78[6];
int func_088BD1C8(int, int);
void func_088D3CB4(struct Obj *s) {
    int idx;
    float y;
    int id1, id2;
    if (s->count > 0) return;
    y = 0.0f;
    idx = 0;
    id1 = 0x5A;
    id2 = 0x442;
    if (g_Save.f8 == 0) {
        if (func_088BD1C8(0x1D, 0)) {
            s->items[idx].f10 = id1;
            s->items[idx].f14 = id2;
            s->items[idx].f0 = D_08A295A0[0];
            s->items[idx].f4 = D_089BCF78[0].f0;
            s->items[idx].f8 = D_089BCF78[0].f4;
            s->items[idx].fC = D_089BCF78[0].f8;
            s->items[idx].f18 = y;
            s->items[idx].f1C = 0x1A;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (func_088BD1C8(0x1D, 1)) {
            s->items[idx].f10 = id1;
            s->items[idx].f14 = id2;
            s->items[idx].f0 = D_08A295A0[1];
            s->items[idx].f4 = D_089BCF78[1].f0;
            s->items[idx].f8 = D_089BCF78[1].f4;
            s->items[idx].fC = D_089BCF78[1].f8;
            s->items[idx].f18 = y;
            s->items[idx].f1C = 0x1B;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (func_088BD1C8(0x1D, 2)) {
            s->items[idx].f10 = id1;
            s->items[idx].f14 = id2;
            s->items[idx].f0 = D_08A295A0[2];
            s->items[idx].f4 = D_089BCF78[2].f0;
            s->items[idx].f8 = D_089BCF78[2].f4;
            s->items[idx].fC = D_089BCF78[2].f8;
            s->items[idx].f18 = y;
            s->items[idx].f1C = 0x1C;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (func_088BD1C8(0x1D, 3)) {
            s->items[idx].f10 = id1;
            s->items[idx].f14 = id2;
            s->items[idx].f0 = D_08A295A0[3];
            s->items[idx].f4 = D_089BCF78[3].f0;
            s->items[idx].f8 = D_089BCF78[3].f4;
            s->items[idx].fC = D_089BCF78[3].f8;
            s->items[idx].f18 = y;
            s->items[idx].f1C = 0x1D;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (func_088BD1C8(0x1D, 4)) {
            s->items[idx].f10 = id1;
            s->items[idx].f14 = id2;
            s->items[idx].f0 = D_08A295A0[4];
            s->items[idx].f4 = D_089BCF78[4].f0;
            s->items[idx].f8 = D_089BCF78[4].f4;
            s->items[idx].fC = D_089BCF78[4].f8;
            s->items[idx].f18 = y;
            s->items[idx].f1C = 0x1E;
            idx++;
        } else {
            y -= 21.0f;
        }
    }
    s->items[idx].f10 = 0x5F;
    s->items[idx].f14 = 0x447;
    s->items[idx].f0 = D_08A295A0[5];
    s->items[idx].f4 = D_089BCF78[5].f0;
    s->items[idx].f8 = D_089BCF78[5].f4;
    s->items[idx].fC = D_089BCF78[5].f8;
    s->items[idx].f18 = y;
    s->items[idx].f1C = 0x1F;
    s->count = idx + 1;
}
