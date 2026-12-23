#include "game/vec.h"
#include "game/event.h"
#include "game/actor.h"
struct Save { char p0[8]; int f8; char pC[0x30]; int f3C; char p40[3760 - 0x40]; char fEB0[1]; };


extern "C" { extern Save g_Save; extern const char D_089BD878[]; Actor *Actor_FindByName(const char *); int func_0880BBD0(Actor *); int CharaParam_FindIndex(int); int Chara_GetLevel(Actor *); Vec3WA *Actor_BackupPos(Actor *); Vec3WA *Actor_GetRotation(Actor *); void Chara_ReleaseResources(Actor *, unsigned char); int CharaData_Find(int); void CharaData_Free(int); void Var_Set(int, int); void CharaPack_ReleaseByCharaId(int);
void CharaPack_Spawn(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void Actor_SetPosVec(Actor *, Vec3WA *); void Actor_SetRotationVec(Actor *, Vec3WA *); int EventRes_HasPakId(void *, int); int EventRes_GetServantPakIndex(void *, int); void EventRes_ReleaseById(void *, int, int); void EventRes_ReleasePakById(void *, int); void Event_LoadFiles2(void *); void Event_LoadFilesById(void *, int); }
extern "C" void Event_ReloadServant(Event *o, int kind)
{
    int who = kind;
    int old = g_Save.f3C;
    Actor *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->group;
        int k = a->kind;
        int id = a->id;
        int f24 = a->linkId;
        int n84 = func_0880BBD0(a);
        int n80 = CharaParam_FindIndex(id);
        int m = Chara_GetLevel(a);
        Vec3WA *p = Actor_BackupPos(a);
        if (p) pos = *p;
        Vec3WA *q = Actor_GetRotation(a);
        if (q) rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = CharaData_Find(id);
        if (r) CharaData_Free(r);
        if (k == 1) {
            w = g_Save.fEB0;
            Var_Set(0x13, who);
            x = 1;
        }
        CharaPack_ReleaseByCharaId(id);
        CharaPack_Spawn(f18, k, id, x, f24, n80, 1, w, m, 0, who, n84, -1, 0, 0, 1, 1, 1, 1);
        a = Actor_FindByName(D_089BD878);
        if (a) {
            Actor_SetPosVec(a, &pos);
            Actor_SetRotationVec(a, &rot);
            if (kind != old) {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->res, id) && EventRes_GetServantPakIndex(o->res, id) != who) {
                        EventRes_ReleaseById(o->res, id, 0);
                        EventRes_ReleasePakById(o->res, id);
                    }
                }
                Event_LoadFiles2(o->res);
            } else {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->res, id) && EventRes_GetServantPakIndex(o->res, id) == who) {
                        EventRes_ReleaseById(o->res, id, 0);
                        Event_LoadFilesById(o->res, id);
                    }
                }
            }
        }
    }
}
