#include "game/my_room.h"
#include "game/save.h"
#include "game/my_room_param.h"

extern "C" {
extern const char *D_08A295A0[6];
extern struct MyRoomPartNames D_089BCF78[6];
int Item_IsOwned(int, int);

void MyRoom_BuildItemsFemale(struct MyRoom *s)
{
    int idx;
    float y;
    int id1, id2;
    if (s->femaleItemCount > 0)
        return;
    y = 0.0f;
    idx = 0;
    id1 = 0x64;
    id2 = 0x44C;
    if (g_Save.playerId == 1) {
        if (Item_IsOwned(0x1E, 0)) {
            s->femaleItems[idx].textId = id1;
            s->femaleItems[idx].helpTextId = id2;
            s->femaleItems[idx].name = D_08A295A0[0];
            s->femaleItems[idx].part = D_089BCF78[0].part;
            s->femaleItems[idx].part2 = D_089BCF78[0].part2;
            s->femaleItems[idx].part3 = D_089BCF78[0].part3;
            s->femaleItems[idx].offsetY = y;
            s->femaleItems[idx].costumeId = 0x20;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 1)) {
            s->femaleItems[idx].textId = id1;
            s->femaleItems[idx].helpTextId = id2;
            s->femaleItems[idx].name = D_08A295A0[1];
            s->femaleItems[idx].part = D_089BCF78[1].part;
            s->femaleItems[idx].part2 = D_089BCF78[1].part2;
            s->femaleItems[idx].part3 = D_089BCF78[1].part3;
            s->femaleItems[idx].offsetY = y;
            s->femaleItems[idx].costumeId = 0x21;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 2)) {
            s->femaleItems[idx].textId = id1;
            s->femaleItems[idx].helpTextId = id2;
            s->femaleItems[idx].name = D_08A295A0[2];
            s->femaleItems[idx].part = D_089BCF78[2].part;
            s->femaleItems[idx].part2 = D_089BCF78[2].part2;
            s->femaleItems[idx].part3 = D_089BCF78[2].part3;
            s->femaleItems[idx].offsetY = y;
            s->femaleItems[idx].costumeId = 0x22;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 3)) {
            s->femaleItems[idx].textId = id1;
            s->femaleItems[idx].helpTextId = id2;
            s->femaleItems[idx].name = D_08A295A0[3];
            s->femaleItems[idx].part = D_089BCF78[3].part;
            s->femaleItems[idx].part2 = D_089BCF78[3].part2;
            s->femaleItems[idx].part3 = D_089BCF78[3].part3;
            s->femaleItems[idx].offsetY = y;
            s->femaleItems[idx].costumeId = 0x23;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1E, 4)) {
            s->femaleItems[idx].textId = id1;
            s->femaleItems[idx].helpTextId = id2;
            s->femaleItems[idx].name = D_08A295A0[4];
            s->femaleItems[idx].part = D_089BCF78[4].part;
            s->femaleItems[idx].part2 = D_089BCF78[4].part2;
            s->femaleItems[idx].part3 = D_089BCF78[4].part3;
            s->femaleItems[idx].offsetY = y;
            s->femaleItems[idx].costumeId = 0x24;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
    }
    s->femaleItems[idx].textId = id1;
    s->femaleItems[idx].helpTextId = id2;
    s->femaleItems[idx].name = D_08A295A0[5];
    s->femaleItems[idx].part = D_089BCF78[5].part;
    s->femaleItems[idx].part2 = D_089BCF78[5].part2;
    s->femaleItems[idx].part3 = D_089BCF78[5].part3;
    s->femaleItems[idx].offsetY = y;
    s->femaleItems[idx].costumeId = 0x25;
    s->femaleItemCount = idx + 1;
}
}
