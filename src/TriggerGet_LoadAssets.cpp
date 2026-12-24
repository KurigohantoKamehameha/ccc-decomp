#include "game/trigger_get.h"
#include "game/mob.h"

extern "C" {
extern char D_089BC1A8[1], D_089BC1CC[1], D_089BC1F8[1], D_089BC218[1], D_089BC228[1];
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

void TriggerGet_LoadAssets(TriggerGet *triggerGet)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load(D_089BC1A8, 0x108, 0);
    LayoutRes_Load(D_089BC1CC, 0x47, 1);
    ResTable_Add(D_089BC1F8, 0x1F);
    Mob_MoveRootParts(LayoutRes_Get(0x47, 1), v);
    Mob_SetFrame(LayoutRes_Get(0x47, 1), 0x108);
    Mob_SetPriority(LayoutRes_Get(0x47, 1), 0xB);
    triggerGet->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x47, 1), -1, 0, 0);
    *((struct Mob *)triggerGet->mob)->packs = 0x1F;
    k = Mob_FindPart(((struct Mob *)triggerGet->mob)->layout, D_089BC218);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerGet->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerGet->mob)->layout, k, 0, 0x134000C);
    }
    k = Mob_FindPart(((struct Mob *)triggerGet->mob)->layout, D_089BC228);
    if (k != -1) {
        Mob_SetPartFrame(((struct Mob *)triggerGet->mob)->layout, k, 0x134);
        Mob_SetPartImage(((struct Mob *)triggerGet->mob)->layout, k, 0, 0x134000C);
    }
}
}
