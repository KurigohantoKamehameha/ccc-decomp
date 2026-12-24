#include "game/save.h"
#include "game/my_room.h"
#include "game/item_funcs.h"
#include "game/my_room_funcs.h"
#include "game/chara_ids.h"

extern "C" {
struct Str3 {
    int a, b, c;
};

extern int D_08A295A0[6];
extern struct Str3 D_089BCF78[6];

void MyRoom_BuildServantCostumes(MyRoom *myRoom)
{
    int kind, id1, id2;
    float y;
    int n;
    if (myRoom->servantCostumeCount > 0)
        return;
    kind = -1;
    id1 = -1;
    id2 = -1;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        kind = 0x15;
        id1 = 0x28;
        id2 = 0x410;
        break;
    case CHARA_ARCHER:
        kind = 0x16;
        id1 = 0x2E;
        id2 = 0x416;
        break;
    case CHARA_CASTER:
        kind = 0x17;
        id1 = 0x34;
        id2 = 0x41C;
        break;
    case CHARA_GILGAMESH:
        kind = 0x18;
        id1 = 0x3A;
        id2 = 0x422;
        break;
    }
    y = 0.0f;
    n = 0;
    if (Item_IsOwned(kind, 0)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = (const char *)D_08A295A0[0];
        myRoom->servantCostumes[n].part = D_089BCF78[0].a;
        myRoom->servantCostumes[n].part2 = D_089BCF78[0].b;
        myRoom->servantCostumes[n].part3 = D_089BCF78[0].c;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0xE;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 1) && g_Save.servantId != CHARA_GILGAMESH) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = (const char *)D_08A295A0[1];
        myRoom->servantCostumes[n].part = D_089BCF78[1].a;
        myRoom->servantCostumes[n].part2 = D_089BCF78[1].b;
        myRoom->servantCostumes[n].part3 = D_089BCF78[1].c;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0xF;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 2)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = (const char *)D_08A295A0[2];
        myRoom->servantCostumes[n].part = D_089BCF78[2].a;
        myRoom->servantCostumes[n].part2 = D_089BCF78[2].b;
        myRoom->servantCostumes[n].part3 = D_089BCF78[2].c;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0x10;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 3)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = (const char *)D_08A295A0[3];
        myRoom->servantCostumes[n].part = D_089BCF78[3].a;
        myRoom->servantCostumes[n].part2 = D_089BCF78[3].b;
        myRoom->servantCostumes[n].part3 = D_089BCF78[3].c;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0x11;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    if (Item_IsOwned(kind, 4)) {
        myRoom->servantCostumes[n].textId = id1;
        myRoom->servantCostumes[n].helpTextId = id2;
        myRoom->servantCostumes[n].name = (const char *)D_08A295A0[4];
        myRoom->servantCostumes[n].part = D_089BCF78[4].a;
        myRoom->servantCostumes[n].part2 = D_089BCF78[4].b;
        myRoom->servantCostumes[n].part3 = D_089BCF78[4].c;
        myRoom->servantCostumes[n].offsetY = y;
        myRoom->servantCostumes[n].costumeId = 0x12;
        n++;
    } else {
        y -= 21.0f;
    }
    id1++;
    id2++;
    myRoom->servantCostumes[n].textId = id1;
    myRoom->servantCostumes[n].helpTextId = id2;
    myRoom->servantCostumes[n].name = (const char *)D_08A295A0[5];
    myRoom->servantCostumes[n].part = D_089BCF78[5].a;
    myRoom->servantCostumes[n].part2 = D_089BCF78[5].b;
    myRoom->servantCostumes[n].part3 = D_089BCF78[5].c;
    myRoom->servantCostumes[n].offsetY = y;
    myRoom->servantCostumes[n].costumeId = 0x13;
    n++;
    myRoom->servantCostumeCount = n;
}
}
