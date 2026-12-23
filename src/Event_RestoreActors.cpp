#include "game/vec.h"

struct Save { char p0[3268]; char fCC4[492]; char fEB0[1]; };
struct A { char p[12]; int kind; char q[4]; int id; int f18; char r[8]; int f24; char s[7116 - 40]; int f1BCC; char t[7138 - 7120]; unsigned char f1BE2; };
struct E { int id, lv, who; E() {} E(int a, int b, int c) : id(a), lv(b), who(c) {} };
struct Q { char p[8]; E e[10]; int n; unsigned char f84; };
struct Pack { char p[136]; int f88, f8C; };
extern "C" { extern Save g_Save; A *Actor_FindById(int); int func_08823EF8(int); int func_08829600(A *); Vec3WA *Actor_BackupPos(A *); Vec3WA *func_08809BA8(A *); void Chara_ReleaseResources(A *, unsigned char); int CharaData_Find(int); void func_0881E1C0(int); void Var_Set(int, int); unsigned char func_088150AC(int); void CharaPack_ResetBySecondaryId(int);
void func_088147E8(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void Actor_SetPosVec(A *, Vec3WA *); void Actor_SetRotationVec(A *, Vec3WA *); const char *Chara_GetSlot(int); void func_088217C8(const char *, int); Pack *func_088151D0(int); void func_088149F4(int); }
extern "C" void Event_RestoreActors(Q *q)
{
    for (int i = 0; i < q->n; i++) {
        int who = q->e[i].who;
        int lv = q->e[i].lv;
        A *a = Actor_FindById(q->e[i].id);
        if (a) {
            Vec3WA pos, rot;
            int s = a->f1BCC;
            int f18 = a->f18;
            int k = a->kind;
            int id = a->id;
            int f24 = a->f24;
            int n = func_08823EF8(id);
            int m = func_08829600(a);
            Vec3WA *p = Actor_BackupPos(a);
            if (p) pos = *p;
            Vec3WA *r = func_08809BA8(a);
            if (r) rot = *r;
            unsigned char b = a->f1BE2;
            int x = -1;
            char *w = 0;
            Chara_ReleaseResources(a, 1);
            int h = CharaData_Find(id);
            if (h) func_0881E1C0(h);
            if (k == 0) { w = g_Save.fCC4; Var_Set(0x12, who); x = 0; }
            else if (k == 1) { w = g_Save.fEB0; Var_Set(0x13, who); x = 1; }
            else if (k == 2) x = 2;
            else if (k == 3) x = 3;
            else if (k >= 4) x = 4;
            if (lv < 1) lv = 1;
            else if (lv >= 5) lv = 4;
            unsigned char g = func_088150AC(id);
            CharaPack_ResetBySecondaryId(id);
            func_088147E8(f18, k, id, x, f24, n, 1, w, m, 0, who, lv, -1, 0, 0, g, 0, 0, b);
            a = Actor_FindById(q->e[i].id);
            if (a) {
                a->f1BCC = s;
                Actor_SetPosVec(a, &pos);
                Actor_SetRotationVec(a, &rot);
                if (!q->f84) func_088217C8(Chara_GetSlot(q->e[i].id), 0);
            }
        } else {
            Pack *t = func_088151D0(q->e[i].id);
            if (t) {
                t->f88 = who;
                t->f8C = lv;
                func_088149F4(q->e[i].id);
            }
        }
        q->e[i] = E(-1, 0, -1);
    }
    q->n = 0;
}
