#include "game/collision_list_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_model_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"

extern "C" {
extern int AssetTable_Create(int);
extern int AssetTable_SetModel(int, int);
extern int AssetTable_GetModel(int);
extern int AssetTable_SetCollision(int, int);
extern int AssetTable_GetCollision(int);
extern int AssetTable_Clear();
extern int AssetTable_Destroy();
extern int PropTable_Create(int);
}

void FieldAsset_Create(int a)
{
    AssetTable_Create(a);
}

void FieldAsset_SetModel(int a, int b)
{
    AssetTable_SetModel(a, b);
}

int FieldAsset_GetModel(int a)
{
    return AssetTable_GetModel(a);
}

void FieldAsset_SetCollision(int a, int b)
{
    AssetTable_SetCollision(a, b);
}

int FieldAsset_GetCollision(int a)
{
    return AssetTable_GetCollision(a);
}

void FieldAsset_Clear(void)
{
    AssetTable_Clear();
}

void FieldAsset_Destroy(void)
{
    AssetTable_Destroy();
}

void FieldAsset_InitCollisions(void)
{
    CollisionList_Init();
}

void FieldAsset_ClearCollisions(void)
{
    CollisionList_Clear();
}

void FieldAsset_CreateProps(int a)
{
    PropTable_Create(a);
}

void FieldAsset_DestroyProps(void)
{
    PropTable_Destroy();
}

void FieldAsset_LoadProp(int a, int b, int c, int d)
{
    PropTable_Load(a, b, c, d);
}

void FieldAsset_SetPropLoop(int a, int b)
{
    PropTable_SetModelLoop(a, b);
}

void FieldAsset_SetPropColor(int p0, int p1, int p2, int p3, int p4, int p5, float x0)
{
    int r0 = PropTable_Get(p0);
    if (r0 == 0) {
        return;
    }
    FieldModel_SetPaletteAnim((FieldModel *)r0, p1, p2, p3, p4, p5, x0);
    return;
}

int FieldAsset_GetPropCount(void)
{
    return g_PropCount;
}

int FieldAsset_GetProp(int arg0)
{
    if (arg0 < g_PropCount) {
        return PropTable_Get(arg0);
    }
    return 0;
}

struct FL {
    unsigned f;
};

struct T {
    struct FL *fl;
    char pad[0x6C];
    char m[4];
};

void FieldAsset_UpdatePropColors(void)
{
    for (int i = 0; i < g_PropCount; i++) {
        struct T *t = (T *)PropTable_Get(i);
        if (t && (t->fl->f & 0x1000))
            PaletteAnim_Update((PaletteAnim *)t->m);
    }
}

void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap)
{
    for (int i = 0; i < g_PropCount; i++) {
        struct T *t = (T *)PropTable_Get(i);
        if (t && (t->fl->f & 0x1000))
            PaletteAnim_Apply((PaletteAnim *)t->m);
    }
}

void FieldAsset_RestorePropColors(void)
{
    for (int i = 0; i < g_PropCount; i++) {
        struct T *t = (T *)PropTable_Get(i);
        if (t && (t->fl->f & 0x1000))
            PaletteAnim_Restore((PaletteAnim *)t->m);
    }
}

int FieldAsset_AddCollision(int p0, int arg1, void *arg2)
{
    int r0 = CollisionList_Add(p0, 0, (int)arg2);
    return r0;
}
