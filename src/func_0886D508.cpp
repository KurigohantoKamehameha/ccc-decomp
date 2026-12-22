struct Flags { unsigned int w[3]; };
extern "C" { void func_0886C598(void *); void func_08843434(void *, int); void Flag_Split(unsigned int, int *, int *); }
struct Unit { char p0[0x140]; unsigned int f140; char p144[0x14]; unsigned int f158; int f15C[4], f16C[4]; int f17C; Flags fl[7]; int a[7][35], b[7][35], c[7][35], d[7][35];
int St(int i) const { const int *p = f15C; return p[i]; } unsigned int Any() const { return f158; } bool Has4(int i) const { return (f158 & (1 << i)) != 0; }
void Clear4(int i) { f158 &= ~(1 << i); f16C[i] = 0; f15C[i] = 0; }
void Clear(int j, int k) { int q, r; Flag_Split(k, &q, &r); fl[j].w[q] &= ~(1 << r); d[j][k] = 0; c[j][k] = 0; b[j][k] = 0; a[j][k] = 0; } };
inline bool Get(const Flags *f, int q, int r) { return (f->w[q] & (1 << r)) != 0; }
inline int GetI(const int *p, int k) { return p[k]; }
inline bool K1(const Unit *u, int n, int k) { int q, r; Flag_Split(k, &q, &r); return Get(&u->fl[n], q, r); }
inline int T1(const Unit *u, int n, int k) { return GetI(u->b[n], k); }
extern "C" bool func_0886D508(Unit *u, int kind)
{
    bool r = false;
    int i, j;
    if (kind != 0 || !(u->f140 & 1)) {
        r = u->f140 != 0;
        func_0886C598(u);
    }
    if (kind == 1 || kind == 2) {
        if (!r && u->f17C > 0)
            r = true;
        u->f17C = 0;
        func_08843434(u, 4);
        if (kind == 1) {
            for (int i = 0, *st = u->f15C; i < 4; i++) {
                if (u->Has4(i) && st[i] != 3) {
                    if (!r && u->Any())
                        r = true;
                    u->Clear4(i);
                }
            }
            for (j = 0; j < 7; j++) {
                if (!K1(u, j, 5) || T1(u, j, 5) != 3) {
                    if (!r && K1(u, j, 5))
                        r = true;
                    u->Clear(j, 5);
                }
                if (!K1(u, j, 6) || T1(u, j, 6) != 3) {
                    if (!r && K1(u, j, 6))
                        r = true;
                    u->Clear(j, 6);
                }
                if (!K1(u, j, 7) || T1(u, j, 7) != 3) {
                    if (!r && K1(u, j, 7))
                        r = true;
                    u->Clear(j, 7);
                }
                if (!K1(u, j, 8) || T1(u, j, 8) != 3) {
                    if (!r && K1(u, j, 8))
                        r = true;
                    u->Clear(j, 8);
                }
                if (!K1(u, j, 11) || T1(u, j, 11) != 3) {
                    if (!r && K1(u, j, 11))
                        r = true;
                    u->Clear(j, 11);
                }
                if (!K1(u, j, 25) || T1(u, j, 25) != 3) {
                    if (!r && K1(u, j, 25))
                        r = true;
                    u->Clear(j, 25);
                }
                if (!K1(u, j, 28) || T1(u, j, 28) != 3) {
                    if (!r && K1(u, j, 28))
                        r = true;
                    u->Clear(j, 28);
                }
            }
        } else if (kind == 2) {
            if (!r && u->f158 != 0)
                r = true;
            u->f158 = 0;
            for (i = 0; i < 4; i++) {
                u->f16C[i] = 0;
                u->f15C[i] = 0;
            }
            for (j = 0; j < 7; j++) {
                if (!r && K1(u, j, 5))
                    r = true;
                u->Clear(j, 5);
                if (!r && K1(u, j, 6))
                    r = true;
                u->Clear(j, 6);
                if (!r && K1(u, j, 7))
                    r = true;
                u->Clear(j, 7);
                if (!r && K1(u, j, 8))
                    r = true;
                u->Clear(j, 8);
                if (!r && K1(u, j, 11))
                    r = true;
                u->Clear(j, 11);
                if (!r && K1(u, j, 25))
                    r = true;
                u->Clear(j, 25);
                if (!r && K1(u, j, 28))
                    r = true;
                u->Clear(j, 28);
                if (!r && K1(u, j, 5))
                    r = true;
            }
        }
    }
    return r;
}
