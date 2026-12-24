#include "game/save.h"
#include "game/my_room.h"

extern "C" {
struct Str3 {
    int a, b, c;
};

extern int D_08A295A0[6];
extern struct Str3 D_089BCF78[6];
int Item_IsOwned(int, int);
int MyRoom_CountOwnedCostumes(int);

void MyRoom_BuildPlayerCostumes(MyRoom *myRoom)
{
    int kind, id1, id2;
    float y;
    int n;
    if (myRoom->playerCostumeCount > 0)
        return;
    kind = -1;
    id1 = -1;
    id2 = -1;
    switch (g_Save.playerId) {
    case 0:
        kind = 0x19;
        id1 = 0x14;
        id2 = 0x3FC;
        break;
    case 1:
        kind = 0x1A;
        id1 = 0x1A;
        id2 = 0x402;
        break;
    }
    y = 0.0f;
    n = 0;
    if (Item_IsOwned(kind, 0)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = (const char *)D_08A295A0[0];
        myRoom->playerCostumes[n].part = D_089BCF78[0].a;
        myRoom->playerCostumes[n].part2 = D_089BCF78[0].b;
        myRoom->playerCostumes[n].part3 = D_089BCF78[0].c;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 8;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 1)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = (const char *)D_08A295A0[1];
        myRoom->playerCostumes[n].part = D_089BCF78[1].a;
        myRoom->playerCostumes[n].part2 = D_089BCF78[1].b;
        myRoom->playerCostumes[n].part3 = D_089BCF78[1].c;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 9;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 2)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = (const char *)D_08A295A0[2];
        myRoom->playerCostumes[n].part = D_089BCF78[2].a;
        myRoom->playerCostumes[n].part2 = D_089BCF78[2].b;
        myRoom->playerCostumes[n].part3 = D_089BCF78[2].c;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 0xA;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 3)) {
        myRoom->playerCostumes[n].textId = id1;
        myRoom->playerCostumes[n].helpTextId = id2;
        myRoom->playerCostumes[n].name = (const char *)D_08A295A0[3];
        myRoom->playerCostumes[n].part = D_089BCF78[3].a;
        myRoom->playerCostumes[n].part2 = D_089BCF78[3].b;
        myRoom->playerCostumes[n].part3 = D_089BCF78[3].c;
        myRoom->playerCostumes[n].offsetY = y;
        myRoom->playerCostumes[n].costumeId = 0xB;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    switch (g_Save.playerId) {
    case 0:
        if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
            myRoom->playerCostumes[n].textId = id1;
            myRoom->playerCostumes[n].helpTextId = id2;
            myRoom->playerCostumes[n].name = (const char *)D_08A295A0[4];
            myRoom->playerCostumes[n].part = D_089BCF78[4].a;
            myRoom->playerCostumes[n].part2 = D_089BCF78[4].b;
            myRoom->playerCostumes[n].part3 = D_089BCF78[4].c;
            myRoom->playerCostumes[n].offsetY = y;
            myRoom->playerCostumes[n].costumeId = 0xC;
            n++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        break;
    case 1:
        if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
            myRoom->playerCostumes[n].textId = id1;
            myRoom->playerCostumes[n].helpTextId = id2;
            myRoom->playerCostumes[n].name = (const char *)D_08A295A0[4];
            myRoom->playerCostumes[n].part = D_089BCF78[4].a;
            myRoom->playerCostumes[n].part2 = D_089BCF78[4].b;
            myRoom->playerCostumes[n].part3 = D_089BCF78[4].c;
            myRoom->playerCostumes[n].offsetY = y;
            myRoom->playerCostumes[n].costumeId = 0xC;
            n++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        break;
    }
    myRoom->playerCostumes[n].textId = id1;
    myRoom->playerCostumes[n].helpTextId = id2;
    myRoom->playerCostumes[n].name = (const char *)D_08A295A0[5];
    myRoom->playerCostumes[n].part = D_089BCF78[5].a;
    myRoom->playerCostumes[n].part2 = D_089BCF78[5].b;
    myRoom->playerCostumes[n].part3 = D_089BCF78[5].c;
    myRoom->playerCostumes[n].offsetY = y;
    myRoom->playerCostumes[n].costumeId = 0xD;
    n++;
    myRoom->playerCostumeCount = n;
}
}
