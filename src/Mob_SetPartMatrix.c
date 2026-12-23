typedef struct M { int m[16]; } M;
typedef struct E { char p[0x1A0]; M m; } E;
typedef struct A { char p[0x88]; E *e; } A;
int Mob_SetPartMatrix(A *a, int i, const M *m)
{
    if (!a || !a->e || i < 0 || !m) return 0;
    a->e[i].m = *m;
    return 1;
}
