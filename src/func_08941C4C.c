typedef struct O { int a; int h; char p[0xA0]; int mode; char q[0x28]; signed char flags; char r[0xB]; char list[4]; } O;
void func_08941964(O *);
void func_089561F0(void);
void func_08956214(void);
int func_089560B4(int);
void sceGuDisable(int, int);
void *func_0894D2C0(void *);
void *func_0894D320(void *);
void func_08949CC8(void *, O *, int);
void func_08949D7C(O *, int);
void func_08941448(O *, int);
void func_08941C4C(O *o, int x)
{
    func_08941964(o);
    if (o->flags & 0x10) func_089561F0(); else func_08956214();
    if (func_089560B4(o->h) == 0x12) sceGuDisable(1, 0);
    if (o->mode) {
        void *e;
        for (e = func_0894D2C0(o->list); e; e = func_0894D320(o->list)) func_08949CC8(e, o, x);
    } else func_08949D7C(o, x);
    func_08941448(o, x);
}
