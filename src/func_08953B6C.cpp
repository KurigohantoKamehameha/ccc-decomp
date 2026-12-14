struct E { int key; char p[0x20]; };
struct T { E *e; int n; };
extern "C" T D_08A2B500;
extern "C" int func_08953338(E *, int);
extern "C" int func_08953B6C(E **out, int *res, int k)
{
    if (!out || !res) return 0;
    for (int i = 0; i < D_08A2B500.n; i++) {
        E *e = &D_08A2B500.e[i];
        bool used = e->key != 0;
        if (used) {
            *res = func_08953338(e, k);
            if (*res) {
                *out = &D_08A2B500.e[i];
                return 1;
            }
        }
    }
    return 0;
}
