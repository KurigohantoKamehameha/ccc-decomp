#include "game/save.h"
#include "game/bg_field.h"
#include "game/dungeon_map.h"
typedef struct Sub { unsigned int flags; char p4[0x144 - 4]; unsigned char alpha; } Sub;
typedef struct E {
    unsigned int flags;
    char p4[0xC];
    Sub sub;
    char p[0x6A0 - 0x10 - sizeof(Sub)];
    int active;
    int max;
    int cnt;
    float a;
    float b;
    char p6B4[0x6C0 - 0x6B4];
} E;
typedef struct Z { unsigned int *model; char p4[0x6C]; char paletteAnim[4]; } Z;



void FieldAsset_UpdatePropColors(void);
int DesignData_GetModelCount(int);
void PaletteAnim_Update(void *);
void Model_Update(Sub *);
void BgField_UpdateDungeonModels(BgField *s)
{
    int i;
    if (g_GameState.pauseMode) return;
    FieldAsset_UpdatePropColors();
    if (((DungeonMap *)s->map)) {
        int n = DesignData_GetModelCount(((DungeonMap *)s->map)->design);
        Z **list = ((DungeonMap *)s->map)->models;
        int j;
        for (j = 0; j < n; j++) {
            Z *z = list[j];
            if (z && z->model && (*z->model & 0x1000)) PaletteAnim_Update(z->paletteAnim);
        }
    }
    for (i = 0; i < 5; i++) {
        if (!(((E *)s->models)[i].flags & 1) || (((E *)s->models)[i].flags & 0x20)) continue;
        if (((E *)s->models)[i].active) {
            float v;
            ((E *)s->models)[i].cnt++;
            if (((E *)s->models)[i].cnt < ((E *)s->models)[i].max) v = ((E *)s->models)[i].a + (((E *)s->models)[i].b - ((E *)s->models)[i].a) / ((E *)s->models)[i].max * ((E *)s->models)[i].cnt;
            else v = ((E *)s->models)[i].b;
            {
                Sub *sub = &((E *)s->models)[i].sub;
                sub->flags |= 0x40;
                sub->alpha = v * 255.0f;
            }
        }
        Model_Update(&((E *)s->models)[i].sub);
    }
    if (!g_GameState.pauseMode) s->dungeonAnimTime += s->dungeonAnimStep;
}
