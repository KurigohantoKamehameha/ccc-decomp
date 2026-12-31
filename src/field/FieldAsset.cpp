#include "game/addr.h"
#include "game/collision_list_funcs.h"
#include "game/asset_table_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"

void FieldAsset_Create(int count)
{
    AssetTable_Create(count);
}

void FieldAsset_SetModel(Addr model, int index)
{
    AssetTable_SetModel(model, index);
}

Addr FieldAsset_GetModel(int index)
{
    return AssetTable_GetModel(index);
}

void FieldAsset_SetCollision(Addr collision, int index)
{
    AssetTable_SetCollision(collision, index);
}

Addr FieldAsset_GetCollision(int index)
{
    return AssetTable_GetCollision(index);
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

void FieldAsset_CreateProps(int count)
{
    PropTable_Create(count);
}

void FieldAsset_DestroyProps(void)
{
    PropTable_Destroy();
}

void FieldAsset_LoadProp(Addr id, int slot, int instanceCount, int loadFlags)
{
    PropTable_Load(id, slot, instanceCount, loadFlags);
}

void FieldAsset_SetPropLoop(int index, int loop)
{
    PropTable_SetModelLoop(index, loop);
}

void FieldAsset_SetPropColor(int index, int texId, int row, int start, int backwards, int count, float speed)
{
    FieldModel *model = PropTable_Get(index);
    if (!model)
        return;
    FieldModel_SetPaletteAnim(model, texId, row, start, backwards, count, speed);
}

int FieldAsset_GetPropCount(void)
{
    return g_PropCount;
}

Addr FieldAsset_GetProp(int index)
{
    if (index < g_PropCount) {
        return (Addr)PropTable_Get(index);
    }
    return 0;
}

void FieldAsset_UpdatePropColors(void)
{
    for (int i = 0; i < g_PropCount; i++) {
        FieldModel *fieldModel = PropTable_Get(i);
        if (fieldModel && (fieldModel->models->model.flags & MODEL_TEXTURES_CHANGE))
            PaletteAnim_Update(&fieldModel->paletteAnim);
    }
}

void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap)
{
    for (int i = 0; i < g_PropCount; i++) {
        FieldModel *fieldModel = PropTable_Get(i);
        if (fieldModel && (fieldModel->models->model.flags & MODEL_TEXTURES_CHANGE))
            PaletteAnim_Apply(&fieldModel->paletteAnim);
    }
}

void FieldAsset_RestorePropColors(void)
{
    for (int i = 0; i < g_PropCount; i++) {
        FieldModel *fieldModel = PropTable_Get(i);
        if (fieldModel && (fieldModel->models->model.flags & MODEL_TEXTURES_CHANGE))
            PaletteAnim_Restore(&fieldModel->paletteAnim);
    }
}

Addr FieldAsset_AddCollision(Addr data, int arg1, void *matrix)
{
    Addr result = CollisionList_Add(data, 0, (Addr)matrix);
    return result;
}
