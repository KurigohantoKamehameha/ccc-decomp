#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/my_room.h"
#include "game/actor_funcs.h"
#include "game/my_room_funcs.h"
#include "game/chunk_funcs.h"
#include "game/layout_globals.h"
#include "game/my_room_globals.h"
#include "game/layout_funcs.h"

struct Cur {
    int cursor, nextCursor, glassColumn, glassRow, legColumn, legRow;
};

extern "C" {
extern const char *D_08A295B8[12];
extern int D_08A295E8[12];
}

void MyRoom_DrawPage10(MyRoom *myRoom)
{
    Cur *c = ((Cur *)&myRoom->param);
    for (unsigned i = 0; i < 12; i++) {
        const char *txt = (const char *)Chunk_Find((int *)&myRoom->file, i + 110);
        if (txt) {
            Vec2Zero pos;
            LayoutColor col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, D_08A295B8[i]), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, D_08A295B8[i]);
            int sel = 0;
            if (myRoom->glassPickerActive)
                sel = c->glassColumn * 6 + c->glassRow;
            else if (myRoom->legPickerActive)
                sel = c->legColumn * 6 + c->legRow;
            bool off = false;
            int r = (int)Actor_FindById(g_Save.playerId);
            if (r) {
                switch (myRoom->mode) {
                case 6:
                    if (i + 1 == Actor_GetGlassColorId((Actor *)r))
                        off = true;
                    break;
                case 10:
                case 8:
                    if (i + 1 == Actor_GetLegColorId((Actor *)r))
                        off = true;
                    break;
                }
            }
            if (off) {
                col.r = 0x96;
                col.g = 0x96;
                col.b = 0x96;
            } else if (i == sel) {
                col.r = 0xD;
                col.g = 0x30;
                col.b = 0x48;
                MyRoom_HighlightPart(myRoom, (const char *)D_08A295E8[i], false);
            }
            if (i == sel) {
                const char *txt2 = (const char *)Chunk_Find((int *)&myRoom->file, i + 1110);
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
