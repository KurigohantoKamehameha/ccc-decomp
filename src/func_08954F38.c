typedef struct X { char pad[0xC8]; float fC8; float fCC; char pad2[4]; char b0 : 1, b1 : 1, b2 : 1; char pad3[5]; short fDA; } X;
typedef struct O { int a; short f4; short f6; short ids[32]; } O;
X *func_089439E8(int);
void func_08941834(X *, float);
void func_08954E58(O *, int);
void func_08954F38(O *o, float t)
{
    int i;
    for (i = 0; i < 32; i++) {
        X *x = func_089439E8(o->ids[i]);
        if (x == 0) continue;
        if ((o->f4 & 4) && x->fDA < 0) {
            x->b1 = 0;
            x->fC8 = x->fCC;
            x->b0 = 0;
        }
        func_08941834(x, t);
        if (x->b2) func_08954E58(o, i);
    }
}
