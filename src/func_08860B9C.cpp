#include "game/layout.h"

struct Pad { int f[21]; int f54; bool Hit() const { return f54 == 0; } };
struct S { char p[0x180]; Layout l180; char pad1E0[0x3A0]; char f580[0x24C]; bool f7CC; char p7CD[7]; float f7D4; char p7D8[0x14]; int f7EC; char p7F0[0x50]; int f840, f844, f848; char p84C[0x10]; int f85C, f860, f864, f868; char p86C[0xC]; int f878; char p87C[0x264]; int fAE0; };
extern "C" {
extern Pad g_Pad;
extern void *g_Sound;
extern unsigned char D_08A286B1;
void func_0885863C(S *);
bool Layout_IsMotionStop(Layout *);
void Money_Add(int);
bool func_088562E8(int *, int *);
void func_08858F00(S *);
void func_08858DE4(S *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void func_088BA8B8(void *);
void Layout_Update(Layout *);
void func_08872C28(void);
}
inline void Se(int id, bool ch, int vol) { Sound_PlaySeIndex(g_Sound, id, ch, 0, vol, 0x40); }
extern "C" void func_08860B9C(S *s)
{
if (s->f864 == 0) {
int ok = 0;
int snd = 0;
int st = s->f85C;
if (st == 0) { func_0885863C(s); s->f85C = 1; }
else if (st == 1) {
if (!Layout_IsMotionStop(&s->l180)) ok = 0;
else {
if (s->f860 >= 10) { s->f85C = 2; if (D_08A286B1) { snd = D_08A286B1; Money_Add(s->f848); } }
else ok = 0;
s->f860++;
}
} else if (st == 2) ok = 1;
else if (st == 3) { if (!Layout_IsMotionStop(&s->l180)) ok = 0; else { st = 2; s->f85C = 2; } }
if (s->f844 <= 0 || s->f840 >= 99) ok = 0;
if (s->f85C >= 2 && (s->f844 <= 0 || s->f840 >= 99)) s->f85C = s->f878 == s->f840 ? 4 : 5;
if (s->f85C != 0 && s->f85C != 1 && s->f85C != 4 && g_Pad.Hit() && s->f868 == 0 && s->f864 != 1 && ok) {
s->f868 = 1;
int moved = 0;
do {
if (func_088562E8(&s->f844, &s->f840)) { moved = 1; func_08858F00(s); }
} while (s->f840 < 99 && s->f844 > 0);
if (moved) func_08858DE4(s); else Se(8, true, 0x7F);
ok = 0;
}
int done = 0;
if (ok) {
if (func_088562E8(&s->f844, &s->f840)) { func_08858F00(s); func_08858DE4(s); }
done = 1;
}
if (done && s->f85C >= 2) Se(9, true, 0x40);
if (snd) { D_08A286B1 = 0; Se(0xB, true, 0x40); }
} else if (s->f864 == 1) {
if (Layout_IsMotionStop(&s->l180)) s->f85C = 4;
}
func_088BA8B8(s->f580);
Layout_Update(&s->l180);
s->f7D4 += 0.05f; if (s->f7D4 > 1.0f) { s->f7CC ^= 1; s->f7D4 = 0.0f; }
func_08872C28();
if (s->f7EC & 4) {
if (s->fAE0 >= 18) { Se(0x4C, false, 0x7F); s->f7EC &= ~4; s->fAE0 = 0; }
else s->fAE0++;
}
}
