struct Item { char pad[0xDD]; signed char fDD; };
struct S { int f0; short f4; unsigned short f6; short f8[33]; unsigned char f4A; };
void func_08954D24(struct S *, int);
struct Item *func_089439E8(short);
int func_08954F38(struct S *, float);
int func_0895511C(struct S *s, unsigned int a1, int v, float c) {
    if (a1 >= s->f6) {
        if (!(s->f4 & 1)) {
            int j = 0; int i; int best; int lo; struct Item *it;
            short t;
            func_08954D24(s, v);
            for (i = 0; i < s->f4A - 1; i++) {
                it = func_089439E8(s->f8[i]);
                if (it) {
                    lo = it->fDD;
                    best = i;
                    for (j = i + 1; j < s->f4A; j++) {
                        struct Item *it = func_089439E8(s->f8[j]);
                        if (it && it->fDD < lo) {
                            lo = it->fDD;
                            best = j;
                        }
                    }
                    t = s->f8[i];
                    s->f8[i] = s->f8[best];
                    s->f8[best] = t;
                }
            }
        }
        if (s->f4A == 0) return 0;
        func_08954F38(s, c);
    }
    return 1;
}
