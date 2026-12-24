#include "game/save.h"
#include "game/my_room.h"

extern "C" {
struct Str3 {
    int a, b, c;
};

extern int D_08A295A0[2];
extern struct Str3 D_089BCF78[2];
int MyRoom_CountExtraItems(int);
int MyRoom_CountOwnedCostumes(int);

void MyRoom_BuildItems3(MyRoom *myRoom)
{
    float y;
    int n;
    if (myRoom->items3Count > 0)
        return;
    y = 0.0f;
    n = 0;
    switch (g_Save.playerId) {
    case 0:
        if (MyRoom_CountExtraItems(0)) {
            myRoom->items3[0].textId = 0x46;
            myRoom->items3[0].helpTextId = 0x42E;
            myRoom->items3[0].name = (const char *)D_08A295A0[0];
            myRoom->items3[0].part = D_089BCF78[0].a;
            myRoom->items3[0].part2 = D_089BCF78[0].b;
            myRoom->items3[0].part3 = D_089BCF78[0].c;
            myRoom->items3[0].offsetY = y;
            myRoom->items3[0].costumeId = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (MyRoom_CountOwnedCostumes(0)) {
            myRoom->items3[n].textId = 0x47;
            myRoom->items3[n].helpTextId = 0x42F;
            myRoom->items3[n].name = (const char *)D_08A295A0[1];
            myRoom->items3[n].part = D_089BCF78[1].a;
            myRoom->items3[n].part2 = D_089BCF78[1].b;
            myRoom->items3[n].part3 = D_089BCF78[1].c;
            myRoom->items3[n].offsetY = y;
            myRoom->items3[n].costumeId = 0x15;
            n++;
        }
        break;
    case 1:
        if (MyRoom_CountExtraItems(1)) {
            myRoom->items3[0].textId = 0x46;
            myRoom->items3[0].helpTextId = 0x42E;
            myRoom->items3[0].name = (const char *)D_08A295A0[0];
            myRoom->items3[0].part = D_089BCF78[0].a;
            myRoom->items3[0].part2 = D_089BCF78[0].b;
            myRoom->items3[0].part3 = D_089BCF78[0].c;
            myRoom->items3[0].offsetY = y;
            myRoom->items3[0].costumeId = 0x14;
            n = 1;
        } else {
            y -= 21.0f;
        }
        if (MyRoom_CountOwnedCostumes(1)) {
            myRoom->items3[n].textId = 0x48;
            myRoom->items3[n].helpTextId = 0x430;
            myRoom->items3[n].name = (const char *)D_08A295A0[1];
            myRoom->items3[n].part = D_089BCF78[1].a;
            myRoom->items3[n].part2 = D_089BCF78[1].b;
            myRoom->items3[n].part3 = D_089BCF78[1].c;
            myRoom->items3[n].offsetY = y;
            myRoom->items3[n].costumeId = 0x16;
            n++;
        }
        break;
    }
    myRoom->items3Count = n;
}
}
