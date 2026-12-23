typedef struct L { int a; void *h; } L;
typedef struct T { char p[0x48]; L *l; char p4C[4]; char m50[0xBC - 0x50]; int mode; } T;
extern void func_088E4AC0(void *, float, float, int);
extern void DungeonMenu_DrawItemList(T *);
extern void DungeonMenu_DrawSkillList(T *);
extern void MenuIndicator_Draw(void *);
extern void DungeonMenu_DrawHelp(T *);
void DungeonMenu_Draw(T *t)
{
    int m;
    func_088E4AC0(t->l->h, 0.0f, 0.0f, 0);
    m = t->mode;
    if (m < 2) {
        if (m > 0) DungeonMenu_DrawItemList(t);
    } else if (m < 3) {
        DungeonMenu_DrawSkillList(t);
    }
    MenuIndicator_Draw(t->m50);
    DungeonMenu_DrawHelp(t);
}
