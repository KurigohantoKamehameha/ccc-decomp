struct TextInfo {
    int align;
    int fadeSpan;
    int charDelay;
    int position;
    int wrap;
    int width;
    int height;
};
struct Sub1 {
    int flags;
    int frame;
    char pad08[0x8];
    int priority;
    char pad14[0x8];
    int data;
    char pad20[0x4];
    struct TextInfo *scroll;
    char pad28[0x10];
    float baseX;
    char pad3C[0x1C];
    float baseY;
    char pad5C[0x3C];
    float baseScaleX;
    char pad9C[0x18];
    float baseScaleY;
    char padB8[0xCC];
    union {
        unsigned int color;
        struct { unsigned char r, g, b, a; } c;
    } u;
};
struct DialogObj {
    char pad0[0xD0];
    int layer;
};
extern int g_DialogTextLayer;
extern int g_DialogWindowLayer;
extern int g_DialogOutline;
void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, int, int, unsigned int, int, int, int, int, int, int);
void *SkillIcon_Get(void);
void SkillIcon_RequestFromDialog(void *);
int DialogBox_DrawText(struct DialogObj *a0, struct Sub1 *a1) {
    struct TextInfo *info = a1->scroll;
    void *p;
    if (!info) {
        return 1;
    }
    if ((g_DialogTextLayer & g_DialogWindowLayer) < 0) {
        if (g_DialogOutline) {
            int y, x;
            for (y = -1; y < 2; y++) {
                for (x = -1; x < 2; x++) {
                    if (x || y) {
                        Text_DrawFormatted(
                            a1->baseX + (float)(x * 2), a1->baseY + (float)(y * 2),
                            a1->baseScaleX, a1->baseScaleY,
                            info->width, info->height, info->fadeSpan << 8, info->charDelay << 8,
                            info->position, info->wrap, a1->data, info->align | 0x40,
                            (unsigned int)a1->u.c.a << 24, 0, a1->frame, a0->layer, a1->priority, 0, 0);
                    }
                }
            }
        }
        Text_DrawFormatted(
            a1->baseX, a1->baseY,
            a1->baseScaleX, a1->baseScaleY,
            info->width, info->height, info->fadeSpan << 8, info->charDelay << 8,
            info->position, info->wrap, a1->data, info->align | 0x80,
            a1->u.color, 0, a1->frame, a0->layer, a1->priority, 0, 0);
    } else {
        int lim;
        if (g_DialogTextLayer < g_DialogWindowLayer) { lim = g_DialogWindowLayer; } else { lim = g_DialogTextLayer; }
        Text_DrawFormatted(
            a1->baseX, a1->baseY,
            a1->baseScaleX, a1->baseScaleY,
            info->width, info->height, info->fadeSpan << 8, info->charDelay << 8,
            info->position, info->wrap, a1->data, info->align | 0x80,
            a1->u.color, 0, a1->frame, lim + 1, a1->priority, 0, 0);
    }
    p = SkillIcon_Get();
    if (p) {
        SkillIcon_RequestFromDialog(p);
    }
    return 1;
}
