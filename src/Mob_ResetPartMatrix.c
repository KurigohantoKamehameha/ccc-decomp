typedef struct M { int m[16]; } M;
typedef struct E { char p[0x1A0]; M m; } E;
typedef struct A { char p[0x88]; E *e; char q[4]; M m; } A;
int Mob_ResetPartMatrix(A *a, int i)
{
    if (!a || !a->e || i < 0) return 0;
    a->e[i].m = a->m;
    return 1;
}
