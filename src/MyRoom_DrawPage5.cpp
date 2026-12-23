#include "game/funcs.h"
#include "game/my_room.h"
#include "game/layout.h"
struct __attribute__((aligned(16))) Pos {
    float x;
    float y;
    Pos() { x = 0.0f; y = 0.0f; }
};
union Color {
    unsigned int v;
    struct { unsigned char r, g, b, a; } c;
};
struct EntryC {
    int f0;
    int f4;
    int f8;
};

extern "C" {
extern struct Pos D_08B64F60;
extern const char D_089BD0A8[1];
extern const char *D_08A295A0[3];
extern struct EntryC D_089BCF78[3];
union Color Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, struct Pos *, struct Pos *, void *, unsigned int, int, int);
void MyRoom_HighlightPart(struct MyRoom *, int, bool);
int MyRoom_HasAccessory(struct MyRoom *);
void MyRoom_DrawPage5(struct MyRoom *);
}
void MyRoom_DrawPage5(struct MyRoom *s) {
    int i;
    int *p124 = &s->f124[0];
    for (i = 0; i < 3; i++) {
        void *txt = Chunk_Find((int *)(s->file), i + 0x50);
        if (txt) {
            Pos pos;
            union Color col;
            Layout_GetPartPos(((char *)&s->background), Layout_FindPart(((char *)&s->background), (int)(D_08A295A0[i])), &pos);
            pos.y += D_08B64F60.y * 0.5f;
            col = Layout_GetPartColorNamed(((char *)&s->background), D_08A295A0[i]);
            if (*p124 == i) {
                col.c.r = 0xD;
                col.c.g = 0x30;
                col.c.b = 0x48;
                void *txt2 = Chunk_Find((int *)(s->file), i + 0x438);
                if (txt2) {
                    Pos pos2;
                    union Color col2;
                    Layout_GetPartPos(((char *)&s->background), Layout_FindPart(((char *)&s->background), (int)(D_089BD0A8)), &pos2);
                    pos2.y += D_08B64F60.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(((char *)&s->background), D_089BD0A8);
                    Layout_DrawText(((char *)&s->background), &pos2, &D_08B64F60, txt2, col2.v, 0x10, 3);
                }
                MyRoom_HighlightPart(s, D_089BCF78[i].f0, false);
            }
            if (!MyRoom_HasAccessory(s) && i == 2) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            }
            Layout_DrawText(((char *)&s->background), &pos, &D_08B64F60, txt, col.v, 0x10, 3);
        }
    }
}
