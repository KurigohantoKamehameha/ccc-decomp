extern "C" {
struct Side { char p[0x18]; int f11C[6]; char q[0x97]; unsigned char f1CB[6]; char r[0x3F]; };
struct Arg { int w[35]; };
struct Cfg { int f50, f54, f58[4], f68[4], f78[4], f88[4], f98[4], fA8[4], fB8, fBC, fC0, fC4, fC8, fCC[4]; };
struct Battle { char p[0x50]; Cfg c; char q[0x18]; int units[4]; Side side[2]; char r[0xB8]; unsigned char f3D4[2]; int f3D8[2]; char t[0x1C]; unsigned char f3FC[4]; };
extern Battle *g_Battle;
extern void *D_08A29A48;
extern void *D_08A27468;
void Field_SetEnabled(int, int);
void List_PushBack(void *, Battle *);
void Task_SetPriority(Battle *, int);
void func_0882C544(void *, float);
void func_0882E114(void *, float);
void func_0882DF44(void *);
void func_0884EB4C(Battle *);
void func_088352CC(Battle *);
void func_0884DC30(Battle *, int);
void func_0884E7F0(Battle *b, Arg *arg)
{
    Field_SetEnabled(0, 1);
    List_PushBack(D_08A29A48, b);
    Task_SetPriority(b, 2);
    func_0882C544(D_08A27468, 0.785398185f);
    func_0882E114(D_08A27468, 0.0f);
    func_0882DF44(D_08A27468);
    func_0884EB4C(b);
    g_Battle = b;
    for (int i = 0; i < 4; i++) {
        b->units[i] = 0;
        b->f3FC[i] = 0;
    }
    b->c.f50 = -1;
    b->c.f54 = 0;
    for (int i = 0; i < 4; i++) {
        b->c.f58[i] = -1;
        b->c.f68[i] = -1;
        b->c.fCC[i] = 0;
        b->c.f88[i] = -1;
        b->c.f98[i] = 1;
        b->c.fA8[i] = -1;
        b->c.f78[i] = 0;
    }
    b->c.fB8 = 0x82;
    b->c.fBC = 0;
    *(Arg *)&b->c = *arg;
    b->c.fC0 = 0;
    b->c.fC4 = 0;
    b->c.fC8 = 0;
    func_088352CC(b);
    func_0884DC30(b, 0);
    for (int i = 0; i < 2; i++) {
        b->f3D4[i] = 0;
        b->f3D8[i] = 0;
        for (int j = 0; j < 6; j++) {
            b->side[i].f11C[j] = 0;
            b->side[i].f1CB[j] = 0;
        }
    }
    b->c.fC8 |= 1;
}
}
