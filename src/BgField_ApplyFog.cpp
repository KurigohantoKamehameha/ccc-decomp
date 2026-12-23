extern "C" {
typedef struct Cmd { int op; int a; float x; float y; } Cmd;
typedef struct O { char pad[0x8C]; int f8C; float f90; float f94; } O;
extern int *D_08B64DE0;
void RenderQueue_Select(int);
void RenderQueue_Flush(void);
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
    RenderQueue_Select(1);
    Put(o);
    RenderQueue_Select(0);
    Put(o);
    RenderQueue_Flush();
}

}
