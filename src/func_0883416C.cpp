extern "C" {
struct Unit { int actor; char p[0x14]; int f18; };
struct Hud;
struct Battle { char p[0xE8]; int fE8; char p1[8]; Unit *units[4]; int f104[6]; char q[0xF4]; int f210[6]; char r[0x1B8]; Hud *hud; void Show(int k); };
extern void *D_08A27468;
void func_0884EDE8(Battle *);
void func_08834A70(Battle *, int);
int func_0884BA5C(void);
int func_0884BAA8(void);
int func_088332E4(int, int);
void func_0884D0E4(Battle *);
void func_08856B94(Hud *, int, int, int, int);
int Layout_IsMotionStop(Hud *);
void func_0885A218(Hud *);
void func_0880B0E8(int, int);
void func_0884FA20(Battle *, int);
void func_0882FBE0(void *, int, int);
void func_088673F8(Unit *, int, int, int);
int Chara_GetKind(int);
void func_08821E40(int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void Battle::Show(int k) { Hud *h = hud; func_08856B94(h, k, 1, 0, 1); }

void func_0883416C(Battle *b)
{
    func_0884EDE8(b);
    func_08834A70(b, 1);
    int r = func_0884BA5C();
    if (r)
    {
        if (func_0884BAA8())
        {
            for (int i = 0; 6 > i; i++)
                b->f104[i] = func_088332E4(b->f210[i], 1);
        }
        else
            func_08834A70(b, 0);
        func_0884D0E4(b);
        if (!b->fE8)
        {
            func_08856B94(b->hud, 3, 1, 0, 1);
            while (!Layout_IsMotionStop(b->hud))
                func_0885A218(b->hud);
        }
        for (int i = 0; i < 4; i++)
        {
            bool has = At(b->units, i) != 0;
            if (has)
            {
                Unit *ew = At(b->units, i);
                func_0880B0E8(ew->actor, 2);
            }
        }
    }
    else
    {
        func_0884FA20(b, 2);
        func_0882FBE0(D_08A27468, 0xB, 0);
        func_088673F8(*b->units, 1, 4, 0);
        if (!b->fE8)
        {
            func_08856B94(b->hud, 0, 1, 0, 1);
            if (1 == Chara_GetKind(At(b->units, 1)->actor))
                func_08821E40(At(b->units, 1)->f18);
        }
        else
            func_08856B94(b->hud, 1, 1, 0, 1);
        for (int i = 0; i < 4; i++)
        {
            bool has = 0 != At(b->units, i);
            if (has)
            {
                Unit *ew = At(b->units, i);
                func_0880B0E8(ew->actor, 0);
            }
        }
    }
}
}
