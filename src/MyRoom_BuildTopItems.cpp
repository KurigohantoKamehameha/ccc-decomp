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

void MyRoom_BuildTopItems(MyRoom *myRoom)
{
    float y;
    int n;
    unsigned char flag;
    if (myRoom->topCount > 0)
        return;
    y = 0.0f;
    n = 0;
    myRoom->topItems[n].textId = 0;
    myRoom->topItems[n].helpTextId = 0x3E8;
    myRoom->topItems[n].name = (const char *)D_08A295A0[0];
    myRoom->topItems[n].part = D_089BCF78[0].a;
    myRoom->topItems[n].part2 = D_089BCF78[0].b;
    myRoom->topItems[n].part3 = D_089BCF78[0].c;
    myRoom->topItems[n].offsetY = y;
    myRoom->topItems[n].costumeId = 0;
    n++;
    if (MyRoom_HasFlag4A(myRoom)) {
        myRoom->topItems[n].textId = 1;
        myRoom->topItems[n].helpTextId = 0x3E9;
        myRoom->topItems[n].name = (const char *)D_08A295A0[1];
        myRoom->topItems[n].part = D_089BCF78[1].a;
        myRoom->topItems[n].part2 = D_089BCF78[1].b;
        myRoom->topItems[n].part3 = D_089BCF78[1].c;
        myRoom->topItems[n].offsetY = y;
        myRoom->topItems[n].costumeId = 1;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag4B(myRoom)) {
        myRoom->topItems[n].textId = 2;
        myRoom->topItems[n].helpTextId = 0x3EA;
        myRoom->topItems[n].name = (const char *)D_08A295A0[2];
        myRoom->topItems[n].part = D_089BCF78[2].a;
        myRoom->topItems[n].part2 = D_089BCF78[2].b;
        myRoom->topItems[n].part3 = D_089BCF78[2].c;
        myRoom->topItems[n].offsetY = y;
        myRoom->topItems[n].costumeId = 2;
        n++;
    } else {
        y -= 21.0f;
    }
    if (MyRoom_HasFlag7D(myRoom)) {
        myRoom->topItems[n].textId = 3;
        myRoom->topItems[n].helpTextId = 0x3EB;
        myRoom->topItems[n].name = (const char *)D_08A295A0[3];
        myRoom->topItems[n].part = D_089BCF78[3].a;
        myRoom->topItems[n].part2 = D_089BCF78[3].b;
        myRoom->topItems[n].part3 = D_089BCF78[3].c;
        myRoom->topItems[n].offsetY = y;
        myRoom->topItems[n].costumeId = 3;
        n++;
    } else {
        y -= 21.0f;
    }
    flag = 0;
    if (Flag_Get(0x2A) || Flag_Get(0x3A9)) {
        flag = 1;
    }
    int f2 = flag & 0xFF;
    myRoom->topItems[n].textId = f2 ? 5 : 4;
    myRoom->topItems[n].helpTextId = f2 ? 0x3ED : 0x3EC;
    myRoom->topItems[n].name = (const char *)D_08A295A0[4];
    myRoom->topItems[n].part = D_089BCF78[4].a;
    myRoom->topItems[n].part2 = D_089BCF78[4].b;
    myRoom->topItems[n].part3 = D_089BCF78[4].c;
    myRoom->topItems[n].offsetY = y;
    myRoom->topItems[n].costumeId = 4;
    n++;
    myRoom->topCount = n;
}
}
