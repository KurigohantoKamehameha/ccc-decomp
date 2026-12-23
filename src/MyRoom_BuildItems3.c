#include "game/save.h"
#include "game/my_room.h"

struct Str3 { int a, b, c; };
extern int D_08A295A0[2];
extern struct Str3 D_089BCF78[2];
int func_088BD3BC(int);
int func_088BD49C(int);
void MyRoom_BuildItems3(struct MyRoom *o) {
    float y;
    int n;
    if (o->items3Count > 0) return;
    y = 0.0f;
    n = 0;
    switch (g_Save.f8) {
    case 0:
        if (func_088BD3BC(0)) {
            o->items3[0].textId = 0x46;
            o->items3[0].helpTextId = 0x42E;
            o->items3[0].name = D_08A295A0[0];
            o->items3[0].part = D_089BCF78[0].a;
            o->items3[0].f8 = D_089BCF78[0].b;
            o->items3[0].fC = D_089BCF78[0].c;
            o->items3[0].f18 = y;
            o->items3[0].costumeId = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (func_088BD49C(0)) {
            o->items3[n].textId = 0x47;
            o->items3[n].helpTextId = 0x42F;
            o->items3[n].name = D_08A295A0[1];
            o->items3[n].part = D_089BCF78[1].a;
            o->items3[n].f8 = D_089BCF78[1].b;
            o->items3[n].fC = D_089BCF78[1].c;
            o->items3[n].f18 = y;
            o->items3[n].costumeId = 0x15;
            n++;
        }
        break;
    case 1:
        if (func_088BD3BC(1)) {
            o->items3[0].textId = 0x46;
            o->items3[0].helpTextId = 0x42E;
            o->items3[0].name = D_08A295A0[0];
            o->items3[0].part = D_089BCF78[0].a;
            o->items3[0].f8 = D_089BCF78[0].b;
            o->items3[0].fC = D_089BCF78[0].c;
            o->items3[0].f18 = y;
            o->items3[0].costumeId = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (func_088BD49C(1)) {
            o->items3[n].textId = 0x48;
            o->items3[n].helpTextId = 0x430;
            o->items3[n].name = D_08A295A0[1];
            o->items3[n].part = D_089BCF78[1].a;
            o->items3[n].f8 = D_089BCF78[1].b;
            o->items3[n].fC = D_089BCF78[1].c;
            o->items3[n].f18 = y;
            o->items3[n].costumeId = 0x16;
            n++;
        }
        break;
    }
    o->items3Count = n;
}
