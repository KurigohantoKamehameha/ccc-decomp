struct Inner { char pad[0xD5]; char fD5; };
struct Arg1 { struct Inner *f0; };
struct S1 { char pad[6]; short f6; short f8; unsigned short fA; };
struct S2 { char pad[0x240]; short f240; };
int func_0894D794(struct Arg1 *);
struct S2 *func_0894D820(int);
void func_0894D1B0(struct S1 *s1, struct Arg1 *s0) {
    int id = func_0894D794(s0);
    if (id < 0) return;
    func_0894D820(id);
    if (s1->f6 >= 0) {
        struct S2 *x = func_0894D820(s1->f8);
        { short v = id; x->f240 = v; }
        s1->f8 = id;
    } else {
        s1->f6 = id;
        s1->f8 = id;
    }
    s1->fA++;
    if (s0->f0) {
        s0->f0->fD5 |= 0x20;
    }
}
