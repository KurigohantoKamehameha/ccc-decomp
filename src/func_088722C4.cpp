struct Image { int f0, f4, f8, fC, f10; };
struct Actor { char p[0x2C]; int f2C; };
struct S { char p[0x4C]; int f4C; int f50; int f54, f58; const char *f5C; };
struct GameState { int f0, f4; };
struct Save { int f0, f4, f8; };
extern "C" {
bool func_08805724(void);
extern GameState g_GameState;
extern Save g_Save;
Actor *Actor_FindById(int);
Image *TexBank_GetImage(int);
void Gfx_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int);
void Text_Draw(float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);
}
inline void Draw(S *s, int tex, float x, float y) { Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, (s->f50 << 24) | 0xFFFFFF, 0, 0, tex, 0, 0); }
extern "C" void func_088722C4(S *s)
{
    int tex = -1; Image *im = 0;
    if (!s->f5C || func_08805724()) return;
    if (!(g_GameState.f4 & 0x10) || g_GameState.f0 != 0) return;
    Actor *a = Actor_FindById(g_Save.f8);
    if (a && a->f2C == 0x18) return;

    int w = TexBank_GetImage(0x1210000)->f4 - 5;
    w += TexBank_GetImage(0x1210001)->f4 * s->f4C;
    Image *c = TexBank_GetImage(0x1210002);
    w += c->f4; w -= 5; w /= 2;
    float x = (float)(c->fC - w + 240);
    float y = (float)(c->f10 + 192);
    Image *p = TexBank_GetImage(0x1210000);
    Draw(s, 0x1210000, x, y);
    int off = (int)((float)p->f4 * 0.75f - 2.0f);
    im = TexBank_GetImage(0x1210001);
    for (int i = 0; i < s->f4C; i++) { Draw(s, 0x1210001, x + (float)off, y); off += im->f4; }
    Image *r = TexBank_GetImage(0x1210002);
    Draw(s, 0x1210002, (float)(off - w + r->fC + 240), (float)(r->f10 + 192));
    Text_Draw(x + 20.0f, y + 5.0f, -1, -1, s->f5C, 0, (s->f50 << 24) | 0xD9FDFF, 1.0f, 1.0f, 0, 0x200000, 0, 0, 0, 0);
    switch (s->f58) {
    case 0: tex = 0x1210003; break;
    case 1: tex = 0x1210004; break;
    case 2: tex = 0x1210005; break;
    }
    if (TexBank_GetImage(tex)) Draw(s, tex, x + 42.0f, y - 8.0f);
}
