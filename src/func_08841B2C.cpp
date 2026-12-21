extern "C" {
struct Unit { char *actor; char p[0x14]; int f18; char q[0x34]; int kind; char r[0x48]; int skill; };
struct Anim { char p[0x84]; int length; };
struct Camera { char p[0x558]; float time; Anim *anim; bool Late() { return (float)anim->length <= time; } int Done() { if (anim) return Late(); return 1; } };
extern Camera *D_08A27468;
int func_0883FE08(int);
int func_0883FE44(int);
int func_088FD444(void *);
int func_088442A4(Unit *);
void func_08846008(Unit *, int, int);
int func_0884C644(int);
void func_0884151C(Unit *, int, int);
inline int Busy1(char *a) { return func_088FD444(a + 0x3F0); }
inline int Busy(Unit *u) { return Busy1(u->actor); }
int func_08841B2C(Unit *u)
{
    int r = 1;
    switch (u->kind) {
    case 1:
        if (func_0883FE08(u->f18)) {
            int a = Busy(u);
            int d = D_08A27468->Done();
            r = (a != 0) & (d != 0);
        } else if (func_088442A4(u))
            r = 0;
        break;
    case 2:
        if (func_0883FE44(u->f18)) {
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
        if (u->skill == 0x76C) {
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
