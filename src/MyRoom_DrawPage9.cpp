#include "game/vec_copy.h"
#include "game/my_room.h"
#include "game/layout.h"
#include "game/my_room_funcs.h"
#include "game/chunk_funcs.h"
#include "game/layout_globals.h"
#include "game/my_room_globals.h"
#include "game/layout_funcs.h"

void MyRoom_DrawPage9(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param[0];
    struct MyRoomItem *it = myRoom->femaleItems;
    for (i = 0; i < myRoom->femaleItemCount; i++, it++) {
        const char *txt = (const char *)Chunk_Find((int *)(myRoom->file), it->textId);
        const char *name = it->name;
        if (txt && name) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, name), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, name);
            if (MyRoom_IsPlayerItem(myRoom, it->costumeId)) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (*p124 == i) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                MyRoom_HighlightPart(myRoom, (const char *)it->part, false);
            }
            if (!MyRoom_HasOtherCostume(myRoom) && i == myRoom->femaleItemCount - 1) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            }
            if (*p124 == i) {
                const char *txt2 = (const char *)Chunk_Find((int *)(myRoom->file), it->helpTextId);
                if (txt2) {
                    Vec2Zero pos2;
                    LayoutColor col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, D_089BD0A8), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, D_089BD0A8);
                    Layout_DrawText(&myRoom->background, (const Vec2 *)&pos2,
                        (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale), txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(&myRoom->background, (const Vec2 *)&pos, (const Vec2 *)((Vec2Zero *)&g_LayoutTextScale),
                txt, col.word, 0x10, 3);
        }
    }
}
