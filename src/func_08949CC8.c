typedef struct X { char p[0xA8]; int kind; } X;
typedef struct O { char p[0x23D]; signed char flags; } O;
void func_08948F30(O *, X *, int);
void func_0894900C(O *, X *, int);
void func_089490C8(O *, X *, int);
void func_08949104(O *, X *, int);
void func_08949CC8(O *o, X *x, int a)
{
    if (o->flags & 8) {
        switch (x->kind) {
        case 0: func_08948F30(o, x, a); break;
        case 1: func_0894900C(o, x, a); break;
        case 2: func_089490C8(o, x, a); break;
        case 5: func_08949104(o, x, a); break;
        case 3: case 4: case 6: case 7: break;
        }
    }
    o->flags &= ~0x10;
}
