struct V { float x, y, z, w; };
struct Chr { char p[0x10]; float radius; };
struct Actor { char p00[0xC]; int kind; char p10[0xC]; int flags; char p20[0x1C]; int f3C, f40; char p44[0x2C]; int f70; char p74[0x60]; int fD4; char pD8[0x834]; int *f90C; char p910[0x38]; Chr *chr; char p94C[0xD4]; V pos; char pA30[0x11D4]; virtual void v0(); virtual void v1(); };
struct Node { Actor *actor; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct Cmd { int op; void *fn; void *arg; };
struct GS { int f0, flags; };
struct Ge { Cmd *cur; };
extern "C" {
extern GS g_GameState;
extern Group g_ActorMgr[4];
extern Ge *D_08B64DE0;
int CharaRes_AllReady(void); int func_089616C4(void); void func_088E3674(int);
void func_08817208(void *); void func_08817240(void *); void func_08817224(void *);
int func_08966F90(void); int func_08805724(void); void func_0880E1F0(Actor *); void func_0882282C(Actor *); void func_0880BB30(Actor *);
int func_08826B4C(Actor *); int Chara_GetMaxHp(Actor *); int func_088270A0(Actor *); int Chara_GetHp(Actor *); int func_08829600(Actor *);
void func_088C11D0(V *, float, int, int, int, int, int, int);
void func_08961AC0(void); void func_088DD514(void); void func_088DD670(void); void func_08961A90(void); void func_088DD7D4(void); void func_08961A60(void);
}
inline void Callback(void (*fn)(void *), void *arg) { func_088E3674(1); Cmd *c = D_08B64DE0->cur; c->op = 0x1B; c->fn = (void *)fn; c->arg = arg; D_08B64DE0->cur++; D_08B64DE0->cur->op = 0; }
extern "C" void Proc_Render3D(void)
{
    int i;
    Node *n;
    if (!CharaRes_AllReady())
        return;
    if ((!(g_GameState.flags & 0x40) || (g_GameState.flags & 0x80)) && func_089616C4()) {
        Callback(func_08817208, 0);
        for (i = 0; i < 4; i++) {
            Node *head = &g_ActorMgr[i].head;
            for (n = head->next; n != head; n = n->next) {
                Actor *a = n->actor;
                if (!a->f90C)
                    continue;
                if (a->f40 & 0x54000)
                    continue;
                if (a->flags & 0x8004)
                    continue;
                if (a->f70 == 5)
                    continue;
                if (!(*a->f90C & 1))
                    continue;
                Callback(func_08817240, a);
            }
        }
        Callback(func_08817224, 0);
    }
    int m8 = func_08966F90();
    i = 0;
    for (; i < 4; i++) {
        Node *head = &g_ActorMgr[i].head;
        for (n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->f40 & 0x54000)
                continue;
            if (a->flags & 4)
                continue;
            if (!func_08805724() && a->fD4 && !(a->f3C & 0x580)) {
                if (a->fD4 % 8 < 3)
                    continue;
            }
            if (a->f70 == 5)
                continue;
            func_0880E1F0(a);
            func_0882282C(a);
            a->v1();
            func_0880BB30(a);
            if (a->flags & 0x80)
                continue;
            if (!(m8 & 8))
                continue;
            if (i == 0)
                continue;
            if (a->kind == 2 || a->kind == 3)
                continue;
            if (func_08805724())
                continue;
            func_088C11D0(&a->pos, a->chr->radius, func_08826B4C(a), Chara_GetMaxHp(a), func_088270A0(a), Chara_GetHp(a), func_08829600(a), (int)(255.0f - a->f70 / 5.0f * 255.0f));
        }
    }
    func_08961AC0();
    func_088DD514();
    func_088DD670();
    func_08961A90();
    func_088DD7D4();
    func_08961A60();
}
