typedef union {
    unsigned int word;
    unsigned char channel[4];
} Color;

typedef struct Mob Mob;
typedef struct {
    char pad00[4];
    Mob *mob;
} Scene;

typedef struct {
    char pad00[0x60];
    Scene *scene;
    char pad64[0x44];
    int frame;
} Title;

extern const char D_089BB4D0[1];
extern const char D_089BB4DC[1];
extern int Mob_FindPart(Mob *, const char *);
extern Color Mob_GetPartColor(Mob *, int);
extern void Mob_SetPartColor(Mob *, int, Color);

void Title_DrawPressStart(Title *title)
{
    Color color;
    int frame = title->frame;
    float alpha;
    if (frame <= 20) {
        alpha = 1.0f - 0.4f * frame / 20.0f;
    } else {
        alpha = 0.4f * (frame - 20) / 20.0f + 0.6f;
    }
    {
        int part = Mob_FindPart(title->scene->mob, D_089BB4D0);
        if (part) {
            color = Mob_GetPartColor(title->scene->mob, part);
            color.channel[3] = (unsigned char)(int)(color.channel[3] * alpha);
            Mob_SetPartColor(title->scene->mob, part, color);
        }
    }
    {
        int part = Mob_FindPart(title->scene->mob, D_089BB4DC);
        if (part) {
            color = Mob_GetPartColor(title->scene->mob, part);
            color.channel[3] = (unsigned char)(int)(color.channel[3] * alpha);
            Mob_SetPartColor(title->scene->mob, part, color);
        }
    }
}
