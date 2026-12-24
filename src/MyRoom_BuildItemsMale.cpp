#include "game/my_room.h"
#include "game/save.h"
#include "game/my_room_param.h"

extern "C" {
extern const char *D_08A295A0[6];
extern struct MyRoomPartNames D_089BCF78[6];
int Item_IsOwned(int, int);

void MyRoom_BuildItemsMale(struct MyRoom *s)
{
    int idx;
    float y;
    int id1, id2;
    if (s->maleItemCount > 0)
        return;
    y = 0.0f;
    idx = 0;
    id1 = 0x5A;
    id2 = 0x442;
    if (g_Save.playerId == 0) {
        if (Item_IsOwned(0x1D, 0)) {
            s->maleItems[idx].textId = id1;
            s->maleItems[idx].helpTextId = id2;
            s->maleItems[idx].name = D_08A295A0[0];
            s->maleItems[idx].part = D_089BCF78[0].part;
            s->maleItems[idx].part2 = D_089BCF78[0].part2;
            s->maleItems[idx].part3 = D_089BCF78[0].part3;
            s->maleItems[idx].offsetY = y;
            s->maleItems[idx].costumeId = 0x1A;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 1)) {
            s->maleItems[idx].textId = id1;
            s->maleItems[idx].helpTextId = id2;
            s->maleItems[idx].name = D_08A295A0[1];
            s->maleItems[idx].part = D_089BCF78[1].part;
            s->maleItems[idx].part2 = D_089BCF78[1].part2;
            s->maleItems[idx].part3 = D_089BCF78[1].part3;
            s->maleItems[idx].offsetY = y;
            s->maleItems[idx].costumeId = 0x1B;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 2)) {
            s->maleItems[idx].textId = id1;
            s->maleItems[idx].helpTextId = id2;
            s->maleItems[idx].name = D_08A295A0[2];
            s->maleItems[idx].part = D_089BCF78[2].part;
            s->maleItems[idx].part2 = D_089BCF78[2].part2;
            s->maleItems[idx].part3 = D_089BCF78[2].part3;
            s->maleItems[idx].offsetY = y;
            s->maleItems[idx].costumeId = 0x1C;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 3)) {
            s->maleItems[idx].textId = id1;
            s->maleItems[idx].helpTextId = id2;
            s->maleItems[idx].name = D_08A295A0[3];
            s->maleItems[idx].part = D_089BCF78[3].part;
            s->maleItems[idx].part2 = D_089BCF78[3].part2;
            s->maleItems[idx].part3 = D_089BCF78[3].part3;
            s->maleItems[idx].offsetY = y;
            s->maleItems[idx].costumeId = 0x1D;
            idx++;
        } else {
            y -= 21.0f;
        }
        id1++;
        id2++;
        if (Item_IsOwned(0x1D, 4)) {
            s->maleItems[idx].textId = id1;
            s->maleItems[idx].helpTextId = id2;
            s->maleItems[idx].name = D_08A295A0[4];
            s->maleItems[idx].part = D_089BCF78[4].part;
            s->maleItems[idx].part2 = D_089BCF78[4].part2;
            s->maleItems[idx].part3 = D_089BCF78[4].part3;
            s->maleItems[idx].offsetY = y;
            s->maleItems[idx].costumeId = 0x1E;
            idx++;
        } else {
            y -= 21.0f;
        }
    }
    s->maleItems[idx].textId = 0x5F;
    s->maleItems[idx].helpTextId = 0x447;
    s->maleItems[idx].name = D_08A295A0[5];
    s->maleItems[idx].part = D_089BCF78[5].part;
    s->maleItems[idx].part2 = D_089BCF78[5].part2;
    s->maleItems[idx].part3 = D_089BCF78[5].part3;
    s->maleItems[idx].offsetY = y;
    s->maleItems[idx].costumeId = 0x1F;
    s->maleItemCount = idx + 1;
}
}
