#include "game/color.h"
#include "game/vec_copy.h"
#include "game/funcs.h"
#include "game/my_room.h"
#include "game/layout.h"
struct EntryC {
    int part;
    int part2;
    int part3;
};

extern "C" {
extern Vec2Zero g_LayoutTextScale;
extern const char D_089BD0A8[1];
extern const char *D_08A295A0[3];
extern struct EntryC D_089BCF78[3];
ColorValue Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, Vec2Zero *, Vec2Zero *, void *, unsigned int, int, int);
void MyRoom_HighlightPart(struct MyRoom *, int, bool);
int MyRoom_HasAccessory(struct MyRoom *);
void MyRoom_DrawPage5(struct MyRoom *);
}
void MyRoom_DrawPage5(struct MyRoom *s) {
    int i;
    int *p124 = &s->param[0];
    for (i = 0; i < 3; i++) {
        void *txt = Chunk_Find((int *)(s->file), i + 0x50);
        if (txt) {
            Vec2Zero pos;
            ColorValue col;
            Layout_GetPartPos(((char *)&s->background), Layout_FindPart(((char *)&s->background), (int)(D_08A295A0[i])), &pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(((char *)&s->background), D_08A295A0[i]);
            if (*p124 == i) {
                col.c.r = 0xD;
                col.c.g = 0x30;
                col.c.b = 0x48;
                void *txt2 = Chunk_Find((int *)(s->file), i + 0x438);
                if (txt2) {
                    Vec2Zero pos2;
                    ColorValue col2;
                    Layout_GetPartPos(((char *)&s->background), Layout_FindPart(((char *)&s->background), (int)(D_089BD0A8)), &pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(((char *)&s->background), D_089BD0A8);
                    Layout_DrawText(((char *)&s->background), &pos2, &g_LayoutTextScale, txt2, col2.word, 0x10, 3);
                }
                MyRoom_HighlightPart(s, D_089BCF78[i].part, false);
            }
            if (!MyRoom_HasAccessory(s) && i == 2) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            }
            Layout_DrawText(((char *)&s->background), &pos, &g_LayoutTextScale, txt, col.word, 0x10, 3);
        }
    }
}
