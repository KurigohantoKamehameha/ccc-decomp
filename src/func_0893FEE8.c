typedef struct E { char p[0x1C]; unsigned char on; char p2[3]; } E;
typedef struct S { E *e; unsigned int n; int p8; signed char flags; } S;
int func_0893FA78(S *);
void func_0893FEE8(S *s)
{
    unsigned int i;
    if (!(s->flags & 4)) s->flags |= 4;
    if (func_0893FA78(s) < 2) {
        s->flags |= 2;
        return;
    }
    for (i = 0; i < s->n; i++) {
        if (s->e[i].on) {
            s->e[i].on = 0;
            break;
        }
    }
}
