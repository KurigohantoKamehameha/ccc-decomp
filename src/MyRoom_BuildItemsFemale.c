#include "game/my_room.h"
#include "game/save.h"
struct EntryC {
    int f0;
    int f4;
    int f8;
};

extern const char *D_08A295A0[6];
extern struct EntryC D_089BCF78[6];
int Item_IsOwned(int, int);
void MyRoom_BuildItemsFemale(struct MyRoom *s) {
    int idx;
    float y;
    int id1, id2;
    if (s->femaleItemCount > 0) return;
    y = 0.0f;
    idx = 0;
    id1 = 0x64;
    id2 = 0x44C;
    if (g_Save.playerId == 1) {
        if (Item_IsOwned(0x1E, 0)) {
            s->femaleItems[idx].textId = id1;
            s->femaleItems[idx].helpTextId = id2;
            s->femaleItems[idx].name = D_08A295A0[0];
            s->femaleItems[idx].part = D_089BCF78[0].f0;
            s->femaleItems[idx].f8 = D_089BCF78[0].f4;
            s->femaleItems[idx].fC = D_089BCF78[0].f8;
            s->femaleItems[idx].f18 = y;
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
            s->femaleItems[idx].part = D_089BCF78[1].f0;
            s->femaleItems[idx].f8 = D_089BCF78[1].f4;
            s->femaleItems[idx].fC = D_089BCF78[1].f8;
            s->femaleItems[idx].f18 = y;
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
            s->femaleItems[idx].part = D_089BCF78[2].f0;
            s->femaleItems[idx].f8 = D_089BCF78[2].f4;
            s->femaleItems[idx].fC = D_089BCF78[2].f8;
            s->femaleItems[idx].f18 = y;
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
            s->femaleItems[idx].part = D_089BCF78[3].f0;
            s->femaleItems[idx].f8 = D_089BCF78[3].f4;
            s->femaleItems[idx].fC = D_089BCF78[3].f8;
            s->femaleItems[idx].f18 = y;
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
            s->femaleItems[idx].part = D_089BCF78[4].f0;
            s->femaleItems[idx].f8 = D_089BCF78[4].f4;
            s->femaleItems[idx].fC = D_089BCF78[4].f8;
            s->femaleItems[idx].f18 = y;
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
    s->femaleItems[idx].part = D_089BCF78[5].f0;
    s->femaleItems[idx].f8 = D_089BCF78[5].f4;
    s->femaleItems[idx].fC = D_089BCF78[5].f8;
    s->femaleItems[idx].f18 = y;
    s->femaleItems[idx].costumeId = 0x25;
    s->femaleItemCount = idx + 1;
}
