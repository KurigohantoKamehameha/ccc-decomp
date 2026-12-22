struct Save { char p[0x70]; int money; };
extern "C" Save g_Save;
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct St { int mode, a0, a1, a2, a3, a4, count, b0, b1, b2; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct S { char p[0xCB0]; char seq[0x14]; St st; char q[0xB5]; unsigned char fDD9; };
extern "C" {
int func_088BD080(int, int);
int func_088BB550(int);
int func_088BB648(int);
int func_088BB5CC(int);
int func_088BB6C4(int);
int Se_Play(int);
void func_089A3BEC(void *, St *);
void func_088A7474(S *s, int have, int price, int x, int y)
{
    St st = s->st;
    int max = 1;
    if (st.mode == 0) {
        max = 99 - have;
        if (func_088BD080(x, y) >= 0)
            max = 1;
    } else if (st.mode == 1)
        max = have;
    if (max != 1) {
        int d = 0;
        if (func_088BB550(0))
            d = 1;
        else if (func_088BB648(0))
            d = 10;
        else if (func_088BB5CC(0))
            d = -1;
        else if (func_088BB6C4(0))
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
                if (!s->fDD9) {
                    Se_Play(7);
                    s->fDD9 = 1;
                }
            } else {
                Se_Play(0x1BB);
                s->fDD9 = 0;
            }
        } else if (d < 0) {
            int n = st.count + d;
            st.count = n;
            if (n <= 0) {
                st.count = 1;
                if (!s->fDD9) {
                    Se_Play(7);
                    s->fDD9 = 1;
                }
            } else {
                Se_Play(0x1BB);
                s->fDD9 = 0;
            }
        }
        func_089A3BEC(s->seq, &st);
    }
}
}
