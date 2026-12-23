extern "C" {
typedef struct Cmd { int op; int a; float x; float y; } Cmd;
typedef struct O { char pad[0x8C]; int f8C; float f90; float f94; } O;
extern int *D_08B64DE0;
void func_088E3674(int);
void func_088E3728(void);
inline void Put(O *o)
{
    float x = o->f90;
    float y = o->f94;
    int a = o->f8C;
    Cmd *c = (Cmd *)*D_08B64DE0;
    c->op = 4;
    c->a = a;
    c->x = x;
    c->y = y;
    *D_08B64DE0 += 0x10;
    *(int *)*D_08B64DE0 = 0;
}
void BgField_ApplyFog(O *o)
{
    func_088E3674(1);
    Put(o);
    func_088E3674(0);
    Put(o);
    func_088E3728();
}

}
