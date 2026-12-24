#include "game/save.h"
#include "game/my_room.h"

extern "C" {
struct Str3 {
    int a, b, c;
};

extern int D_08A295A0[6];
extern struct Str3 D_089BCF78[6];
int Item_IsOwned(int, int);

void MyRoom_BuildServantCostumes(struct MyRoom *o)
{
    int kind, id1, id2;
    float y;
    int n;
    if (o->servantCostumeCount > 0)
        return;
    kind = -1;
    id1 = -1;
    id2 = -1;
    switch (g_Save.servantId) {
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
    if (Item_IsOwned(kind, 0)) {
        o->servantCostumes[n].textId = id1;
        o->servantCostumes[n].helpTextId = id2;
        o->servantCostumes[n].name = (const char *)D_08A295A0[0];
        o->servantCostumes[n].part = D_089BCF78[0].a;
        o->servantCostumes[n].part2 = D_089BCF78[0].b;
        o->servantCostumes[n].part3 = D_089BCF78[0].c;
        o->servantCostumes[n].offsetY = y;
        o->servantCostumes[n].costumeId = 0xE;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 1) && g_Save.servantId != 0x14) {
        o->servantCostumes[n].textId = id1;
        o->servantCostumes[n].helpTextId = id2;
        o->servantCostumes[n].name = (const char *)D_08A295A0[1];
        o->servantCostumes[n].part = D_089BCF78[1].a;
        o->servantCostumes[n].part2 = D_089BCF78[1].b;
        o->servantCostumes[n].part3 = D_089BCF78[1].c;
        o->servantCostumes[n].offsetY = y;
        o->servantCostumes[n].costumeId = 0xF;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 2)) {
        o->servantCostumes[n].textId = id1;
        o->servantCostumes[n].helpTextId = id2;
        o->servantCostumes[n].name = (const char *)D_08A295A0[2];
        o->servantCostumes[n].part = D_089BCF78[2].a;
        o->servantCostumes[n].part2 = D_089BCF78[2].b;
        o->servantCostumes[n].part3 = D_089BCF78[2].c;
        o->servantCostumes[n].offsetY = y;
        o->servantCostumes[n].costumeId = 0x10;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 3)) {
        o->servantCostumes[n].textId = id1;
        o->servantCostumes[n].helpTextId = id2;
        o->servantCostumes[n].name = (const char *)D_08A295A0[3];
        o->servantCostumes[n].part = D_089BCF78[3].a;
        o->servantCostumes[n].part2 = D_089BCF78[3].b;
        o->servantCostumes[n].part3 = D_089BCF78[3].c;
        o->servantCostumes[n].offsetY = y;
        o->servantCostumes[n].costumeId = 0x11;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 4)) {
        o->servantCostumes[n].textId = id1;
        o->servantCostumes[n].helpTextId = id2;
        o->servantCostumes[n].name = (const char *)D_08A295A0[4];
        o->servantCostumes[n].part = D_089BCF78[4].a;
        o->servantCostumes[n].part2 = D_089BCF78[4].b;
        o->servantCostumes[n].part3 = D_089BCF78[4].c;
        o->servantCostumes[n].offsetY = y;
        o->servantCostumes[n].costumeId = 0x12;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    o->servantCostumes[n].textId = id1;
    o->servantCostumes[n].helpTextId = id2;
    o->servantCostumes[n].name = (const char *)D_08A295A0[5];
    o->servantCostumes[n].part = D_089BCF78[5].a;
    o->servantCostumes[n].part2 = D_089BCF78[5].b;
    o->servantCostumes[n].part3 = D_089BCF78[5].c;
    o->servantCostumes[n].offsetY = y;
    o->servantCostumes[n].costumeId = 0x13;
    n++;
    o->servantCostumeCount = n;
}
}
