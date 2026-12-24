#include "game/vec_copy.h"
#include "game/mob.h"
#include "game/title_screen.h"
extern "C" {
union Color {
    int word;
    unsigned char rgba[4];
};

extern const char s_font[1];
extern const float g_DefaultTextSize;
extern int g_LayoutTextScale;
extern int g_TitleInstallSizeText;
void Mob_NegatePriorities(struct Script *);
void Mob_Draw(struct Script *, float, float, int);
void Mob_RestorePriorities(struct Script *);
void LayoutMob_GetPartPosNamed(Mob *, const char *, Pos2 *);
Color LayoutMob_GetPartColorNamed(Mob *, const char *);
const char *Chunk_Find(void *, int);
int Text_Measure(const char *, int, int);
int sprintf(char *, const char *, ...);
void Text_DrawVec(Pos2 *, Pos2 *, int *, char *, unsigned int, int, int, int);
void Title_DrawFade(Title *);

void Title_Draw(Title *title)
{
    if (title->flags & 1)
        return;
    Mob_NegatePriorities(title->menuMob->layout);
    Mob_Draw(title->menuMob->layout, 0, 0, 0);
    Mob_RestorePriorities(title->menuMob->layout);
    Mob_Draw(title->mob->layout, 0, 0, 0);
    Pos2 pos(0.0f, 0.0f);
    LayoutMob_GetPartPosNamed(title->mob, s_font, &pos);
    Color color = LayoutMob_GetPartColorNamed(title->mob, s_font);
    Pos2 scale(1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        char buf[0x200];
        const char *t = Chunk_Find(&title->text, i);
        if (t) {
            float half = Text_Measure(t, (int)g_DefaultTextSize, 0) >> 1;
            if (i == 1)
                sprintf(buf, t, g_TitleInstallSizeText);
            else
                sprintf(buf, t);
            Pos2 p(pos.x - half, pos.y);
            Text_DrawVec(&p, &scale, &g_LayoutTextScale, buf, color.word, 0, 14, 0);
        }
        pos.y += 18.0f;
    }
    Title_DrawFade(title);
}
}
