typedef struct E { char d[0x240]; } E;
typedef struct P { E *arr; char pad[0x490]; int n; } P;
typedef struct S { P *p; char pad[8]; unsigned char bC, bD; } S;
void func_088FBEE0(E *);
void func_0883E108(S *s)
{
    int i;
    if (s->p && s->bD) {
        for (i = 0; i < s->p->n; i++) {
            E *e = &s->p->arr[i];
            if (e)
                func_088FBEE0(e);
        }
        s->bC = 0;
    }
}
