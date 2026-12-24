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

void MyRoom_BuildPlayerCostumes(struct MyRoom *o)
{
    int kind, id1, id2;
    float y;
    int n;
    if (o->playerCostumeCount > 0)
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
        o->playerCostumes[n].textId = id1;
        o->playerCostumes[n].helpTextId = id2;
        o->playerCostumes[n].name = (const char *)D_08A295A0[0];
        o->playerCostumes[n].part = D_089BCF78[0].a;
        o->playerCostumes[n].part2 = D_089BCF78[0].b;
        o->playerCostumes[n].part3 = D_089BCF78[0].c;
        o->playerCostumes[n].offsetY = y;
        o->playerCostumes[n].costumeId = 8;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 1)) {
        o->playerCostumes[n].textId = id1;
        o->playerCostumes[n].helpTextId = id2;
        o->playerCostumes[n].name = (const char *)D_08A295A0[1];
        o->playerCostumes[n].part = D_089BCF78[1].a;
        o->playerCostumes[n].part2 = D_089BCF78[1].b;
        o->playerCostumes[n].part3 = D_089BCF78[1].c;
        o->playerCostumes[n].offsetY = y;
        o->playerCostumes[n].costumeId = 9;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 2)) {
        o->playerCostumes[n].textId = id1;
        o->playerCostumes[n].helpTextId = id2;
        o->playerCostumes[n].name = (const char *)D_08A295A0[2];
        o->playerCostumes[n].part = D_089BCF78[2].a;
        o->playerCostumes[n].part2 = D_089BCF78[2].b;
        o->playerCostumes[n].part3 = D_089BCF78[2].c;
        o->playerCostumes[n].offsetY = y;
        o->playerCostumes[n].costumeId = 0xA;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 3)) {
        o->playerCostumes[n].textId = id1;
        o->playerCostumes[n].helpTextId = id2;
        o->playerCostumes[n].name = (const char *)D_08A295A0[3];
        o->playerCostumes[n].part = D_089BCF78[3].a;
        o->playerCostumes[n].part2 = D_089BCF78[3].b;
        o->playerCostumes[n].part3 = D_089BCF78[3].c;
        o->playerCostumes[n].offsetY = y;
        o->playerCostumes[n].costumeId = 0xB;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    switch (g_Save.playerId) {
    case 0:
        if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
            o->playerCostumes[n].textId = id1;
            o->playerCostumes[n].helpTextId = id2;
            o->playerCostumes[n].name = (const char *)D_08A295A0[4];
            o->playerCostumes[n].part = D_089BCF78[4].a;
            o->playerCostumes[n].part2 = D_089BCF78[4].b;
            o->playerCostumes[n].part3 = D_089BCF78[4].c;
            o->playerCostumes[n].offsetY = y;
            o->playerCostumes[n].costumeId = 0xC;
            n++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        break;
    case 1:
        if (MyRoom_CountOwnedCostumes(g_Save.playerId) > 0) {
            o->playerCostumes[n].textId = id1;
            o->playerCostumes[n].helpTextId = id2;
            o->playerCostumes[n].name = (const char *)D_08A295A0[4];
            o->playerCostumes[n].part = D_089BCF78[4].a;
            o->playerCostumes[n].part2 = D_089BCF78[4].b;
            o->playerCostumes[n].part3 = D_089BCF78[4].c;
            o->playerCostumes[n].offsetY = y;
            o->playerCostumes[n].costumeId = 0xC;
            n++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        break;
    }
    o->playerCostumes[n].textId = id1;
    o->playerCostumes[n].helpTextId = id2;
    o->playerCostumes[n].name = (const char *)D_08A295A0[5];
    o->playerCostumes[n].part = D_089BCF78[5].a;
    o->playerCostumes[n].part2 = D_089BCF78[5].b;
    o->playerCostumes[n].part3 = D_089BCF78[5].c;
    o->playerCostumes[n].offsetY = y;
    o->playerCostumes[n].costumeId = 0xD;
    n++;
    o->playerCostumeCount = n;
}
}
