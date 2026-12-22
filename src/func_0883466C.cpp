struct Cmd { int f0[9]; int rate[6]; int f3C[10]; };
extern "C" int rand(void);
extern "C" void func_08833EE0(int *, int);
struct Rng { unsigned long s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
struct Side { char p[0x54]; Cmd cmd; char q[0x54]; };
struct Battle { char p[0x104]; Side sides[2]; };
extern "C" void func_0883466C(Battle *b, int side, int *out, int n)
{
    Cmd c = b->sides[side].cmd;
    bool used[6];
    used[0] = 0;
    used[1] = 0;
    used[2] = 0;
    used[3] = 0;
    used[4] = 0;
    used[5] = 0;
    bool hit[6];
    hit[0] = 0;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    hit[4] = 0;
    hit[5] = 0;
    int total = 0;
    for (int i = 0; i < 6; i++)
        out[i] = -1;
    Rng g;
    int pos = 0;
    while (n > 0) {
        int best = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i] && best < c.rate[i])
                best = c.rate[i];
        int k = 0;
        int cand[6];
        for (int i = 0; i < 6; i++) {
            if (!used[i] && best == c.rate[i]) {
                if (c.rate[i] >= g.next() % 100) {
                    cand[k++] = i;
                    hit[i] = 1;
                }
                used[i] = 1;
                total++;
            }
        }
        if (k > 0) {
            func_08833EE0(cand, k);
            for (int i = 0; i < k; i++) {
                out[pos] = cand[i];
                pos++;
                if (--n <= 0)
                    break;
            }
        }
        if (total >= 6) {
            if (n <= 0)
                break;
            int m = 0;
            int rest[6];
            for (int i = 0; i < 6; i++)
                if (used[i] && !hit[i])
                    rest[m++] = i;
            if (m > 0) {
                func_08833EE0(rest, m);
                for (int i = 0; i < m; i++) {
                    out[pos] = rest[i];
                    pos++;
                    if (--n <= 0)
                        break;
                }
            }
        }
    }
}
