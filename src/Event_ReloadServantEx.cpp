#include "game/vec.h"
#include "game/event.h"
#include "game/actor.h"
struct Save { char p0[8]; int f8; char pC[0x30]; int f3C; char p40[3760 - 0x40]; char fEB0[1]; };


extern "C" { extern Save g_Save; extern const char D_089BD878[]; Actor *Actor_FindByName(const char *); int func_0880BBD0(Actor *); int CharaParam_FindIndex(int); int Chara_GetLevel(Actor *); Vec3WA *Actor_BackupPos(Actor *); Vec3WA *Actor_GetRotation(Actor *); void Chara_ReleaseResources(Actor *, unsigned char); int CharaData_Find(int); void CharaData_Free(int); void Var_Set(int, int); void CharaPack_ReleaseByCharaId(int);
void CharaPack_Spawn(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void Actor_SetPosVec(Actor *, Vec3WA *); void Actor_SetRotationVec(Actor *, Vec3WA *); int EventRes_HasPakId(void *, int); int EventRes_GetServantPakIndex(void *, int); void EventRes_ReleaseById(void *, int, int); void EventRes_ReleasePakById(void *, int); void Event_LoadFiles2(void *); void Event_LoadFilesById(void *, int); }
extern "C" { int BgField_IsCurrentServantName(void); void Field_ReleaseMapResources(void); void Field_ReleaseSubMapPak(void); int BgField_GetId(void); void Field_RequestSubMapPak(int, int, int); void EventRes_ReleaseServantExPak(void *); void CharaPack_ResetBySecondaryId(int); void CharaPack_SetPosition(int, Vec3WA *); void CharaPack_SetRotation(int, Vec3WA *); int EventRes_GetServantPakGroup(void *, int); void Event_RequestCharaPak(Event *, int, int, int, int); }
extern "C" void Event_ReloadServantEx(Event *o, int kind)
{
    Actor *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->group;
        int k = a->kind;
        int id = a->id;
        int f24 = a->linkId;
        int n = func_0880BBD0(a);
        int n2 = CharaParam_FindIndex(id);
        int m = Chara_GetLevel(a);
        int f20 = a->f20;
        Vec3WA *p = Actor_BackupPos(a);
        if (p) pos = *p;
        Vec3WA *q = Actor_GetRotation(a);
        if (q) rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = CharaData_Find(id);
        if (r) CharaData_Free(r);
        switch (k) {
        case 1:
            w = g_Save.fEB0;
            Var_Set(0x13, kind);
            x = 1;
        }
        if (BgField_IsCurrentServantName()) {
            Field_ReleaseMapResources();
            Field_ReleaseSubMapPak();
            Field_RequestSubMapPak(BgField_GetId(), -1, kind);
        }
        if (f20 & 2) {
            EventRes_ReleaseServantExPak(o->res);
            CharaPack_ResetBySecondaryId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n2, 1, w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 1);
        } else {
            CharaPack_ReleaseByCharaId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n2, 1, w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 0);
        }
        CharaPack_SetPosition(k, &pos);
        CharaPack_SetRotation(k, &rot);
        for (int i = 0; i < 60; i++) {
            int id = i + 25;
            if (EventRes_HasPakId(o->res, id)) {
                EventRes_ReleaseById(o->res, id, 0);
                EventRes_ReleasePakById(o->res, id);
                int s = EventRes_GetServantPakGroup(o->res, id);
                if (EventRes_GetServantPakIndex(o->res, id) == kind) Event_RequestCharaPak(o, s, 0, kind, 0);
            }
        }
        o->busy = 2;
    }
}
