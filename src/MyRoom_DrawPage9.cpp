#include "game/color.h"
#include "game/vec_copy.h"
#include "game/funcs.h"
#include "game/my_room.h"
#include "game/layout.h"

extern "C" {
extern Vec2Zero g_LayoutTextScale;
extern const char D_089BD0A8[1];
ColorValue Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, Vec2Zero *, Vec2Zero *, void *, unsigned int, int, int);
void MyRoom_HighlightPart(struct MyRoom *, int, bool);
int MyRoom_IsPlayerItem(struct MyRoom *, int);
int MyRoom_HasOtherCostume(struct MyRoom *);
void MyRoom_DrawPage9(struct MyRoom *);
}

void MyRoom_DrawPage9(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param[0];
    struct MyRoomItem *it = myRoom->femaleItems;
    for (i = 0; i < myRoom->femaleItemCount; i++, it++) {
        void *txt = Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            ColorValue col;
            Layout_GetPartPos(((char *)&myRoom->background), Layout_FindPart(((char *)&myRoom->background), (int)(name)), &pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(((char *)&myRoom->background), name);
            if (MyRoom_IsPlayerItem(myRoom, it->costumeId)) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            } else if (*p124 == i) {
                col.c.r = 0xD;
                col.c.g = 0x30;
                col.c.b = 0x48;
                MyRoom_HighlightPart(myRoom, it->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->femaleItemCount - 1) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            }
            if (*p124 == i) {
                void *txt2 = Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    ColorValue col2;
                    Layout_GetPartPos(
                        ((char *)&myRoom->background), Layout_FindPart(((char *)&myRoom->background), (int)(D_089BD0A8)), &pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(((char *)&myRoom->background), D_089BD0A8);
                    Layout_DrawText(((char *)&myRoom->background), &pos2, &g_LayoutTextScale, txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(((char *)&myRoom->background), &pos, &g_LayoutTextScale, txt, col.word, 0x10, 3);
        }
    }
}
