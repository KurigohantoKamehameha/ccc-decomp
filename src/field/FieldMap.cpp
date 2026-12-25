#include "game/field_map.h"
#include "game/bg_field_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/field_map_funcs.h"
#include "game/field_map_globals.h"
#include "game/field_model_slot_funcs.h"
#include "game/field_settings_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/pak_funcs.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
extern void Model_Reset(void *);
BgFieldModel *__vec_new(void *, int, int, void *(*)(void *));
extern int __vec_delete(int, int, int, void *, int, int);
extern char s_pack_field_map_03d[1], s_pack_field_map_03d_pak[1];
}

void *FieldMap_Ctor(FieldMap *map)
{
    map->vtable = &FieldMap_vtable;
    map->models = 0;
    map->script = 0;
    FieldSettings_Ctor(((void *)((char *)map->bgParams)));
    map->fadeLength = -1;
    map->fadeTime = 0;
    map->fadeFrom = 0;
    map->fadeTo = 0;
    map->color = 0;
    map->extraFile = 0;
    map->mapId = -1;
    FieldMap_NewModels(map);
    return map;
}

void FieldMap_Dtor(FieldMap *map, int flags)
{
    if (map) {
        map->vtable = (void *)FieldMap_vtable;
        FieldMap_DeleteModels(map);
        FieldSettings_Dtor(((char *)&map->bgParams), 2);
        if (flags & 1)
            Mem_Free(map);
    }
}

void FieldMap_RequestPak(FieldMap *fieldMap, int mapId)
{
    char path[256];
    sprintf(path, s_pack_field_map_03d, mapId);
    Pak_Request(path, 0, -1, 0, 0);
    fieldMap->mapId = mapId;
}

void FieldMap_ReleasePak(FieldMap *map)
{
    char path[256];
    sprintf(path, s_pack_field_map_03d_pak, map->mapId);
    Pak_ReleaseByName((int)path);
    Pak_Release((int)(path));
}

typedef struct E {
    int f0;
    char p4[0xC];
    char m10[0x240 - 0x10];
    char m240[0x264 - 0x240];
    char m264[8];
    char m26C[8];
    char m274[0x6C0 - 0x274];
} E;

void FieldMap_Release(FieldMap *map)
{
    int i;
    if (map->extraFile)
        File_Free(map->extraFile);
    if (BgField_GetId() == map->mapId) {
        for (i = 0; i < 5; i++) {
            E *model = (E *)&map->models[i];
            Model_Unload((Model *)model->m10);
            Model_Reset(model->m10);
            Model_ClearMotions((Model *)model->m10);
            model->f0 = 0;
        }
        if (map->script) {
            Script_Dtor((Script *)map->script, 3);
            map->script = 0;
        }
    } else {
        for (i = 0; i < 5; i++) {
            E *model = (E *)&map->models[i];
            UvAnimData_Release((UvAnimData *)model->m240);
            MaterialAnim_Release((MaterialAnim *)model->m274);
            Motion_Release((Motion *)model->m26C);
            ColorAnim_Unload((ColorAnim *)model->m264);
            Model_Unload((Model *)model->m10);
            Model_Reset(model->m10);
            Model_ClearMotions((Model *)model->m10);
            model->f0 = 0;
        }
        if (map->script) {
            Script_Dtor((Script *)map->script, 3);
            map->script = 0;
        }
        FieldMap_ReleasePak(map);
    }
}

typedef struct Entry {
    unsigned int flags;
    char pad[0xC];
    char data[0x6B0];
} Entry;

void FieldMap_Draw(FieldMap *map)
{
    if (map->script) {
        int i, offset;
        RenderTask_UpdateAll((MobLayout *)map->script);
        if (!map->hideEffects)
            BgField_ApplyCurrentFog();
        i = 0;
        offset = 0;
        do {
            Entry *entry = (Entry *)((char *)map->models + offset);
            if (entry->flags & 1)
                Model_Draw((Model *)entry->data);
            ++i;
            offset += 0x6C0;
        } while (i < 5);
        if (!map->hideEffects)
            ScreenFx_DrawWave();
        if (map->fadeLength >= 0)
            FieldMap_SetColor(map, map->color);
    }
}

