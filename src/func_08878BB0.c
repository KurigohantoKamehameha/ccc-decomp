typedef struct B2 { unsigned char a, b; } B2;
typedef struct O { char pad[0xB0]; char fB0[0x18]; int fC8; int fCC; int fD0; } O;
extern char D_089B52D8[1];
void func_089A0A44(void *, B2 *);
void func_089A09FC(void *, void *, int);
void func_08878BB0(O *o, int a, int b)
{
    B2 t;
    o->fC8 = a; if (o->fC8 < 0) o->fC8 = 0;
    o->fD0 = b;
    t.a = 0;
    t.b = 0;
    func_089A0A44(o->fB0, &t);
    func_089A09FC(o->fB0, D_089B52D8, 0);
}
