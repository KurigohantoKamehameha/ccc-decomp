struct Save { char pad0[0x24]; int f24; };
struct Item {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    float f18;
    int f1C;
};
struct Obj {
    char pad0[0x328];
    struct Item items[6];
    int f3E8;
};
struct Str3 { int a, b, c; };
extern struct Save g_Save;
extern int D_08A295A0[6];
extern struct Str3 D_089BCF78[6];
int func_088BD1C8(int, int);
void func_088D3740(struct Obj *o) {
    int kind, id1, id2;
    float y;
    int n;
    if (o->f3E8 > 0) return;
    kind = -1;
    id1 = -1;
    id2 = -1;
    switch (g_Save.f24) {
    case 0x11:
        kind = 0x15;
        id1 = 0x28;
        id2 = 0x410;
        break;
    case 0x12:
        kind = 0x16;
        id1 = 0x2E;
        id2 = 0x416;
        break;
    case 0x13:
        kind = 0x17;
        id1 = 0x34;
        id2 = 0x41C;
        break;
    case 0x14:
        kind = 0x18;
        id1 = 0x3A;
        id2 = 0x422;
        break;
    }
    y = 0.0f;
    n = 0;
    if (func_088BD1C8(kind, 0)) {
        o->items[n].f10 = id1;
        o->items[n].f14 = id2;
        o->items[n].f00 = D_08A295A0[0];
        o->items[n].f04 = D_089BCF78[0].a;
        o->items[n].f08 = D_089BCF78[0].b;
        o->items[n].f0C = D_089BCF78[0].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 0xE;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (func_088BD1C8(kind, 1) && g_Save.f24 != 0x14) {
        o->items[n].f10 = id1;
        o->items[n].f14 = id2;
        o->items[n].f00 = D_08A295A0[1];
        o->items[n].f04 = D_089BCF78[1].a;
        o->items[n].f08 = D_089BCF78[1].b;
        o->items[n].f0C = D_089BCF78[1].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 0xF;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (func_088BD1C8(kind, 2)) {
        o->items[n].f10 = id1;
        o->items[n].f14 = id2;
        o->items[n].f00 = D_08A295A0[2];
        o->items[n].f04 = D_089BCF78[2].a;
        o->items[n].f08 = D_089BCF78[2].b;
        o->items[n].f0C = D_089BCF78[2].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 0x10;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (func_088BD1C8(kind, 3)) {
        o->items[n].f10 = id1;
        o->items[n].f14 = id2;
        o->items[n].f00 = D_08A295A0[3];
        o->items[n].f04 = D_089BCF78[3].a;
        o->items[n].f08 = D_089BCF78[3].b;
        o->items[n].f0C = D_089BCF78[3].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 0x11;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (func_088BD1C8(kind, 4)) {
        o->items[n].f10 = id1;
        o->items[n].f14 = id2;
        o->items[n].f00 = D_08A295A0[4];
        o->items[n].f04 = D_089BCF78[4].a;
        o->items[n].f08 = D_089BCF78[4].b;
        o->items[n].f0C = D_089BCF78[4].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 0x12;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    o->items[n].f10 = id1;
    o->items[n].f14 = id2;
    o->items[n].f00 = D_08A295A0[5];
    o->items[n].f04 = D_089BCF78[5].a;
    o->items[n].f08 = D_089BCF78[5].b;
    o->items[n].f0C = D_089BCF78[5].c;
    o->items[n].f18 = y;
    o->items[n].f1C = 0x13;
    n++;
    o->f3E8 = n;
}
