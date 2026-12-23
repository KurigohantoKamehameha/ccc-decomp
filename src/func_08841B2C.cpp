#include "game/battle_unit.h"

extern "C" {

struct Anim { char p[0x84]; int length; };
struct Camera { char p[0x558]; float time; Anim *anim; bool Late() { return (float)anim->length <= time; } int Done() { if (anim) return Late(); return 1; } };
extern Camera *D_08A27468;
int func_0883FE08(int);
int func_0883FE44(int);
int Model_IsMotionDone(void *);
int func_088442A4(BattleUnit *);
void func_08846008(BattleUnit *, int, int);
int func_0884C644(int);
void func_0884151C(BattleUnit *, int, int);
inline int Busy1(char *a) { return Model_IsMotionDone(a + 0x3F0); }
inline int Busy(BattleUnit *u) { return Busy1(((char *)u->actor)); }
int func_08841B2C(BattleUnit *u)
{
    int r = 1;
    switch (u->state) {
    case 1:
        if (func_0883FE08(u->kind)) {
            int a = Busy(u);
            int d = D_08A27468->Done();
            r = (a != 0) & (d != 0);
        } else if (func_088442A4(u))
            r = 0;
        break;
    case 2:
        if (func_0883FE44(u->kind)) {
            int a = Busy(u);
            int d = D_08A27468->Done();
            r = (a != 0) & (d != 0);
        } else if (func_088442A4(u))
            r = 0;
        if (r) {
            func_08846008(u, 3, 0);
            r = 0;
        }
        break;
    default:
        if (u->f9C == 0x76C) {
            if (Busy(u)) {
                if (func_0884C644(4)) {
                    func_0884151C(u, 0x4CE, 0);
                    r = 0;
                } else if (func_0884C644(0x80)) {
                    func_0884151C(u, 0x4CF, 0);
                    r = 0;
                }
            } else
                r = 0;
        } else
            r = Busy(u);
        break;
    }
    return r;
}
}
