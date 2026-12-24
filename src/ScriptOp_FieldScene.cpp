#include "game/field_model.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/game_flags.h"
#include "game/actor_actions.h"

struct Field {
    char p[0x80];
    Script sub[2];
};

struct Sub {
    char p[0x1C0];
    unsigned char b0, b1, b2, b3;

    void Set0(bool v) { b0 = v; }

    void Set1(bool v) { b1 = v; }

    void Set2(bool v) { b2 = v; }

    void Set3(bool v) { b3 = v; }
};

struct Ent {
    unsigned int flags;
    char p4[0xC];
    Sub sub;
    char rest[0x4EC];
};

struct ObjList {
    FieldModel **items;
    char p4[4];
    void *design;
};

struct Copy4 {
    float a, b, c;
    int d;
};

struct Pos {
    char p[0x10];
    float x, y, z;
    char p1C[4];
    float directionX, directionY, directionZ;
    char p2C[4];
    int shadowColor;
};

extern "C" unsigned int strlen(const char *s);
extern "C" int strcmp(const char *a, const char *b);
extern "C" void Field_SetArea(int a);
extern "C" void Field_Destroy(void);
extern "C" void Field_RequestArea(int a, int b);
extern "C" void FieldTrigger_SetLeaveScript(char *p);
extern "C" void FieldTrigger_SetZoneLeaveScript(char *p);
extern "C" int Field_IsActive(void);
extern "C" int FieldTrigger_GetCurrentId(void);
extern "C" void AreaShape_LinkObjects(void);
extern "C" void BgField_UpdateCurrentVisibility(Vec3A *p);
extern "C" void Field_SetEnabled(unsigned char a, int b);
extern "C" void Field_CopyScript(Script *s);
extern "C" void Field_SetPointTable(char *p);
extern "C" void FieldTrigger_SetScriptValue(int a);
extern "C" int FieldTrigger_GetScriptValue(void);
extern "C" void Field_SetPointNames(char *p);
extern "C" void BgField_SetCurrentShapeVisible(int a, int *pc, unsigned char b);
extern "C" void BgField_SetCurrentModelFlags(int a, int b);
extern "C" void *BgField_GetDesign(void);
extern "C" void *DesignData_FindStartMarker(void *a, int b);
extern "C" void *BgField_GetNavigation(void);
extern "C" int NavGrid_GetDistance(void *a, void *b, void *c);
extern "C" void BgField_SetLightBox(char *p);
extern "C" int BgField_GetCurrentModel(int a);
extern "C" void Battle_StartFromField(Actor *a, Actor *b, int c, int d, int e, int f, float g);
extern "C" void FieldAsset_CreateProps(int a);
extern "C" void FieldAsset_LoadProp(int *pc, int a, int b, int c);
extern "C" Field *Field_Get(void);
extern "C" void ScriptOp_FieldSceneStub(int *pc, int a, int b);
extern "C" void *FieldAsset_GetProp(int i);
extern "C" void FieldModel_PlayAnim(void *a, int b, int c);
extern "C" Pos *BgField_GetLight(void);
extern "C" Ent *BgField_GetModels(void);
extern "C" Copy4 *DesignData_FindMarkerByData(void *a, int b);
extern "C" AreaShape *AreaShape_FindByShape(Copy4 *a);
extern "C" void Field_ChangeArea(int a);
extern "C" void Field_Unload(void);
extern "C" int Treasure_Open(Script *s, int a);
extern "C" ObjList *BgField_GetMap(void);
extern "C" int DesignData_GetModelCount(void *a);
extern "C" void FieldModel_SetPaletteAnim(FieldModel *o, int a, int b, int c, int d, int e, float f);
extern "C" int FieldAsset_GetPropCount(void);
extern "C" void FieldAsset_SetPropColor(int i, int a, int b, int c, int d, int e, float f);
extern "C" void FieldAsset_SetPropLoop(int i, int a);
extern "C" void ScreenFilter_Set(char *p);
extern "C" void BgField_StartCurrentPaletteAnim(int a, int *name, int b, int c, int d, int e, float f);
extern "C" void BgField_StartCurrentModelFade(int a, int b, float c, float d);
extern "C" int ObjFile_FindDataByName(int *pc, int a, int b);
extern "C" int TexBank_Load(int *name, int a, int b);
extern "C" int Field_LoadTexture(int a, int *pc);
extern "C" int Treasure_OpenByGroup(Script *s, int a);
extern "C" void Dialog_Open(char *p, int a, int b);
extern "C" int Dialog_StopScript(void);
extern "C" int Dialog_GetYesNoResult(void);
extern "C" void Dialog_OpenMode3(char *p);
extern "C" void Field_SetScriptTable(char *p);
extern "C" void Save_FillMasterMp(void);
extern "C" void Save_FillServantHpMp(void);
extern "C" int Treasure_GiveItem(int a, int b, int c);
extern "C" void Dialog_OpenItem(char *p, int a, int b);
extern "C" void FieldStatus_Add(int a, int b, int c, int d);
extern "C" void FieldStatus_Remove(int a);
extern "C" int Field_GetEnemyKind(void);
extern "C" void Field_Exit(void);
extern "C" void Dialog_OpenMode5(char *a, char *b);
extern "C" void Dialog_OpenMode1(char *a, int b);
extern "C" void Dialog_OpenMode2(char *a, char *b, int c);
extern "C" void Dialog_OpenMode4(char *p);
extern "C" void Dialog_OpenMode6(char *a, char *b);
#define SKIPAT(o)                                                                                                      \
    do {                                                                                                               \
        int *p_ = s->pc;                                                                                               \
        int n_ = strlen((const char *)(p_ + (o))) + 1;                                                                 \
        s->pc = (int *)((char *)p_ + ((((n_ + 3) & ~3) / 4) * sizeof(int) + (o) * sizeof(int)));                       \
    } while (0)

