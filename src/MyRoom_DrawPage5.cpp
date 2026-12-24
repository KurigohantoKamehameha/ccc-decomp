#include "game/color.h"
#include "game/vec_copy.h"
#include "game/my_room.h"
#include "game/layout.h"
#include "game/my_room_param.h"
#include "game/my_room_funcs.h"
#include "game/chunk_funcs.h"
extern "C" {
extern Vec2Zero g_LayoutTextScale;
extern const char D_089BD0A8[1];
extern const char *D_08A295A0[3];
extern struct MyRoomPartNames D_089BCF78[3];
ColorValue Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, Vec2Zero *, Vec2Zero *, void *, unsigned int, int, int);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

void MyRoom_DrawPage5(MyRoom *myRoom)
{
    int i;
    int *p124 = &myRoom->param[0];
    for (i = 0; i < 3; i++) {
        void *txt = (void *)Chunk_Find((int *)(myRoom->file), i + 0x50);
        if (txt) {
            Vec2Zero pos;
            ColorValue col;
            Layout_GetPartPos(&myRoom->background, Layout_FindPart(&myRoom->background, (D_08A295A0[i])), (Vec2 *)&pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&myRoom->background, D_08A295A0[i]);
            if (*p124 == i) {
                col.c.r = 0xD;
                col.c.g = 0x30;
                col.c.b = 0x48;
                void *txt2 = (void *)Chunk_Find((int *)(myRoom->file), i + 0x438);
                if (txt2) {
                    Vec2Zero pos2;
                    ColorValue col2;
                    Layout_GetPartPos(
                        &myRoom->background, Layout_FindPart(&myRoom->background, D_089BD0A8), (Vec2 *)&pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&myRoom->background, D_089BD0A8);
                    Layout_DrawText(&myRoom->background, &pos2, &g_LayoutTextScale, txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(myRoom, (const char *)D_089BCF78[i].part, false);
            }
            if (!MyRoom_HasAccessory(myRoom) && i == 2) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            }
            Layout_DrawText(&myRoom->background, &pos, &g_LayoutTextScale, txt, col.word, 0x10, 3);
        }
    }
}
