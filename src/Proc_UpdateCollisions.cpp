#include "game/vec.h"

struct Shp { int f0; float f4; char p8[8]; float f10; };
struct Model { int f0; char p4[5]; unsigned char f9; char pA[0x13A]; unsigned char f144; };
struct Eff { int f0; };
struct Slot { int f[0x108]; };
struct Actor { char p[0xC]; int kind; int f10, f14; char p18[4]; int f1C; char p20[0xC]; int f2C; char p30[0xC]; int f3C, f40, f44, f48; char p4C[0x18]; int f64, f68, f6C, f70, f74, f78, f7C; char p80[0x54]; int fD4, fD8, fDC, fE0, fE4; char pE8[0xF8]; Vec3WA f1E0; char p1F0[0x200]; Model model; char p535[0x334]; unsigned char f86C; char p86D[0x6F]; int f8DC; char p8E0[0x2C]; Eff *f90C; char p910[0x38]; Shp *f948; char p94C[0xC]; int f958; char p95C[0xC4]; Vec3WA fA20; char pA30[0x50]; int fA80; char pA84[0x5C]; Slot fAE0[4]; char p1B60[0x74]; float f1BD4; };
struct Node { Actor *a; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct State { int f0, f4; char p8[0x14]; int f1C; };
struct Cam { char p[0x330]; Vec3WA f330, f340; char p350[0x6C]; int f3BC; };
extern "C" {
extern Group g_ActorMgr[4]; extern State g_GameState; extern Cam *D_08A27468; extern int D_08A29758; extern const double D_089AF150;
bool CharaRes_AllReady(void); void func_088DCE14(void); void func_0881644C(void); void func_08816138(void); int func_08805724(void);
void func_0882AE64(Actor *); void func_088DF6C4(Actor *); void func_088DD20C(void); void func_088DCFEC(void); void func_08817134(void);
Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, Vec3WA *); void func_088F9B14(void); void func_088F9B9C(void); void func_0880AA50(Actor *);
int Event_Get(void); float func_0880A86C(Actor *); void func_088F8880(int, int); void func_0880970C(Actor *); void func_0881FE50(Actor *, int);
int Field_HasFlag(int); void func_0880C6C8(Actor *, int); void func_0880B108(Actor *); void func_088E3C8C(Slot *); int func_089616C4(void);
void func_088F9F74(Eff *, Vec3WA *, unsigned int); void func_0882C4F0(Cam *, int); void func_0882B3FC(Actor *, int); int func_0896182C(void); void func_088C5C84(int, Vec3WA *, int);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline float Sq(const Vec3WA &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
inline void SetAlpha(Actor *a, float f) { a->model.f0 |= 0x40; a->model.f144 = (int)(f * 255.0f); }
extern "C" void Proc_UpdateCollisions(void)
{
    if (!CharaRes_AllReady()) return;
    int i; Node *h, *n;
    Actor *a;
    func_088DCE14(); func_0881644C(); func_08816138();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            a = n->a;
            if (a->f40 & 0x4000) continue;
            if (!(g_GameState.f4 & 0x40)) { if (!(a->f1C & 0x1000) && (a->f1C & 4) && !func_08805724()) continue; }
            else if (!(a->f1C & 0x1000) && (a->f1C & 4)) continue;
            if (!(a->f1C & 0x1000) && a->f70 == 5) continue;
            func_0882AE64(a); func_088DF6C4(a);
        }
    }
    func_088DD20C(); func_088DCFEC(); func_08817134();
    Vec3WA t, pos, center, look; Vec3WA *pt = &t;
    { t.x = D_08A27468->f340.x; t.y = D_08A27468->f340.y; t.z = D_08A27468->f340.z; look = t; }
    Actor *p = Actor_FindByKind(D_08A27468->f3BC);
    if (p) Actor_GetPos(p, &center);
    else { Vec3WA t; Vec3WA *pt = &t; t.x = D_08A27468->f330.x; t.y = D_08A27468->f330.y; t.z = D_08A27468->f330.z; center = t; }
    if (!(g_GameState.f4 & 0x40) || (g_GameState.f4 & 0x80)) func_088F9B14();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            a = n->a;
            if (!a->f64) {
                if (a->fD4 && !(a->f3C & 0x580)) a->fD4--;
                if (a->fD8 && !(a->f3C & 0x40)) a->fD8--;
                if (a->fDC && !(a->f3C & 0x2000)) a->fDC--;
                if ((a->f40 & 0x10000) && a->fE0) { a->fE0--; if (!a->fE0) func_0880AA50(a); }
                if ((a->f3C & 0x8000) && a->fE4) a->fE4--;
                if (a->f7C < 18000) a->f7C++;
            }
            if (a->f40 & 0x4000) continue;
            bool hide = false;
            Actor_GetPos(a, &pos);
            pos.y += 1.0f;
            { Vec3WA s; Vec3WA *ps = &s; Sub(s, pos, look); pos = s; }
            bool fade = false;
            if (!Event_Get()) { Shp *sh = a->f948; float r = sh->f10; float d = r / 0.35; if (!(d <= r * 2.0f)) d = r * 2.0f; if (Sq(pos) < d * d) { a->f40 |= 0x40000000; hide = true; } else a->f40 &= ~0x40000000; }
            if (a->kind != 0 && !(g_GameState.f4 & 0x1000000)) {
                Vec3WA s; Vec3WA *ps = &s; Sub(s, a->fA20, center); pos = s;
                if (Sq(pos) > a->f1BD4 * a->f1BD4) hide = true;
            }
            if (a->f1C & 0x4000000) hide = false;
            if (hide) {
                if (a->f1C & 0x2000) { if (a->f70 < 5) a->f70++; }
                else { a->f1C |= 0x2000; a->f70 = 1; }
                fade = true;
            } else if (a->f1C & 0x2000) {
                fade = true;
                a->f70--;
                if (a->f70 == 0 || func_08805724()) { a->f70 = 0; a->f1C &= ~0x2000; }
            }
            if (fade && !(a->f1C & 0x80)) {
                float al = (1.0f - a->f70 / 5.0f) * func_0880A86C(a);
                SetAlpha(a, al);
            }
            if (!(g_GameState.f4 & 0x40)) { if (!(a->f1C & 0x1000) && (a->f1C & 4) && !func_08805724()) continue; }
            else if (!(a->f1C & 0x1000) && (a->f1C & 4)) continue;
            bool gone = false;
            if (!(a->f1C & 0x2000) && a->f70 == 5) gone = true;
            if (!a->f64) func_088F8880(a->f8DC, (a->f1C & 4) | gone);
            func_0880970C(a);
            { int z = 0; a->model.f9 = z; }
            if ((a->f40 & 8) && !a->f86C) func_0881FE50(a, 1);
            else if (!a->f64 && !((a->f1C & 4) | gone)) func_0881FE50(a, 0);
            if (!gone && !Field_HasFlag(0x4000000)) func_0880C6C8(a, 0);
            if (a->f1C & 4) continue;
            func_0880B108(a);
            for (int k = 0; k < 4; k++) func_088E3C8C(&a->fAE0[k]);
            if ((g_GameState.f4 & 0x40) && !(g_GameState.f4 & 0x80)) continue;
            if (a->f1C & 0x8000) continue;
            if (a->f70 == 5) continue;
            if (!func_089616C4()) continue;
            if (!a->f90C) continue;
            bool draw = false;
            if (a->kind == 0) draw = true;
            else if ((D_08A29758 + a->kind) % 10 == 0 || !(a->f90C->f0 & 1)) draw = true;
            else if ((a->fA80 & 3) || (a->f1C & 8) || a->f2C) draw = true;
            if (!draw && !(a->f1C & 0x1000000)) continue;
            float al = a->model.f144 / 255.0f;
            a->f1C &= ~0x1000000;
            a->model.f144 = 255; a->model.f0 |= 0x40;
            { unsigned col = 0x20FFFFFF; func_088F9F74(a->f90C, &a->f1E0, col); }
            SetAlpha(a, al);
        }
    }
    func_0882C4F0(D_08A27468, 0);
    if (!(g_GameState.f4 & 0x40) || (g_GameState.f4 & 0x80)) func_088F9B9C();
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->a;
            if (a->f40 & 0x4000) continue;
            if (a->f64) a->f64--;
            if (!g_GameState.f0) func_0882B3FC(a, 0);
            if (a->f958) a->f958--;
        }
    }
    if (g_GameState.f4 & 0x40) {
        Actor *q = Actor_FindByKind(0);
        if (q) func_088C5C84(func_0896182C(), &q->fA20, g_GameState.f1C);
    }
}
