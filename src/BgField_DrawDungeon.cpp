#include "game/model_data.h"
#include "game/dungeon_map.h"
#include "game/bg_field.h"
#include "game/gfx_vertex.h"
#include "game/actor_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/field_funcs.h"
#include "game/psp_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/model_funcs.h"
#include "game/design_data_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/camera_globals.h"
#include "game/render_queue_globals.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Part {
    int f0;
    ModelData *mdl;
} Part;

typedef struct Act {
    int flags;
    char p4[0xC];
    Part part;
    char p18[0x268];
    char prof[4];
} Act;

typedef struct Ent {
    int *info;
    char p4[0x6C];
    char prof[4];
} Ent;

typedef struct CmdBuf {
    int *cur;
} CmdBuf;

void ScreenFx_DrawWave(void);
int *ScreenFx_GetBarModePtr(void);

static inline void Call(void (*f)(void), int arg)
{
    int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = 0x1B;
    p[1] = (int)f;
    p[2] = arg;
    ((CmdBuf *)g_RenderQueue)->cur += 3;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

static inline void SetPos(TexColorVertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void SetUv(TexColorVertex *v, float a, float b)
{
    v->v = b;
    v->u = a;
}

static inline void Bar(float y0, float y1, int c0, int c1)
{
    TexColorVertex *v = (TexColorVertex *)sceGuGetMemory(sizeof(TexColorVertex) * 4);
    SetPos(&v[0], 0.0f, y0, 0.0f);
    SetPos(&v[1], 480.0f, y0, 0.0f);
    SetPos(&v[2], 0.0f, y1, 0.0f);
    SetPos(&v[3], 480.0f, y1, 0.0f);
    v[0].color = c0;
    v[1].color = c0;
    v[2].color = c1;
    v[3].color = c1;
    SetUv(&v[0], 0.0f, 0.0f);
    SetUv(&v[1], 0.0f, 0.0f);
    SetUv(&v[2], 0.0f, 0.0f);
    SetUv(&v[3], 0.0f, 0.0f);
    sceGuDrawArray(4, (void *)0x80019F, 4, 0, v);
}

static inline int On(Ent *x)
{
    return x && x->info && (*x->info & 0x1000);
}

void BgField_DrawDungeon(BgField *bgField)
{
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
    BgField_ApplyFog(bgField);
    if (BgField_IsDrawStep()) {
        Act **it = ((Act **)bgField->mainModels), **end = ((Act **)bgField->mainModelsEnd);
        int fl = 0;
        ModelData *m = 0;
        Act *a = 0;
        Part *p = 0;
        while (it != end) {
            Act **next;
            a = *it;
            next = it + 1;
            fl = a->flags;
            if (!(fl & 1) || (fl & 0x20)) {
                it = next;
                continue;
            }
            PaletteAnim_Apply((PaletteAnim *)a->prof);
            a = *it;
            p = &a->part;
            m = p->mdl;
            if (m) {
                if (m->flags & 1)
                    Model_DrawSorted((Model *)p);
                else
                    Model_DrawLists((Model *)p);
                a = *it;
            }
            PaletteAnim_Restore((PaletteAnim *)a->prof);
            it = next;
        }
        if (((DungeonMap *)bgField->map)) {
            int n, i;
            Ent **e;
            FieldAsset_ApplyPropColors((DungeonMap *)bgField->map);
            n = DesignData_GetModelCount((DesignData *)(((DungeonMap *)bgField->map)->design));
            e = ((Ent **)((DungeonMap *)bgField->map)->models);
            for (i = 0; i < n; i++)
                if (On(e[i]))
                    PaletteAnim_Apply((PaletteAnim *)e[i]->prof);
            for (i = 0; i < n; i++)
                if (On(e[i]))
                    PaletteAnim_Restore((PaletteAnim *)e[i]->prof);
            FieldAsset_RestorePropColors();
        }
        if (Field_HasFlag(0x200)) {
            RenderQueue_Select(1);
            Call(BgField_DrawBlobShadows, 0);
        } else
            ActorMgr_DrawBlobShadows();
        if (BgField_IsDrawStep())
            ScreenFx_DrawWave();
    }
    {
        int mode = *ScreenFx_GetBarModePtr();
        if (mode) {
            sceGuScissor(0, 0, 480, 272);
            if (mode != 5) {
                int st = (int)sceGuGetAllStatus();
                int w = -1;
                sceGuBlendFunc(0, 2, 10, 0, -1);
                sceGuDisable(1);
                sceGuDepthMask(1);
                sceGuDisable(6);
                sceGuDisable(5);
                sceGuTexFilter(0, 0);
                sceGuTexFunc(0, 1);
                sceGuShadeModel(1);
                sceGuTexWrap(1, 1);
                sceGuEnable(4);
                sceGuSetStatus(0x15, 1);
                Bar(264.0f, 272.0f, 0xFF00, w);
                Bar(272.0f, 280.0f, w, 0xFF00);
                sceGuSetAllStatus((void *)st);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
