typedef struct { char p[0x3A4]; int ids[2]; char x; unsigned char done; } S;
extern int func_0883CD78(int);
extern void *func_0883CC1C(int);
extern void func_0884AF64(void *, int, int, int);
extern void func_0884AE10(void *);
void func_0883D8A0(S *s)
{
    if (!s->done) {
        unsigned int i;
        void *p;
        for (i = 0; i < 2; i++) {
            int id = s->ids[i];
            if (id >= 0) {
                if (id == 0xAA || id == 0xAB || id == 0xAC || id == 0xAD || id == 0xAE || id == 0xAF) {
                    func_0883CD78(i + 1);
                    p = func_0883CC1C(i + 1);
                    if (p)
                        func_0884AF64(p, s->ids[i], 0, 0);
                }
            }
        }
        func_0883CD78(0);
        p = func_0883CC1C(0);
        if (p)
            func_0884AE10(p);
        s->done = 1;
    }
}
