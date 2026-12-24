#include "game/my_room.h"
#include "game/save.h"
#include "game/my_room_param.h"
#include "game/item_funcs.h"
#include "game/my_room_funcs.h"

extern "C" {
extern const char *D_08A295A0[6];
extern struct MyRoomPartNames D_089BCF78[6];

void MyRoom_BuildItemsFemale(MyRoom *myRoom)
{
    int idx;
    float y;
    int id1, id2;
    if (myRoom->femaleItemCount > 0)
        return;
    y = 0.0f;
    idx = 0;
    id1 = 0x64;
    id2 = 0x44C;
    if (g_Save.playerId == 1) {
        if (Item_IsOwned(0x1E, 0)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = D_08A295A0[0];
            myRoom->femaleItems[idx].part = D_089BCF78[0].part;
            myRoom->femaleItems[idx].part2 = D_089BCF78[0].part2;
            myRoom->femaleItems[idx].part3 = D_089BCF78[0].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x20;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 1)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = D_08A295A0[1];
            myRoom->femaleItems[idx].part = D_089BCF78[1].part;
            myRoom->femaleItems[idx].part2 = D_089BCF78[1].part2;
            myRoom->femaleItems[idx].part3 = D_089BCF78[1].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x21;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 2)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = D_08A295A0[2];
            myRoom->femaleItems[idx].part = D_089BCF78[2].part;
            myRoom->femaleItems[idx].part2 = D_089BCF78[2].part2;
            myRoom->femaleItems[idx].part3 = D_089BCF78[2].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x22;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 3)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = D_08A295A0[3];
            myRoom->femaleItems[idx].part = D_089BCF78[3].part;
            myRoom->femaleItems[idx].part2 = D_089BCF78[3].part2;
            myRoom->femaleItems[idx].part3 = D_089BCF78[3].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x23;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 4)) {
            myRoom->femaleItems[idx].textId = id1;
            myRoom->femaleItems[idx].helpTextId = id2;
            myRoom->femaleItems[idx].name = D_08A295A0[4];
            myRoom->femaleItems[idx].part = D_089BCF78[4].part;
            myRoom->femaleItems[idx].part2 = D_089BCF78[4].part2;
            myRoom->femaleItems[idx].part3 = D_089BCF78[4].part3;
            myRoom->femaleItems[idx].offsetY = y;
            myRoom->femaleItems[idx].costumeId = 0x24;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
    }
    myRoom->femaleItems[idx].textId = id1;
    myRoom->femaleItems[idx].helpTextId = id2;
    myRoom->femaleItems[idx].name = D_08A295A0[5];
    myRoom->femaleItems[idx].part = D_089BCF78[5].part;
    myRoom->femaleItems[idx].part2 = D_089BCF78[5].part2;
    myRoom->femaleItems[idx].part3 = D_089BCF78[5].part3;
    myRoom->femaleItems[idx].offsetY = y;
    myRoom->femaleItems[idx].costumeId = 0x25;
    myRoom->femaleItemCount = idx + 1;
}
}
