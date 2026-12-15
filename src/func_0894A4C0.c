typedef struct X { char p[0xA8]; int kind; } X;
typedef struct O O;
void func_0894C6D0(O *, X *, int);
void func_0894CE3C(O *, X *, int);
void func_0894A0C8(O *, X *, int);
void func_0894A2F8(O *, X *, int);
void func_0894A4C0(O *o, X *x, int a)
{
    switch (x->kind) {
    case 4: func_0894C6D0(o, x, a); break;
    case 6: func_0894CE3C(o, x, a); break;
    case 8: func_0894A0C8(o, x, a); break;
    case 9: func_0894A2F8(o, x, a); break;
    }
}
