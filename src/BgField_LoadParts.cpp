#include "game/bg_field.h"
#include "game/model.h"
#include "game/dungeon_map.h"
#include "game/vec.h"

struct Obj {
    Model *model;
    char name[1164];
    int category, modelCount, flags;
};

extern "C" {
extern const char D_08A2018C[], D_08A20194[], D_08A201A8[], D_08A201B0[], D_08A201C0[], D_08A201C8[], D_08A201D8[];
int DesignData_GetModelCount(void *);
void *Mem_NewArray(unsigned);
char *DesignData_GetModel(void *, int);
int DesignData_GetModelInstances(void *, int);
short DesignData_GetModelFlags(void *, int);
void Path_StripExt(const char *, char *);
int sprintf(char *, const char *, ...);
char *strstr(const char *, const char *);
Obj *FieldModel_New(char *, int, short, unsigned, float);
void Model_EnableClip(Model *);
char *strcpy(char *, const char *);
int atoi(const char *);
void *__vec_new(int, int, int, void (*)(void));
void PartCollision_Ctor(void);
void BgField_InitParts(BgField *);
void BgField_UpdatePartFades(BgField *, Vec3WA *, float);
}

inline void Setup(Model *m, int v)
{
    m->alpha = v;
    m->flags |= 0x40;
}

extern "C" void BgField_LoadParts(BgField *bgField, const char *dir, int arg2)
{
    if (!((DungeonMap *)bgField->map))
        return;
    char path[128];
    char base[128];
    const char *keys[3] = {D_08A2018C, D_08A20194, D_08A201A8};
    int n = DesignData_GetModelCount(((DungeonMap *)bgField->map)->design);
    if (!n)
        return;
    bgField->modelCount = n;
    ((DungeonMap *)bgField->map)->models = (void **)((Obj **)Mem_NewArray(n * 4));
    Obj **objs = ((Obj **)((DungeonMap *)bgField->map)->models);
    for (int i = 0; i < n; i++) {
        char *nm = DesignData_GetModel(((DungeonMap *)bgField->map)->design, i);
        int cnt = DesignData_GetModelInstances(((DungeonMap *)bgField->map)->design, i);
        short fl = DesignData_GetModelFlags(((DungeonMap *)bgField->map)->design, i);
        if (cnt == 0)
            cnt = 1;
        if (*nm) {
            Path_StripExt(nm, base);
            sprintf(path, D_08A201B0, dir, base);
            if (strstr(nm, D_08A201C0)) {
                int add = 0;
                if (strstr(nm, D_08A201C8)) {
                    fl |= 2;
                    add = 2;
                }
                objs[i] = FieldModel_New(path, cnt, fl, 0x110, 0.1f);
                Setup((objs[i])->model, 0x19);
                Model_EnableClip((objs[i])->model);
                (objs[i])->flags |= add;
                strcpy((objs[i])->name, nm);
                for (int j = 0; j < 3; j++) {
                    char *p = strstr(nm, keys[j]);
                    if (!p)
                        continue;
                    switch (j) {
                    case 0:
                        (objs[i])->category = 0;
                        break;
                    case 1: {
                        int t = atoi(p + 17);
                        switch (t) {
                        case 0:
                            (objs[i])->category = 0;
                            break;
                        case 1:
                            (objs[i])->category = 1;
                            break;
                        case 2:
                            (objs[i])->category = 2;
                            break;
                        case 3:
                            (objs[i])->category = 3;
                            break;
                        case 4:
                            (objs[i])->category = 4;
                            break;
                        }
                        break;
                    }
                    case 2:
                        (objs[i])->category = atoi(p + 5);
                        break;
                    }
                }
            } else if (strstr(nm, D_08A201D8)) {
                objs[i] = FieldModel_New(path, cnt, fl, 0x10, 0.1f);
                Setup((objs[i])->model, 0xFF);
                (objs[i])->flags |= 1;
                (objs[i])->category = 2;
                strcpy((objs[i])->name, nm);
            } else {
                objs[i] = FieldModel_New(path, cnt, fl, 0, 0.1f);
                strcpy((objs[i])->name, nm);
            }
            Obj *b = objs[i];
            if (b)
                strcpy(b->name, base);
        } else {
            objs[i] = 0;
        }
    }
    if (bgField->modelCount)
        bgField->partCollisions = (int)(__vec_new(0, bgField->modelCount, 12, PartCollision_Ctor));
    ((DungeonMap *)bgField->map)->grid = bgField->collision;
    BgField_InitParts(bgField);
    Vec3WA pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    BgField_UpdatePartFades(bgField, &pos, 4.0f);
}