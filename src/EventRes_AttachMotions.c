typedef struct E { int a; int b; char c[0x44]; } E;
typedef struct O { char pad[0x26CC]; E e[15]; } O;
typedef struct A { char pad[0x14]; int f14; char p2[0x8DC - 0x18]; int f8DC; } A;
void *CharaData_Find(void);
void func_0881E9E8(void *, int, int *, void *, void *, void *);
void MotionSet_SetPak(int, int, int);
void EventRes_AttachMotions(O *o, A *a)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (o->e[i].b == a->f14) {
            int v;
            func_0881E9E8(CharaData_Find(), o->e[i].a, &v, o->e[i].c, 0, 0);
            MotionSet_SetPak(a->f8DC, o->e[i].a, v);
        }
    }
}