extern "C" int *ScriptOp_FieldScene(Script *s)
{
    int *a;
    int *b;
    int *c;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (!(g_GameState.flags & 0x280000))
            Field_SetArea(*a);
        break;
    case 1:
        Field_Destroy();
        s->pc += 1;
        break;
    case 2:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Field_RequestArea(*a, *b);
        break;
    case 3: {
        int off = s->pc[1];
        FieldTrigger_SetLeaveScript(s->base + off);
    }
        s->pc += 2;
        break;
    case 4: {
        int off = s->pc[1];
        FieldTrigger_SetZoneLeaveScript(s->base + off);
    }
        s->pc += 2;
        break;
    case 5: {
        int *p;
        int n;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        p = s->pc;
        n = strlen(s->str) + 1;
        s->pc = p + ((n + 3) & ~3) / 4;
    } break;
    case 6:
        s->res2 = Field_IsActive() ? (s->res = FieldTrigger_GetCurrentId()) : (s->res = -1);
        s->pc += 1;
        break;
    case 7:
        if (Field_IsActive())
            AreaShape_LinkObjects();
        s->pc += 1;
        break;
    case 8: {
        Vec3A v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        BgField_UpdateCurrentVisibility(&v);
        s->pc += 4;
        break;
    }
    case 9:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Field_SetEnabled(*a != 0, 1);
        break;
    case 10:
        Field_CopyScript(s);
        s->pc += 1;
        break;
    case 11: {
        int off = s->pc[1];
        Field_SetPointTable(s->base + off);
    }
        s->pc += 2;
        break;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (Field_IsActive())
            FieldTrigger_SetScriptValue(*a);
        break;
    case 13:
        s->res2 = Field_IsActive() ? (s->res = FieldTrigger_GetScriptValue()) : (s->res = 0);
        s->pc += 1;
        break;
    case 14: {
        int off = s->pc[1];
        Field_SetPointNames(s->base + off);
    }
        s->pc += 2;
        break;
    case 15:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BgField_SetCurrentShapeVisible(*a, s->pc, *b != 0);
        SKIPAT(0);
        break;
    case 16:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (Field_IsActive())
            BgField_SetCurrentModelFlags(*a, *b);
        break;
    case 17:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 18:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 19: {
        void *p1, *p2;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        p1 = DesignData_FindStartMarker(BgField_GetDesign(), *a);
        p2 = DesignData_FindStartMarker(BgField_GetDesign(), *b);
        if (p1 && p2) {
            r = NavGrid_GetDistance(BgField_GetNavigation(), p1, p2);
            s->res = r;
            s->res2 = r;
        }
        break;
    }
    case 20: {
        int off = s->pc[1];
        BgField_SetLightBox(s->base + off);
    }
        s->pc += 2;
        break;
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = BgField_GetCurrentModel(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 22: {
        int k = s->pc[1];
        int x = s->pc[2];
        float w = ((float *)s->pc)[3];
        int y = s->pc[4];
        int z = s->pc[5];
        s->pc += 6;
        Battle_StartFromField(Actor_FindByKind(0), Actor_FindByKind(k), x, 1, y, z, w);
        return 0;
    }
    case 25: {
        Actor *ac;
        Vec3A pos;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ac = Actor_FindByKind(*a);
        if (ac) {
            Actor_GetPos(ac, &pos);
            BgField_UpdateCurrentVisibility(&pos);
        }
        break;
    }
    case 26:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        FieldAsset_CreateProps(*a);
        break;
    case 27:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        FieldAsset_LoadProp(s->pc, *a, *b, *c);
        SKIPAT(0);
        break;
    case 28: {
        Field *f;
        s->res = 0;
        s->res2 = 0;
        f = Field_Get();
        if (f) {
            Script *sc = &f->sub[1];
            if (sc) {
                switch (sc->res) {
                case 0:
                    s->res = 1;
                    s->res2 = 1;
                    break;
                case 1:
                    s->res = 0;
                    s->res2 = 0;
                    break;
                case 2:
                    s->res = -1;
                    s->res2 = -1;
                    break;
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 29:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ScriptOp_FieldSceneStub(s->pc, *a, *b);
        SKIPAT(0);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        FieldModel_PlayAnim(FieldAsset_GetProp(*a), *b, *c);
        break;
    case 31: {
        Pos *p = BgField_GetLight();
        if (p) {
            p->x = ((float *)s->pc)[1];
            p->y = ((float *)s->pc)[2];
            p->z = ((float *)s->pc)[3];
        }
        s->pc += 4;
        break;
    }
    case 32: {
        int *p = (int *)BgField_GetLight();
        if (p)
            p[12] = s->pc[1];
        s->pc += 2;
        break;
    }
    case 33: {
        int *p = (int *)BgField_GetLight();
        if (p)
            p[1] = s->pc[1];
        s->pc += 2;
        break;
    }
    case 34: {
        Pos *p = BgField_GetLight();
        if (p) {
            p->directionX = ((float *)s->pc)[1];
            p->directionY = ((float *)s->pc)[2];
            p->directionZ = ((float *)s->pc)[3];
        }
        s->pc += 4;
        break;
    }
    case 35: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        if (e) {
            for (i = 0; i < 2; i++) {
                if (e[i].flags & 1)
                    e[i].sub.Set0(*a != 0);
            }
        }
        break;
    }
    case 36: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (e[i].flags & 1)
                e[i].sub.Set1(*a != 0);
        }
        break;
    }
    case 37: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (e[i].flags & 1)
                e[i].sub.Set2(*a != 0);
        }
        break;
    }
    case 38: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (e[i].flags & 1)
                e[i].sub.Set3(*a != 0);
        }
        break;
    }
    case 39: {
        void *l;
        Copy4 *d, *src;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        l = BgField_GetDesign();
        d = DesignData_FindMarkerByData(l, *a);
        if (d && (src = (Copy4 *)DesignData_FindStartMarker(l, *b)) != 0) {
            AreaShape *sh;
            *d = *src;
            sh = AreaShape_FindByShape(d);
            if (sh)
                sh->owner = 0;
        }
        break;
    }
    case 40:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 41:
        Field_ChangeArea(g_GameState.nextArea);
        s->pc += 1;
        break;
    case 42:
        Field_Unload();
        s->pc += 1;
        break;
    case 43:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        break;
    case 44:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Treasure_Open(s, *a);
        s->res = r;
        s->res2 = r;
        break;
    case 45: {
        int x = s->pc[1];
        float w = ((float *)s->pc)[2];
        int y = s->pc[3];
        int z = s->pc[4];
        int *name = s->pc + 5;
        Actor *p0;
        s->pc = name;
        p0 = Actor_FindByKind(0);
        Battle_StartFromField(p0, Actor_FindByName((const char *)name), x, 1, y, z, w);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        return 0;
    }
    case 46: {
        int i;
        if (BgField_GetMap()) {
            int n = DesignData_GetModelCount(BgField_GetMap()->design);
            FieldModel **lst = BgField_GetMap()->items;
            int j;
            for (j = 0; j < n; j++) {
                if (lst[j] && ((int)lst[j]->models) && strcmp(lst[j]->name, (const char *)(s->pc + 7)) == 0) {
                    int *p = s->pc;
                    FieldModel_SetPaletteAnim(lst[j], p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                    break;
                }
            }
        }
        for (i = 0; i < FieldAsset_GetPropCount(); i++) {
            char *e = (char *)FieldAsset_GetProp(i);
            if (e && strcmp(e + 4, (const char *)(s->pc + 7)) == 0) {
                int *p = s->pc;
                FieldAsset_SetPropColor(i, p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                break;
            }
        }
        {
            int n_;
            s->pc = (int *)((char *)s->pc +
                            (((((n_ = strlen(s->str + 0x1C) + 1) + 3) & ~3) / 4) * sizeof(int) + 7 * sizeof(int)));
        }
        break;
    }
    case 47: {
        int i;
        for (i = 0; i < FieldAsset_GetPropCount(); i++) {
            char *e = (char *)FieldAsset_GetProp(i);
            if (e && strcmp(e + 4, (const char *)(s->pc + 2)) == 0)
                FieldAsset_SetPropLoop(i, s->pc[1]);
        }
        SKIPAT(2);
        break;
    }
    case 48: {
        int off = s->pc[1];
        ScreenFilter_Set(s->base + off);
    }
        s->pc += 2;
        break;
    case 49: {
        Actor *ac = Actor_FindByKind(0);
        s->res = 0;
        s->res2 = 0;
        if (ac && g_GameState.pauseMode == 0 && (ac->action == ACTION_WALK || ac->action == ACTION_RUN)) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc += 1;
        break;
    }
    case 50:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 51:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 52: {
        int *p = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = p;
        BgField_StartCurrentPaletteAnim(*a, p + 5, p[0], p[1], p[2], p[3], ((float *)p)[4]);
        SKIPAT(5);
        break;
    }
    case 54: {
        float *fx, *fy;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, (int **)&fx);
        s->pc = Script_ReadOperand(s, s->pc, (int **)&fy);
        s->pc = Script_ReadOperand(s, s->pc, &b);
        {
            int i = *a;
            float x = *fx;
            float y = *fy;
            BgField_StartCurrentModelFade(i, *b, x, y);
        }
        break;
    }
    case 55:
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 57:
        s->pc += 2;
        break;
    case 58: {
        int *p;
        int n;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (ObjFile_FindDataByName(s->pc, 0, 0) || (g_GameState.flags & GAME_DUNGEON))
            TexBank_Load(s->pc, *a, 0);
        p = s->pc;
        n = strlen(s->str) + 1;
        s->pc = p + ((n + 3) & ~3) / 4;
    } break;
    case 59: {
        int *p = s->pc;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 60:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Field_LoadTexture(*a, s->pc);
        s->res = r;
        s->res2 = r;
        SKIPAT(0);
        break;
    case 61:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 62:
        s->pc += 1;
        break;
    case 63: {
        int *p = s->pc;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 64:
        s->pc += 1;
        break;
    case 65:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Treasure_OpenByGroup(s, *a);
        s->res = r;
        s->res2 = r;
        break;
    case 80: {
        int off = s->pc[1];
        Dialog_Open(s->base + off, 1, 2);
    }
        s->pc += 2;
        break;
    case 81:
        if (!Dialog_StopScript()) {
            g_GameState.flags &= ~GAME_SCREEN_OPEN;
            s->pc += 1;
        }
        return 0;
    case 82:
        r = Dialog_GetYesNoResult();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 83: {
        int off = s->pc[1];
        Dialog_OpenMode3(s->base + off);
    }
        s->pc += 2;
        break;
    case 84: {
        int off = s->pc[1];
        Field_SetScriptTable(s->base + off);
    }
        s->pc += 2;
        break;
    case 85:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 86:
        Save_FillMasterMp();
        Save_FillServantHpMp();
        s->pc += 1;
        break;
    case 87: {
        Actor *a1, *a2;
        int v;
        int *name = s->pc + 1;
        a1 = Actor_FindByName((const char *)name);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        name = s->pc;
        a2 = Actor_FindByName((const char *)name);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        v = s->pc[1];
        s->pc += 1;
        Battle_StartFromField(a1, a2, 0, 1, 3, v, 0.0f);
        return 0;
    }
    case 88:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->res2 = Treasure_GiveItem(*a, *b, *c);
        break;
    case 89:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int off = *a;
            Dialog_OpenItem(s->base + off, 1, 2);
        }
        break;
    case 90:
        FieldStatus_Add(-1, 0x70, 0, 0);
        FieldStatus_Remove(0x6E);
        s->pc += 1;
        break;
    case 91: {
        Actor *ac = Actor_FindByKind(Field_GetEnemyKind());
        s->res = 0;
        s->res2 = 0;
        if (ac) {
            if (strcmp(ac->name, (const char *)(s->pc + 1)) == 0) {
                s->res = 1;
                s->res2 = 1;
            }
        }
        int n;
        s->pc = (int *)((char *)s->pc + (((((n = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 92:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc += 1;
        break;
    case 93:
        Field_Exit();
        break;
    case 94: {
        int off = s->pc[1];
        Dialog_OpenMode5(s->base + off, 0);
    }
        s->pc += 2;
        break;
    case 95: {
        int o1 = s->pc[1];
        Dialog_OpenMode5(s->base + o1, s->base + s->pc[2]);
    }
        s->pc += 3;
        break;
    case 96: {
        int off = s->pc[1];
        Dialog_OpenMode1(s->base + off, 1);
    }
        s->pc += 2;
        break;
    case 97: {
        int o1 = s->pc[1];
        Dialog_OpenMode2(s->base + o1, s->base + s->pc[2], 1);
    }
        s->pc += 3;
        break;
    case 98: {
        int off = s->pc[1];
        Dialog_OpenMode4(s->base + off);
    }
        s->pc += 2;
        break;
    case 99: {
        int off = s->pc[1];
        Dialog_OpenMode6(s->base + off, 0);
    }
        s->pc += 2;
        break;
    case 100: {
        int o1 = s->pc[1];
        Dialog_OpenMode6(s->base + o1, s->base + s->pc[2]);
    }
        s->pc += 3;
        break;
    }
    return s->pc;
}
