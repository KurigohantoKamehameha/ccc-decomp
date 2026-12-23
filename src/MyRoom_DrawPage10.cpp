#include "game/color.h"
#include "game/funcs.h"
#include "game/layout.h"
struct __attribute__((aligned(16))) Pos { float x, y; Pos() { x = 0.0f; y = 0.0f; } };
struct Cur { int f0, f4, f8, fC, f10, f14; };
struct Obj { char p0[0x50]; Layout f50; char padB0[0x74]; Cur cur; char p1[0x1A0 - 0x13C]; char f1A0[0x10]; int mode; char p2[1509 - 0x1B4]; unsigned char f5E5, f5E6; };
struct Save { char p[8]; int f8; };
extern "C" {
extern Pos g_LayoutTextScale; extern Save g_Save; extern const char D_089BD0A8[1]; extern const char *D_08A295B8[12]; extern int D_08A295E8[12];
ColorValue Layout_GetPartColorNamed(Layout *, const char *);
void Layout_DrawText(Layout *, Pos *, Pos *, void *, unsigned int, int, int);
void MyRoom_HighlightPart(Obj *, int, bool); int Actor_FindById(int); int Actor_GetGlassColorId(int); int Actor_GetLegColorId(int);
}
extern "C" void MyRoom_DrawPage10(Obj *s)
{
    Cur *c = &s->cur;
    for (unsigned i = 0; i < 12; i++) {
        void *txt = Chunk_Find((int *)s->f1A0, i + 110);
        if (txt) {
            Pos pos;
            ColorValue col;
            Layout_GetPartPos(&s->f50, Layout_FindPart(&s->f50, (int)D_08A295B8[i]), &pos);
            pos.y += g_LayoutTextScale.y * 0.5f;
            col = Layout_GetPartColorNamed(&s->f50, D_08A295B8[i]);
            int sel = 0;
            if (s->f5E5) sel = c->f8 * 6 + c->fC;
            else if (s->f5E6) sel = c->f10 * 6 + c->f14;
            bool off = false;
            int r = Actor_FindById(g_Save.f8);
            if (r) {
                switch (s->mode) {
                case 6: if (i + 1 == Actor_GetGlassColorId(r)) off = true; break;
                case 10: case 8: if (i + 1 == Actor_GetLegColorId(r)) off = true; break;
                }
            }
            if (off) { col.c.r = 0x96; col.c.g = 0x96; col.c.b = 0x96; }
            else if (i == sel) { col.c.r = 0xD; col.c.g = 0x30; col.c.b = 0x48; MyRoom_HighlightPart(s, D_08A295E8[i], false); }
            if (i == sel) {
                void *txt2 = Chunk_Find((int *)s->f1A0, i + 1110);
                if (txt2) {
                    Pos pos2;
                    ColorValue col2;
                    Layout_GetPartPos(&s->f50, Layout_FindPart(&s->f50, (int)D_089BD0A8), &pos2);
                    pos2.y += g_LayoutTextScale.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(&s->f50, D_089BD0A8);
                    Layout_DrawText(&s->f50, &pos2, &g_LayoutTextScale, txt2, col2.word, 0x10, 3);
                }
            }
            Layout_DrawText(&s->f50, &pos, &g_LayoutTextScale, txt, col.word, 0x10, 3);
        }
    }
}
