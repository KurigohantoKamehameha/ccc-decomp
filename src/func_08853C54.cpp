struct Unit { char p[0x1140]; int f1140; bool Has() { return (f1140 & 0x10) != 0; } };
struct Side { int cmd[6]; int Cmd(int i) const { return cmd[i]; } char p[0xF4]; };
struct Battle { char p[0xF4]; Unit *units[4]; Side sides[2]; char q[8]; int f324, f328, f32C, f330[2]; char r[0x48]; int f380, f384; char t[0x80]; int f408[6]; };
extern "C" {
int func_08837C9C(Battle *, int);
int func_0884B8CC(int);
int func_08842870(Unit *);
int func_0884C70C(Unit *);
int func_0885204C(Battle *, int *, int, unsigned char *);
int func_0884EEBC(Battle *, int, int);
int func_08851C5C(Battle *, int *);
}
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int At2(int *c, int i) { return c[i]; }
extern "C" void func_08853C54(Battle *b)
{
    int next = b->f324 + 1;
    Unit *m_u;
    int c[2];
    int last = next >= 6;
    if (!(b->f32C & 2) || last)
        return;
    unsigned char hit;
    int i = 0;
    int *cmds = b->f408;
    for (; i < 2; i += 1) {
        if (func_08837C9C(b, i))
            return;
        if (At2(cmds, b->f324) == 7)
            return;
        if (At2(cmds, b->f324) == 8)
            return;
        if (func_0884B8CC(b->sides[i].cmd[b->f324]))
            return;
        m_u = At(b->units, i);
        if (m_u->Has() && func_08842870(m_u)) {
            int o = i == 0;
            if (b->f330[o] & 0x20)
                return;
            if (!func_0884C70C(At(b->units, o)))
                return;
            c[i] = b->sides[i].cmd[next];
            c[o] = b->sides[o].cmd[next];
            if (func_0884B8CC(c[i]) || func_0884B8CC(c[o])) {
                hit = 0;
                if (func_0885204C(b, c, b->f324, &hit) != -1 || hit == 1)
                    return;
            }
            bool win = 0;
            if (!func_0884EEBC(b, o, next))
                win = 1;
            else {
                b->f380 = func_08851C5C(b, c);
                if (i == 0) {
                    if (b->f380 == 0)
                        win = 1;
                } else if (i == 1 && b->f380 == 1)
                    win = 1;
            }
            if (win) {
                if (i == 0)
                    b->f384 |= 1;
                else
                    b->f384 |= 2;
            } else {
                if (i == 0)
                    b->f384 |= 4;
                else
                    b->f384 |= 8;
            }
        }
    }
}
