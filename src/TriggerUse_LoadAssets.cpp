#include "game/trigger_use.h"
#include "game/mob.h"

extern "C" {
extern char D_089BC280[1], D_089BC2A8[1], D_089BC2D0[1], D_089BC2F0[1], D_089BC300[1];
int TexBank_Load(char *, int, int);
void *LayoutRes_Load(char *, int, int);
void *ResTable_Add(char *, int);
void *LayoutRes_Get(int, int);
void Mob_MoveRootParts(void *, float *);
void Mob_SetFrame(void *, int);
void Mob_SetPriority(void *, int);
struct Mob *Mob_CreateOrFail(int, void *, int, int, void *);
int Mob_FindPart(void *, char *);
void Mob_SetPartFrame(void *, int, int);
void Mob_SetPartImage(void *, int, int, int);
extern int g_Sound;
void Sound_LoadBank(int, int);

void TriggerUse_LoadAssets(TriggerUse *triggerUse)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load(D_089BC280, 0x107, 0);
    LayoutRes_Load(D_089BC2A8, 0x48, 1);
    ResTable_Add(D_089BC2D0, 0x20);
    Sound_LoadBank(g_Sound, 0xD4);
    Mob_MoveRootParts(LayoutRes_Get(0x48, 1), v);
    Mob_SetFrame(LayoutRes_Get(0x48, 1), 0x107);
    Mob_SetPriority(LayoutRes_Get(0x48, 1), 0xB);
    triggerUse->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x48, 1), -1, 0, 0);
    *((struct Mob *)triggerUse->mob)->packs = 0x20;
    k = Mob_FindPart(((struct Mob *)triggerUse->mob)->layout, D_089BC2F0);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerUse->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerUse->mob)->layout, k, 0, 0x134000C);
    }
    k = Mob_FindPart(((struct Mob *)triggerUse->mob)->layout, D_089BC300);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerUse->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerUse->mob)->layout, k, 0, 0x134000C);
    }
}
}
