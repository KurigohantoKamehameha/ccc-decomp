#include "game/battle.h"
#include "game/layout.h"

struct Timer { bool on; char p[3]; int count; };
struct S { char p0[0x3C0]; Layout l3C0; char pad420[0x320]; int f740; char p744[0x88]; bool f7CC, f7CD; char p7CE[6]; float f7D4, f7D8; char p7DC[0xC]; int f7E8; int f7EC; bool f7F0; char p7F1[0x27]; int f818, f81C, f820[6]; bool f838; char p839[3]; int f83C; char p840[0x80]; Timer t[6]; char q[0x1E0]; int fAD0; };

extern "C" {
bool func_08856D9C(S *);
bool Layout_IsMotionStop(void *);
void Layout_PlayMotion(void *, int, int, int);
extern int D_08A286AC;
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void func_08835A14(Battle *);
}
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void func_0885BD24(S *s)
{
    Battle *b = Battle_Get();
    if (b) {
        if (func_08856D9C(s)) {
            if (s->f7E8 != b->actionIdx) {
                s->f7E8 = b->actionIdx;
                s->f7CC = false;
                s->f7D4 = 0.0f;
            }
            s->f7D4 += 0.05f;
            if (s->f7D4 > 1.0f) {
                s->f7CC ^= 1;
                s->f7D4 = 0.0f;
            }
            s->f7D8 += 0.05f;
            if (s->f7D8 > 1.0f) {
                s->f7CD ^= 1;
                s->f7D8 = 0.0f;
            }
            for (int i = 0; i < 6; i++) {
                if (s->t[i].on) {
                    if (++s->t[i].count > 16)
                        s->t[i].on = false;
                }
            }
        } else if (s->f740 == 0 || s->f740 == 1) {
            if (Layout_IsMotionStop(s)) {
                if (s->f83C & 1) {
                    s->f83C &= ~1;
                    s->f83C |= 2;
                    int m = -1;
                    switch (s->fAD0 - 1) {
                    case 1:
                        m = 0x12;
                        break;
                    case 2:
                        m = 0x13;
                        break;
                    case 3:
                        m = 0x14;
                        break;
                    }
                    if (m >= 0) {
                        Layout_PlayMotion(&s->l3C0, m, 1, 0);
                        D_08A286AC = 0;
                    } else
                        s->f83C = 0;
                } else if (s->f83C & 2) {
                    if (D_08A286AC == 0x62)
                        Play(0x77, false);
                    if (Layout_IsMotionStop(&s->l3C0))
                        s->f83C = 0;
                    D_08A286AC++;
                } else {
                    if (!s->f7F0) {
                        s->f7F0 = true;
                        func_08835A14(b);
                    }
                    bool ch = false;
                    if (s->f81C < 0) {
                        s->f81C = 0;
                        ch = true;
                    }
                    for (int i = 0; i < s->f818; i++) {
                        bool ok = s->f81C >= i;
                        if (!ok && s->f820[i - 1] >= 3) {
                            if (s->f820[i - 1] == 3) {
                                s->f81C++;
                                ch = true;
                            }
                            ok = true;
                        }
                        if (ok) {
                            if (++s->f820[i] > 16) {
                                s->f820[i] = 17;
                                if (i == s->f818 - 1)
                                    s->f838 = false;
                            }
                        }
                    }
                    if (ch)
                        Play(0xC, false);
                }
            }
        }
    }
}
