#include "game/beginning.h"
#include "game/mob.h"

extern "C" {
extern char D_089BC3F0[1], D_089BC410[1], D_089BC430[1], D_089BC450[1], D_089BC45C[1];
extern void *g_Sound;
int TexBank_Load(char *, int, int);
void *LayoutRes_Load(char *, int, int);
void *ResTable_Add(char *, int);
void *LayoutRes_Get(int, int);
void Mob_MoveRootParts(void *, float *);
void Mob_SetFrame(void *, int);
void Mob_SetPriority(void *, int);
struct Mob *Mob_CreateOrFail(int, void *, int, int, void *);
int Mob_FindPart(void *, char *);
void Mob_SetPartImage(void *, int, int, int);
void Sound_LoadBank(void *, int);
int Day_GetRound(void);
int Beginning_GetRemainingCount(struct Beginning *, int);
void Hud_SetRemainingDigits(struct Beginning *, int);
int Beginning_GetRoundImage(struct Beginning *, int);

void Beginning_LoadAssets(struct Beginning *o)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    TexBank_Load(D_089BC3F0, 0x10B, 0);
    LayoutRes_Load(D_089BC410, 0x45, 1);
    ResTable_Add(D_089BC430, 0x1D);
    Mob_MoveRootParts(LayoutRes_Get(0x45, 1), v);
    Mob_SetFrame(LayoutRes_Get(0x45, 1), 0x10B);
    Mob_SetPriority(LayoutRes_Get(0x45, 1), 0xB);
    Sound_LoadBank(g_Sound, 0x91);
    Sound_LoadBank(g_Sound, 0xA9);
    o->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x45, 1), -1, 0, 0);
    *((struct Mob *)o->mob)->packs = 0x1D;
    Hud_SetRemainingDigits(o, Beginning_GetRemainingCount(o, Day_GetRound() - 1));
    k = Mob_FindPart(((struct Mob *)o->mob)->layout, D_089BC450);
    if (k != -1)
        Mob_SetPartImage(((struct Mob *)o->mob)->layout, k, 0, Beginning_GetRoundImage(o, Day_GetRound() - 1));
    k = Mob_FindPart(((struct Mob *)o->mob)->layout, D_089BC45C);
    if (k != -1)
        Mob_SetPartImage(((struct Mob *)o->mob)->layout, k, 0, Beginning_GetRoundImage(o, Day_GetRound()));
}
}
