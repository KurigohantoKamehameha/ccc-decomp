struct TextInfo {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
};
struct Sub1 {
    int f00;
    int f04;
    char pad08[0x8];
    int f10;
    char pad14[0x8];
    int f1C;
    char pad20[0x4];
    struct TextInfo *f24;
    char pad28[0x10];
    float f38;
    char pad3C[0x1C];
    float f58;
    char pad5C[0x3C];
    float f98;
    char pad9C[0x18];
    float fB4;
    char padB8[0xCC];
    union {
        unsigned int f184;
        struct { unsigned char r, g, b, a; } c;
    } u;
};
struct DialogObj {
    char pad0[0xD0];
    int fD0;
};
extern int g_DialogTextLayer;
extern int g_DialogWindowLayer;
extern int g_DialogOutline;
void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, int, int, unsigned int, int, int, int, int, int, int);
void *SkillIcon_Get(void);
void SkillIcon_RequestFromDialog(void *);
int DialogBox_DrawText(struct DialogObj *a0, struct Sub1 *a1) {
    struct TextInfo *info = a1->f24;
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
                            a1->f38 + (float)(x * 2), a1->f58 + (float)(y * 2),
                            a1->f98, a1->fB4,
                            info->f14, info->f18, info->f04 << 8, info->f08 << 8,
                            info->f0C, info->f10, a1->f1C, info->f00 | 0x40,
                            (unsigned int)a1->u.c.a << 24, 0, a1->f04, a0->fD0, a1->f10, 0, 0);
                    }
                }
            }
        }
        Text_DrawFormatted(
            a1->f38, a1->f58,
            a1->f98, a1->fB4,
            info->f14, info->f18, info->f04 << 8, info->f08 << 8,
            info->f0C, info->f10, a1->f1C, info->f00 | 0x80,
            a1->u.f184, 0, a1->f04, a0->fD0, a1->f10, 0, 0);
    } else {
        int lim;
        if (g_DialogTextLayer < g_DialogWindowLayer) { lim = g_DialogWindowLayer; } else { lim = g_DialogTextLayer; }
        Text_DrawFormatted(
            a1->f38, a1->f58,
            a1->f98, a1->fB4,
            info->f14, info->f18, info->f04 << 8, info->f08 << 8,
            info->f0C, info->f10, a1->f1C, info->f00 | 0x80,
            a1->u.f184, 0, a1->f04, lim + 1, a1->f10, 0, 0);
    }
    p = SkillIcon_Get();
    if (p) {
        SkillIcon_RequestFromDialog(p);
    }
    return 1;
}
