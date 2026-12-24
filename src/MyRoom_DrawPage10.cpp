#include "game/color.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/my_room.h"
#include "game/actor_funcs.h"
#include "game/my_room_funcs.h"
#include "game/chunk_funcs.h"
#include "game/layout_globals.h"
#include "game/my_room_globals.h"

struct Cur {
    int cursor, nextCursor, glassColumn, glassRow, legColumn, legRow;
};

extern "C" {
extern const char *D_08A295B8[12];
extern int D_08A295E8[12];
ColorValue Layout_GetPartColorNamed(Layout *, const char *);
void Layout_DrawText(Layout *, Vec2Zero *, Vec2Zero *, void *, unsigned int, int, int);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

void MyRoom_DrawPage10(MyRoom *myRoom)
{
    Cur *c = ((Cur *)&myRoom->param);
    for (unsigned i = 0; i < 12; i++) {
        void *txt = (void *)Chunk_Find((int *)&myRoom->file, i + 110);
        if (txt) {
            Vec2Zero pos;
            ColorValue col;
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
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            } else if (i == sel) {
                col.c.r = 0xD;
                col.c.g = 0x30;
                col.c.b = 0x48;
                MyRoom_HighlightPart(myRoom, (const char *)D_08A295E8[i], false);
            }
            if (i == sel) {
                void *txt2 = (void *)Chunk_Find((int *)&myRoom->file, i + 1110);
                if (txt2) {
                    Vec2Zero pos2;
                    ColorValue col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, D_089BD0A8), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, D_089BD0A8);
                    Layout_DrawText(&myRoom->background, &pos2, (Vec2Zero *)&g_LayoutTextScale, txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(&myRoom->background, &pos, (Vec2Zero *)&g_LayoutTextScale, txt, col.word, 0x10, 3);
        }
    }
}
