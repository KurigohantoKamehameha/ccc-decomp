typedef struct G2 { int a; unsigned int f; } G2;
typedef struct St { unsigned char a; unsigned char on; } St;
typedef struct O { char p[0xA0]; char mA0[0x14]; St st; char pB6[0xC0 - 0xB6]; int mode; } O;
extern G2 g_GameState;
extern void func_089A0374(void *, O *);
extern void func_088732F0(void);
extern int func_08957470(void);
extern void func_0895748C(int);
void func_08873378(O *o)
{
    St *s;
    func_089A0374(o->mA0, o);
    s = &o->st;
    if (s->on == 1) {
        func_088732F0();
        if (o->mode == 0 || o->mode == 1 || o->mode == 2) {
            g_GameState.f |= 0x40000000;
            func_0895748C(func_08957470());
        }
    }
}
