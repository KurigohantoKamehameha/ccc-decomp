#include "game/funcs.h"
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
    char pad0[0x1C0];
    struct Item items[5];
    int f260;
};
struct Str3 { int a, b, c; };
extern int D_08A295A0[5];
extern struct Str3 D_089BCF78[5];
int MyRoom_HasFlag4A(struct Obj *);
int MyRoom_HasFlag4B(struct Obj *);
int MyRoom_HasFlag7D(struct Obj *);
void MyRoom_BuildTopItems(struct Obj *o) {
    float y;
    int n;
    unsigned char flag;
    if (o->f260 > 0) return;
    y = 0.0f;
    n = 0;
    o->items[n].f10 = 0;
    o->items[n].f14 = 0x3E8;
    o->items[n].f00 = D_08A295A0[0];
    o->items[n].f04 = D_089BCF78[0].a;
    o->items[n].f08 = D_089BCF78[0].b;
    o->items[n].f0C = D_089BCF78[0].c;
    o->items[n].f18 = y;
    o->items[n].f1C = 0;
    n++;
    if (MyRoom_HasFlag4A(o)) {
        o->items[n].f10 = 1;
        o->items[n].f14 = 0x3E9;
        o->items[n].f00 = D_08A295A0[1];
        o->items[n].f04 = D_089BCF78[1].a;
        o->items[n].f08 = D_089BCF78[1].b;
        o->items[n].f0C = D_089BCF78[1].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 1;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag4B(o)) {
        o->items[n].f10 = 2;
        o->items[n].f14 = 0x3EA;
        o->items[n].f00 = D_08A295A0[2];
        o->items[n].f04 = D_089BCF78[2].a;
        o->items[n].f08 = D_089BCF78[2].b;
        o->items[n].f0C = D_089BCF78[2].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 2;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag7D(o)) {
        o->items[n].f10 = 3;
        o->items[n].f14 = 0x3EB;
        o->items[n].f00 = D_08A295A0[3];
        o->items[n].f04 = D_089BCF78[3].a;
        o->items[n].f08 = D_089BCF78[3].b;
        o->items[n].f0C = D_089BCF78[3].c;
        o->items[n].f18 = y;
        o->items[n].f1C = 3;
        n++;
    } else {
        y -= 21.0f;
    }
    flag = 0;
    if (Flag_Get(0x2A) || Flag_Get(0x3A9)) {
        flag = 1;
    }
    int f2 = flag & 0xFF; o->items[n].f10 = f2 ? 5 : 4; o->items[n].f14 = f2 ? 0x3ED : 0x3EC;
    o->items[n].f00 = D_08A295A0[4];
    o->items[n].f04 = D_089BCF78[4].a;
    o->items[n].f08 = D_089BCF78[4].b;
    o->items[n].f0C = D_089BCF78[4].c;
    o->items[n].f18 = y;
    o->items[n].f1C = 4;
    n++;
    o->f260 = n;
}
