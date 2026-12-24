#include "game/save.h"
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct St { int mode, a0, a1, a2, a3, a4, count, b0, b1, b2; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct S { char p[0xCB0]; char seq[0x14]; St st; char q[0xB5]; unsigned char limitBuzzed; };
extern "C" {
int Shop_GetSoldOutFlag(int, int);
int MenuInput_IsUpRepeat(int);
int MenuInput_IsLeftRepeat(int);
int MenuInput_IsDownRepeat(int);
int MenuInput_IsRightRepeat(int);
int Se_Play(int);
void Shop_SetParam(void *, St *);
void Shop_UpdateCount(S *s, int have, int price, int x, int y)
{
    St st = s->st;
    int max = 1;
    if (st.mode == 0) {
        max = 99 - have;
        if (Shop_GetSoldOutFlag(x, y) >= 0)
            max = 1;
    } else if (st.mode == 1)
        max = have;
    if (max != 1) {
        int d = 0;
        if (MenuInput_IsUpRepeat(0))
            d = 1;
        else if (MenuInput_IsLeftRepeat(0))
            d = 10;
        else if (MenuInput_IsDownRepeat(0))
            d = -1;
        else if (MenuInput_IsRightRepeat(0))
            d = -10;
        if (d > 0) {
            int n = st.count + d;
            st.count = n;
            int cost = price * st.count;
            int left = 0;
            if (st.mode == 0)
                left = g_Save.money - cost;
            if (max < n || left < 0) {
                st.count = max;
                if (!s->limitBuzzed) {
                    Se_Play(7);
                    s->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                s->limitBuzzed = 0;
            }
        } else if (d < 0) {
            int n = st.count + d;
            st.count = n;
            if (n <= 0) {
                st.count = 1;
                if (!s->limitBuzzed) {
                    Se_Play(7);
                    s->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                s->limitBuzzed = 0;
            }
        }
        Shop_SetParam(s->seq, &st);
    }
}
}
