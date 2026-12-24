extern "C" {
struct Mob { int flags, mob; };
union Color { int word; unsigned char rgba[4]; };
struct __attribute__((aligned(16))) Pos { float x, y; Pos() {} Pos(float a, float b) { x = a; y = b; } };
struct S { char p[0x54]; int flags; char q[8]; Mob *mob, *menuMob; char chunk[4]; };
extern const char s_font[1];
extern const float g_DefaultTextSize;
extern int g_LayoutTextScale;
extern int g_TitleInstallSizeText;
void Mob_NegatePriorities(int);
void Mob_Draw(int, float, float, int);
void Mob_RestorePriorities(int);
void LayoutMob_GetPartPosNamed(Mob *, const char *, Pos *);
Color LayoutMob_GetPartColorNamed(Mob *, const char *);
const char *Chunk_Find(void *, int);
int Text_Measure(const char *, int, int);
int sprintf(char *, const char *, ...);
void Text_DrawVec(Pos *, Pos *, int *, char *, unsigned int, int, int, int);
void Title_DrawFade(S *);
void Title_Draw(S *title)
{
    if (title->flags & 1)
        return;
    Mob_NegatePriorities(title->menuMob->mob);
    Mob_Draw(title->menuMob->mob, 0, 0, 0);
    Mob_RestorePriorities(title->menuMob->mob);
    Mob_Draw(title->mob->mob, 0, 0, 0);
    Pos pos(0.0f, 0.0f);
    LayoutMob_GetPartPosNamed(title->mob, s_font, &pos);
    Color color = LayoutMob_GetPartColorNamed(title->mob, s_font);
    Pos scale(1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        char buf[0x200];
        const char *t = Chunk_Find(title->chunk, i);
        if (t) {
            float half = Text_Measure(t, (int)g_DefaultTextSize, 0) >> 1;
            if (i == 1)
                sprintf(buf, t, g_TitleInstallSizeText);
            else
                sprintf(buf, t);
            Pos p(pos.x - half, pos.y);
            Text_DrawVec(&p, &scale, &g_LayoutTextScale, buf, color.word, 0, 14, 0);
        }
        pos.y += 18.0f;
    }
    Title_DrawFade(title);
}
}
