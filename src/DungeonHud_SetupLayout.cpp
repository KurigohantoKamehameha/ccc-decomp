#include "game/save.h"
#include "game/mob.h"

extern "C" {
typedef struct Obj
{
    char pad00[0x48];
    Mob *statusMob;
    Mob *logMob;
    char pad50[0x114];
    char file[0x10];
} Obj;

extern void *g_RootTask;
extern char D_089BBD98[1];
extern char D_089BBDBC[1];
extern char D_089BBDCC[1];
extern char D_089BBDDC[1];
extern char D_089BBDEC[1];
extern char D_089BBDFC[1];
extern char D_089BBD48[1];
extern char D_089BBE0C[1];
extern char D_089BBE18[1];
extern char D_089BBE24[1];
extern void FileBuf_Load(void *, const char *);
extern void *LayoutRes_Get(int, int);
extern Mob *Mob_CreateOrFail(int, void *, int, int, int);
extern int Mob_FindPart(void *, const char *);
extern void Mob_SetPartFrame(void *, int, int);
extern void Mob_SetPartImage(void *, int, int, int);
extern void Task_AddChild(void *, Obj *);
extern void Task_SetPriority(Obj *, int);
extern void Task_SetEnabled(Obj *, int);

void DungeonHud_SetupLayout(void *s)
{
    int p;
    int texId;
    FileBuf_Load(((Obj *)s)->file, D_089BBD98);
    ((Obj *)s)->statusMob = Mob_CreateOrFail(1, LayoutRes_Get(0x29, 1), -1, 0, 0);
    *((Obj *)s)->statusMob->packs = 0x14;
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBDBC);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBDCC);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBDDC);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBDEC);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBDFC);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->statusMob->layout, p, 0x134);
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x134000C);
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBD48);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->statusMob->layout, p, 0x10);
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x10001E);
    }
    texId = -1;
    switch (g_Save.servantId) {
    case 0x11:
        texId = 0x190091;
        break;
    case 0x12:
        texId = 0x190092;
        break;
    case 0x13:
        texId = 0x190093;
        break;
    case 0x14:
        texId = 0x1900A3;
        break;
    case 0x26:
        texId = 0x1900AE;
        break;
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBE0C);
    if (texId != -1 && p != -1) {
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, texId);
    }
    p = Mob_FindPart(((Obj *)s)->statusMob->layout, D_089BBE18);
    if (p != -1) {
        Mob_SetPartImage(((Obj *)s)->statusMob->layout, p, 0, 0x190094);
    }
    ((Obj *)s)->logMob = Mob_CreateOrFail(1, LayoutRes_Get(0x2A, 1), -1, 0, 0);
    *((Obj *)s)->logMob->packs = 0x14;
    p = Mob_FindPart(((Obj *)s)->logMob->layout, D_089BBE24);
    if (p != -1) {
        Mob_SetPartFrame(((Obj *)s)->logMob->layout, p, 0x134);
        Mob_SetPartImage(((Obj *)s)->logMob->layout, p, 0, 0x134000C);
    }
    Task_AddChild(g_RootTask, (Obj *)s);
    Task_SetPriority((Obj *)s, 7);
    Task_SetEnabled((Obj *)s, 0);
}
}
