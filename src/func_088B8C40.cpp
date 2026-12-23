extern "C" {
struct Mob { int f0, f4; };
struct S { Mob *mob; };
struct Quad { float v[12]; };
void Mob_GetPartMatrix(int, int, Quad **);
void Mob_SetPartMatrix(int, int, Quad *);
inline void Swap(float *a, float *b) { float t = *a; *a = *b; *b = t; }
void func_088B8C40(S *s, short *pair)
{
    int i = pair[0];
    int j = pair[1];
    if (i >= 0 && j >= 0) {
        Quad *a = 0;
        Quad *b = 0;
        Mob_GetPartMatrix(s->mob->f4, i, &a);
        Mob_GetPartMatrix(s->mob->f4, j, &b);
        Swap(&a->v[0], &b->v[0]);
        Swap(&a->v[1], &b->v[1]);
        Swap(&a->v[2], &b->v[2]);
        Swap(&a->v[3], &b->v[3]);
        Swap(&a->v[4], &b->v[4]);
        Swap(&a->v[5], &b->v[5]);
        Swap(&a->v[6], &b->v[6]);
        Swap(&a->v[7], &b->v[7]);
        Swap(&a->v[8], &b->v[8]);
        Swap(&a->v[9], &b->v[9]);
        Swap(&a->v[10], &b->v[10]);
        Swap(&a->v[11], &b->v[11]);
        Mob_SetPartMatrix(s->mob->f4, i, a);
        Mob_SetPartMatrix(s->mob->f4, j, b);
    }
}
}
