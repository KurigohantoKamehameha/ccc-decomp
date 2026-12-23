#include "game/vec.h"

struct Save { char p0[8]; int f8; char pC[0x30]; int f3C; char p40[3760 - 0x40]; char fEB0[1]; };
struct A { char p[12]; int kind; char q[4]; int id; int f18; char r[8]; int f24; };
struct O { char p[448]; void *list; };
extern "C" { extern Save g_Save; extern const char D_089BD878[]; A *Actor_FindByName(const char *); int func_0880BBD0(A *); int func_08823EF8(int); int func_08829600(A *); Vec3WA *Actor_BackupPos(A *); Vec3WA *func_08809BA8(A *); void Chara_ReleaseResources(A *, unsigned char); int CharaData_Find(int); void func_0881E1C0(int); void Var_Set(int, int); void func_08814B3C(int);
void func_088147E8(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void Actor_SetPosVec(A *, Vec3WA *); void Actor_SetRotationVec(A *, Vec3WA *); int EventRes_HasPakId(void *, int); int EventRes_GetServantPakIndex(void *, int); void EventRes_ReleaseById(void *, int, int); void Event_ReleasePakById(void *, int); void Event_LoadFiles2(void *); void Event_LoadFilesById(void *, int); }
extern "C" void Event_ReloadServant(O *o, int kind)
{
    int who = kind;
    int old = g_Save.f3C;
    A *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->f18;
        int k = a->kind;
        int id = a->id;
        int f24 = a->f24;
        int n84 = func_0880BBD0(a);
        int n80 = func_08823EF8(id);
        int m = func_08829600(a);
        Vec3WA *p = Actor_BackupPos(a);
        if (p) pos = *p;
        Vec3WA *q = func_08809BA8(a);
        if (q) rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = CharaData_Find(id);
        if (r) func_0881E1C0(r);
        if (k == 1) {
            w = g_Save.fEB0;
            Var_Set(0x13, who);
            x = 1;
        }
        func_08814B3C(id);
        func_088147E8(f18, k, id, x, f24, n80, 1, w, m, 0, who, n84, -1, 0, 0, 1, 1, 1, 1);
        a = Actor_FindByName(D_089BD878);
        if (a) {
            Actor_SetPosVec(a, &pos);
            Actor_SetRotationVec(a, &rot);
            if (kind != old) {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->list, id) && EventRes_GetServantPakIndex(o->list, id) != who) {
                        EventRes_ReleaseById(o->list, id, 0);
                        Event_ReleasePakById(o->list, id);
                    }
                }
                Event_LoadFiles2(o->list);
            } else {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->list, id) && EventRes_GetServantPakIndex(o->list, id) == who) {
                        EventRes_ReleaseById(o->list, id, 0);
                        Event_LoadFilesById(o->list, id);
                    }
                }
            }
        }
    }
}
