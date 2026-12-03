typedef struct Side { void *u[2]; } Side;
typedef struct O { char p[0xF4]; Side side; } O;
typedef struct Tab { int v[4]; } Tab;
extern Tab D_08A2D670[2];
extern void func_08846008(void *, int, int);
extern void func_088673F8(void *, int, int, int);
extern void func_0884E400(O *, int, Tab *, Tab *);
extern void func_0884FA20(O *, int);
void func_0884D038(O *o)
{
    Side *s = &o->side;
    func_08846008(s->u[0], 0, 0);
    func_08846008(s->u[1], 0, 0);
    func_088673F8(s->u[0], 0, 3, 0);
    func_088673F8(s->u[0], 1, 2, 0);
    func_088673F8(s->u[0], 0, 0, 0);
    func_0884E400(o, 2, &D_08A2D670[0], &D_08A2D670[1]);
    func_0884FA20(o, 2);
}
