#include "game/vec.h"

struct Actor { char p[0x40]; int f40, f44; char q[0x9C]; int fE4; char r[0x938]; Vec3WA pos; };
struct Task { int kind; int f4; int count; int fC; int timer; };
struct Node { Task *data; Node *next; };
extern "C" { extern int g_StatusPool; extern Node g_StatusList; extern void *g_Sound; extern double D_08A202F8;
Actor *Actor_FindByKind(int); float *func_08961C5C(void); int Chara_GetHp(Actor *); void func_088272C4(Actor *, int); void DungeonDamage_Show(Vec3WA *, int, int, int, int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int); void func_0880BAA8(Actor *, int, int, int, int); void func_08826DDC(Actor *, int); int func_08826B4C(Actor *); void func_08826D0C(Actor *, int);
void FieldTrap_ClearPoisonOn(void); void FieldTrap_ClearStanOn(void); void StatusList_Remove(Task *); void FieldEffect_SpawnAt(int, Vec3WA *); void DungeonHud_PushCharaMsg(int); }
inline void Se(int id, bool f = false) { Sound_PlaySeIndex(g_Sound, id, f, 0, 0x7F, 0x40); }
inline void HitB(int dmg, int col)
{
    Actor *b = Actor_FindByKind(1);
    if (b) {
        func_08826DDC(b, -dmg);
        if (func_08826B4C(b) <= 0) func_08826D0C(b, 1);
        func_088272C4(b, -dmg);
        func_0880BAA8(b, 2, col, 0xFF969696, 0x18);
    }
}
inline void HitA(Actor *a, int dmg, int col)
{
    func_088272C4(a, -dmg);
    Vec3WA p = a->pos;
    p.y += 0.35;
    DungeonDamage_Show(&a->pos, -dmg, -1, 0, 0);
    Se(0x50);
    func_0880BAA8(a, 2, col, 0xFF969696, 0x18);
}
extern "C" void StatusList_Update(void)
{
    if (!g_StatusPool) return;
    Node *next;
    for (Node *it = g_StatusList.next; it != &g_StatusList; it = next) {
        Task *t = it->data;
        next = it->next;
        switch (t->kind) {
        case 3:
        case 110:
        case 111:
        case 112:
            if (++t->timer == 120) {
                int dmg = 0;
                int col = 0;
                Actor *a = Actor_FindByKind(0);
                if (t->kind == 3) {
                    float *x = func_08961C5C();
                    if (x) {
                        if (a) {
                            dmg = (int)((float)Chara_GetHp(a) * (*x / 100.0f));
                            col = 0xFF2020FF;
                            HitA(a, dmg, col);
                        }
                        HitB(dmg, col);
                        t->timer = 0;
                        break;
                    }
                } else if (t->kind == 111) {
                    dmg = 1;
                    col = 0xFF2020FF;
                } else if (t->kind == 110) {
                    dmg = 1;
                    col = 0xFFFFFF20;
                } else if (t->kind == 112) {
                    dmg = 10;
                    col = 0xFF2020FF;
                }
                if (a) HitA(a, dmg, col);
                HitB(dmg, col);
                t->timer = 0;
            }
            if (t->count != -1 && --t->count <= 0) {
                FieldTrap_ClearPoisonOn();
                StatusList_Remove(t);
            }
            break;
        case 4:
            if (++t->timer == 120) {
                Actor *a = Actor_FindByKind(0);
                if (a) {
                    int id = 0x22C3000;
                    Se(0x210);
                    Vec3WA *q = &a->pos;
                    FieldEffect_SpawnAt(id, q);
                    FieldEffect_SpawnAt(0x200005A, q);
                    a->fE4 = 0x3C;
                    a->f40 |= 0x20;
                    a->f44 |= 0x400;
                    t->timer = 0;
                }
            }
            if (t->count != -1 && --t->count <= 0) {
                FieldTrap_ClearStanOn();
                StatusList_Remove(t);
            }
            break;
        default:
            if (t->count != -1 && --t->count <= 0) {
                Se(0x6D);
                DungeonHud_PushCharaMsg(t->f4);
                StatusList_Remove(t);
            }
            break;
        }
    }
}
