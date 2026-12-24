#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

extern "C" {
bool BattleHud_IsCmdPanelReady(BattleHud *);
bool Layout_IsMotionStop(void *);
void Layout_PlayMotion(void *, int, int, int);
extern int D_08A286AC;
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void Battle_PlayTurnVoice(Battle *);
}
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void BattleHud_UpdateCmdPanel(BattleHud *s)
{
    Battle *b = Battle_Get();
    if (b) {
        if (BattleHud_IsCmdPanelReady(s)) {
            if (s->f7E8 != b->actionIdx) {
                s->f7E8 = b->actionIdx;
                s->f7CC[0] = false;
                s->f7D4[0] = 0.0f;
            }
            s->f7D4[0] += 0.05f;
            if (s->f7D4[0] > 1.0f) {
                *(bool *)&s->f7CC[0] ^= 1;
                s->f7D4[0] = 0.0f;
            }
            s->f7D4[1] += 0.05f;
            if (s->f7D4[1] > 1.0f) {
                *(bool *)&s->f7CC[1] ^= 1;
                s->f7D4[1] = 0.0f;
            }
            for (int i = 0; i < 6; i++) {
                if (s->f8C0[i].on) {
                    if (++s->f8C0[i].time > 16)
                        s->f8C0[i].on = false;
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
                        Battle_PlayTurnVoice(b);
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
