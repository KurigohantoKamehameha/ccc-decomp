typedef union Color { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct Handle { int f0; void *mob; } Handle;
typedef struct Menu { char pad[0x4C]; Handle *lay; char tabs[1]; } Menu;
extern int D_08A29528[5];
extern int D_08A2953C[5];
extern void *D_08A29520;
extern unsigned int Select_GetItemColor(Menu *, int);
extern Color LayoutMob_GetPartColorNamed(Handle *, int);
extern void LayoutMob_SetPartColorNamed(Handle *, int, Color);
extern void Mob_Draw(void *, int, float, float);
extern int func_08805488(void *, int);
extern void Select_DrawTextAtPart(Menu *, Handle *, int, int, int, int, unsigned int);
extern void MenuIndicator_Draw(void *);
void Select_UpdateItemColors(Menu *m)
{
    unsigned int col[5];
    unsigned int i, j, k;
    for (i = 0; i < 5; i++)
        col[i] = Select_GetItemColor(m, i);
    for (j = 0; j < 5; j++) {
        Color c;
        Color t;
        c.word = col[j];
        t = LayoutMob_GetPartColorNamed(m->lay, D_08A29528[j]);
        c.rgba[3] = t.rgba[3];
        if (c.rgba[0] == 0xFF && c.rgba[1] == 0xFF && c.rgba[2] == 0xFF) {
            c.rgba[0] = t.rgba[0];
            c.rgba[1] = t.rgba[1];
            c.rgba[2] = t.rgba[2];
        }
        LayoutMob_SetPartColorNamed(m->lay, D_08A29528[j], c);
    }
    Mob_Draw(m->lay->mob, 0, 0.0f, 0.0f);
    for (k = 0; k < 5; k++)
        Select_DrawTextAtPart(m, m->lay, 0, 0, D_08A2953C[k], func_08805488(D_08A29520, k), col[k]);
    MenuIndicator_Draw((char *)m + 0x50);
}
