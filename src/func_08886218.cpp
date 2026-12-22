union Color { struct { unsigned char r, g, b, a; }; int v; };
extern "C" {
struct __attribute__((aligned(16))) Pos { float x, y; int z, w; };
struct Surf { Pos pos; char p[0x10]; int color; char q[0x2C]; };
struct S { char p[0x50]; char lay[0x60]; Surf surf[4]; char f1F0[0x2C]; int n; };
extern const char *D_08A28B14;
extern const char D_089B71DC[1];
void func_089A1190(void *, S *);
void Layout_Update(void *);
void *Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, void *, Pos *);
Color Layout_GetPartColorNamed(void *, const char *);
inline void SetAlpha(Surf *s, int a) { int c = s->color; s->color = (((a >> 24) & 0xFF) << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF); }
void func_08886218(S *s)
{
    func_089A1190(s->f1F0, s);
    char *lay = s->lay;
    Layout_Update(lay);
    const char *name = D_08A28B14;
    Pos pos;
    pos.x = 0;
    pos.y = 0;
    Layout_GetPartPos(lay, Layout_FindPart(lay, name), &pos);
    pos.x -= 8.0f;
    pos.y -= 8.0f;
    Color a = Layout_GetPartColorNamed(lay, name);
    Color b = Layout_GetPartColorNamed(lay, D_089B71DC);
    for (int i = 0; i < s->n; i++) {
        if (i == s->n - 1)
            SetAlpha(&s->surf[i], b.v);
        else
            SetAlpha(&s->surf[i], a.v);
        s->surf[i].pos = pos;
        pos.x += 14.0f;
    }
}
}
