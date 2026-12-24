#include "game/mob.h"

extern "C" {
struct O {
    char p[0x48];
    struct Mob *mob;
    unsigned int flags;
    int state;
};

extern char D_089BC088[1], D_089BC0AC[1], D_089BC0D4[1], D_089BC0F8[1], D_089BC11C[1], D_089BC144[1], D_089BC168[1],
    D_089BC178[1], D_089BC188[1];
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

void Hunting_LoadAssets2(O *huntingGet)
{
    float v[4];
    int k;
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    switch (huntingGet->state) {
    case 0:
    case 1:
        TexBank_Load(D_089BC088, 0x101, 0);
        LayoutRes_Load(D_089BC0AC, 0x4C, 1);
        ResTable_Add(D_089BC0D4, 0x23);
        break;
    case 2:
    case 3:
        TexBank_Load(D_089BC0F8, 0x101, 0);
        LayoutRes_Load(D_089BC11C, 0x4C, 1);
        ResTable_Add(D_089BC144, 0x23);
        huntingGet->flags |= 1;
        break;
    }
    Mob_MoveRootParts(LayoutRes_Get(0x4C, 1), v);
    Mob_SetFrame(LayoutRes_Get(0x4C, 1), 0x101);
    Mob_SetPriority(LayoutRes_Get(0x4C, 1), 0xB);
    huntingGet->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x4C, 1), -1, 0, 0);
    *huntingGet->mob->packs = 0x23;
    switch (huntingGet->state) {
    case 0:
    case 1:
        k = Mob_FindPart(huntingGet->mob->layout, D_089BC168);
        if (k != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, k, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, k, 0, 0x134000C);
        }
        k = Mob_FindPart(huntingGet->mob->layout, D_089BC178);
        if (k != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, k, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, k, 0, 0x134000C);
        }
        break;
    case 2:
    case 3: {
        int j = Mob_FindPart(huntingGet->mob->layout, D_089BC188);
        if (j != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, j, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, j, 0, 0x134000C);
        }
        break;
    }
    }
}
}
