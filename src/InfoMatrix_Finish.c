typedef struct T { int a, b, c; unsigned char d, e; } T;
typedef struct S { char pad[0x1210]; char p[0x14]; T t; } S;
void InfoMatrix_SetParam(void *, T *);
void InfoMatrix_Finish(S *s)
{
    T t;
    t.a = s->t.a; t.b = s->t.b; t.c = s->t.c; t.e = s->t.e; t.d = 1;
    InfoMatrix_SetParam(s->p, &t);
}
