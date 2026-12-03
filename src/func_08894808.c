typedef struct Pair { unsigned char a, b; } Pair;
typedef struct O { char p[0x85C]; char m85C[0x870 - 0x85C]; Pair cur; } O;
extern O *D_08A28C88;
extern void func_089A2694(void *, Pair *);
void func_08894808(void)
{
    Pair p;
    if (D_08A28C88) {
        p.a = D_08A28C88->cur.a;
        p.b = D_08A28C88->cur.b;
        p.a = 1;
        func_089A2694(D_08A28C88->m85C, &p);
    }
}
