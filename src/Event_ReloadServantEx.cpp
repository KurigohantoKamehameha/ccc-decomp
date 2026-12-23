#include "game/vec.h"

struct Save { char p0[8]; int f8; char pC[0x30]; int f3C; char p40[3760 - 0x40]; char fEB0[1]; };
struct A { char p[12]; int kind; char q[4]; int id; int f18; char r[4]; int f20, f24; };
struct O { int state; char p[444]; void *list; };
extern "C" { extern Save g_Save; extern const char D_089BD878[]; A *Actor_FindByName(const char *); int func_0880BBD0(A *); int func_08823EF8(int); int func_08829600(A *); Vec3WA *Actor_BackupPos(A *); Vec3WA *func_08809BA8(A *); void Chara_ReleaseResources(A *, unsigned char); int CharaData_Find(int); void func_0881E1C0(int); void Var_Set(int, int); void func_08814B3C(int);
void func_088147E8(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void Actor_SetPosVec(A *, Vec3WA *); void Actor_SetRotationVec(A *, Vec3WA *); int EventRes_HasPakId(void *, int); int EventRes_GetServantPakIndex(void *, int); void EventRes_ReleaseById(void *, int, int); void Event_ReleasePakById(void *, int); void Event_LoadFiles2(void *); void Event_LoadFilesById(void *, int); }
extern "C" { int BgField_IsCurrentServantName(void); void Field_ReleaseMapResources(void); void Field_ReleaseSubMapPak(void); int BgField_GetId(void); void Field_RequestSubMapPak(int, int, int); void EventRes_ReleaseServantExPak(void *); void CharaPack_ResetBySecondaryId(int); void CharaPack_SetPosition(int, Vec3WA *); void CharaPack_SetRotation(int, Vec3WA *); int EventRes_GetServantPakGroup(void *, int); void Event_RequestCharaPak(O *, int, int, int, int); }
extern "C" void Event_ReloadServantEx(O *o, int kind)
{
    A *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->f18;
        int k = a->kind;
        int id = a->id;
        int f24 = a->f24;
        int n = func_0880BBD0(a);
        int n2 = func_08823EF8(id);
        int m = func_08829600(a);
        int f20 = a->f20;
        Vec3WA *p = Actor_BackupPos(a);
        if (p) pos = *p;
        Vec3WA *q = func_08809BA8(a);
        if (q) rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = CharaData_Find(id);
        if (r) func_0881E1C0(r);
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
            EventRes_ReleaseServantExPak(o->list);
            CharaPack_ResetBySecondaryId(id);
            func_088147E8(f18, k, id, x, f24, n2, 1, w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 1);
        } else {
            func_08814B3C(id);
            func_088147E8(f18, k, id, x, f24, n2, 1, w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 0);
        }
        CharaPack_SetPosition(k, &pos);
        CharaPack_SetRotation(k, &rot);
        for (int i = 0; i < 60; i++) {
            int id = i + 25;
            if (EventRes_HasPakId(o->list, id)) {
                EventRes_ReleaseById(o->list, id, 0);
                Event_ReleasePakById(o->list, id);
                int s = EventRes_GetServantPakGroup(o->list, id);
                if (EventRes_GetServantPakIndex(o->list, id) == kind) Event_RequestCharaPak(o, s, 0, kind, 0);
            }
        }
        o->state = 2;
    }
}
