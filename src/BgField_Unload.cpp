#include "game/palette_list.h"
#include "game/dungeon_map.h"
#include "game/part_collision.h"
extern "C" {

struct Ent {
    int flags;
    char p4[0xC];
    char model[0x230];
    char uvAnim[0x24];
    char colorAnim[8];
    char motion[8];
    char materialAnim[0xC];
    char paletteAnim[0x420];
    int fadeActive;
    char p6A4[0x1C];
};

void PaletteList_Clear(PaletteList *);
void BgField_ClearParts(void *);
void Collision_Delete(void *);
void CollisionData_Free(void *);
void CollisionData_DeleteSeenFlags(void *);
void CollisionGroup_Clear(void *);
void NavGrid_Free(void *);
int DesignData_GetModelCount(void *);
void FieldModel_Delete(void *);
void Mem_FreeHeap3(void *);
void File_Free(void *);
void DesignData_Free(void *);
void ColorAnim_Unload(void *);
void Motion_Release(void *);
void MaterialAnim_Release(void *);
void UvAnimData_Release(void *);
void PaletteAnim_Clear(void *);
void Model_Unload(void *);
void Model_Reset(void *);
void Model_ClearMotions(void *);
void __vec_delete(void *, int, int, void *, int, int);

struct Dir {
    int n;
    char e[1][0x30];
    char pad[0x37D8];
};

void FieldDirectory_Ctor(Dir *);
void FieldDirectory_Dtor(Dir *, int);
int FieldDirectory_Find(int, Dir *);
char *Path_GetExt(char *);
int strcmp(const char *, const char *);
char *strstr(const char *, const char *);
int BustTex_FindIdByPath(char *);
int DungeonIcon_FindIdByPath(char *);
void TexBank_Free(int);
void Sound_FreeBank(void *, int);
extern void *g_Sound;
extern const char D_08A1FE54[1], D_08A1FE24[1], D_08A1FE34[1];
}

struct F {
    bool b;

    F() : b(false) {}
};

struct D2 : Dir {
    D2() { FieldDirectory_Ctor(this); }

    ~D2() { FieldDirectory_Dtor(this, 2); }
};

struct Vec {
    int *begin, *end, *cap;

    unsigned size() const { return end - begin; }

    static void D1(int *a, int *b, const F &) {}

    static void D2(int *a, int *b, const F &, const F &) {}

    static void D0(int *a, int *b, const F &) { D1(a, b, F()); }

    static void Clr2(Vec *a, Vec *b)
    {
        int *x = a->begin, *y = b->begin;
        D0(x, a->end, F());
        a->end = x;
        D0(y, b->end, F());
        b->end = y;
    }

    static int *E(int *a, int *b)
    {
        D0(a, b, F());
        return a;
    }

    void clear()
    {
        D2(begin, end, F(), F());
        end = begin;
    }
};

struct Obj {
    int id, flags;
    Ent *models;
    DungeonMap *map;
    PartCollision *partCollisions;
    void *collision, *shadowCollision, *shadowSeen;
    char collisionList[0x60];
    void *design, *navigation;
    char p88[0x18];
    void *lightBox;
    char pA4[0x6C];
    PaletteList palettes[5];
    Vec mainModels, frontModels, partList, animPartList, soundBanks;
    int paletteFrom, paletteTo, paletteTime, paletteDuration;
    char paletteFadeActive;
    char p185[0x1B];
    int modelCount;
};

