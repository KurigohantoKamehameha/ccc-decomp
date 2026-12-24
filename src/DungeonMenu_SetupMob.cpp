#include "game/dungeon_menu.h"

extern "C" {
struct Mob {
    int flags;
    int layout;
    char p[0x14];
    int *packs;
};

extern const char D_089BBA8C[1], D_089BBA94[1], D_089BBA9C[1], D_089BBAA8[1], D_089BBAB0[1], D_089BBABC[1],
    D_089BBAC8[1], D_089BBAD4[1], D_089BBAE0[1];
extern void *g_RootTask;
void *LayoutRes_Get(int, int);
Mob *Mob_CreateOrFail(int, void *, int, int, int);
void LayoutMob_SetLayer(Mob *, int);
int Mob_FindPart(int, const char *);
void Mob_SetPartFrame(int, int, int);
void Mob_SetPartImage(int, int, int, int);
void LayoutMob_ShowPartNamed(Mob *, const char *, int);
void Task_AddChild(void *, DungeonMenu *);
void Task_SetPriority(DungeonMenu *, int);
void Task_SetEnabled(DungeonMenu *, int);

void DungeonMenu_SetupMob(DungeonMenu *s)
{
    s->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x31, 1), -1, 0, 0);
    *((Mob *)s->mob)->packs = 0x14;
    LayoutMob_SetLayer(((Mob *)s->mob), 1);
    const char *names[9] = {
        D_089BBA8C, D_089BBA94, D_089BBA9C, D_089BBAA8, D_089BBAB0, D_089BBABC, D_089BBAC8, D_089BBAD4, D_089BBAE0};
    int tex[9] = {0x1340044, 0x134000C, 0x134000C, 0x1090001, 0x1340011, 0x1090000, 0x134000C, 0x1340016, 0x1090020};
    for (int i = 0; i < 9; i++) {
        int part = Mob_FindPart(((Mob *)s->mob)->layout, names[i]);
        if (part != -1) {
            Mob_SetPartFrame(((Mob *)s->mob)->layout, part, tex[i] >> 16);
            Mob_SetPartImage(((Mob *)s->mob)->layout, part, 0, tex[i]);
        }
    }
    LayoutMob_ShowPartNamed(((Mob *)s->mob), D_089BBAE0, 0);
    LayoutMob_ShowPartNamed(((Mob *)s->mob), D_089BBA8C, 0);
    LayoutMob_ShowPartNamed(((Mob *)s->mob), D_089BBAD4, 0);
    Task_AddChild(g_RootTask, s);
    Task_SetPriority(s, 7);
    Task_SetEnabled(s, 0);
}
}
