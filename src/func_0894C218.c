typedef struct Q { char p0[0x9C]; float x, y, z, ox, oy, oz; char pB4[0xC0 - 0xB4]; char sC0[0xC]; char sCC[0x10]; char sDC[0x10]; char sEC[0x20]; char s10C[0x10]; char s11C[0x24]; char s140[0x23]; unsigned char b163; char p164[0xC]; char s170[0x20]; char s190[0x14]; int f1A4; char p1A8[4]; float f1AC, f1B0, f1B4; char p1B8[0x23C - 0x1B8]; signed char f23C; char p23D[5]; short h242; } Q;
typedef struct T { char p[0x23E]; short h23E; } T;
typedef struct O { char *k0, *k4, *k8, *kC, *k10, *k14, *k18, *k1C, *k20, *k24, *k28, *k2C, *k30, *k34; char p38[0xA8 - 0x38]; int fA8; char pAC[0xD5 - 0xAC]; signed char d5; char pD6[4]; short dA; } O;
T *func_0894D820(short); float func_089441A0(void); void func_089441AC(float); int func_089441DC(void); int func_08944870(void *); int func_089560B4(char *); void *func_089439E8(short); int func_089416C0(void *, short); float func_089441B8(void); int func_0893FEC8(int); void func_0893FEE8(int, float); int func_08944844(void *); int func_08944860(void *);
void func_0894505C(void *, char *); void func_089450DC(void *, char *); void func_089454B8(void *, char *); void func_089456E0(void *, char *); void func_08945838(void *, char *); void func_08945BCC(void *, char *); void func_08946298(void *, char *); void func_089466C8(void *, char *); void func_0894A588(Q *, O *);
void func_089495B4(Q *, O *); void func_08949650(Q *, O *); void func_089495FC(Q *, O *); void func_089497A4(Q *, O *); void func_089497C0(Q *, O *); void func_089497DC(Q *, O *);
int func_08956144(char *); int func_08956138(char *); void func_0894A914(Q *, int, int);
static __inline void Disp(Q *q, O *o, int kind) {
    switch (kind) {
        case 2: func_089495B4(q, o); break;
        case 3: func_08949650(q, o); break;
        case 4: func_089495FC(q, o); break;
        case 5: func_089497A4(q, o); break;
        case 7: func_089497C0(q, o); break;
        case 8: func_089497DC(q, o); break;
    }
}
static __inline void Disp2(Q *q, O *o, int *kind) {
    switch (*kind) {
        case 2: func_089495B4(q, o); break;
        case 3: func_08949650(q, o); break;
        case 4: func_089495FC(q, o); break;
        case 5: func_089497A4(q, o); break;
        case 7: func_089497C0(q, o); break;
        case 8: func_089497DC(q, o); break;
    }
}
static __inline void Disp3(Q *q, O *o, short kind) {
    switch (kind) {
        case 2: func_089495B4(q, o); break;
        case 3: func_08949650(q, o); break;
        case 4: func_089495FC(q, o); break;
        case 5: func_089497A4(q, o); break;
        case 7: func_089497C0(q, o); break;
        case 8: func_089497DC(q, o); break;
    }
}
static __inline void Disp4(Q *q, O *o, int kind) {
    switch (kind - 2) {
        case 0: func_089495B4(q, o); break;
        case 1: func_08949650(q, o); break;
        case 2: func_089495FC(q, o); break;
        case 3: func_089497A4(q, o); break;
        case 5: func_089497C0(q, o); break;
        case 6: func_089497DC(q, o); break;
    }
}
void func_0894C218(Q *q, O *o)
{
    int kind;
    if (!(q->f23C & 2)) {
        T *t = func_0894D820(q->h242);
        if (t && t->h23E < 0) q->h242 = -1;
        kind = o->fA8;
        func_089441AC(func_089441A0() * q->f1B0);
        if (func_089441DC() && func_08944870(q->s140) && !q->b163) q->f23C &= ~1;
        if (o->d5 & 6 && func_089560B4(o->k4) == 6) {
            void *p = func_089439E8(o->dA);
            if (!p || !func_089416C0(p, q->h242)) {
                q->f23C &= ~1;
                q->f1B4 = 0.0f;
            }
        }
        if (!(q->f23C & 1)) {
            q->f1B4 -= func_089441B8();
            if (q->f1B4 < 0.0f && q->f1AC != 0.0f) {
                if (kind == 5 && q->b163 && !func_0893FEC8(q->f1A4)) {
                    func_0893FEE8(q->f1A4, 1.0f);
                    goto end;
                }
                q->f23C |= 2;
                goto end;
            }
        }
        if (func_08944844(q->sC0)) func_0894505C(q->sC0, o->k14);
        if (func_08944844(q->sCC)) func_089450DC(q->sCC, o->k18);
        if (func_08944844(q->sDC)) func_089450DC(q->sDC, o->k1C);
        if (func_08944844(q->sEC)) func_089454B8(q->sEC, o->k20);
        if (func_08944844(q->s10C)) func_089456E0(q->s10C, o->k24);
        if (func_08944844(q->s11C)) func_08945838(q->s11C, o->k2C);
        if (func_08944844(q->s140)) func_08945BCC(q->s140, o->k28);
        if (func_08944844(q->s170) || func_08944860(q->s170)) func_08946298(q->s170, o->k30);
        if (func_08944844(q->s190)) func_089466C8(q->s190, o->k34);
        func_0894A588(q, o);
        {
            int k = kind;
            Disp(q, o, k);
        }
        int n = 4;
        int k, m;
        if (o->fA8 != 1) n = func_08956144(o->k2C);
        k = n;
        m = func_08956138(o->k2C);
        if (q->f1AC == 0.0f) {
            func_0894A914(q, k, m);
        }
        else if (n == 7) {
            if (q->x != q->ox || q->y != q->oy || q->z != q->oz) func_0894A914(q, k, m);
        }
        else if (func_08944844(q->s11C)) {
            func_0894A914(q, k, m);
        }
        q->f1AC += func_089441B8();
    }
    end:;
}