extern "C" void BgField_Unload(void *o)
{
    if (((Obj *)o)->id == -1)
        return;
    for (int i = 0; i < 5; i++)
        PaletteList_Clear(&((Obj *)o)->palettes[i]);
    ((Obj *)o)->paletteFrom = -1;
    ((Obj *)o)->paletteTo = -1;
    ((Obj *)o)->paletteTime = 0;
    ((Obj *)o)->paletteDuration = 0;
    ((Obj *)o)->paletteFadeActive = 0;
    BgField_ClearParts((Obj *)o);
    if (((Obj *)o)->partCollisions) {
        for (int i = 0; i < ((Obj *)o)->modelCount; i++) {
            if (((Obj *)o)->partCollisions[i].collision)
                Collision_Delete(((Obj *)o)->partCollisions[i].collision);
            if (((Obj *)o)->partCollisions[i].data)
                CollisionData_Free(((Obj *)o)->partCollisions[i].data);
        }
        __vec_delete(((Obj *)o)->partCollisions, -1, 0xC, 0, 1, 0);
        ((Obj *)o)->partCollisions = 0;
    }
    if (((Obj *)o)->shadowCollision) {
        CollisionData_Free(((Obj *)o)->shadowCollision);
        ((Obj *)o)->shadowCollision = 0;
    }
    if (((Obj *)o)->shadowSeen) {
        CollisionData_DeleteSeenFlags(((Obj *)o)->shadowSeen);
        ((Obj *)o)->shadowSeen = 0;
    }
    if (((Obj *)o)->soundBanks.size()) {
        for (int *p = ((Obj *)o)->soundBanks.begin, *e = ((Obj *)o)->soundBanks.end; p != e; ++p)
            Sound_FreeBank(g_Sound, *p);
        ((Obj *)o)->soundBanks.clear();
    }
    if (((Obj *)o)->lightBox) {
        File_Free(((Obj *)o)->lightBox);
        ((Obj *)o)->lightBox = 0;
    }
    CollisionGroup_Clear(((Obj *)o)->collisionList);
    if (((Obj *)o)->navigation) {
        NavGrid_Free(((Obj *)o)->navigation);
        ((Obj *)o)->navigation = 0;
    }
    if (((Obj *)o)->map) {
        int n = DesignData_GetModelCount(((Obj *)o)->map->design);
        if (n > 0 && ((Obj *)o)->map->models)
            for (int i = 0; i < n; i++)
                FieldModel_Delete(((Obj *)o)->map->models[i]);
        if (((Obj *)o)->map->models) {
            Mem_FreeHeap3(((Obj *)o)->map->models);
            ((Obj *)o)->map->models = 0;
        }
        File_Free(((Obj *)o)->map);
        ((Obj *)o)->map = 0;
    }
    if (((Obj *)o)->design) {
        DesignData_Free(((Obj *)o)->design);
        ((Obj *)o)->design = 0;
    }
    if (((Obj *)o)->collision) {
        CollisionData_Free(((Obj *)o)->collision);
        ((Obj *)o)->collision = 0;
    }
    {
        int *a = ((Obj *)o)->mainModels.begin, *b = ((Obj *)o)->frontModels.begin;
        ((Obj *)o)->mainModels.end = Vec::E(a, ((Obj *)o)->mainModels.end);
        ((Obj *)o)->frontModels.end = Vec::E(b, ((Obj *)o)->frontModels.end);
    }
    for (int i = 0; i < 5; i++) {
        Ent *p = &((Obj *)o)->models[i];
        if (p) {
            ColorAnim_Unload(p->colorAnim);
            Motion_Release(p->motion);
            MaterialAnim_Release(p->materialAnim);
            UvAnimData_Release(p->uvAnim);
            PaletteAnim_Clear(p->paletteAnim);
            Model_Unload(p->model);
            Model_Reset(p->model);
            Model_ClearMotions(p->model);
            p->fadeActive = 0;
            p->flags = 0;
        }
    }
    {
        D2 dir;
        if (FieldDirectory_Find(((Obj *)o)->id, &dir)) {
            for (int i = 0; i < dir.n; i++) {
                char *name = dir.e[i];
                char *ext = Path_GetExt(name);
                if (ext) {
                    if (!strcmp(ext, D_08A1FE54) && strstr(name, D_08A1FE24)) {
                        int id = BustTex_FindIdByPath(name);
                        if (id >= 0)
                            TexBank_Free(id);
                    } else if (!strcmp(ext, D_08A1FE54) && strstr(name, D_08A1FE34)) {
                        int id = DungeonIcon_FindIdByPath(name);
                        if (id >= 0)
                            TexBank_Free(id);
                    }
                }
            }
        }
        ((Obj *)o)->id = -1;
        ((Obj *)o)->flags = 0;
    }
}
