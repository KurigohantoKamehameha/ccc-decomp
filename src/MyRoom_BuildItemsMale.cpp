#include "game/my_room.h"
#include "game/save.h"
#include "game/my_room_param.h"
#include "game/item_funcs.h"
#include "game/my_room_funcs.h"

extern "C" {
extern const char *D_08A295A0[6];
extern struct MyRoomPartNames D_089BCF78[6];

void MyRoom_BuildItemsMale(MyRoom *myRoom)
{
    int idx;
    float y;
    int id1, id2;
    if (myRoom->maleItemCount > 0)
        return;
    y = 0.0f;
    idx = 0;
    id1 = 0x5A;
    id2 = 0x442;
    if (g_Save.playerId == 0) {
        if (Item_IsOwned(0x1D, 0)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = D_08A295A0[0];
            myRoom->maleItems[idx].part = D_089BCF78[0].part;
            myRoom->maleItems[idx].part2 = D_089BCF78[0].part2;
            myRoom->maleItems[idx].part3 = D_089BCF78[0].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1A;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 1)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = D_08A295A0[1];
            myRoom->maleItems[idx].part = D_089BCF78[1].part;
            myRoom->maleItems[idx].part2 = D_089BCF78[1].part2;
            myRoom->maleItems[idx].part3 = D_089BCF78[1].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1B;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 2)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = D_08A295A0[2];
            myRoom->maleItems[idx].part = D_089BCF78[2].part;
            myRoom->maleItems[idx].part2 = D_089BCF78[2].part2;
            myRoom->maleItems[idx].part3 = D_089BCF78[2].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1C;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 3)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = D_08A295A0[3];
            myRoom->maleItems[idx].part = D_089BCF78[3].part;
            myRoom->maleItems[idx].part2 = D_089BCF78[3].part2;
            myRoom->maleItems[idx].part3 = D_089BCF78[3].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1D;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 4)) {
            myRoom->maleItems[idx].textId = id1;
            myRoom->maleItems[idx].helpTextId = id2;
            myRoom->maleItems[idx].name = D_08A295A0[4];
            myRoom->maleItems[idx].part = D_089BCF78[4].part;
            myRoom->maleItems[idx].part2 = D_089BCF78[4].part2;
            myRoom->maleItems[idx].part3 = D_089BCF78[4].part3;
            myRoom->maleItems[idx].offsetY = y;
            myRoom->maleItems[idx].costumeId = 0x1E;
            idx++;
        } else {
            y -= 21.0f;
        }
    }
    myRoom->maleItems[idx].textId = 0x5F;
    myRoom->maleItems[idx].helpTextId = 0x447;
    myRoom->maleItems[idx].name = D_08A295A0[5];
    myRoom->maleItems[idx].part = D_089BCF78[5].part;
    myRoom->maleItems[idx].part2 = D_089BCF78[5].part2;
    myRoom->maleItems[idx].part3 = D_089BCF78[5].part3;
    myRoom->maleItems[idx].offsetY = y;
    myRoom->maleItems[idx].costumeId = 0x1F;
    myRoom->maleItemCount = idx + 1;
}
}
