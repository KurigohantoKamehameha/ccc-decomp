#include "game/save.h"
#include "game/layout.h"
extern "C" {
#include "game/pad.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) { x = a; y = b; z = c; } };
struct __attribute__((aligned(16))) V2 { float x, y; int z, w; V2() {} V2(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Ind : Layout { void Tint(Color c); };
struct S { char p[0x34]; unsigned char done; char q[0x13]; Mob *mob; int f4C; Ind ind; char text[0x10]; char dialog[0x130]; int state, difficulty; };
extern void *g_Sound; extern const char s_shar_csr[1], s_shar_32x32[1];
void Mob_Play(Mob *, int, int, int); void PopupDialog_SetMode(void *, int); void *Chunk_Find(void *, int); void PopupDialog_SetText(void *, void *, int); void Save_SetDifficulty(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); bool Pad_IsMenuRepeat(Pad *, int); int PopupDialog_IsOpen(void *); void Mob_Update(Mob *); void Mob_UpdateParts(void *, int, int, int);
int Mob_FindPart(void *, const char *); void Mob_GetPartPos(void *, int, V *); void Mob_SetPartPos(void *, int, V *); void Vfpu_Vec3Add(V *, V *, V *); void MenuIndicator_Update(void *); void PopupDialog_Update(void *); Color Mob_GetPartColor(void *, int); void Layout_SetPartAlpha(Layout *, int, Color);
}
inline void Ind::Tint(Color c) { for (int i = 0; i < partCount; i++) Layout_SetPartAlpha(this, i, c); }
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline void Add(V &d, V &a, V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); d = V(r.x, r.y, r.z); }
extern "C" void ModeSelect_Update(S *s)
{
    switch (s->state) {
    case 0:
        Mob_Play(s->mob, -1, 1, 0);
        s->state = 10;
    case 10:
        if (s->mob->flags & 2) {
            if (!g_Save.clearCount) {
                s->state = 11;
            } else {
                s->state = 20;
                PopupDialog_SetMode(s->dialog, 1);
                PopupDialog_SetText(s->dialog, Chunk_Find(s->text, 3), 0);
            }
        }
        break;
    case 11: {
        int moved = 0;
        if (Hit(9)) {
            Save_SetDifficulty(s->difficulty);
            Mob_Play(s->mob, -1, 0, 0);
            s->state = 12;
            Play(3, false);
        } else if (Pad_IsMenuRepeat(&g_Pad, 2)) {
            if (--s->difficulty < 0) s->difficulty = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4)) {
            if (++s->difficulty >= 3) s->difficulty = 0;
            moved = 1;
        }
        if (moved) Play(2, true);
    }
        break;
    case 12:
        if (s->mob->flags & 2) {
            s->done = 1;
            s->state = 30;
            return;
        }
        break;
    case 20:
        if (!PopupDialog_IsOpen(s->dialog)) {
            s->state = 21;
            PopupDialog_SetMode(s->dialog, 2);
            PopupDialog_SetText(s->dialog, Chunk_Find(s->text, 4), 0);
        }
        break;
    case 21:
        if (!PopupDialog_IsOpen(s->dialog)) s->state = 11;
        break;
    case 30:
        return;
    }
    Mob_Update(s->mob);
    Mob_UpdateParts(s->mob->layout, 0, 0, 0);
    V off(0.0f, s->difficulty * 21.0f, 0.0f);
    int part = Mob_FindPart(s->mob->layout, s_shar_csr);
    if (part != -1) {
        V p(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(s->mob->layout, part, &p);
        Add(p, p, off);
        Mob_SetPartPos(s->mob->layout, part, &p);
    }
    part = Mob_FindPart(s->mob->layout, s_shar_32x32);
    if (part != -1) {
        V p(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(s->mob->layout, part, &p);
        Add(p, p, off);
        Mob_SetPartPos(s->mob->layout, part, &p);
    }
    MenuIndicator_Update(&s->ind);
    PopupDialog_Update(s->dialog);
    int last = Mob_FindPart(s->mob->layout, s_shar_csr);
    if (last != -1) {
        Color c = Mob_GetPartColor(s->mob->layout, last);
        s->ind.Tint(c);
        V t;
        Mob_GetPartPos(s->mob->layout, last, &t);
        V2 u(t.x, t.y);
        *(V2 *)&s->ind.pos = u;
    }
}
