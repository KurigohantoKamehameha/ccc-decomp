#include "game/script_context.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
#include "game/save.h"
#include "game/field_scene.h"
#include "game/bg_field.h"
#include "game/effect.h"
#include "game/actor_funcs.h"

extern "C" {
extern ScriptContext g_ScriptContext;
extern void *g_Sound;
unsigned int strlen(const char *s);
void Field_SetArea(int a);
void Field_RequestArea(int a, int b);
void *GameFlow_Get(void);
void GameFlow_RequestNext(void *a);
void BgField_CheckTraps(int a);
void FieldScene_ResetCamera(FieldScene *f);
void FieldAsset_Create(int a);
void FieldAsset_Destroy(void);
int FieldModel_New(int *name, int a, int b, int c, float f);
void FieldAsset_SetModel(int a, int b);
int CollisionData_Load(int *name, int a);
void FieldAsset_SetCollision(int a, int b);
char *FieldAsset_GetModel(int a);
void PaletteAnim_Update(char *p);
void PaletteAnim_Apply(char *p);
void PaletteAnim_Restore(char *p);
Effect *FieldEffect_Attach(void *a, int b, int c, int d, float f);
void BgField_SetCurrentModelScroll(int a, float f);
void Field_ShowObjectiveBriefly(void);
void Field_HideObjective(void);
int Save_SelectByPlayer(int a);
int Sound_IsVoicePlaying(void *s, int a);
void BgField_PlayAllCurrentModels(unsigned char a);
void BgField_PlayCurrentModel(int a, unsigned char b);
void BgField_SetCurrentModelsVisible(unsigned char a);
void BgField_SetCurrentModelFlag145(int a, unsigned char b);
void BgField_SetCurrentModelFrame(int a, int b);
void BgField_StartCurrentPaletteFade(int a, int b, int c);
void Field_SetFlag(int a);
void BgField_HideModel(BgField *b, int a);
void BgField_ShowModel(BgField *b, int a);
void BgField_ChangeModelMotion(BgField *b, int a, int *name);
void BgField_ChangeModelTexAnim(BgField *b, int a, int *name);
void FieldUi_Show(void);
void FieldUi_Enable(void);
void FieldUi_Disable(int a);
void BgField_SetVisible(BgField *b, int a);
void BgField_SetTrapEnterSub(BgField *b, int a);
void FieldScene_ClearPadToggle(FieldScene *f);
void BgField_SetTrapsEnabled(BgField *b, unsigned char a);
void BgField_StartBrighten(BgField *b, int a);
void BgField_StartDarken(BgField *b, int a);
void Field_ClearFlag(int a);
void *EffectSystem_Create(int a, int b);
void FieldEffect_Add(void *a);
void Area_SpawnEffect(int a);
void Field_ReleaseMapResources(void);
void Field_ReleaseSubMapPak(void);
int BgField_GetId(void);
void Field_RequestSubMapPak(int a, int b, int c);
int Field_IsSubMapPakReady(void);
void Field_LoadMapTextures(int a);
void Field_StartFadeIn(void);
int Field_UpdateFade(void);
int Field_HasNoFade(void);
unsigned char FieldTrap_IsPoisonOn(void);
void Field_SetScriptFlag(unsigned char a);
int Field_GetScriptFlag(void);
void Field_ClearFade(void);
void BgField_SetTrapLeaveSub(BgField *b, int a);
unsigned char FieldTrap_IsStanOn(void);
#define SKIP()                                                                                                         \
    do {                                                                                                               \
        int *p_ = s->pc;                                                                                               \
        int n_ = strlen((const char *)p_) + 1;                                                                         \
        s->pc = p_ + ((n_ + 3) & ~3) / 4;                                                                              \
    } while (0)

int *ScriptOp_Field(Script *s)
{
    int *a;
    int *b;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Field_SetArea(*a);
        break;
    case 1:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Field_RequestArea(*a, *b);
        break;
    case 2:
        r = g_GameState.area;
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 3:
        Field_SetArea(g_GameState.startArea);
        s->pc += 1;
        break;
    case 4:
        GameFlow_RequestNext(GameFlow_Get());
        s->pc += 2;
        break;
    case 5:
        if (((int)g_ScriptContext.actor))
            BgField_CheckTraps(((int)g_ScriptContext.actor));
        s->pc = s->pc + 1;
        break;
    case 6: {
        void *o = Actor_FindByKind(0);
        if (o)
            Actor_EnterTriggerZone((Actor *)o);
        s->pc += 1;
        break;
    }
    case 7: {
        FieldScene *f = (FieldScene *)Field_Get();
        if (f)
            FieldScene_ResetCamera(f);
        s->pc += 1;
        break;
    }
    case 8:
        FieldAsset_Create(s->pc[2]);
        s->pc += 3;
        break;
    case 9:
        FieldAsset_Destroy();
        s->pc += 1;
        break;
    case 10: {
        int x = s->pc[4];
        int y = s->pc[2];
        int z = s->pc[6];
        s->pc += 7;
        FieldAsset_SetModel(FieldModel_New(s->pc, y, (short)x, 0, 1.0f), z);
        SKIP();
        break;
    }
    case 11: {
        int y = s->pc[2];
        s->pc += 3;
        FieldAsset_SetCollision(CollisionData_Load(s->pc, 0), y);
        SKIP();
        break;
    }
    case 12:
        break;
    case 13: {
        char *o = FieldAsset_GetModel(s->pc[2]);
        if (o)
            PaletteAnim_Update(o + 0x70);
        s->pc += 3;
        break;
    }
    case 14: {
        char *o = FieldAsset_GetModel(s->pc[2]);
        if (o)
            PaletteAnim_Apply(o + 0x70);
        s->pc += 3;
        break;
    }
    case 15: {
        char *o = FieldAsset_GetModel(s->pc[2]);
        if (o)
            PaletteAnim_Restore(o + 0x70);
        s->pc += 3;
        break;
    }
    case 16: {
        int x = s->pc[2];
        int y = s->pc[4];
        int z = s->pc[6];
        void *act;
        Effect *o;
        s->pc += 7;
        act = Actor_FindByName((const char *)s->pc);
        o = 0;
        if (act)
            o = FieldEffect_Attach(act, x, y, z, -1.0f);
        if (o && (g_ScriptContext.effectFlags & 0x20))
            o->time = (float)g_ScriptContext.effectTime;
        g_ScriptContext.effectTime = 0;
        g_ScriptContext.effectFlags &= ~0x20;
        SKIP();
        break;
    }
    case 17:
        BgField_SetCurrentModelScroll(s->pc[2], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 18:
        Field_ShowObjectiveBriefly();
        s->pc += 1;
        break;
    case 19:
        Field_HideObjective();
        s->pc += 1;
        break;
    case 20:
        s->pc += 1;
        break;
    case 21:
        s->pc += 1;
        break;
    case 22: {
        int off = s->pc[2];
        int id = Save_SelectByPlayer(*(int *)(s->base + off));
        if (Sound_IsVoicePlaying(g_Sound, id))
            return 0;
    }
        s->pc += 3;
        break;
    case 23: {
        int off = s->pc[2];
        int id = Save_SelectByPlayer(*(int *)(s->base + off));
        if (!Sound_IsVoicePlaying(g_Sound, id))
            return 0;
    }
        s->pc += 3;
        break;
    case 24:
        BgField_PlayAllCurrentModels(s->pc[2] != 0);
        s->pc += 3;
        break;
    case 25:
        BgField_PlayCurrentModel(s->pc[2], s->pc[4] != 0);
        s->pc += 5;
        break;
    case 26:
        BgField_SetCurrentModelsVisible(s->pc[2] != 0);
        s->pc += 3;
        break;
    case 27:
        BgField_SetCurrentModelFlag145(s->pc[2], s->pc[4] != 0);
        s->pc += 5;
        break;
    case 28:
        BgField_SetCurrentModelFrame(s->pc[2], s->pc[4]);
        s->pc += 5;
        break;
    case 29:
        BgField_StartCurrentPaletteFade(s->pc[2], s->pc[4], s->pc[6]);
        s->pc += 7;
        break;
    case 30:
        Field_SetFlag(1);
        s->pc += 1;
        break;
    case 31:
        r = Field_HasFlag(1);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 32: {
        int v = s->pc[2];
        int w = s->pc[4];
        BgField *bg = (BgField *)BgField_Get();
        if (bg) {
            if (w)
                BgField_ShowModel(bg, v);
            else
                BgField_HideModel(bg, v);
        }
        s->pc += 5;
        break;
    }
    case 33: {
        int v = s->pc[2];
        int *name;
        BgField *bg;
        s->pc += 3;
        name = s->pc;
        if (name && (bg = (BgField *)BgField_Get()) != 0)
            BgField_ChangeModelMotion(bg, v, name);
        SKIP();
        break;
    }
    case 34: {
        int v = s->pc[2];
        int *name;
        BgField *bg;
        s->pc += 3;
        name = s->pc;
        if (name && (bg = (BgField *)BgField_Get()) != 0)
            BgField_ChangeModelTexAnim(bg, v, name);
        SKIP();
        break;
    }
    case 35:
        FieldUi_Show();
        s->pc += 1;
        break;
    case 36:
        FieldUi_Enable();
        s->pc += 1;
        break;
    case 37:
        FieldUi_Disable(0);
        s->pc += 1;
        break;
    case 38: {
        int v = s->pc[1];
        if (BgField_Get())
            BgField_SetVisible((BgField *)BgField_Get(), v);
        s->pc += 2;
        break;
    }
    case 39: {
        FieldScene *f = (FieldScene *)Field_Get();
        if (f) {
            r = f->padToggle;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    }
    case 40: {
        int v = s->pc[1];
        BgField *bg = (BgField *)BgField_Get();
        if (bg)
            BgField_SetTrapEnterSub(bg, v);
        s->pc += 2;
        break;
    }
    case 41: {
        FieldScene *f = (FieldScene *)Field_Get();
        BgField *bg = (BgField *)BgField_Get();
        if (f && bg) {
            Script *sc = &f->script;
            if (sc) {
                int id = bg->trapEnterSub;
                if (id != -1) {
                    bg->scriptCode = sc->pc;
                    Script_PrepareSub(sc, id);
                    sc->pc = Script_RunAt(sc, sc->pc);
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 42: {
        FieldScene *f = (FieldScene *)Field_Get();
        if (f)
            FieldScene_ClearPadToggle(f);
        s->pc += 1;
        break;
    }
    case 43: {
        int v = s->pc[1];
        BgField *bg = (BgField *)BgField_Get();
        if (bg)
            BgField_SetTrapsEnabled(bg, v != 0);
        s->pc += 2;
        break;
    }
    case 44: {
        int v = s->pc[1];
        FieldScene *f = (FieldScene *)Field_Get();
        if (f) {
            if (v)
                f->flags |= 0x4000000;
            else
                *(unsigned int *)((char *)f + 0x48) = f->flags & ~0x4000000;
        }
        s->pc += 2;
        break;
    }
    case 45: {
        int v = s->pc[1];
        BgField *bg = (BgField *)BgField_Get();
        if (bg) {
            if (v)
                BgField_StartDarken(bg, 0);
            else
                BgField_StartBrighten(bg, 0);
        }
        s->pc += 2;
        break;
    }
    case 46: {
        int v = s->pc[1];
        if (BgField_Get()) {
            if (v == 0)
                Field_ClearFlag(0x8000000);
            else
                Field_SetFlag(0x8000000);
        }
        s->pc += 2;
        break;
    }
    case 47: {
        int v = s->pc[1];
        if (BgField_Get()) {
            if (v == 0)
                Field_ClearFlag(0x10000000);
            else
                Field_SetFlag(0x10000000);
        }
        s->pc += 2;
        break;
    }
    case 48:
        FieldEffect_Add(EffectSystem_Create(0x22C300B, 1));
        s->pc += 1;
        break;
    case 49:
        Area_SpawnEffect(g_GameState.area);
        s->pc += 1;
        break;
    case 50: {
        FieldScene *f;
        int *p1;
        int *p2;
        int *p3;
        int *p4;
        int *p5;
        s->pc = Script_ReadOpOperands2(s, s->pc, &p1, &p2);
        s->pc = Script_ReadOperand(s, s->pc, &p3);
        s->pc = Script_ReadOperand(s, s->pc, &p4);
        s->pc = Script_ReadOperand(s, s->pc, &p5);
        Field_RequestArea(*p1, *p2);
        f = (FieldScene *)Field_Get();
        if (f) {
            f->fadeOutFrames = *p4;
            f->fadeInFrames = *p5;
            f->whiteFade = *p3;
        }
        break;
    }
    case 51:
        Field_ReleaseMapResources();
        Field_ReleaseSubMapPak();
        Field_RequestSubMapPak(BgField_GetId(), -1, -1);
        s->pc += 1;
        break;
    case 52:
        if (!Field_IsSubMapPakReady())
            return 0;
        Field_LoadMapTextures(BgField_GetId());
        s->pc += 1;
        break;
    case 53:
        Field_StartFadeIn();
        s->pc += 1;
        break;
    case 54:
        if (!Field_UpdateFade())
            return 0;
        s->pc += 1;
        break;
    case 55:
        if (!Field_HasNoFade())
            return 0;
        s->pc += 1;
        break;
    case 56:
        s->res2 = FieldTrap_IsPoisonOn() ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    case 57:
        if (s->pc[1] == 0)
            Field_SetScriptFlag(0);
        else
            Field_SetScriptFlag(1);
        s->pc += 2;
        break;
    case 58:
        s->res2 = Field_GetScriptFlag() ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    case 59:
        Field_ClearFade();
        s->pc += 1;
        break;
    case 60: {
        FieldScene *f = (FieldScene *)Field_Get();
        if (f)
            f->subScript = s->pc[1];
        s->pc += 2;
        break;
    }
    case 61: {
        BgField *bg = (BgField *)BgField_Get();
        if (bg)
            BgField_SetTrapLeaveSub(bg, s->pc[1]);
        s->pc += 2;
        break;
    }
    case 62: {
        FieldScene *f = (FieldScene *)Field_Get();
        BgField *bg = (BgField *)BgField_Get();
        if (f && bg) {
            Script *sc = &f->script;
            if (sc) {
                int id = bg->trapLeaveSub;
                if (id != -1) {
                    bg->scriptCode = sc->pc;
                    Script_PrepareSub(sc, id);
                    Script_RunAt(sc, sc->pc);
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 63: {
        FieldScene *f = (FieldScene *)Field_Get();
        Script *sc;
        if (f && (sc = &f->script) != 0) {
            BgField *bg;
            if (sc->pc) {
                s->res = 0;
                s->res2 = 0;
                return 0;
            }
            bg = (BgField *)BgField_Get();
            if (bg)
                sc->pc = (int *)bg->scriptCode;
            s->res = 1;
            s->res2 = 1;
            s->pc += 1;
        }
        break;
    }
    case 64:
        s->res2 = FieldTrap_IsStanOn() ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    case 65:
        Flag_Set(0xB6, 0);
        s->pc += 1;
        break;
    case 66:
        Flag_Set(0xB6, 1);
        s->pc += 1;
        break;
    case 67:
        Flag_Set(0x11DA, 1);
        s->pc += 1;
        break;
    case 68:
        Flag_Set(0x11DA, 0);
        s->pc += 1;
        break;
    case 69: {
        int x = s->pc[2];
        int y = s->pc[4];
        int z = s->pc[6];
        float fv = ((float *)s->pc)[8];
        void *act;
        s->pc += 9;
        act = Actor_FindByName((const char *)s->pc);
        if (act)
            FieldEffect_Attach(act, x, y, z, fv);
        SKIP();
        break;
    }
    }
    return s->pc;
}
}
