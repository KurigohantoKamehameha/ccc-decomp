#include "game/color.h"
#include "game/vec_copy.h"
#include "game/my_room.h"
#include "game/layout.h"
#include "game/my_room_funcs.h"
#include "game/chunk_funcs.h"
#include "game/layout_globals.h"
#include "game/my_room_globals.h"

extern "C" {
ColorValue Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, Vec2Zero *, Vec2Zero *, void *, unsigned int, int, int);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

void MyRoom_DrawPage9(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param[0];
    struct MyRoomItem *it = myRoom->femaleItems;
    for (i = 0; i < myRoom->femaleItemCount; i++, it++) {
        void *txt = (void *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            ColorValue col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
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
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->femaleItemCount - 1) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            }
            if (*p124 == i) {
                void *txt2 = (void *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    ColorValue col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, D_089BD0A8), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(((char *)&myRoom->background), D_089BD0A8);
                    Layout_DrawText(((char *)&myRoom->background), &pos2, (Vec2Zero *)&g_LayoutTextScale, txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(((char *)&myRoom->background), &pos, (Vec2Zero *)&g_LayoutTextScale, txt, col.word, 0x10, 3);
        }
    }
}
