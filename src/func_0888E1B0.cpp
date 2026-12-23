#include "game/save.h"
extern "C" {
#include "game/pad.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) { x = a; y = b; z = c; } };
struct __attribute__((aligned(16))) V2 { float x, y; int z, w; V2() {} V2(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Mob { int flags; void *f4; };
struct Ind { char p[0x24]; int count; char q[0x18]; V2 pos; void Tint(Color c); };
struct S { char p[0x34]; unsigned char f34; char q[0x13]; Mob *mob; int f4C; Ind ind; char fA0[0x10]; char fB0[0x10]; char fC0[0x130]; int f1F0, f1F4; };
extern void *g_Sound; extern const char D_089B7EE4[1], D_089B7E58[1];
void Mob_Play(Mob *, int, int, int); void func_0887402C(void *, int); void *Chunk_Find(void *, int); void func_08873E34(void *, void *, int); void func_08807198(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); bool Pad_IsMenuRepeat(Pad *, int); int func_088740EC(void *); void Mob_Update(Mob *); void Mob_UpdateParts(void *, int, int, int);
int Mob_FindPart(void *, const char *); void Mob_GetPartPos(void *, int, V *); void Mob_SetPartPos(void *, int, V *); void Vfpu_Vec3Add(V *, V *, V *); void MenuIndicator_Update(void *); void func_08874300(void *); Color Mob_GetPartColor(void *, int); void Layout_SetPartAlpha(void *, int, Color);
}
inline void Ind::Tint(Color c) { for (int i = 0; i < count; i++) Layout_SetPartAlpha(this, i, c); }
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline void Add(V &d, V &a, V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); d = V(r.x, r.y, r.z); }
extern "C" void func_0888E1B0(S *s)
{
    switch (s->f1F0) {
    case 0:
        Mob_Play(s->mob, -1, 1, 0);
        s->f1F0 = 10;
    case 10:
        if (s->mob->flags & 2) {
            if (!g_Save.f2C) {
                s->f1F0 = 11;
            } else {
                s->f1F0 = 20;
                func_0887402C(s->fC0, 1);
                func_08873E34(s->fC0, Chunk_Find(s->fB0, 3), 0);
            }
        }
        break;
    case 11: {
        int moved = 0;
        if (Hit(9)) {
            func_08807198(s->f1F4);
            Mob_Play(s->mob, -1, 0, 0);
            s->f1F0 = 12;
            Play(3, false);
        } else if (Pad_IsMenuRepeat(&g_Pad, 2)) {
            if (--s->f1F4 < 0) s->f1F4 = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4)) {
            if (++s->f1F4 >= 3) s->f1F4 = 0;
            moved = 1;
        }
        if (moved) Play(2, true);
    }
        break;
    case 12:
        if (s->mob->flags & 2) {
            s->f34 = 1;
            s->f1F0 = 30;
            return;
        }
        break;
    case 20:
        if (!func_088740EC(s->fC0)) {
            s->f1F0 = 21;
            func_0887402C(s->fC0, 2);
            func_08873E34(s->fC0, Chunk_Find(s->fB0, 4), 0);
        }
        break;
    case 21:
        if (!func_088740EC(s->fC0)) s->f1F0 = 11;
        break;
    case 30:
        return;
    }
    Mob_Update(s->mob);
    Mob_UpdateParts(s->mob->f4, 0, 0, 0);
    V off(0.0f, s->f1F4 * 21.0f, 0.0f);
    int part = Mob_FindPart(s->mob->f4, D_089B7EE4);
    if (part != -1) {
        V p(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(s->mob->f4, part, &p);
        Add(p, p, off);
        Mob_SetPartPos(s->mob->f4, part, &p);
    }
    part = Mob_FindPart(s->mob->f4, D_089B7E58);
    if (part != -1) {
        V p(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(s->mob->f4, part, &p);
        Add(p, p, off);
        Mob_SetPartPos(s->mob->f4, part, &p);
    }
    MenuIndicator_Update(&s->ind);
    func_08874300(s->fC0);
    int last = Mob_FindPart(s->mob->f4, D_089B7EE4);
    if (last != -1) {
        Color c = Mob_GetPartColor(s->mob->f4, last);
        s->ind.Tint(c);
        V t;
        Mob_GetPartPos(s->mob->f4, last, &t);
        V2 u(t.x, t.y);
        s->ind.pos = u;
    }
}
