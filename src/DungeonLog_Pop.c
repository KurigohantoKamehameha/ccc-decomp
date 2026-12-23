#include "game/dungeon_hud.h"

extern char *strcpy(char *, const char *);
extern int func_08805724(void);
extern void DungeonLog_SetCharaFace(DungeonHud *, int, int);
extern int func_08806AF4(int);
int DungeonLog_Pop(DungeonHud *m)
{
    int i;
    if (!m->f1398)
        return 0;
    i = (m->f1390 - m->f1398) & 31;
    if (m->f1290[i] == -3 && func_08805724())
        return 0;
    if (m->f1190[i] == -1) {
        strcpy(m->f13BC[m->f13B0], m->f170[i]);
        m->f13B0 = (m->f13B0 + 1) & 1;
        m->f13B4++;
        m->f13B4 = m->f13B4 < 4 ? m->f13B4 : 3;
    } else {
        m->f13B0 = 0;
        m->f13B4 = 1;
        strcpy(m->f13BC[0], m->f170[i]);
    }
    m->f13A8 = m->f1190[i];
    m->f13AC = m->f1210[i];
    DungeonLog_SetCharaFace(m, m->f13A8, m->f13AC);
    m->f139C = m->f1290[i];
    m->f13A0 = -1;
    m->f13B8 = func_08806AF4(m->f1310[i]);
    m->f1398--;
    return 1;
}
