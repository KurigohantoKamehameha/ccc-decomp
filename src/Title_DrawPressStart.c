#include "game/title_screen.h"

typedef union {
    unsigned int word;
    unsigned char channel[4];
} Color;

typedef struct Mob Mob;
typedef struct {
    char pad00[4];
    Mob *mob;
} Scene;



extern const char s_list_add[1];
extern const char s_press[1];
extern int Mob_FindPart(Mob *, const char *);
extern Color Mob_GetPartColor(Mob *, int);
extern void Mob_SetPartColor(Mob *, int, Color);

void Title_DrawPressStart(Title *title)
{
    Color color;
    int frame = title->fA8;
    float alpha;
    if (frame <= 20) {
        alpha = 1.0f - 0.4f * frame / 20.0f;
    } else {
        alpha = 0.4f * (frame - 20) / 20.0f + 0.6f;
    }
    {
        int part = Mob_FindPart(((Scene *)title->f60)->mob, s_list_add);
        if (part) {
            color = Mob_GetPartColor(((Scene *)title->f60)->mob, part);
            color.channel[3] = (unsigned char)(int)(color.channel[3] * alpha);
            Mob_SetPartColor(((Scene *)title->f60)->mob, part, color);
        }
    }
    {
        int part = Mob_FindPart(((Scene *)title->f60)->mob, s_press);
        if (part) {
            color = Mob_GetPartColor(((Scene *)title->f60)->mob, part);
            color.channel[3] = (unsigned char)(int)(color.channel[3] * alpha);
            Mob_SetPartColor(((Scene *)title->f60)->mob, part, color);
        }
    }
}
