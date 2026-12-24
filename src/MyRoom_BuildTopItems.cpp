#include "game/funcs.h"
#include "game/my_room.h"

extern "C" {
struct Str3 {
    int a, b, c;
};

extern int D_08A295A0[5];
extern struct Str3 D_089BCF78[5];
int MyRoom_HasFlag4A(struct MyRoom *);
int MyRoom_HasFlag4B(struct MyRoom *);
int MyRoom_HasFlag7D(struct MyRoom *);

void MyRoom_BuildTopItems(struct MyRoom *o)
{
    float y;
    int n;
    unsigned char flag;
    if (o->topCount > 0)
        return;
    y = 0.0f;
    n = 0;
    o->topItems[n].textId = 0;
    o->topItems[n].helpTextId = 0x3E8;
    o->topItems[n].name = (const char *)D_08A295A0[0];
    o->topItems[n].part = D_089BCF78[0].a;
    o->topItems[n].part2 = D_089BCF78[0].b;
    o->topItems[n].part3 = D_089BCF78[0].c;
    o->topItems[n].offsetY = y;
    o->topItems[n].costumeId = 0;
    n++;
    if (MyRoom_HasFlag4A(o)) {
        o->topItems[n].textId = 1;
        o->topItems[n].helpTextId = 0x3E9;
        o->topItems[n].name = (const char *)D_08A295A0[1];
        o->topItems[n].part = D_089BCF78[1].a;
        o->topItems[n].part2 = D_089BCF78[1].b;
        o->topItems[n].part3 = D_089BCF78[1].c;
        o->topItems[n].offsetY = y;
        o->topItems[n].costumeId = 1;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag4B(o)) {
        o->topItems[n].textId = 2;
        o->topItems[n].helpTextId = 0x3EA;
        o->topItems[n].name = (const char *)D_08A295A0[2];
        o->topItems[n].part = D_089BCF78[2].a;
        o->topItems[n].part2 = D_089BCF78[2].b;
        o->topItems[n].part3 = D_089BCF78[2].c;
        o->topItems[n].offsetY = y;
        o->topItems[n].costumeId = 2;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag7D(o)) {
        o->topItems[n].textId = 3;
        o->topItems[n].helpTextId = 0x3EB;
        o->topItems[n].name = (const char *)D_08A295A0[3];
        o->topItems[n].part = D_089BCF78[3].a;
        o->topItems[n].part2 = D_089BCF78[3].b;
        o->topItems[n].part3 = D_089BCF78[3].c;
        o->topItems[n].offsetY = y;
        o->topItems[n].costumeId = 3;
        n++;
    } else {
        y -= 21.0f;
    }
    flag = 0;
    if (Flag_Get(0x2A) || Flag_Get(0x3A9)) {
        flag = 1;
    }
    int f2 = flag & 0xFF;
    o->topItems[n].textId = f2 ? 5 : 4;
    o->topItems[n].helpTextId = f2 ? 0x3ED : 0x3EC;
    o->topItems[n].name = (const char *)D_08A295A0[4];
    o->topItems[n].part = D_089BCF78[4].a;
    o->topItems[n].part2 = D_089BCF78[4].b;
    o->topItems[n].part3 = D_089BCF78[4].c;
    o->topItems[n].offsetY = y;
    o->topItems[n].costumeId = 4;
    n++;
    o->topCount = n;
}
}