void FieldMap_NewModels(FieldMap *map)
{
    int i;
    map->models = __vec_new(0, 5, sizeof(BgFieldModel), FieldModelSlot_Ctor);
    for (i = 0; i < 5; i++)
        map->models[i].flags = 0;
}

void FieldMap_DeleteModels(FieldMap *map)
{
    FieldMap_Release(map);
    if ((*(int *)&map->models) == 0) {
        return;
    }
    __vec_delete((*(int *)&map->models), -1, 0x6C0, &FieldModelSlot_Dtor, 1, 0);
    (*(int *)&map->models) = 0;
}

void FieldMap_SaveBloom(FieldMap *map)
{
    map->bloom[0] = g_GameState.screenParams[0];
    map->bloom[1] = g_GameState.screenParams[1];
    map->bloom[2] = g_GameState.screenParams[2];
    map->bloom[3] = g_GameState.screenParams[3];
}

void FieldMap_RestoreBloom(FieldMap *map)
{
    g_GameState.screenParams[0] = map->bloom[0];
    g_GameState.screenParams[1] = map->bloom[1];
    g_GameState.screenParams[2] = map->bloom[2];
    g_GameState.screenParams[3] = map->bloom[3];
}

struct X {
    unsigned flags;
    char pad[0x1E0 - 4];
    int f1E0;
};

struct SetColorE {
    unsigned flags;
    char p4[0xC];
    X x;
    char pad[0x6C0 - 0x10 - sizeof(X)];
};

void FieldMap_SetColor(FieldMap *map, int color)
{
    if (map->script) {
        for (int i = 0; i < 5; i++) {
            SetColorE *entry = &((SetColorE *)map->models)[i];
            if (entry->flags & 1) {
                X *model = &entry->x;
                model->f1E0 = color;
                model->flags |= 0x80;
            }
        }
    }
}

typedef struct Sub {
    char p[0x1E0];
    int v;
} Sub;

void FieldMap_FadeBack(unsigned int *map, unsigned int duration)
{
    int color;
    if (map[1] != 0) {
        if (duration == 0) {
            map[0x19] = -1;
            map[0x18] = -1;
            FieldMap_SetColor((FieldMap *)map, map[0x15]);
            return;
        }
        map[0x19] = 0x1a * 0;
        map[0x18] = duration;
        color = (map[0x1a] = ((Sub *)((*map) + 0x10))[0].v);
        map[0x1b] = map[0x15];
        map[0x1c] = map[0x1a];
    }
}

struct FieldMapView : FieldMap {
    void Fin(int c)
    {
        color = c;
        fadeLength = fadeTime = -1;
    }

    void Sc(int c) { color = c; }

    int Gc() const { return color; }

    void Rs() { fadeLength = fadeTime = -1; }
};

struct Slot {
    int flags;
    char p[0xC];
    char body[0x6B0];
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Lerp(const int &from, const int &to, const int &n, const int &t)
{
    unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
    unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
    unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
    unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
    return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}

void FieldMap_Update(FieldMapView *map)
{
    if (map->script) {
        Script_Update((Script *)map->script, 0);
        for (int i = 0; i < 5; i++)
            if (((Slot *)map->models)[i].flags & 1)
                Model_Update((Model *)(((Slot *)map->models)[i].body));
        if (map->fadeLength >= 0) {
            if (map->fadeLength != map->fadeTime)
                map->color = Lerp(map->fadeFrom, map->fadeTo, map->fadeLength, map->fadeTime);
            else {
                map->color = map->fadeTo;
                map->Rs();
                FieldMap_SetColor(map, map->color);
            }
            map->fadeTime++;
            map->fadeTime = Clamp(map->fadeTime, 0, map->fadeLength);
        }
    }
}
